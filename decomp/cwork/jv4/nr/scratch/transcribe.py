#!/usr/bin/env python3
"""Rewrite a stock section's [pc,#imm] pool loads into label form
(.Lpool_<off>), labels placed on the pool .word lines. Byte output
must stay identical; sect.build verifies."""
import re, subprocess, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).parent))
import sect

POOL_OFF = {"app_fn_081fa540": 0x70,
            "rhos_event_handler__081fab14": 0x2A0}


def transcribe(sym, addr):
    text = sect.extract(sym)
    # stock build first (elf for objdump)
    sect.build(sym, addr, text, f"stock_{sym}")
    elf = sect.SCR / f"stock_{sym}.elf"
    r = subprocess.run(["arm-none-eabi-objdump", "-d", str(elf)],
                       capture_output=True, text=True)
    sites = []  # (instr_off, target_off)
    for line in r.stdout.splitlines():
        m = re.match(r"\s*([0-9a-f]+):\s+(?:[0-9a-f]{4} |[0-9a-f]{4} [0-9a-f]{4} )"
                     r"\s*ldr\s+r\d+, \[pc, #\d+\]\s+@ \(([0-9a-f]+)",
                     line)
        if m:
            io = int(m.group(1), 16) - addr
            to = int(m.group(2), 16) - addr
            if io < POOL_OFF[sym]:
                sites.append((io, to))
    lines = text.splitlines(keepends=True)
    src_sites = [i for i, l in enumerate(lines)
                 if re.search(r"ldr\s+r\d+, \[pc, #", l)]
    assert len(src_sites) == len(sites), \
        (sym, len(src_sites), len(sites))
    targets = set()
    for (idx, (io, to)) in zip(src_sites, sites):
        lines[idx] = re.sub(r"\[pc, #0x[0-9a-f]+\]",
                            f".Lpool_{to:03x}_{sym[-6:]}", lines[idx])
        targets.add(to)
    out = []
    for l in lines:
        m = re.search(r"@ pool \+0x([0-9a-f]+)", l)
        if m and int(m.group(1), 16) in targets:
            out.append(f".Lpool_{int(m.group(1), 16):03x}"
                         f"_{sym[-6:]}:\n")
        out.append(l)
    return "".join(out)


if __name__ == "__main__":
    for sym, addr, n in [("app_fn_081fa540", 0x081FA540, 136),
                         ("rhos_event_handler__081fab14",
                          0x081FAB14, 756)]:
        t = transcribe(sym, addr)
        (sect.SCR / f"label_{sym}.s").write_text(sect.HDR + t)
        b = sect.build(sym, addr, t, f"label_{sym}")
        ref = sect.seg_slice(addr, n)
        print(sym, len(b), "IDENTICAL" if b == ref else "DIFF")
