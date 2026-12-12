import traceback, os
OUT="/work/ida_out_client/gost2.txt"
def log(m):
    print(f"[gost2] {m}", flush=True)
    open(OUT,"a").write(m+"\n")
try:
    import ida_auto, ida_funcs, ida_hexrays, ida_pro, idautils, ida_name, ida_idaapi
    ida_auto.auto_wait()
    log("ready")
    for ea in [0x4546d0, 0x4e28bf]:
        try:
            fn = ida_funcs.get_func(ea)
            log(f"{ea:#x} in func {ida_funcs.get_func_name(ea) if fn else 'none'} [{fn.start_ea:#x}-{fn.end_ea:#x}]" if fn else f"{ea:#x} no func")
        except Exception as e:
            log(f"{ea:#x} err {e}")
        try:
            c = ida_hexrays.decompile(ea)
            txt = str(c) if c else "None"
            open(f"/work/ida_out_client/gost_{ea:x}.c","w").write(f"// {ea:#x}\n"+txt)
            log(f"decompiled {ea:#x} len={len(txt)}")
            # print surrounding disasm context: 5 lines around
            import ida_lines, ida_bytes
            for a in range(ea-30, ea+30, 5):
                try:
                    log(f"  {a:#x}: {ida_lines.generate_disasm_line(a, 0)}")
                except: pass
        except Exception as e:
            log(f"decomp fail {ea:#x}: {e}\n{traceback.format_exc()}")
    # also search for any func containing RequireGOST in demangled name
    BAD = ida_idaapi.BADADDR
    found=[]
    for ea in idautils.Functions():
        try: n = ida_funcs.get_func_name(ea)
        except: continue
        try: d = ida_name.demangle_name(n, 0) or n
        except: d = n
        if "RequireGOST" in d or "requireGOST" in d.lower():
            found.append((ea, d))
    log(f"found {len(found)} RequireGOST funcs")
    for ea, d in found[:20]:
        log(f"  {ea:#x} {d}")
    log("done")
    ida_pro.qexit(0)
except Exception as e:
    open(OUT,"a").write(f"FAIL {e}\n{traceback.format_exc()}\n")
    try:
        import ida_pro; ida_pro.qexit(1)
    except: pass
