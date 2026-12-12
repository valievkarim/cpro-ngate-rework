import traceback, os
OUT="/work/ida_out_client/gost.txt"
def log(m):
    print(f"[gost] {m}", flush=True)
    open(OUT,"a").write(m+"\n")
try:
    import ida_auto, ida_funcs, ida_hexrays, ida_pro, idautils, ida_name, ida_idaapi, ida_xref
    ida_auto.auto_wait()
    log("ready")
    BAD = ida_idaapi.BADADDR
    ea = ida_name.get_name_ea(BAD, "gDisableGOST")
    log(f"gDisableGOST ea={ea:#x}" if ea != BAD else "gDisableGOST NOT FOUND")
    if ea != BAD:
        for xr in idautils.XrefsTo(ea):
            try: fn = ida_funcs.get_func_name(xr.frm)
            except: fn = "?"
            log(f"xref {xr.frm:#x} in {fn} type={xr.type}")
    for nm in ["setRequireGOST", "aRequireGOST"]:
        e2 = ida_name.get_name_ea(BAD, nm)
        log(f"{nm} ea={e2:#x}" if e2 != BAD else f"{nm} NOT FOUND")
    for addr in [0x5047c0, 0x5167b0]:
        log(f"func at {addr:#x}: {ida_funcs.get_func_name(addr)}")
    log("done")
    ida_pro.qexit(0)
except Exception as e:
    open(OUT,"a").write(f"FAIL {e}\n{traceback.format_exc()}\n")
    try:
        import ida_pro; ida_pro.qexit(1)
    except: pass
