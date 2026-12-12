import traceback, os
OUT_DIR = "/work/ida_out"
os.makedirs(OUT_DIR, exist_ok=True)
def log(msg):
    print(f"[dump2] {msg}", flush=True)
    with open(os.path.join(OUT_DIR, "log2.txt"), "a") as f:
        f.write(msg + "\n")
try:
    import ida_auto, ida_funcs, ida_hexrays, ida_pro, idautils, ida_name
    log("imports ok")
    log("waiting for autoanalysis...")
    ida_auto.auto_wait()
    log("autoanalysis done")
    try:
        ok = ida_hexrays.init_hexrays_plugin()
        log(f"hexrays init returned {ok}")
    except Exception as e:
        log(f"hexrays init exc: {e}\n{traceback.format_exc()}")
    # count funcs
    try:
        total = sum(1 for _ in idautils.Functions())
        log(f"total funcs: {total}")
    except Exception as e:
        log(f"count fail: {e}\n{traceback.format_exc()}")
    # list first 5
    try:
        c=0
        for ea in idautils.Functions():
            n=ida_funcs.get_func_name(ea)
            if c<5:
                log(f"sample func {ea:#x} {n}")
            c+=1
            if c>5:
                break
    except Exception as e:
        log(f"sample fail: {e}\n{traceback.format_exc()}")
    # targets
    try:
        patterns=["tunnel","tundevice","commandinterface","putioblock","gettypestring","configure","readpacket","writepacket","opendevice","closedevice","processcommand","handletun","sendresponse"]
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
        with open(os.path.join(OUT_DIR,"targets2.txt"),"w") as f:
            for ea,n in sorted(targets):
                f.write(f"{ea:#x} {n}\n")
        for idx,(ea,name) in enumerate(sorted(targets)[:120]):
            safe="".join(c if c.isalnum() or c in "._-" else "_" for c in name)[:100]
            out_path=os.path.join(OUT_DIR,f"tun_{ea:08x}_{safe}.c")
            try:
                cfunc=ida_hexrays.decompile(ea)
                if cfunc is None:
                    log(f"decompile None {ea:#x} {name}")
                    continue
                with open(out_path,"w") as out:
                    out.write(f"// EA {ea:#x} {name}\n")
                    out.write(str(cfunc))
                log(f"ok {idx} {ea:#x} {name} len={len(str(cfunc))}")
            except Exception as e:
                log(f"fail decompile {ea:#x} {name}: {e}")
    except Exception as e:
        log(f"targets fail: {e}\n{traceback.format_exc()}")
    log("done")
    ida_pro.qexit(0)
except Exception as e:
    try:
        with open("/work/ida_out/log2.txt","a") as f:
            f.write(f"TOP FAIL {e}\n{traceback.format_exc()}\n")
    except:
        pass
    print(f"TOP FAIL {e}\n{traceback.format_exc()}", flush=True)
    try:
        import ida_pro
        ida_pro.qexit(1)
    except:
        pass
