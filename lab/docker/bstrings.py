#!/usr/bin/env python3
"""Print interesting printable strings from a binary file."""
import re, sys
path = sys.argv[1]
pats = sys.argv[2:]
d = open(path, "rb").read()
seen = set()
for m in re.findall(rb"[\x20-\x7e]{4,}", d):
    try:
        t = m.decode()
    except Exception:
        continue
    if len(t) >= 200 or t in seen or "GCC" in t or ".so" in t or "boost" in t:
        continue
    tl = t.lower()
    if any(p.lower() in tl for p in pats):
        seen.add(t)
        print(t)
