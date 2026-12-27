#!/usr/bin/env python3
"""Task HG sweep: adjudicate ONE population record and
print the result as JSON on stdout. Run as a subprocess
by hg_sweep.py so a hard wall-clock budget can be
enforced from outside — in-process signal budgets do not
work here: the formed chain is exception-tolerant per
case and swallows timer exceptions, and ae2run_client
retries a dropped daemon once.

argv: addr prior_json config size [nocallees]
The optional "nocallees" mode suppresses the callees
declaration (ft_formed._callees_for -> []) — the
single-variable control for the sweep: same code, same
config, only HE's declaration removed.
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))


def verdict_of(res):
    if res["fail_detail"]:
        return "FAIL"
    if res["comparable"] == 0:
        return "no-comparable"
    if res["blocks_covered"] >= res["blocks_total"]:
        return "C-semantic"
    return "coverage-partial"


def main():
    addr, prior, cfg, size = (sys.argv[1], json.loads(sys.argv[2]),
                              sys.argv[3], int(sys.argv[4]))
    import fw_readjudicate as fwr
    import gi_formed
    ft = gi_formed.ft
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
    ft.M1 = cfg == "gw"
    ft.HA_EXT = cfg == "hb"
    img = ft.IMAGE.read_bytes()
    if cfg == "hb":
        import ha_produce
        sc = prior.get("size_correction")
        sz = (sc.get("adjudicated_span") or size) if sc else size
        try:
            table, _p, _e = ha_produce.analyse(
                int(addr, 16), sz, img)
        except Exception:
            table = {}
        ft.HA_ENTRY = table
    if len(sys.argv) > 5 and sys.argv[5] == "nocallees":
        ft._callees_for = lambda orig, addr: []
    res = gi_formed.adjudicate_sized(addr, prior, img, fwr.MD,
                                      size)
    print(json.dumps(
        {"verdict": verdict_of(res),
         "comparable": res["comparable"],
         "blocks_covered": res["blocks_covered"],
         "blocks_total": res["blocks_total"],
         "fail_detail": res["fail_detail"],
         "size": res["size"]}))


if __name__ == "__main__":
    main()
