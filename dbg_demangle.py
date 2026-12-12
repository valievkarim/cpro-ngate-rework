import ida_name
for n in ["_ZN10vpnSession5loginEv", "_ZN13dynamicTunnel5startEv"]:
    for mask in [0, 0xFFFFFFFF, 8, 0x60]:
        try:
            d=ida_name.demangle_name(n, mask)
            print(f"{n} mask {mask:#x} -> {d!r}")
        except Exception as e:
            print(f"exc {e}")
