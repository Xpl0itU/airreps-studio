#!/usr/bin/env python3
"""Extract one section from cluster_081f8000.S, assemble+link it at
its VMA (pipeline.py compile_candidate_vma recipe), return bytes."""
import re, subprocess, sys
from pathlib import Path

WT = Path.home() / "workspace/airreps/jv4-wt"
SCR = WT / "decomp/cwork/jv4/nr/scratch"
CLUSTER = WT / "decomp/src/app/cluster_081f8000.S"
SEG = WT / "decomp/build/segment/865-custom/segment.bin"
BASE = 0x81CA000
HDR = "    .thumb\n    .syntax unified\n    .fpu fpv4-sp-d16\n"


def extract(sym):
    lines = CLUSTER.read_text().splitlines(keepends=True)
    start = next(i for i, l in enumerate(lines)
                 if l.startswith(f"    .section .text.{sym},"))
    end = next(i for i in range(start, len(lines))
               if lines[i].startswith("    .size "))
    return "".join(lines[start:end + 1])


def build(sym, addr, text, tag):
    src = SCR / f"{tag}.s"
    src.write_text(HDR + text)
    obj = SCR / f"{tag}.o"
    r = subprocess.run(["arm-none-eabi-gcc", "-mcpu=cortex-m4",
                        "-mthumb", "-mfloat-abi=soft", "-c",
                        str(src), "-o", str(obj)],
                       capture_output=True, text=True)
    if r.returncode:
        raise RuntimeError(r.stderr)
    r = subprocess.run(["arm-none-eabi-nm", "-u", str(obj)],
                       capture_output=True, text=True)
    assigns = []
    for line in r.stdout.splitlines():
        p = line.split()
        if not p:
            continue
        m = re.fullmatch(r"ext_([0-9a-f]{8})", p[-1])
        if not m:
            raise RuntimeError(f"undef {p[-1]}")
        assigns.append(f"{p[-1]} = 0x{m.group(1)};")
    ld = SCR / f"{tag}.ld"
    ld.write_text("\n".join(assigns) + "\nSECTIONS {\n"
                  f"  .text.{sym} {addr:#x} : "
                  f"{{ *(.text.{sym}) }}\n"
                  "  /DISCARD/ : { *(.ARM.attributes) *(.comment) "
                  "*(.note*) }\n}\n")
    elf = SCR / f"{tag}.elf"
    r = subprocess.run(["arm-none-eabi-ld", "-T", str(ld), "-o",
                        str(elf), str(obj)], capture_output=True,
                       text=True)
    if r.returncode:
        raise RuntimeError(r.stderr)
    out = SCR / f"{tag}.bin"
    r = subprocess.run(["arm-none-eabi-objcopy", "-O", "binary",
                        f"--only-section=.text.{sym}", str(elf),
                        str(out)], capture_output=True, text=True)
    if r.returncode:
        raise RuntimeError(r.stderr)
    return out.read_bytes()


def seg_slice(addr, n):
    seg = SEG.read_bytes()
    return seg[addr - BASE: addr - BASE + n]


if __name__ == "__main__":
    for sym, addr, n in [("app_fn_081fa540", 0x081FA540, 136),
                         ("rhos_event_handler__081fab14",
                          0x081FAB14, 756)]:
        text = extract(sym)
        (SCR / f"stock_{sym}.s").write_text(HDR + text)
        b = build(sym, addr, text, f"stock_{sym}")
        ref = seg_slice(addr, n)
        print(sym, "built", len(b), "ref", len(ref),
              "IDENTICAL" if b == ref else "DIFF")
