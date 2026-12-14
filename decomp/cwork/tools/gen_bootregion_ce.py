#!/usr/bin/env python3
"""gen_bootregion_ce — C candidate generator for the boot region's
non-leaf band (Task CE tranche 2).

Reuses the CM4 programme's band generator (gen_band.py: NAT
natural-expression backend + SIM register-file simulation backend)
parameterised onto the boot-region baseline image: gen_band's
IMAGE/FLASH_OF_RAW0 globals are rebound to the pre-tranche source
build (decomp/build/bootregion/probe-baseline.bin, byte-identical
to the corrected re-capture by the bootregion_build.py --verify
gate) with flash base 0x08000000.

Generated candidates follow the boot-region probe conventions:
the function is named boot_<addr8>, carries the
.text.func_<addr8> section attribute, and calls callees through
ext_<addr8> declarations (bootregion_probe.py's VMA mode binds
them to the callee VMAs; the call-stubbing runner abstracts them).

The generator only AUTHORS candidates; conversion happens solely
through bootregion_probe.py's tiered proofs.

Usage: gen_bootregion_ce.py --addrs 0x08004930,0x08004a00,...
       [--out-dir decomp/cwork/boot-ce] [--manifest name.json]
Run with the decomp-tools venv python.
"""
import argparse
import importlib.util
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
BASELINE = DECOMP / "build" / "bootregion" / "probe-baseline.bin"

_spec = importlib.util.spec_from_file_location("gen_band",
                                               HERE / "gen_band.py")
gen_band = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(gen_band)
gen_band.IMAGE = BASELINE
gen_band.FLASH_OF_RAW0 = 0x08000000


def postprocess(src: str, addr: int) -> str:
    """Rename the generated function to the boot symbol and add
    the section attribute the boot probe/build expect."""
    name = f"boot_{addr:08x}"
    pat = re.compile(r"(uint32_t|uint64_t) " + name +
                     r"\((uint32_t a0)")
    src, n = pat.subn(
        f'__attribute__((section(".text.func_{addr:08x}"), used))\n'
        f"\\1 {name}(\\2", src, count=1)
    if n == 0:
        raise gen_band.Unsupported("signature rename failed")
    return src


# Entries returning a 64-bit value in r1:r0 (double soft-float).
RETURN_PAIR = {0x08005E64}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--addrs", required=True,
                    help="comma-separated hex addresses")
    ap.add_argument("--out-dir", default="cwork/boot-ce")
    ap.add_argument("--manifest", default="boot-ce-manifest.json")
    ap.add_argument("--task", default="CE")
    args = ap.parse_args()
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    led = json.loads((DECOMP / "ledger-bootregion.json").read_text())["functions"]
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    out_root = DECOMP / args.out_dir
    sim_dir = out_root / "sim"
    nat_dir = out_root / "nat"
    sim_dir.mkdir(parents=True, exist_ok=True)
    nat_dir.mkdir(parents=True, exist_ok=True)
    entries, skipped = [], []
    for addr_s in [a.strip() for a in args.addrs.split(",") if a.strip()]:
        addr = int(addr_s, 16)
        row = led[f"0x{addr:08x}"]
        size = row["size"]
        try:
            fn = gen_band.Func(addr, size, md)
        except gen_band.Unsupported as e:
            skipped.append({"address": addr_s, "reason": f"cfg: {e}"})
            continue
        name = f"boot_{addr:08x}"
        dis = "\n".join(
            f" *   0x{i.address:08x}  {i.mnemonic} {i.op_str}"
            for _, i in sorted(fn.insns.items()))
        callees = sorted({t for t in fn.ext_calls} |
                         {int(c) for c in row.get("calls", [])})
        common = {"address": f"0x{addr:08x}", "symbol": name,
                  "size": size, "leaf": False,
                  "callees": [f"0x{t:08x}" for t in callees],
                  "returns_value": not gen_band.r0_dead_at_exits(fn),
                  # Task CN: 64-bit return (r1:r0) must be gated
                  # for the double soft-float entry.
                  "returns_pair": addr in RETURN_PAIR}
        header = (f"/*\n * {name} — boot region, flash 0x{addr:08X}, "
                  f"{size} bytes.\n * GENERATED candidate (Task {args.task}, "
                  f"gen_bootregion_ce.py / gen_band.py BACKEND backend:\n"
                  f" * register-file simulation) from the original:\n"
                  f"{dis}\n * Proof decides: this file converts "
                  f"nothing until bootregion_probe.py records C-byte "
                  f"or C-semantic for it.\n */\n"
                  f"#include <stdint.h>\n#include <stddef.h>\n\n")
        # SIM backend (always attempted)
        try:
            sim = gen_band.Sim(fn)
            body, helpers = sim.render(name, addr in RETURN_PAIR)
            extdecls = "".join(
                f"uint32_t ext_{t:08x}(uint32_t, uint32_t, uint32_t, "
                f"uint32_t);\n" for t in sorted(fn.ext_calls))
            src = header.replace("BACKEND", "sim") + extdecls + \
                helpers + body
            src = postprocess(src, addr)
            fname = f"{name}__{addr:08x}.c"
            (sim_dir / fname).write_text(src)
            entries.append({**common,
                            "source": f"{args.out_dir}/sim/{fname}",
                            "group": "boot-ce-sim"})
        except gen_band.Unsupported as e:
            skipped.append({"address": addr_s, "reason": f"sim: {e}"})
        # NAT backend (simple schemas; the byte-tier candidate)
        try:
            nat = gen_band.Nat(fn)
            body = nat.render(name)
            src = header.replace("BACKEND", "nat") + body
            src = postprocess(src, addr)
            fname = f"{name}__{addr:08x}.c"
            (nat_dir / fname).write_text(src)
            entries.append({**common,
                            "source": f"{args.out_dir}/nat/{fname}",
                            "group": "boot-ce-nat"})
        except gen_band.Unsupported:
            pass
    doc = {"functions": entries}
    (out_root / args.manifest).write_text(json.dumps(doc, indent=1))
    print(json.dumps({"generated": len(entries), "skipped": skipped},
                     indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main())
