# IDAPython batch dump: enumerate interesting functions and decompile them
# usage: idat -A -S/work/ida_dump.py /work/cprongate/ngatetun
import ida_auto, ida_funcs, ida_hexrays, ida_kernwin, ida_name, ida_pro, ida_segment, idautils
import os, traceback

OUT_DIR = "/work/ida_out"
os.makedirs(OUT_DIR, exist_ok=True)

def log(msg):
    print(f"[dump] {msg}", flush=True)
    with open(os.path.join(OUT_DIR, "log.txt"), "a") as f:
        f.write(msg + "\n")

log("waiting for autoanalysis...")
ida_auto.auto_wait()
log("autoanalysis done")

# init hexrays
try:
    ida_hexrays.init_hexrays_plugin()
    log("hexrays init ok")
except Exception as e:
    log(f"hexrays init fail: {e}")

# collect funcs
targets = []
patterns = ["tunnel", "tunDevice", "commandInterface", "vpnSession", "dynamicTunnel", "tunnelConfig", "tunnelPacket", "tunnelCommand", "tunnelIOBlock", "tunnelResponse", "putIOBlock", "getTypeString", "configure", "readPacket", "writePacket", "openDevice", "closeDevice", "processCommand", "handleTun", "sendResponse"]
for ea in idautils.Functions():
    try:
        name = ida_funcs.get_func_name(ea)
    except:
        continue
    ln = name.lower()
    if any(p.lower() in ln or p.lower() in name.lower() for p in patterns):
        targets.append((ea, name))

# also add by name lookup for mangled Qt names that may not be functions yet
import ida_name
extra_names = [
    "putIOBlockToDataStream",
]
for n in extra_names:
    ea = ida_name.get_name_ea(ida_name.BADADDR, n)
    if ea != ida_name.BADADDR:
        targets.append((ea, n))

# dedupe
seen=set()
uniq=[]
for ea,n in targets:
    if ea in seen: continue
    seen.add(ea)
    uniq.append((ea,n))
uniq.sort()
log(f"found {len(uniq)} target funcs")
with open(os.path.join(OUT_DIR, "targets.txt"), "w") as f:
    for ea,n in uniq:
        f.write(f"{ea:#x} {n}\n")

# decompile each, cap at 150 funcs to avoid huge output
for idx,(ea,name) in enumerate(uniq[:150]):
    safe = "".join(c if c.isalnum() or c in "._-" else "_" for c in name)[:120]
    out_path = os.path.join(OUT_DIR, f"{ea:08x}_{safe}.c")
    try:
        cfunc = ida_hexrays.decompile(ea)
        if cfunc is None:
            log(f"decompile None {ea:#x} {name}")
            continue
        with open(out_path, "w") as out:
            out.write(f"// EA {ea:#x} {name}\n")
            out.write(str(cfunc))
        log(f"ok {idx} {ea:#x} {name} -> {os.path.basename(out_path)} ({len(str(cfunc))} chars)")
    except Exception as e:
        log(f"fail {ea:#x} {name}: {e}")
        traceback.print_exc()

log("done, exiting")
ida_pro.qexit(0)
