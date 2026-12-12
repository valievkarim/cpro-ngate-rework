import traceback, os
OUT_DIR = "/work/ida_out_client"
def log(msg):
    print(f"[c3] {msg}", flush=True)
    with open(os.path.join(OUT_DIR, "log3.txt"), "a") as f:
        f.write(msg + "\n")
try:
    import ida_auto, ida_funcs, ida_hexrays, ida_pro, idautils, ida_name
    ida_auto.auto_wait()
    log("ready")
    try: ida_hexrays.init_hexrays_plugin()
    except: pass
    wanted_addrs = [0x51aa40, 0x51f650, 0x51dee0, 0x51df80, 0x51a9e0]
    for ea in wanted_addrs:
        try:
            name = ida_funcs.get_func_name(ea)
        except:
            name = f"sub_{ea:x}"
        log(f"decompiling {ea:#x} {name}")
        try:
            cfunc = ida_hexrays.decompile(ea)
            if cfunc is None:
                log("None")
                continue
            txt = str(cfunc)
            safe = "".join(c if c.isalnum() or c in "._-" else "_" for c in name)[:100]
            with open(os.path.join(OUT_DIR, f"gw_{ea:08x}_{safe}.c"), "w") as out:
                out.write(f"// EA {ea:#x} {name}\n")
                out.write(txt)
            log(f"ok len={len(txt)}")
        except Exception as e:
            log(f"fail: {e}\n{traceback.format_exc()}")
    log("done3")
    ida_pro.qexit(0)
except Exception as e:
    with open("/work/ida_out_client/log3.txt","a") as f:
        f.write(f"TOP FAIL {e}\n{traceback.format_exc()}\n")
    try:
        import ida_pro
        ida_pro.qexit(1)
    except: pass
