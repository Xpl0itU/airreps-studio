#!/usr/bin/env python3
"""Diagnose truncate_proof failure legs per record (mirrors build_segment.py)."""
import json, re, subprocess
from pathlib import Path

DECOMP = Path(__file__).resolve().parents[2]
TC = Path.home() / "workspace/airreps/decomp-tools/arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi/bin"
cls = json.loads((DECOMP / "cwork/msg/classification.json").read_text())

def run(cmd):
    return subprocess.run(cmd, capture_output=True, text=True).stdout

out = {}
for ahex, rec in cls.items():
    if "G" not in rec:
        continue
    addr, G, S, entry = int(ahex, 16), rec["G"], rec["S"], rec["entry"]
    obj = DECOMP / f"cwork/msg/obj/{addr:08x}.o"
    tmp = DECOMP / f"cwork/msg/obj/trunc_{addr:08x}.bin"
    subprocess.run([str(TC / "arm-none-eabi-objcopy"),
                    f"--dump-section=.text.{entry}={tmp}", str(obj)],
                   capture_output=True)
    data = tmp.read_bytes()
    d = run([str(TC / "arm-none-eabi-objdump"), "-d", str(obj)])
    insns = []
    for line in d.splitlines():
        m = re.match(r"\s*([0-9a-f]+):\t((?:[0-9a-f]{4,8} )+)\t(\S+)\s*(.*?)\s*$", line)
        if not m:
            continue
        off = int(m.group(1), 16)
        size = len(m.group(2).replace(" ", "")) // 2
        mn, ops = m.group(3).lower(), m.group(4)
        tgt = None
        tm = re.match(r"([0-9a-f]+)\s*<", ops)
        if tm and mn[0] in "bc" and not ops.startswith("0 <"):
            tgt = int(tm.group(1), 16)
        lit = None
        if "[pc," in ops:
            cm = re.search(r";\s*\(?([0-9a-f]+)", line)
            if cm:
                lit = int(cm.group(1), 16)
            else:
                im = re.search(r"\[pc, #(-?\d+)\]", ops)
                if im:
                    lit = ((off + 4) & ~3) + int(im.group(1))
        insns.append((off, size, mn, ops, tgt, lit))

    def uncond(mn, ops):
        return (mn in ("b", "b.w", "bx", "tbb", "tbh")
                or (mn == "pop" and "pc" in ops)
                or (mn.startswith("ldmia") and "pc" in ops)
                or (mn == "mov" and ops.strip().startswith("pc"))
                or (mn == "ldr" and ops.strip().startswith("pc")))

    legs = []
    if any(mn in ("tbb", "tbh") for _, _, mn, _, _, _ in insns):
        legs.append("TBB/TBH present")
    if not any(o == G for o, *_ in insns):
        legs.append("G not an instruction boundary")
    for o, s, mn, ops, tgt, lit in insns:
        if o + s == G and not uncond(mn, ops):
            legs.append(f"fallthrough into G (insn at {o:#x}: {mn} {ops})")
        if o < G and tgt is not None and G <= tgt < S:
            legs.append(f"head branch into tail at {o:#x} -> {tgt:#x}")
        if o < G and lit is not None and lit >= G:
            legs.append(f"head literal-load target {lit:#x} >= G at {o:#x}")
    for off in range(0, max(G - 3, 0), 2):
        v = int.from_bytes(data[off:off + 4], "little")
        if addr + G < v < addr + S:
            legs.append(f"head literal word into (G,S) at {off:#x}")
            break
    rel = run([str(TC / "arm-none-eabi-objdump"), "-r", str(obj)])
    cur = None
    for line in rel.splitlines():
        mm = re.match(r"RELOCATION RECORDS FOR \[(.+)\]:", line)
        if mm:
            cur = mm.group(1); continue
        mm = re.match(r"([0-9a-f]{8}) ", line)
        if mm and cur == f".text.{entry}" and int(mm.group(1), 16) >= G:
            legs.append(f"relocation site {mm.group(1)} >= G")
    rec["trunc_legs"] = legs or ["PROOF PASSES"]
    out[ahex] = legs
    print(ahex, "over", rec["overshoot"], "->", "; ".join(sorted(set(legs)))[:160], flush=True)

(DECOMP / "cwork/msg/trunc-diag.json").write_text(json.dumps(out, indent=1))
