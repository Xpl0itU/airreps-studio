#!/usr/bin/env python3
"""Assemble p2a-rows.jsonl from ny_run outputs + caps.

Unified sums: per record, intersect case keys across every
cap leg available (cb/ca/rb/ra from runs A and B, or base),
then sum o_insns/c_insns per leg over that intersection.
Gates come from the ny_run rows' in-row gate fields (drv-
based, intersection-independent). Candidate choice per
language: gated-passing recipes only; lowest unified
after sum; tie -> RS json, C o2. Standing (before) is
always a candidate with value = before sum.
LZ verdicts are merged from p2a-lz.json if present.
"""
import json
from pathlib import Path

NY = Path(__file__).resolve().parent
CAP = NY / "cap"
SPECIAL = "0x081e672c"


def load_jsonl(p):
    out = {}
    if Path(p).exists():
        for ln in Path(p).read_text().splitlines():
            if ln.strip():
                r = json.loads(ln)
                out[r["address"]] = r
    return out


def cap_map(addr, tag):
    p = CAP / f"{addr[2:]}_{tag}.json"
    if not p.exists():
        return None
    out = {}
    for e in json.loads(p.read_text()):
        if e["o_insns"] is not None and e["c_insns"] is not None:
            out[e["key"]] = e
    return out


def main():
    sel = json.loads((NY / "p2a-sel.json").read_text())
    byt = {}
    for name in ("rs-o3", "rs-json", "c-o2", "c-o3"):
        byt[name] = load_jsonl(NY / f"p2a-bytes-{name}.jsonl")
    run_a = load_jsonl(NY / "p2a-runA.jsonl")
    run_b = load_jsonl(NY / "p2a-runB.jsonl")
    base = load_jsonl(NY / "p2a-base.jsonl")
    lz = {}
    if (NY / "p2a-lz.json").exists():
        lz = json.loads((NY / "p2a-lz.json").read_text())
    oc = {"oc60": [], "pulled": [], "pending": []}
    if (NY / "oc-overlap.json").exists():
        oc.update(json.loads((NY / "oc-overlap.json").read_text()))
    oc60, pulled, pending = (set(oc["oc60"]), set(oc["pulled"]),
                             set(oc["pending"]))

    def oc_tags(addr):
        t = []
        if addr in oc60:
            t.append("oc-source-changed")
        if addr in pulled:
            t.append("pulled-by-oc")
        if addr in pending:
            t.append("oc-pending-decision")
        return t
    rows = []
    for rec in sel:
        addr = rec["address"]
        row = {"address": addr}
        if addr == SPECIAL:
            ch = {n: (byt[n].get(addr, {}).get("status") == "done"
                      and not byt[n][addr]["identical"])
                  for n in byt}
            row.update({
                "orig_insns": "unmeasured",
                "c_before": "unmeasured", "c_after": "unmeasured",
                "c_recipe": "byte-check-only",
                "c_gate": "n/a", "c_lz": "n/a",
                "rs_before": "unmeasured", "rs_after": "unmeasured",
                "rs_recipe": "byte-check-only",
                "rs_gate": "n/a", "rs_lz": "n/a",
                "notes": "special: harvested-entry-state gate proof, "
                         "0 comparable formed cases; candidate bytes "
                         "changed: " +
                         ",".join(k for k, v in ch.items() if v) +
                         " -> after marked unmeasured-recipe-changed"
                         if any(ch.values()) else
                         "special: no candidate recipe changes bytes"})
            tags = oc_tags(addr)
            if tags:
                row["notes"] += "; " + "; ".join(tags)
            rows.append(row)
            continue
        # collect caps: tag -> (map, source)
        caps = {}
        for src, sfx in ((run_a, "_A"), (run_b, "_B"),
                         (base, "_base")):
            if addr not in src:
                continue
            for tag, leg in (("cb", "c_before"), ("ca", "c_after"),
                             ("rb", "rs_before"), ("ra", "rs_after")):
                m = cap_map(addr, tag + sfx)
                if m:  # skip missing AND empty (failed-leg) caps
                    caps.setdefault(leg + sfx, m)
        # unified intersection over all distinct legs present
        # (dedupe: cb_A and cb_B are the same leg type; keep
        # one map per (leg,run) but intersect across all)
        keys = None
        for m in caps.values():
            keys = set(m) if keys is None else keys & set(m)
        keys = sorted(keys or [])

        def total(tag_sfx):
            m = caps.get(tag_sfx)
            if m is None or not keys:
                return None
            return sum(m[k]["c_insns"] for k in keys)

        orig = None
        if keys and caps:
            first = next(iter(caps.values()))
            orig = sum(first[k]["o_insns"] for k in keys)
        row["orig_insns"] = orig if orig is not None else "unmeasured"
        row["cases_intersection"] = len(keys)
        cb = total("c_before_A") or total("c_before_B") or \
            total("c_before_base")
        rb = total("rs_before_A") or total("rs_before_B") or \
            total("rs_before_base")
        row["c_before"] = cb
        row["rs_before"] = rb
        notes = []
        # C candidates: o2 from run A, o3 from run B
        cands_c = [("standing", cb, True)]
        for run, sfx, recipe in ((run_a, "_A", "o2"),
                                 (run_b, "_B", "o3")):
            r = run.get(addr)
            b = byt[f"c-{recipe}"].get(addr, {})
            if b.get("status") == "done" and b.get("identical"):
                cands_c.append((recipe, cb, True))
                continue
            if r and r.get("status") == "done" and \
                    "c_after" in (r.get("drv") or {}):
                g = (r.get("c_gate") or {})
                cands_c.append((recipe, total(f"c_after{sfx}"),
                                bool(g.get("keep")), g.get("reasons")))
            elif b.get("status") == "done":
                cands_c.append((recipe, None, False,
                                ["leg failed or not run"]))
        cands_r = [("standing", rb, True)]
        for run, sfx, recipe in ((run_a, "_A", "o3"),
                                 (run_b, "_B", "json")):
            r = run.get(addr)
            b = byt[f"rs-{recipe}"].get(addr, {})
            if b.get("status") == "done" and b.get("identical"):
                cands_r.append((recipe, rb, True))
                continue
            if r and r.get("status") == "done" and \
                    "rs_after" in (r.get("drv") or {}):
                g = (r.get("rs_gate") or {})
                cands_r.append((recipe, total(f"rs_after{sfx}"),
                                bool(g.get("keep")), g.get("reasons")))
            elif b.get("status") == "done":
                cands_r.append((recipe, None, False,
                                ["leg failed or not run"]))

        def choose(cands, tie_pref):
            ok = [c for c in cands
                  if c[2] and c[1] is not None]
            if not ok:
                return ("standing", None, False, ["no candidate"])
            best = min(c[1] for c in ok)
            tied = [c for c in ok if c[1] == best]
            for t in tied:
                if t[0] == tie_pref:
                    return t
            return tied[0]

        cc = choose(cands_c, "o2")
        cr = choose(cands_r, "json")
        # a byte-identical winning recipe is a noop: the
        # standing build stands, whatever the tie-break said
        if cc[0] in ("o2", "o3") and \
                byt[f"c-{cc[0]}"].get(addr, {}).get("identical"):
            cc = ("standing", cc[1], True)
        if cr[0] in ("o3", "json") and \
                byt[f"rs-{cr[0]}"].get(addr, {}).get("identical"):
            cr = ("standing", cr[1], True)
        row["c_after"] = cc[1] if cc[1] is not None else cb
        row["c_recipe"] = cc[0]
        row["c_gate"] = "pass" if cc[2] and cc[0] != "standing" \
            else ("recipe-noop" if cc[0] == "standing" else "fail")
        if cc[0] != "standing":
            row["c_gate"] = "pass"
        row["rs_after"] = cr[1] if cr[1] is not None else rb
        row["rs_recipe"] = cr[0]
        row["rs_gate"] = "pass" if cr[0] != "standing" \
            else "recipe-noop"
        if cr[0] != "standing" and not cr[2]:
            row["rs_gate"] = "fail"
        rej_c = [c[0] for c in cands_c
                 if c[0] != "standing" and not c[2]]
        rej_r = [c[0] for c in cands_r
                 if c[0] != "standing" and not c[2]]
        if rej_c:
            notes.append("c recipe-rejected: " + ",".join(rej_c))
        if rej_r:
            notes.append("rs recipe-rejected: " + ",".join(rej_r))
        lzr = lz.get(addr, {})
        row["c_lz"] = lzr.get("c", "n/a" if cc[0] == "standing"
                              else "pending")
        row["rs_lz"] = lzr.get("rs", "n/a" if cr[0] == "standing"
                               else "pending")
        notes += oc_tags(addr)
        row["notes"] = "; ".join(notes)
        rows.append(row)
    (NY / "p2a-rows.jsonl").write_text(
        "\n".join(json.dumps(r) for r in rows) + "\n")
    print(f"{len(rows)} rows written")


if __name__ == "__main__":
    main()
