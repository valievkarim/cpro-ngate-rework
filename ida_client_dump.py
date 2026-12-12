import traceback, os
OUT_DIR = "/work/ida_out_client"
os.makedirs(OUT_DIR, exist_ok=True)
def log(msg):
    print(f"[client] {msg}", flush=True)
    with open(os.path.join(OUT_DIR, "log.txt"), "a") as f:
        f.write(msg + "\n")
try:
    import ida_auto, ida_funcs, ida_hexrays, ida_pro, idautils
    log("imports ok")
    log("waiting for autoanalysis...")
    ida_auto.auto_wait()
    log("autoanalysis done")
    try:
        ok = ida_hexrays.init_hexrays_plugin()
        log(f"hexrays init {ok}")
    except Exception as e:
        log(f"hexrays exc {e}\n{traceback.format_exc()}")
    try:
        total = sum(1 for _ in idautils.Functions())
        log(f"total funcs {total}")
    except Exception as e:
        log(f"count fail {e}")
    patterns = ["dynamictunnel", "vpnsession", "tunnelconfig", "tunnelcommand", "tunnelpacket", "tunnelioblock", "tunnelresponse", "computeSessionId".lower(), "obfuscate", "printwspeer", "constructconfiguration", "onreceivedpkt", "resolveandstart", "restartand", "createTunnels".lower(), "refreshtunnels", "onhttptransaction", "printrequest", "printreply", "getTunnel".lower()]
    targets=[]
    for ea in idautils.Functions():
        try:
            name=ida_funcs.get_func_name(ea)
        except:
            continue
        ln=name.lower()
        if any(p in ln for p in patterns):
            targets.append((ea,name))
    log(f"found {len(targets)} targets")
    with open(os.path.join(OUT_DIR,"targets.txt"),"w") as f:
        for ea,n in sorted(targets):
            f.write(f"{ea:#x} {n}\n")
    for idx,(ea,name) in enumerate(sorted(targets)[:200]):
        safe="".join(c if c.isalnum() or c in "._-" else "_" for c in name)[:110]
        out_path=os.path.join(OUT_DIR,f"c_{ea:08x}_{safe}.c")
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
            log(f"fail {ea:#x} {name}: {e}")
    log("done")
    ida_pro.qexit(0)
except Exception as e:
    try:
        with open("/work/ida_out_client/log.txt","a") as f:
            f.write(f"TOP FAIL {e}\n{traceback.format_exc()}\n")
    except: pass
    print(f"TOP FAIL {e}\n{traceback.format_exc()}", flush=True)
    try:
        import ida_pro
        ida_pro.qexit(1)
    except: pass
