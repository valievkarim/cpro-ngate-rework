import traceback, os
OUT_DIR = "/work/ida_out_client"
os.makedirs(OUT_DIR, exist_ok=True)
def log(msg):
    print(f"[c2] {msg}", flush=True)
    with open(os.path.join(OUT_DIR, "log2.txt"), "a") as f:
        f.write(msg + "\n")
try:
    import ida_auto, ida_funcs, ida_hexrays, ida_pro, idautils, ida_name
    log("waiting...")
    ida_auto.auto_wait()
    log("ready")
    try:
        ida_hexrays.init_hexrays_plugin()
    except: pass
    wanted = [
        "vpnSession::login", "vpnSession::start", "vpnSession::resolveAndStart", "vpnSession::onResolve",
        "vpnSession::createTunnels", "vpnSession::refreshTunnels", "vpnSession::extraAuth",
        "vpnSession::logout", "vpnSession::refresh", "vpnSession::computeSessionId",
        "vpnSession::obfuscateSessionIdHeader", "vpnSession::onHttpTransactionFinished",
        "vpnSession::onHttpTransactionEncrypted", "vpnSession::printRequest", "vpnSession::printReply",
        "vpnSession::changePassword", "vpnSession::setCredentialsAuth", "vpnSession::setCertificateAuth",
        "dynamicTunnel::resolveAndStart", "dynamicTunnel::start", "dynamicTunnel::onWsConnected",
        "dynamicTunnel::onReceivedPktFromWS", "dynamicTunnel::onReceivedPktFromTUN",
        "dynamicTunnel::onReceivedPongFromWS", "dynamicTunnel::printWsPeerRequest",
        "dynamicTunnel::printWsPeerReply", "dynamicTunnel::obfuscateSecWebsocketAcceptHeader",
        "dynamicTunnel::constructConfigurationCmd", "dynamicTunnel::restartAndReconfig",
        "dynamicTunnel::restart", "dynamicTunnel::updateStatus",
        "dynamicTunnel::onResolve", "dynamicTunnel::onWsDisconnected", "dynamicTunnel::onWsConnectionError",
        "dynamicTunnelConfig::dynamicTunnelConfig", "dynamicTunnelConfig::getTunnelDNSes",
        "dynamicTunnelConfig::getTunnelRouteMetric", "dynamicTunnelConfig::getTunnelInterfaceMetric",
        "tunnelConfig::getTunnelRemoteURI", "tunnelConfig::getTunnelStartCommand",
        "staticTunnelConfig::staticTunnelConfig",
    ]
    # pre-split wanted into parts
    wanted_parts=[tuple(w.split("::")) for w in wanted]
    targets=[]
    for ea in idautils.Functions():
        try:
            name=ida_funcs.get_func_name(ea)
        except: continue
        if ".cold" in name: continue
        try:
            dem=ida_name.demangle_name(name, 0)
        except:
            dem=None
        hay=(dem or "")+" "+name
        for cls, meth in wanted_parts:
            if cls in hay and meth in hay:
                targets.append((ea, dem if dem else name))
                break
    seen=set(); uniq=[]
    for ea,n in sorted(targets):
        if ea in seen: continue
        seen.add(ea); uniq.append((ea,n))
    log(f"matched {len(uniq)}")
    with open(os.path.join(OUT_DIR,"targets2.txt"),"w") as f:
        for ea,n in uniq:
            f.write(f"{ea:#x} {n}\n")
    for idx,(ea,name) in enumerate(uniq):
        safe="".join(c if c.isalnum() or c in "._-" else "_" for c in name)[:120]
        out_path=os.path.join(OUT_DIR,f"proto_{idx:02d}_{ea:08x}_{safe}.c")
        try:
            cfunc=ida_hexrays.decompile(ea)
            if cfunc is None:
                log(f"None {ea:#x} {name}")
                continue
            txt=str(cfunc)
            with open(out_path,"w") as out:
                out.write(f"// EA {ea:#x} {name}\n")
                out.write(txt)
            log(f"ok {idx} {ea:#x} {name} len={len(txt)}")
        except Exception as e:
            log(f"fail {ea:#x} {name}: {e}\n{traceback.format_exc()}")
    log("done2")
    ida_pro.qexit(0)
except Exception as e:
    with open("/work/ida_out_client/log2.txt","a") as f:
        f.write(f"TOP FAIL {e}\n{traceback.format_exc()}\n")
    print(f"TOP FAIL {e}", flush=True)
    try:
        import ida_pro
        ida_pro.qexit(1)
    except: pass
