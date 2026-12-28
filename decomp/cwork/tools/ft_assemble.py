#!/usr/bin/env python3
"""ft_assemble — Task FT: assemble adjudication-ft.json
from the ft_formed raw files, stage promotions, classify
stays by the derived input-structure shape."""
import argparse
import glob
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))

import ft_formed as ft  # noqa: E402

PROMOTE_BAR = 4   # comparable formed cases, minimum


def classify_stay(addr, raw):
    if "error" in raw:
        return (f"tooling error during formed adjudication "
                f"({raw['error']}): unconvicted, re-run owed")
    st = raw["structure"]
    fl = st["flags"]
    if raw["fail_detail"]:
        return (f"formed-input divergence — a formed case "
                f"completes on the original and the candidate "
                f"diverges: {raw['fail_detail']}: unconvicted")
    if raw["comparable"] >= PROMOTE_BAR:
        return (f"formed-input coverage-partial — formed "
                f"differential PASS ({raw['comparable']} "
                f"comparable cases, zero failures) but "
                f"{len(raw['blocks_uncovered'])}/"
                f"{raw['blocks_total']} blocks unexercised "
                f"after steering "
                f"({raw['steering_tries']} tries): "
                f"{', '.join(raw['blocks_uncovered'][:8])}")
    if raw["comparable"] > 0:
        return (f"formed-input thin — only "
                f"{raw['comparable']} comparable formed "
                f"case(s) (below the {PROMOTE_BAR}-case "
                f"promotion bar), zero failures, coverage "
                f"{raw['blocks_covered']}/{raw['blocks_total']}")
    # zero comparable: name the unformable shape
    if fl["fnptr"]:
        shape = ("function-pointer field — a loaded field is "
                 "used as a branch/call target; the seeder "
                 "does not fabricate code pointers")
    elif fl["depth3"]:
        shape = ("nested dereference depth >= 3 — pointer "
                 "chains deeper than the seeder's depth-2 "
                 "closure")
    elif st["n_accesses"] == 0 and not st["globals"]:
        shape = ("no pointer-argument or global input "
                 "structure derived — the contract is not "
                 "buffer-formed (scalar/state-machine shape "
                 "the seeder cannot prime)")
    elif st["n_accesses"] == 0 and st["globals"]:
        shape = ("global-state contract — formed global "
                 "pokes produced no completing case (global "
                 "fields whose values must satisfy relations "
                 "the profile set does not draw)")
    elif any(v.get("dyn") for v in st["args"].values()):
        shape = ("dynamic-offset array walk — register-"
                 "indexed accesses whose formed extents "
                 "the seeder's profiles do not satisfy")
    else:
        shape = ("formed variants produced no completing "
                 "case — sentinel/length relation the "
                 "profile set does not draw")
    return f"formed-input no-comparable — {shape}"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--raws", nargs="+",
                    default=["adjudication-ft-raw-0.json",
                             "adjudication-ft-raw-1.json",
                             "adjudication-ft-raw-2.json"])
    ap.add_argument("--out", default="adjudication-ft.json")
    args = ap.parse_args()
    raw = {}
    for f in args.raws:
        raw.update(json.loads((HERE.parent / f).read_text()))
    priors = {}
    for f in ("adjudication-fq.json", "adjudication-fr.json",
              "adjudication-fs.json"):
        d = json.loads((HERE.parent / f).read_text())
        for a in raw:
            if a in d:
                priors[a] = d[a]
    out = {}
    for addr_s in sorted(raw):
        r = raw[addr_s]
        prior = priors[addr_s]
        entry = {"task": "FT", "band": "4-formed",
                 "probe_tier": prior.get("probe_tier"),
                 "probe_source": prior.get("probe_source"),
                 "probe_semantic_build":
                     prior.get("probe_semantic_build"),
                 "probe_detail": prior.get("probe_detail")}
        if prior.get("size_correction"):
            entry["size_correction"] = prior["size_correction"]
        if "error" not in r:
            entry["verify"] = {"formed": {
                "comparable_cases": r["comparable"],
                "fail_detail": r["fail_detail"],
                "blocks_total": r["blocks_total"],
                "blocks_covered": r["blocks_covered"],
                "blocks_uncovered": r["blocks_uncovered"],
                "steering_tries": r["steering_tries"],
                "n_accesses": r["structure"]["n_accesses"],
                "n_fields": len(r["structure"]["fields"]),
                "n_globals": len(r["structure"]["globals"]),
                "flags": r["structure"]["flags"]}}
        promote = ("error" not in r and not r["fail_detail"]
                   and r["comparable"] >= PROMOTE_BAR
                   and r["blocks_covered"] == r["blocks_total"])
        if promote:
            entry["verdict"] = ("PROMOTE C-semantic: confirmed "
                                "C-semantic (formed-input)")
            entry["source"] = ft.stage(addr_s, r, prior)
        else:
            entry["verdict"] = "STAY asm: " + classify_stay(
                addr_s, r)
        out[addr_s] = entry
        print(f"{addr_s}: {entry['verdict'][:80]}", flush=True)
    (HERE.parent / args.out).write_text(json.dumps(out, indent=1))
    prom = sum(1 for e in out.values()
               if e["verdict"].startswith("PROMOTE"))
    print(f"total {len(out)}: {prom} PROMOTE, "
          f"{len(out) - prom} STAY")


if __name__ == "__main__":
    main()
