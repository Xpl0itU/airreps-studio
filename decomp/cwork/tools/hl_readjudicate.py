#!/usr/bin/env python3
"""Task HL re-adjudication driver (daemon only).

Same configuration and verdict derivation as
he_readjudicate.py (GU config: FW build fixes, FY
relativize/APSR, joint steering, GI_EXT; HA/M1 off),
plus an "hbp" mode: HB records adjudicated in the GU
config + HA_EXT with the HB production table (the
trio's origin configuration). Output:
hl-readjudication.json (checkpointed per record).

Modes (argv):
  std   <addr>...            existing prior, census size
  prior <addr>:<source_rel>:<build>:<size>...
                             constructed prior
  hbp   <addr>...            HB population prior + table
"""
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import ft_formed as ft  # noqa: E402
import gi_formed  # noqa: E402
import fw_readjudicate as fwr  # noqa: E402

ft.BUILD_EXTRA_FLAGS = [
    "-fno-isolate-erroneous-paths-dereference",
    "-fno-delete-null-pointer-checks"]
ft.PREFIX_MOD4_2 = True
ft.VMA_LINK = True
ft.FRAME_RELATIVIZE = True
ft.ENTRY_APSR = 0
ft.JOINT_STEERING = True
ft.JOINT_MAX_DEPTH = 12
ft.JOINT_BUDGET = 48
ft.GI_EXT = True
ft.M1 = False

HERE = Path(__file__).resolve().parent
IMG = ft.IMAGE.read_bytes()
OUT = HERE.parent / "hl-readjudication.json"

pop = {}
for fn in ("population-gx-formed.json", "population-hb.json"):
    for r in json.loads((HERE.parent / fn).read_text())["functions"]:
        pop[r["address"]] = r


def verdict_of(res):
    if res["fail_detail"]:
        return "FAIL"
    if res["comparable"] == 0:
        return "no-comparable"
    if res["blocks_covered"] >= res["blocks_total"]:
        return "C-semantic"
    return "coverage-partial"


def main():
    mode = sys.argv[1]
    items = sys.argv[2:]
    out = {}
    if OUT.exists():
        out = json.loads(OUT.read_text())
    for it in items:
        if mode == "std":
            addr_s = it
            rec = pop[addr_s]
            res = gi_formed.adjudicate_sized(
                addr_s, rec["prior"], IMG, fwr.MD, rec["size"])
        elif mode == "prior":
            addr_s, src, build, size = it.split(":", 3)
            prior = {"probe_source": src,
                     "probe_semantic_build": build}
            res = gi_formed.adjudicate_sized(
                addr_s, prior, IMG, fwr.MD, int(size, 0))
        elif mode == "hbp":
            import ha_produce  # noqa: E402
            addr_s = it
            rec = pop[addr_s]
            size = rec["size"]
            sc = rec["prior"].get("size_correction")
            if sc:
                size = sc.get("adjudicated_span") or size
            table, _p, _e = ha_produce.analyse(
                int(addr_s, 16), size, IMG)
            ft.HA_EXT = True
            ft.HA_ENTRY = table
            try:
                res = gi_formed.adjudicate_sized(
                    addr_s, rec["prior"], IMG, fwr.MD,
                    rec["size"])
            finally:
                ft.HA_EXT = False
                ft.HA_ENTRY = {}
        else:
            raise SystemExit(f"bad mode {mode}")
        keep = {"verdict": verdict_of(res),
                "comparable": res["comparable"],
                "blocks_covered": res["blocks_covered"],
                "blocks_total": res["blocks_total"],
                "fail_detail": res["fail_detail"],
                "size": res["size"]}
        out[addr_s] = keep
        OUT.write_text(json.dumps(out, indent=1))
        print(addr_s, keep, flush=True)


if __name__ == "__main__":
    main()
