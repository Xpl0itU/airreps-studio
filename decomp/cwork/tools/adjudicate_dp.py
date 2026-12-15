#!/usr/bin/env python3
"""adjudicate_dp — std ladder + coverage for DP-generated
candidates (cwork/dp/*.c), writing adjudication-dp.json."""
import importlib.util
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))


def _load(name, fn):
    spec = importlib.util.spec_from_file_location(name, HERE / fn)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


ae2 = _load("ae2_probe", "ae2_probe.py")
vb = _load("verify_band", "verify_band.py")
vdn = _load("verify_dn", "verify_dn.py")
import cprobe  # noqa: E402
import gen_band  # noqa: E402

OUT = DECOMP / "cwork/adjudication-dp.json"

# addr: (symbol, src, span, leaf)
ENTRIES = {
    "0x0830ad10": ("func_0830ad10", "cwork/dp/func_0830ad10__0830ad10.c", 34, False),
    "0x0830c488": ("func_0830c488", "cwork/dp/func_0830c488__0830c488.c", 46, False),
    "0x08341dfc": ("func_08341dfc", "cwork/dp/func_08341dfc__08341dfc.c", 48, False),
    "0x0832c258": ("func_0832c258", "cwork/dp/func_0832c258__0832c258.c", 222, False),
    "0x08219a4c": ("func_08219a4c", "cwork/dp/func_08219a4c__08219a4c.c", 22, False),
    "0x082652f0": ("func_082652f0", "cwork/dp/func_082652f0__082652f0.c", 10, False),
    "0x082752d4": ("func_082752d4", "cwork/dp/func_082752d4__082752d4.c", 26, False),
    "0x0827607c": ("func_0827607c", "cwork/dp/func_0827607c__0827607c.c", 30, False),
    "0x08281984": ("func_08281984", "cwork/dp/func_08281984__08281984.c", 30, False),
    "0x082d5528": ("func_082d5528", "cwork/dp/func_082d5528__082d5528.c", 26, False),
}


def main():
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    img = cprobe.IMAGE.read_bytes()
    out = {}
    if OUT.exists():
        out = json.loads(OUT.read_text()).get("adjudications", {})
    for addr_s, (symbol, src, span, leaf) in sorted(ENTRIES.items()):
        addr = int(addr_s, 16)
        orig = img[addr - cprobe.FLASH_OF_RAW0:
                   addr - cprobe.FLASH_OF_RAW0 + span]
        cand = vdn.build_cand(symbol, src, addr, span, leaf)
        verdict, detail = ae2.semantic_check_vma(
            orig, cand, addr, cases=128, returns_value=True)
        adj = {"address": addr_s, "symbol": symbol, "span": span,
               "extended_verdict": verdict, "extended_detail": detail}
        try:
            fn = gen_band.Func(addr, span, md)
            hit, completed = vdn.std_coverage_hit(fn, orig)
            covered, uncovered = vdn.blocks_of(fn, hit)
            adj["blocks_total"] = len(fn.blocks)
            adj["blocks_covered"] = len(covered)
            adj["blocks_uncovered"] = [f"0x{b:08x}" for b in uncovered]
            adj["coverage_cases_completed"] = completed
            fd = None
            if verdict != "PASS":
                fd = vb.classify_frame_address(orig, cand, addr)
                if fd is not None:
                    adj["frame_delta"] = fd
            if verdict == "PASS" and not uncovered:
                adj["adjudication"] = "confirmed C-semantic"
            elif fd is not None and not uncovered:
                adj["adjudication"] = ("confirmed C-semantic "
                                       "(frame-address caveat)")
            elif verdict == "PASS":
                adj["adjudication"] = ("STAYS: blocks unexercised: "
                                       + ", ".join(adj["blocks_uncovered"]))
            else:
                adj["adjudication"] = f"STAYS: differential {verdict}"
        except Exception as e:
            adj["adjudication"] = f"gen_band: {e}"
        out[addr_s] = adj
        print(json.dumps(adj), flush=True)
        OUT.write_text(json.dumps({"adjudications": out}, indent=1))


if __name__ == "__main__":
    main()
