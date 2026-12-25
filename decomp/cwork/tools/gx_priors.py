#!/usr/bin/env python3
"""gx_priors — attach formed-chain priors to the GX formed
population. Sources, in order: (1) the origin tranche's
payload entry (probe_source/probe_semantic_build/
size_correction), (2) the fresh GX probe result (winning
compiler cell), (3) on-disk dp/ generator output with the
standard gcc13@-Os build (the GU no-prior recovery).
Records with no prior from any source keep prior=None and
are reported; gx_run skips them as no-candidate.
"""
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"

PAYLOADS = {
    "Task GJ": "adjudication-gj.json", "Task GT": "adjudication-gt.json",
    "Task GU": "adjudication-gu.json", "Task GW": "adjudication-gw.json",
    "Task GI": "adjudication-gi.json", "Task GC": "adjudication-gc.json",
    "Task GE": "adjudication-ge.json", "Task GH": "adjudication-gh.json",
    "Task GD": "adjudication-gd.json", "Task FZ": "adjudication-fz.json",
    "Task FX": "adjudication-fx.json", "Task FS": "adjudication-fs.json",
    "Task FH": "adjudication-fh.json", "Task FR": "adjudication-fr.json",
    "Task FQ": "adjudication-fq.json", "Task FT": "adjudication-ft.json",
    "Task FW": "adjudication-fw.json", "Task EW": "adjudication-ew.json",
    "Task FI2": "adjudication-fi2.json", "Task FY": "adjudication-fy.json",
    "Task FM": "adjudication-fm.json", "Task FV": "adjudication-fv.json",
}
_cache = {}


def payload(name):
    if name not in _cache:
        d = json.loads((CW / name).read_text())
        _cache[name] = d.get("adjudications", d)
    return _cache[name]


def prior_for(addr_s, by):
    name = PAYLOADS.get(by or "")
    if not name:
        return None
    try:
        e = payload(name).get(addr_s)
    except (OSError, json.JSONDecodeError):
        return None
    if not e:
        return None
    ps, pb = e.get("probe_source"), e.get("probe_semantic_build")
    if not ps or not pb:
        return None
    return {"probe_source": ps, "probe_semantic_build": pb,
            "size_correction": e.get("size_correction")}


def main():
    pop = json.loads((CW / "population-gx-formed.json").read_text())
    probe = json.loads((CW / "results-gx-probe.json").read_text())["functions"]
    n = {"payload": 0, "probe": 0, "dp": 0, "none": 0}
    for rec in pop["functions"]:
        addr_s = rec["address"]
        pr = prior_for(addr_s, rec.get("origin"))
        if pr:
            n["payload"] += 1
        if not pr:
            pv = probe.get(addr_s) or {}
            if pv.get("tier") == "C-semantic" and pv.get("source"):
                for cname, cells in (pv.get("compilers") or {}).items():
                    for opt, cell in cells.items():
                        if cell.get("class") == "semantic" or \
                                cell.get("byte_compare") == "PASS" or \
                                "semantic" in str(cell.get("class", "")):
                            pr = {"probe_source": pv["source"],
                                  "probe_semantic_build": f"{cname}@{opt}",
                                  "size_correction": None}
                            n["probe"] += 1
                            break
                    if pr:
                        break
        if not pr:
            dp = CW / "dp" / f"func_{addr_s[2:]}__{addr_s[2:]}.c"
            if dp.exists():
                pr = {"probe_source": f"cwork/dp/{dp.name}",
                      "probe_semantic_build": "gcc13@-Os",
                      "size_correction": None}
                n["dp"] += 1
        rec["prior"] = pr
        if not pr:
            n["none"] += 1
    (CW / "population-gx-formed.json").write_text(json.dumps(pop, indent=1))
    print("priors:", n)


if __name__ == "__main__":
    main()
