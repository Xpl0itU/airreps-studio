#!/usr/bin/env python3
"""PW-P1 sample selection (fixed in advance of any gating).
Source: decomp/ledger.json on origin/main (git show), parsed
deterministically; picks are evenly spaced over the
address-sorted eligible list per class."""
import json, re, subprocess, sys
from pathlib import Path
REPO = Path(__file__).resolve().parents[3]
led = json.loads(subprocess.check_output(
    ["git", "-C", str(REPO), "show", "origin/main:decomp/ledger.json"]))

def txt(v):
    cc = v.get("c_conversion") or {}
    return ((cc.get("proof") or "") + " " + (cc.get("reason") or "")).strip()

def comparable(t):
    for pat in (r"(\d+) comparable", r"(\d+) compared cases",
                r"(\d+) seeded cases", r"(\d+) formed cases",
                r"(\d+) cases identical", r"(\d+) cases,"):
        m = re.search(pat, t)
        if m: return int(m.group(1))
    return None

def blocks(t):
    m = re.search(r"(?:blocks|block coverage) (\d+)/(\d+)", t)
    return (int(m.group(1)), int(m.group(2))) if m else None

def spaced(rows, n):
    if len(rows) <= n: return rows
    idx = sorted({round(i * (len(rows) - 1) / (n - 1)) for i in range(n)})
    while len(idx) < n:  # rounding collisions: fill forward
        for j in range(len(rows)):
            if j not in idx: idx.append(j); break
        idx.sort()
    return [rows[i] for i in idx[:n]]

def row(k, v, cls, note=""):
    cc = v.get("c_conversion") or {}
    return {"address": k, "size": v.get("size"), "class": cls,
            "form": cc.get("form"), "standing_comparable": comparable(txt(v)),
            "standing_blocks": blocks(txt(v)),
            "standing_source": cc.get("source"),
            "note": note}

controls, covp, nocand, frag = [], [], [], []
heads = {}
for k, v in sorted(led.items()):
    cc = v.get("c_conversion") or {}; t = txt(v); form = cc.get("form")
    size = v.get("size") or 0
    m = re.search(r"unit 0x([0-9a-f]+)\+\d+ \(head 0x([0-9a-f]+)", t)
    if m: heads.setdefault(f"0x{m.group(2)}", k)
    if form == "C-semantic" and "coverage-partial" in t:
        c = comparable(t); b = blocks(t)
        if c and "0 failures" in t or (c and b and b[0] < b[1]):
            if size <= 900: covp.append(row(k, v, "coverage-partial"))
    elif form == "C-semantic" and "PASS" in t:
        c = comparable(t); b = blocks(t)
        full = (b and b[0] == b[1]) or "full" in t.lower()
        # Ledger proofs phrase comparable counts in many
        # eras; where a count parses it must be >= 18, and
        # the authoritative standing comparable for every
        # control is the same-session re-gate (method step 4).
        if full and (c is None or c >= 18) and 32 <= size <= 900:
            controls.append(row(k, v, "control"))
    if form == "asm" and "no-candidate" in t and size >= 16:
        nocand.append(row(k, v, "no-candidate"))
    if form == "asm" and "STAY asm: fragment" in t and "true parent established" in t:
        frag.append(row(k, v, "fragment-of-unit"))

sel = []
sel += spaced(controls, 10)
sel += spaced(covp, 15)
sel += spaced(nocand, 10)
fragsel = spaced(frag, 3)
sel += fragsel
used = {r["address"] for r in sel}
headrows = []
for h in sorted(heads):
    if h in used: continue
    v = led.get(h)
    if v and (v.get("c_conversion") or {}).get("form") == "asm":
        headrows.append(row(h, v, "unit-head-asm",
                            f"head of unit per {heads[h]}"))
sel += headrows[:2]
if len([r for r in sel if r["class"] in ("fragment-of-unit", "unit-head-asm")]) < 5:
    for r in frag:
        if r["address"] not in used:
            r = dict(r); r["class"] = "fragment-of-unit"
            sel.append(r); used.add(r["address"])
        if len([x for x in sel if x["class"] in ("fragment-of-unit", "unit-head-asm")]) >= 5: break
print(f"eligible: controls={len(controls)} covpartial={len(covp)} "
      f"nocand={len(nocand)} frag={len(frag)} heads={len(headrows)}")
print(f"selected={len(sel)}")
for r in sel: print(r["address"], r["class"], r["size"],
                     r["standing_comparable"], r["standing_blocks"])
out = Path(__file__).parent / "sample.json"
out.write_text(json.dumps({"source": "origin/main:decomp/ledger.json",
                           "records": sel}, indent=1))
print("WROTE", out)
