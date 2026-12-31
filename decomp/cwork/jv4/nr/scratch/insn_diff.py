#!/usr/bin/env python3
"""Instruction-stream diff: mnemonic+operands only, targets as
section offsets. Lines whose offset falls in [skip_lo, skip_hi)
are dropped (pool / tbh table bytes)."""
import re, subprocess, sys, difflib


def stream(elf, base, skip):
    r = subprocess.run(["arm-none-eabi-objdump", "-d", elf],
                       capture_output=True, text=True)
    out = []
    for line in r.stdout.splitlines():
        m = re.match(r"\s*([0-9a-f]+):\s+(?:[0-9a-f]{4} ?)+"
                     r"\s+([a-z][a-z0-9.]*)\s*(.*)", line)
        if not m:
            continue
        off = int(m.group(1), 16) - base
        if skip and skip[0] <= off < skip[1]:
            continue
        ins = (m.group(2) + " " + m.group(3)).strip()
        ins = re.sub(r"@ \(([0-9a-f]+)[^)]*\)",
                     lambda mm: "@ +0x%x" % (int(mm.group(1), 16)
                                              - base), ins)
        ins = re.sub(r"\b([0-9a-f]+) <ext_",
                     lambda mm: mm.group(1) + " <ext_", ins)
        ins = re.sub(r"^((?:b\w*|cbz|cbnz)(?:\.\w+)?)\s+([0-9a-f]+) ",
                     lambda mm: "%s +0x%x " % (
                         mm.group(1), int(mm.group(2), 16) - base),
                     ins)
        out.append(ins)
    return out


if __name__ == "__main__":
    base = int(sys.argv[3], 16)
    skip = None
    if len(sys.argv) > 4:
        skip = tuple(int(x, 16) for x in sys.argv[4].split(":"))
    a = stream(sys.argv[1], base, skip)
    b = stream(sys.argv[2], base, skip)
    d = list(difflib.unified_diff(a, b, lineterm="", n=0))
    print("\n".join(x for x in d if x.startswith(("+", "-"))
                    and not x.startswith(("+++", "---"))))
