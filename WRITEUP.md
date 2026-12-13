# CryptoPro NGate VPN — what it is, how it works, how this was done

A from-scratch reconstruction of CryptoPro NGate's VPN protocol: a Python
gateway mock, a usable Python VPN client with a real TUN interface, and a
lab where the stock vendor gateway passes real traffic to that client,
including over real open-source GOST-TLS. Nothing here reimplements GOST
primitives — Streebog comes from the `gostcrypto` package, TLS GOST comes
from the open-source `gost-engine` + open-source `stunnel`.

## 1. How the NGate VPN works (as reverse-engineered)

Three processes on the client machine cooperate:

- `ngateclient` / `ngateconsoleclient` — control plane (HTTPS) plus data
  plane (one TLS WebSocket per tunnel). Key classes: `vpnSession`,
  `dynamicTunnel`, `gatewayConfig`, `tunnelConfig`.
- `ngatetun` — privileged helper owning `/dev/net/tun`, routes, DNS.
  Talks to the clients over a `QLocalSocket` (`/tmp/ngatetuncmdint`) with
  an 8-byte length header + `QDataStream` framing. Commands:
  Open/Close/Configure/Deconfigure/GetConfigInfo; packets flow as raw IP.

Control plane — `POST https://<gateway>/ng_login_and_cln_tunnels`
(`username=…&password=…&otppin=…&otp=…`, or `GET` with no credentials).
The reply sets a `nginxauth` cookie and returns JSON listing tunnels
(`TCPTunnels`/`IPTunnels` with `RemoteURI: wss://…`, client address,
netmask, gateway, MTU, DNS, pushed subnets). Other endpoints:
`/ng_refresh_tunnel_session`, `/ng_tunnel_logout`, `/ng_change_password`,
extra-auth 302 flow. Session identity is
`SessionId = base64(Streebog-256(nginxauth cookie))` (GOST R 34.11-2012,
provider `CALG_GR3411_2012_256`, SHA-256 fallback only without CSP).

Data plane — one `wss://` WebSocket per tunnel, `Cookie: nginxauth=…`
header, GOST cipher suites on a production server. Above TLS there is no
extra encryption: each binary WS message is one raw IP packet in each
direction. Keepalive is WS ping/pong with RTT stats and a watchdog.

Gateway side (from the server ISO):nginx with Lua (`ngate_nginx`
module) terminates TLS and checks cookies via a CSP HMAC key, Tarantool
stores sessions and answers `check_access`, and `ng-ip-ws-proxy` bridges
WebSockets to a TUN device. The stock login path never calls
`check_cookie` (it forwards the backend's cookie straight to
`Set-Cookie`); the tunnel path does (`res_access.lua` → `check_cookie` +
TNT `check_access` → proxy to the ws-proxy).

## 2. How this was done, step by step

1. **Unpack + decompile.** The Linux x64 offline installer
   (`installerLin-offline-1.0.20-98-ga6f39b7-x64`, QtIF format) was carved
   into components (`cprongate/`: GUI client, console client, `ngatetun`,
   7za) and decompiled with IDA (`ida_out*/`, scripts `ida_*.py` run via
   `/Users/karim/ida-docker/idat`). Findings became `ngate-vpn-protocol.md`.
2. **PoC gateway** (`poc_server.py`, stdlib + `gostcrypto`, hard-fails
   without it): implements the real session API with the real Streebog
   session-ID algorithm. Plain RSA test certs — it covers the protocol
   above TLS, not the GOST handshake.
3. **PoC client** (`poc_client.py`, same stack rules): all auth methods —
   user/pass, OTP (missing/correct/wrong), extra-auth 302, locked, anon
   on/off, client-cert mutual TLS, password-change, refresh, logout —
   plus WS data-plane ping. An 11-scenario matrix passes 11/11 on t27.
4. **Real-client E2E.** The stock ARM64 console client (1-byte patch to a
   GOST-cert check) + real `ngatetun` against the PoC server: TUN up,
   `ping` replies with ttl=64 (proof the packets came through our server,
   not the LAN), clean teardown.
5. **Real TUN mode for the PoC** (`--tun`): opens a real TUN interface,
   configures address/routes from the gateway JSON, pumps live kernel
   packets both ways. Verified on t27 host and in Docker (ttl=64);
   macOS utun path implemented, scripted (`lab/docker/mac_tun_test.sh`),
   awaiting a sudo run by the owner.
6. **Official gateway lab.** The server ISO
   (`installer-gate-1.0-R2-1-20221010-arm64.iso`) was unpacked to a
   rootfs, built into Docker image `ngate-root:1.0-R2-1`, and run on t27
   with host networking: official nginx + official ip-ws-proxy + the
   Python backend speaking the real session API. Anonymous login through
   the stock frontend works unmodified; the WS path needed a lab-only Lua
   shim (`res_access.lua`, later `ng_tunnel_logout.lua`) because this
   image cannot provision CSP key storage headless (no HDIMAGE reader
   ships in it, keygen has no entropy, imports fail) — documented, not
   hidden. Result: our PoC TUN client passes real traffic through the
   stock data plane (proxy counters `rp2/wp2`, ttl=64).
7. **Real open-source GOST transport.** `gost-engine` built from source;
   GOST CA + server cert minted; open-source `stunnel` 5.74 terminates
   RFC 9189 GOST-TLS (negotiated suite on the wire:
   `LEGACY-GOST2012-GOST8912-GOST8912`, TLS 1.2 — the engine has no
   TLS-1.3 GOST, so clients pin 1.2). Two shapes, both green: direct
   (PoC + engine, `POC_GOST_CIPHERS`) and subprocess
   (`poc-stunnel.sh` spawns one stunnel child per run: loopback RSA
   accept → loopback plain → GOST upstream; killed on exit, no LAN ports).
8. **Clean exits.** SIGTERM unwinds like Ctrl-C, a WS close frame is sent,
   routes/TUN are torn down, logout runs, exit code is preserved
   (`timeout --preserve-status`), and every E2E asserts ping **plus**
   `CLI_RC==0`, `logged out`, `POC CLIENT OK` (`CLEAN_EXIT=yes`).

## 3. Lab layout and repro

- `poc_server.py`, `poc_client.py` — the PoC pair.
- `lab/docker/` — every lab script: matrix (`run_matrix.sh`), TUN tests
  (`tun_*`), gateway stack (`gw-stack.sh`, `gw-lab-run.sh`,
  `gw-gen-confs.py`, `gw-backend.py`, `gw-config/`), probes
  (`gw-ws-probe.py`, `gw-e2e*.sh`), GOST bring-up (`gw-gost-*.sh`,
  `gost-engine.cnf`, `gw-server-net.sh`, `gw-gost-down.sh`), stunnel
  subprocess path (`poc-stunnel.sh`, `stunnel-redir.conf.tpl`,
  `gw-stunnel-e2e*.sh`), CSP experiments (`csp*`, `gw-spyraw.c`, …).
- `gate-src/`, `gate-sys/`, `cprongate/`, `unpacked/`, `ida_out*/`,
  `debs/`, `arm64/` — unpacked vendor artifacts and decompilation.
- `ngate-vpn-protocol.md` — full protocol notes (§1–§5.5).

Repro on t27 (all vendor binaries run there or in Docker, never on a Mac):

```bash
bash lab/docker/gw-lab-run.sh     # official gateway container
bash lab/docker/gw-server-net.sh  # host route + in-subnet endpoint
bash lab/docker/gw-gost-up.sh     # GOST-TLS front on :18443
bash lab/docker/gw-stunnel-e2e.sh # PoC+stunnel-child E2E (expect E2E_PASS)
```

Debug: `gw-ws-probe.py` (expect 101), `journalctl -t ng-ip-ws-proxy`,
`stunnel-*.log`, `tcpdump -i tun0` (ttl=64 is the discriminator —
ttl=61/62 is the office LAN, not the tunnel). Test license used in the
lab: `50500-10037-ELQF5-H28KM-8E6BA`. Server certs/keys are throwaway
lab material (see `.gitignore`).

## 4. Honest limits

- The lab gateway is original *binaries* (verified byte-identical) but
  not a full appliance: Python backend instead of directory
  service + Tarantool, two Lua shims for the CSP-cookie checks, GOST
  served by the stunnel front instead of `sspi_certificate`.
- Never tested against a fully provisioned production gateway. By code
  reading, user/pass (+OTP) flows should work there as-is (stock login
  never checks the cookie); cert-on-token auth will not (nothing here
  touches engine-resident keys).
- The PoC is a lab client, not a daily driver: no token/keychain
  identity, no DNS application, no reconnect, single tunnel, no IPv6,
  must run as root. A correct, minimal, proven base — not a product.
- macOS utun path is implemented but untested (needs the owner's sudo).

## Addendum (2026-12-13): macOS runs the crypto path end to end

The old `mac_tun_test.sh` (RSA, untested) is superseded by
`lab/docker/mac-gost-test.sh`. OpenSSL 4 (brew) has no ENGINE API and its
GOST provider registers no TLS cipher suites, so the Mac uses a small
self-built stack, all inside this repo: `lab/docker/build-mac-gost.sh`
compiles open-source stunnel 5.74 + gost-engine against Homebrew
openssl@3.6 into `thirdparty/mac-gost/` (pinned tarball SHA, committed
test CA at `lab/pki-test-ca/`). Stage 1 (`ping`, no sudo) is verified
from this Mac: loopback redir, GOST-TLS 1.2 negotiation, login 200,
WS 101, ICMP echo-reply through the official gateway, clean logout.
Stage 2 (`tun`, needs sudo for utun + routes) is prepared and waiting
on the owner to run it.
