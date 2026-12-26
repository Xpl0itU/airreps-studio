#!/usr/bin/env python3
"""Task HG re-adjudication driver (daemon only).

Re-adjudicates records after the HE chain fixes, in the
GX origin configuration (GU config: FW build fixes, FY
relativize/APSR, joint steering, GI_EXT; HA/M1 off), and
records full verdict fields to hg-readjudication.json.

Modes (argv):
  std   <addr>...            existing prior, census size
  sized <addr>:<full>...     existing prior at full extent
  prior <addr>:<source_rel>:<build>:<size>...
                             constructed prior (regenerated
                             candidate source, path relative
                             to decomp/, build like gcc13@-Os)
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
OUT = HERE.parent / "hg-readjudication.json"

pop = {}
for fn in ("population-gx-formed.json",):
    for r in json.loads((HERE.parent / fn).read_text())["functions"]:
        pop[r["address"]] = r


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
        elif mode == "sized":
            addr_s, full = it.split(":")
            rec = pop[addr_s]
            res = gi_formed.adjudicate_sized(
                addr_s, rec["prior"], IMG, fwr.MD, int(full, 0))
        elif mode == "prior":
            addr_s, src, build, size = it.split(":", 3)
            prior = {"probe_source": src,
                     "probe_semantic_build": build}
            res = gi_formed.adjudicate_sized(
                addr_s, prior, IMG, fwr.MD, int(size, 0))
        else:
            raise SystemExit(f"bad mode {mode}")
        # verdict derivation identical to gx_run.verdict_of
        if res["fail_detail"]:
            verdict = "FAIL"
        elif res["comparable"] == 0:
            verdict = "no-comparable"
        elif res["blocks_covered"] >= res["blocks_total"]:
            verdict = "C-semantic"
        else:
            verdict = "coverage-partial"
        keep = {"verdict": verdict,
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
