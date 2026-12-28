#!/usr/bin/env python3
"""ge_dissolution — Task GE: per-record dissolution
evidence for population-A rows the chain produced
nothing for, applying the FS evidence standard
(RESULTS-FS §2) per record rather than per region:

  - decode coherence: a linear capstone sweep of the
    census span from the entry (bytes consumed before
    desync, clean end or not), the gen_band reachable
    set (closes / flows out / undecodable), and
    prologue/epilogue structure (push with lr early,
    pop with pc or bx lr present in the reachable set);
  - neighbourhood winner behaviour: the ±8 census
    rows around the record — how many are in C, how
    many dissolved, how many asm stays (FS's contrast:
    inside the dissolved region winners were zero
    while the same pipeline converted on both sides);
  - caller evidence: the census row's own confidence,
    evidence list and caller_count.

A row is flagged DISSOLUTION-CANDIDATE only when ALL
of these hold: the chain produced no candidate or no
comparable case at any stage (input from the caller:
the set of no-output addresses), the decode is
incoherent (gen_band undecodable/refused, or the
linear sweep desyncs before the span end), and the
census carries no call-target evidence for the row.
Everything else stays a named-ceiling stay. The flag
is a candidate for the maintainer's decision — GE
dissolves nothing.

Usage: ge_dissolution.py --addrs a.json,b.json
       (files of address lists) --out ge-dissolution.json
Run with the decomp-tools venv python.
"""
import argparse
import json
import sys
from bisect import bisect_left
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import cprobe  # noqa: E402
import gen_band  # noqa: E402

CW = DECOMP / "cwork"
IMG = cprobe.IMAGE.read_bytes()
BASE = cprobe.FLASH_OF_RAW0


def hx(a):
    return f"0x{a:08x}"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--addrs", required=True)
    ap.add_argument("--out", default="ge-dissolution.json")
    args = ap.parse_args()
    addrs = set()
    for name in args.addrs.split(","):
        addrs |= set(json.loads((CW / name).read_text()))
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    led = json.loads((DECOMP / "ledger.json").read_text())
    rows = sorted(led.values(), key=lambda r: r["address"])
    starts = [r["address"] for r in rows]

    def neighbourhood(a):
        i = bisect_left(starts, a)
        win = rows[max(0, i - 8):i] + rows[i + 1:i + 9]
        n_c = n_d = n_asm = 0
        for r in win:
            cc = r.get("c_conversion")
            if isinstance(cc, dict) and \
                    cc.get("form", "").startswith("C"):
                n_c += 1
            elif r.get("dissolved") or (
                    isinstance(cc, dict) and
                    "dissolved" in cc.get("form", "")):
                n_d += 1
            else:
                n_asm += 1
        return {"window": len(win), "in_c": n_c,
                "dissolved": n_d, "asm_or_other": n_asm}

    out = {}
    for a_s in sorted(addrs):
        a = int(a_s, 16)
        row = led[a_s]
        size = row["size"]
        code = IMG[a - BASE:a - BASE + size]
        # linear sweep coherence
        consumed = 0
        n_ins = 0
        for ins in md.disasm(code, a):
            consumed = ins.address + ins.size - a
            n_ins += 1
        linear_clean = (consumed == size)
        # reachable set + structure
        try:
            fn = gen_band.Func(a, size, md)
            end = max(x + i.size for x, i in fn.insns.items())
            reach = {"closes": end <= a + size,
                     "end": hx(end), "error": None}
            txt = " ".join(f"{i.mnemonic} {i.op_str}"
                           for _, i in sorted(fn.insns.items()))
            structure = {
                "push_lr": "push" in txt and "lr" in txt,
                "pop_pc": "pop" in txt and "pc" in txt,
                "bx_lr": "bx lr" in txt,
                "n_blocks": len(fn.blocks)
                if hasattr(fn, "blocks") else None}
        except gen_band.Unsupported as e:
            reach = {"closes": False, "end": None,
                     "error": f"Unsupported: {e}"}
            structure = None
        except Exception as e:
            reach = {"closes": False, "end": None,
                     "error": f"{type(e).__name__}: {e}"}
            structure = None
        incoherent = (reach["error"] is not None and
                      "undecodable" in (reach["error"] or "")) \
            or (not linear_clean and reach["error"] is not None)
        ev = row.get("evidence") or []
        has_call_evidence = (row.get("caller_count") or 0) > 0 \
            or "call_target" in ev or "known" in ev
        cand = bool(incoherent and not has_call_evidence)
        out[a_s] = {
            "size": size,
            "confidence": row.get("confidence"),
            "evidence": ev,
            "caller_count": row.get("caller_count"),
            "linear_sweep": {"clean_end": linear_clean,
                             "bytes_consumed": consumed,
                             "n_insns": n_ins},
            "reachable": reach, "structure": structure,
            "neighbourhood": neighbourhood(a),
            "dissolution_candidate": cand}
        print(f"{a_s}: linear={'clean' if linear_clean else 'desync'} "
              f"reach_err={reach['error']!r} callers="
              f"{row.get('caller_count')} cand={cand}",
              flush=True)
    (CW / args.out).write_text(json.dumps(out, indent=1))
    from collections import Counter
    print("candidates:",
          sum(1 for v in out.values()
              if v["dissolution_candidate"]), "of", len(out))


if __name__ == "__main__":
    main()
