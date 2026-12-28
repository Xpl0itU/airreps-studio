#!/usr/bin/env python3
"""Task JU frame-model fix transformer: FRAME static ->
stack-local MaybeUninit in one port source. Mechanical part
only; prose adjustments are reviewed per file afterwards."""
import re, sys
from pathlib import Path

src = Path(sys.argv[1]); dst = Path(sys.argv[2])
lines = src.read_text().splitlines(keepends=True)
out = []
i = 0
while i < len(lines):
    ln = lines[i]
    if ln.startswith("static mut FRAME: [u32; 512] = [0; 512];"):
        i += 1
        continue
    m = re.match(r"^(\s*)let (bp|frame_ptr) = core::ptr::addr_of_mut!\(FRAME\) as \*mut u8;", ln)
    if m:
        ind, var = m.group(1), m.group(2)
        out.append(f"{ind}let mut frame = "
                   f"core::mem::MaybeUninit::<[u32; 512]>::uninit();\n")
        out.append(ln.replace("core::ptr::addr_of_mut!(FRAME)",
                              "frame.as_mut_ptr()"))
        i += 1
        continue
    out.append(ln); i += 1
dst.write_text("".join(out))
print("wrote", dst)
