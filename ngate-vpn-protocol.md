# CryptoPro NGate VPN — protocol notes

Version: `1.0.20-98-ga6f39b7` (Linux x64 offline installer)

Installer download:

- https://ng-client.cryptopro.ru/installer/offline/linux_x64/installerLin-offline-1.0.20-98-ga6f39b7-x64

Local copies / unpacked artifacts in this dir:

- `installerLin-offline-1.0.20-98-ga6f39b7-x64` — original QtIF 4.1.1 offline installer (ELF x64, 43M)
- `cprongate/` — merged payload (like `PKGBUILD` copies to `/opt/cprongate/`):
  - `ngateclient` (28M ELF GUI client)
  - `ngateconsoleclient` (12M ELF console client)
  - `ngatetun` (10M ELF privileged TUN helper)
  - `7za`, `ngate_logo_*.png`, `qt.conf`, `*.template`
- `unpacked/seg1|seg2|seg3` — per-component 7z carves
- `ida_out/tun_*.c` — IDA Hex-Rays decompilation of `ngatetun`
- `ida_out_client/proto_*.c`, `ida_out_client/gw_*.c` — IDA Hex-Rays decompilation of `ngateconsoleclient`
- `ida_dump*.py`, `dbg_demangle.py` — IDA batch scripts used via `/Users/karim/ida-docker/idat`

IDA used as:

```bash
/Users/karim/ida-docker/idat -A -S/work/ida_client_dump2.py /work/cprongate/ngateconsoleclient
/Users/karim/ida-docker/idat -A -S/work/ida_dump2.py /work/cprongate/ngatetun
```

## 1. Processes / trust boundary

- `ngateclient` / `ngateconsoleclient`: control plane + WebSocket data plane. Key classes: `vpnSession`, `dynamicTunnel`, `gatewayConfig`, `tunnelConfig`, `dynamicTunnelConfig`.
- `ngatetun`: privileged helper. Owns `/dev/net/tun`, routes, DNS. Talks to clients over `QLocalSocket` `/tmp/ngatetuncmdint` (`/tmp/ngatectrlint` in GUI build).

Local IPC framing (`commandInterfaceInstance::handleRead`, `ida_out/tun_004d7c20...c`): 8-byte length header + `QDataStream`-serialized block. Dispatch in `commandInterfaceInstance::processCommand` (`ida_out/tun_004d7240...c`):

- Commands: `Unknown, OpenTun, CloseTun, ConfigureTun, DeconfigureTun, GetConfigInfo`
- Packets: `Unknown, NetPacket`
- Responses: `Ok, Failed`

`OpenTun` uses base name `ntun2`, calls `tunDevice::openDevice` (`open("/dev/net/tun")` + `ioctl(TUNSETIFF)`, `ida_out/tun_004d2610...c`), then `ConfigureTun` → `tunDevice::configure` (`ida_out/tun_004d3d30...c`).

## 2. Control plane: HTTPS + `nginxauth` cookie

`vpnSession::login` (`ida_out_client/proto_01_...login...c`):

```text
POST https://<gateway>/ng_login_and_cln_tunnels
Content-Type: application/x-www-form-urlencoded

username=<urlenc>&password=<urlenc>&otppin=<urlenc>&otp=<urlenc>
```

If no credentials are configured it does `GET` on the same URL. Client cert from CryptoPro CSP can be attached via `QSslConfiguration`.

Response handling in `vpnSession::onHttpTransactionFinished` (`ida_out_client/proto_16_...onHttpTransactionFinished...c`):

- Requires `Set-Cookie: nginxauth=...`. That value becomes `vpnSession::mAuthCookie`.
- Checks `X-NG-Request-Password: 0/1`, `X-NG-Request-OTP-PIN: 1`, `X-NG-Request-OTP: 1`, `X-NG-Password-Change: prohibited/allowed/suggested/required`. These drive `extraAuth()`, OTP dialog, or `changePassword()`.
- Other endpoints:
  - `/ng_refresh_tunnel_session`
  - `/ng_tunnel_logout`
  - `/ng_change_password` (`&oldpassword=&newpassword=&newpasswordconfirmation=`)
- TLS verified with GOST chain + OCSP/CRL. `onHttpTransactionEncrypted` logs `SSL handshake succesful` and caches issuer list; `GOST required but peer using non-GOST cert -> stop`.

Session ID in `vpnSession::computeSessionId` (`ida_out_client/proto_20_...computeSessionId...c`):

```text
SessionId = base64( HASH( value_of_nginxauth_cookie ) )
```

`HASH` is `CryptCreateHash(hProv, 32801 /* CALG_GR3411_2012_256 */, ...)` via `CryptAcquireContext(PROV_GOST_2012_256)`, fallback to `QCryptographicHash::Sha256` if no CryptoPro provider. `vpnSession::obfuscateSessionIdHeader` (`ida_out_client/proto_13...c`) only masks `nginxauth=([^;]*)` and `Sec-WebSocket-Accept` in logs; wire value is unchanged.

## 3. Gateway config JSON

`gatewayConfig::parseFromJSon` (`ida_out_client/gw_0051aa40...parseFromJSon...c`) expects:

```json
{
  "TCPTunnels": [ { "RemoteURI": "wss://...", "ClientAddress": "...", "Netmask": "...", "GatewayAddress": "...", "MTU": 0, "Metric": { "Interface": { "Linux": 0 }, "Route": { "Linux": 0 } }, "DNSs": [], "Subnets": [{ "Network": "...", "Netmask": "..." }], "Name": "...", "Description": "...", "LocalPort": 0, "Version": "..." } ],
  "IPTunnels": [ "... same ..." ],
  "AuthCookie": "..."
}
```

All tunnel URIs must be `wss://`, else `WSS (ssl based websocket) is expected`.

Per-tunnel fields:

- `tunnelConfig::getTunnelRemoteURI` (`RemoteURI`), `getTunnelStartCommand` (`OnTunnelUp.StartCommand.Linux`)
- `dynamicTunnelConfig::getTunnelDNSes` (`DNSs[]`), interface/route metrics
- `dynamicTunnel::constructConfigurationCmd` (`ida_out_client/proto_29...constructConfigurationCmd...c`) builds the `ConfigureTun` map:

```text
ClientAddress, Netmask, MTU, InterfaceMetric, RouteMetric,
GatewayAddress, Network/Subnets + Netmask, ExcludeAddress%i,
Resource%i, DNSs -> Dns%i, SearchDomains -> SearchDomain%i,
DomainName, OverridePrimaryInterface
```

That map is sent over the local socket; `ngatetun` applies IP, MTU, metrics, routes (`0.0.0.0/1` + `128.0.0.0/1` split style), DNS/resolv.conf/NetworkManager, then `bringUp()`.

## 4. Data plane: `wss://` binary WebSocket, raw IP packets

One `QWebSocket` per tunnel, started in `dynamicTunnel::start` (`ida_out_client/proto_31...start...c`):

- URL = `RemoteURI` from config, hostname replaced by resolved IPv4 (`resolveAndStart`/`onResolve`).
- `Cookie: nginxauth=<authcookie>` header, proxy from `QNetworkProxyFactory`, `QSslConfiguration` with GOST ciphersuites (`GOST2012-GOST8912-GOST8912`, `GOST2001-GOST89-GOST89`, `TLS_GOSTR341001_WITH_28147_CNT_IMIT`, etc.).
- Signals: `binaryMessageReceived -> onReceivedPktFromWS`, `pong -> onReceivedPongFromWS`, `connected -> onWsConnected`, `disconnected/error/sslErrors`.

`dynamicTunnel::onWsConnected` (`ida_out_client/proto_34...onWsConnected...c`) verifies peer cert, optionally enforces GOST cert, sends `interfaceOpened`, connects `receivedPacket -> onReceivedPktFromTUN`, flushes queued TUN packets.

No extra encryption or framing above WebSocket:

- `dynamicTunnel::onReceivedPktFromTUN` (`ida_out_client/proto_27...c`): `QWebSocket::sendBinaryMessage(raw_ip_packet)`, or queue if WS not connected.
- `dynamicTunnel::onReceivedPktFromWS` (`ida_out_client/proto_26...c`): if TUN ready, `putPacketToSend()` to `ngatetun`; else append to local queue. `ngatetun` `readPacket`/`writePacket` are plain queue pop/push to the TUN fd.

Keepalive is WebSocket ping/pong: `dynamicTunnelPingInterval`, `dynamicTunnelPingWatchdogTimeout`, `dynamicTunnelForceMTU`, `dynamicTunnelOverridePrimaryInterface`. `onReceivedPongFromWS` (`ida_out_client/proto_23...c`) updates min/max/avg RTT stats; watchdog triggers `restartAndReconfig(cookie)`.

In short: **HTTPS login → `nginxauth` cookie + JSON with `wss://` URIs + IP/DNS/route plan → one TLS-GOST WebSocket per tunnel carrying raw IP packets as binary messages → local privileged TUN writer via Unix-socket IPC.**

## 5. PoC implementation (this repo)

- `poc_server.py` — gateway mock (stdlib + `gostcrypto` only, hard-fails without it).
  SessionId = `base64(Streebog-256(nginxauth cookie))`, matching the real client algorithm.
  TLS here is plain RSA (test certs); the real gateway terminates GOST TLS in nginx+sspi/CSP
  (`gate-sys/nginx/templates/siteCertificates.conf`: `sspi_certificate`, `sspi_verify_client`).
  Stock client enforces a GOST peer cert and refuses RSA — PoC covers the control+data plane
  above TLS, not the GOST handshake itself.
- `poc_client.py` — client mock (stdlib + `gostcrypto`, no fallbacks). Covers user/pass,
  OTP (missing/correct/wrong), extra-auth 302 follow-up, locked, anon (allowed/denied via
  `--allow-anon`), CERT_OOU mutual TLS, change-password flow, refresh with cookie rotation,
  logout, and WS data-plane ICMP echo (`--ping-test`).

Auth matrix, all passing on t27.local 2026-12-12 (`lab/docker/run_matrix.sh`, 11 scenarios):
1 user/pass full flow (login→WS ping→refresh→logout) PASS; 2 wrong password refused PASS;
3 OTP missing refused PASS; 4 OTP correct PASS; 5 OTP wrong refused PASS;
6 extra-auth 302→follow-up PASS; 7 locked refused PASS; 8 anon disabled refused PASS;
9 client-cert (CERT_OOU) PASS; 10 expired→change-password→login PASS; 11 anon allowed PASS.

Run: `poc_server.py --host 127.0.0.1 --host-pub 127.0.0.1 --port 8443 --cert ... --key ...`
then `poc_client.py --url https://127.0.0.1:8443 --insecure --ping-test --refresh --logout`.
GOST note: Streebog comes from the `gostcrypto` package (not hand-implemented); the only
SHA-1 in the tree is the RFC6455 WebSocket handshake accept, which is protocol-mandated.

### 5.1 Real-client E2E (t27, 2026-12-13) — first full success

Stock ARM64 `ngateconsoleclient` 1.0.20 (1-byte GOST-cert-check patch) + real
`ngatetun` 1.0.20 daemon + `poc_server.py`, all on t27 host (has D-Bus + Qt):

- Daemon: `ngatetun -D` with a valid `console_client.ini` (URL) in the exe dir
  listens on `/tmp/ngatetuncmdint`; without it, it exits 0 silently.
- Client: connects to the local socket, sends an **unauthenticated GET probe**
  to `/ng_login_and_cln_tunnels` first; the gateway must answer
  `401 + X-NG-Request-Password` (never 404 — fixed in `poc_server.py`),
  then the client POSTs credentials.
- Result: `login OK` (Streebog sid), `tun0` up with `10.10.10.2/24`,
  route `192.168.100.0/24 via 10.10.10.1 dev tun0`,
  `ping 192.168.100.1` replies with **ttl=64** (proof the packets came from
  our server, not the LAN), 8+ IP packets through the WS data plane,
  clean teardown (interface removed).

Environment lessons: the daemon fails silently in bare containers (needs the
host D-Bus/Qt stack); container `ping` positives with ttl=61/62 were the
office LAN, not the tunnel — ttl=64 is the discriminator. Test harness:
`lab/docker/e2_*.sh` (drivers run on t27, payloads mounted into containers
as files — avoids shell-quoting layers entirely).

### 5.2 PoC client with real TUN (2026-12-14)

`poc_client.py --tun` is now a fully usable (if simple) VPN client: after the
normal login it opens a real TUN interface, configures the address/routes from
the gateway JSON and pumps live kernel packets both ways over the WebSocket.
Needs root (`--tun` refuses otherwise). Requirements: stdlib + `gostcrypto`
only — same no-fallbacks rule as the server.

- Linux (`/dev/net/tun`, `IFF_TUN|IFF_NO_PI`, `ip` routes): **tested**.
  Host test (`lab/docker/tun_host_test.sh`, t27):
  `tun0` up `10.10.10.2/24`, route `192.168.100.0/24 dev tun0`,
  system `ping 192.168.100.1` → **ttl=64** 3/3, server logged the packets,
  clean teardown (interface removed, logout).
  Docker test (`lab/docker/tun_docker_test.sh`, separate netns as a second
  machine): identical result — login, TUN, ttl=64 ping, logout.
- macOS (`utun` via PF_SYSTEM control socket, 4-byte AF header stripped/added,
  `ifconfig`/`route` setup): **implemented but untested** — needs sudo, which
  the user runs themselves (`lab/docker/mac_tun_test.sh` has the exact
  commands: server on t27 with `--host 0.0.0.0 --host-pub <T27_LAN_IP>`,
  then `sudo python3 poc_client.py --url https://<T27_LAN_IP>:18447
  --insecure --tun --logout` from the repo root, plus `ping`/`netstat`
  checks in §5.2 of this file).
- DNS from the gateway JSON is intentionally not applied (documented
  limitation); routes cover the pushed subnets unless `--no-routes`.
- Auth matrix (`lab/docker/run_matrix.sh`, 11 scenarios incl. OTP,
  extra-auth, locked, anon, CERT_OOU, change-password): still all PASS.

## 5.3 Official gateway E2E (t27, 2026-12-13) — first real traffic via stock server

Server: `installer-gate-1.0-R2-1-20221010-arm64.iso` unpacked to a rootfs,
Docker image `ngate-root:1.0-R2-1`, run with `--network host` on t27 as
`gwspy`. Official `nginx` (front `8443`) + official `ng-ip-ws-proxy`
(`127.0.0.1:8081`, owns host `tun0` as `10.10.10.1`) + Python backend on host
`127.0.0.1:8080` speaking the real session API (`ng_create_session`,
`ng_create_anonymous_session`, `ng_list_cln_tunnels[_external]`,
`ng_refresh_tunnel_session`, `ng_park_session`, `ng_abort_session`).

- Anon login through the official nginx+Lua frontend works unmodified
  (`POST /ng_login_and_cln_tunnels` → 200 + tunnel JSON with
  `wss://192.168.2.28:8443/tunnel1/`), because the login path never calls
  `check_cookie` — it forwards the backend cookie straight to `Set-Cookie`.
- WS data path (`location /tunnel1/` → `access_by_lua_file res_access.lua`)
  was 302 → `/ng_logout`: `ngate_nginx.check_cookie` fails, CSP
  `init_cookie_key` → `Can't import cookie key: 80090005`, every
  `CryptImportKey` PLAINTEXTKEYBLOB attempt → `0x8009000a`, Tarantool
  `check_access` unreachable without the cookie HMAC. Lab-only shim
  (`lab/docker/gw-lua/res_access.lua`, mounted over the stock file):
  validates the raw `nginxauth` cookie against the Python backend's
  `/ng_list_cln_tunnels` and grants access. **Not for production.**
  The CSP/TNT-backed originals are untouched in the image.
- ip-ws-proxy session log (host journal, `/dev/log` mounted into the
  container) confirms per-session
  `register_client_session ... with 10.10.10.x address` and final
  `rp/wp` counters.
- Result (`lab/docker/gw-e2e.sh` + `gw-e2e-inner.sh`, PoC client in Docker
  as a second machine): login 200 (GOST sid), WS 101, client `tun0`
  `10.10.10.26/24`, system `ping 192.168.100.1` → **2/2 ttl=64**,
  proxy stats `rp2/rb168/wp2/wb168`, backend `park` on teardown — real
  packets both ways through the stock data plane. Re-run prints `E2E_PASS`.
- Two lab networking facts (scripted in `lab/docker/gw-server-net.sh`,
  idempotent, re-run if the proxy recreates `tun0`): host needs
  `ip route add 10.10.10.0/24 dev tun0` (else replies escape via the LAN
  default route) and an in-subnet answered endpoint
  `ip addr add 192.168.100.1/24 dev tun0` (the proxy only bridges packets
  inside the client's pushed Subnets; the PoC server faked this address
  in-process, the stock proxy does not).
- Repro: on t27, backend up (`gw-stack.sh` pattern), `gw-lab-run.sh`,
  `gw-server-net.sh`, then `gw-e2e.sh`. Debug: `gw-ws-probe.py` (expect
  101), `journalctl -t ng-ip-ws-proxy`, `tcpdump -i tun0`.

## 5.4 GOST-TLS transport (t27, 2026-12-13) — open-source stunnel + engine

The VPN protocol above TLS was already GOST-native (§5: Streebog session
IDs). The remaining gap was the TLS handshake itself: the production
gateway negotiates GOST cipher suites (RFC 9189, TLS 1.2), which Python's
`ssl` cannot do alone. Closed loop now, with 100% open source:

- `gost-engine` built from source on t27 (`~/gost-engine`, engine +
  provider modules). Loopback proven first: engine↔engine TLS 1.2 with
  `GOST2012-GOST8912-GOST8912`.
- Minted lab GOST CA + server cert (SAN IP 192.168.2.28) with the engine.
  CryptoPro's nginx cannot load a GOST file cert (`x509_pubkey_decode:
  unsupported algorithm`) — its GOST path is `sspi_certificate <serial>`
  from a CSP container (`privateKeyType: 1`), and this image ships no
  HDIMAGE reader, `certmgr -install -pfx` fails (`0x45a`), `ng-certool`
  container import fails (`0x80090017`, no CSP user profiles), and
  headless keygen has no entropy (`bio_tui` is interactive). So GOST
  terminates one hop earlier instead of inside nginx.
- Open-source stunnel 5.74 (Debian package) in server mode on
  192.168.2.28:18443 terminates real GOST-TLS with the engine and
  forwards plaintext to a loopback nginx listener (`127.0.0.1:18449`,
  added by `lab/docker/gw-gost-plain.sh`, idempotent). nginx/Lua,
  ip-ws-proxy and the backend are unchanged; backend runs with
  `--front-port 18443` so tunnel URIs point at the GOST front.
- PoC changes (minimal, default behavior unchanged): `POC_GOST_CIPHERS`
  env restricts the cipher list, forces TLS ≤ 1.2 (the ENGINE path is
  TLS-1.2-RFC-9189-only; offering 1.3 fails with `no suitable signature
  algorithm`), optional `POC_GOST_CAFILE` trust. With `--insecure` the
  handshake still negotiates GOST (cipher selection is independent of
  verification).
- Logout needed its own lab shim (`lab/docker/gw-lua/ng_tunnel_logout.lua`,
  same pattern as `res_access.lua`): the stock file calls the real
  `check_cookie` → 403 in this lab. Refresh needs no shim.
- Exit hygiene (the client must stop correctly): SIGTERM now raises
  KeyboardInterrupt like Ctrl-C (so `docker stop` unwinds instead of
  killing mid-pump), a WS close frame is sent on pump exit, routes are
  torn down, logout runs, and the process exits 0 (`POC CLIENT OK`).
  Drivers use `timeout --preserve-status` and grant PASS only on
  ping-ok **plus** `CLI_RC==0` + `logged out` + `POC CLIENT OK`
  (`CLEAN_EXIT=yes`); `lab/docker/gw-gost-down.sh` stops the front.
- Result (`lab/docker/gw-gost-e2e.sh`): login 200, WS 101, TUN up,
  system ping 192.168.100.1 2/2 ttl=64, stunnel logs
  `TLSv1.2 ciphersuite: LEGACY-GOST2012-GOST8912-GOST8912`, proxy stats
  `rp2/wp2`, backend `logout`, `E2E_PASS` + `CLEAN_EXIT=yes`, TUN gone.
  Repro: `gw-lab-run.sh` → `gw-server-net.sh` → `gw-gost-up.sh` →
  `gw-gost-e2e.sh`. Debug: `gw-ws-probe.py` (101), `journalctl -t
  ng-ip-ws-proxy`, `stunnel-gost-front.log`, `tcpdump -i tun0`.

## 5.5 stunnel lives in a subprocess (t27, 2026-12-13) — proxying, no extra ports

The GOST front (18443, §5.4) stays as lab infra. What changed is who owns
the client-side GOST endpoint: `lab/docker/poc-stunnel.sh` spawns one
open-source stunnel child per run (loopback RSA accept on 127.0.0.1:18444
-> loopback plain on +1 -> GOST-TLS upstream), runs the PoC against it,
and kills it on exit (trap on EXIT/INT/TERM). No LAN listeners anywhere;
the tunnel lifetime equals the client run.

- Why proxying, not inetd: stock stunnel 5.x has no pipe-stdio client
  mode (classic inetd mode needs a socket on stdin and is the server-side
  pattern); one service does TLS on exactly one side, so the redir is two
  services in one child (`[lo-in]` server-mode RSA, `[gost-out]`
  client-mode GOST). Verified against `stunnel -help` + man page.
- PoC changes: `--ws-connect HOST:PORT` overrides the WS dial target
  (RemoteURI still supplies path + config); the control plane already
  follows `--url`, so pointing both at the redir routes everything
  through it. No Python TLS/engine coupling in this mode (plain default
  TLS to loopback, `--insecure` as before); verification of the real
  gateway happens in stunnel (`verifyChain` + lab CA; `checkHost`
  deliberately off — it does not match IP SANs, chain pinning is the
  control). The `POC_GOST_*` env path (§5.4) stays as the no-stunnel
  alternative.
- Result (`lab/docker/gw-stunnel-e2e.sh`, same gates as §5.3/5.4):
  login 200, WS 101 via the redir, TUN up, `ping -I tun0` 2/2 ttl=64
  (interface-bound, so it cannot false-positive via docker0),
  redir logs `TLSv1.2 ciphersuite: LEGACY-GOST2012-GOST8912-GOST8912`
  upstream, proxy `rp2/wp2`, backend `logout`, `E2E_PASS` +
  `CLEAN_EXIT=yes`, TUN gone, child reaped (`client exited rc=0`).
- Repro: `gw-lab-run.sh` -> `gw-server-net.sh` -> `gw-gost-up.sh` ->
  `gw-stunnel-e2e.sh`. Mac shape is identical except the engine source
  (build `gost.so` from the same repo, `OPENSSL_ENGINES` or engines dir)
  and brew stunnel; no sudo, no listeners.
