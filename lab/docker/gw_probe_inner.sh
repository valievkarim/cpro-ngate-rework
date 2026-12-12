#!/bin/bash
export LD_LIBRARY_PATH=/opt/cprocsp/lib/aarch64
/opt/cprocsp/bin/aarch64/csptest -keyset 2>&1 | head -n 40
