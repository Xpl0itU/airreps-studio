#!/usr/bin/env python3
"""gw_pairing_audit — Task GW: for every GW promotion
and FAIL whose joint cases drew per-callsite returns,
compare the original's and the candidate's callsite
counts per drawn target. Ordinal pairing is the natural
correspondence only when the counts match; a mismatch
marks the record's M1 evidence as formally ambiguous
(promotions with a mismatch are NOT believed without a
manual source-level check; FAILs with a mismatch are
classified as pairing-suspect, not divergences).
"""
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import ft_formed as ft  # noqa: E402
import cprobe  # noqa: E402

ft.BUILD_EXTRA_FLAGS = [
    "-fno-isolate-erroneous-paths-dereference",
    "-fno-delete-null-pointer-checks"]
ft.PREFIX_MOD4_2 = True
ft.VMA_LINK = True
DECOMP = ft.DECOMP


def cand_bytes(rec, addr, size):
    src = DECOMP / rec["prior"]["probe_source"]
    cname, opt = rec["prior"]["probe_semantic_build"].split("@")
    cfg = dict(cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(HERE / "ghidra_types.h")] + \
        list(ft.BUILD_EXTRA_FLAGS)
    m = re.search(r"^uint32_t ((?:fn|func)_[0-9a-f]{8})"
                  r"\(uint32_t a0", src.read_text(), re.M)
    symbol = m.group(1) if m else f"fn_{addr:08x}"
    return ft.compile_candidate(cfg, src, opt, symbol, addr,
                                size, f"audit_{symbol}")


def main(files):
    pop = {r["address"]: r for r in
           json.loads((HERE.parent / "population-gw.json")
                      .read_text())["functions"]}
    img = ft.IMAGE.read_bytes()
    for f in files:
        d = json.loads((HERE.parent / f).read_text())
        for a, e in sorted(d.items()):
            if e["verdict"] not in ("C-semantic", "FAIL"):
                continue
            tgts = set()
            for c in e["cases"]:
                for k in (c.get("assignments") or {}):
                    if k.startswith("ret") and "@" in k:
                        t = k[3:].split("@")[0]
                        if t.startswith("obj"):
                            t = t[3:]
                        if t not in ("ind", "-ind"):
                            tgts.add(int(t, 16))
            if not tgts:
                print(a, e["verdict"], "no ret draws")
                continue
            rec = pop[a]
            addr = int(a, 16)
            size = rec["size"]
            sc = rec["prior"].get("size_correction")
            if sc:
                size = sc.get("adjudicated_span") or size
            orig = img[addr - ft.FLASH:
                       addr - ft.FLASH + size]
            cand = cand_bytes(rec, addr, size)
            os_ = ft._span_callsites(orig, addr)
            cs_ = ft._span_callsites(cand, addr)
            notes = []
            amb = False
            for t in sorted(tgts):
                no, nc = len(os_.get(t, [])), len(cs_.get(t, []))
                if no != nc:
                    amb = True
                notes.append(f"{t:#x}: orig {no} vs cand {nc}")
            print(a, e["verdict"],
                  "AMBIGUOUS" if amb else "paired",
                  "; ".join(notes), flush=True)


if __name__ == "__main__":
    main(sys.argv[1:] or ["gw-formed-raw-0.json",
                          "gw-formed-raw-1.json"])
