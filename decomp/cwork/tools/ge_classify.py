#!/usr/bin/env python3
"""ge_classify — Task GE population-B structural
classification + extent adjudication.

Classification (capstone decode of the entry's true
Ghidra body ranges + a reachable walk confined to
those ranges):
  thunk        the reachable stream is a single
               unconditional branch out (or Ghidra's
               thunk flag with that shape); target
               recorded.
  tail         the stream does work (>=1 non-branch
               instruction), has no return, and every
               exit branch lands on another function's
               ENTRY; targets recorded.
  case-body    no return of its own and an exit
               (branch or fall-through) lands in the
               INTERIOR of another Ghidra body (a
               non-entry address) — a switch-case /
               shared-body fragment shape.
  whole        a return (pop {..,pc} / bx lr) is
               reachable inside the body.
  undecodable  the body bytes do not decode as a
               coherent Thumb stream from the entry.

Extent adjudication for entries that will be probed
(>=64 B not already adjudicated by GC, plus mid-size
entries classified whole): gen_band reachable set per
the FR/FS/GC method — try the Ghidra span first, then
a widened bound (nearest census row start or Ghidra
entry above). Outputs ge-classify-b.json and
population-ge-b-big.json (the probe pool).
"""
import json
import sys
from bisect import bisect_right
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import cprobe  # noqa: E402
import gen_band  # noqa: E402

CW = DECOMP / "cwork"
PILOT = Path.home() / "workspace/airreps/ghidra-pilot"
IMG = cprobe.IMAGE.read_bytes()
BASE = cprobe.FLASH_OF_RAW0


def hx(a):
    return f"0x{a:08x}"


def main():
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True

    led = json.loads((DECOMP / "ledger.json").read_text())
    popB = json.loads((CW / "population-ge-b.json")
                      .read_text())["functions"]
    bodies = {e["entry"]: e["ranges"] for e in json.loads(
        (PILOT / "gc-ghidra-bodies.json").read_text())}
    gentries = sorted(bodies)
    allranges = sorted((lo, hi, e) for e, rr in bodies.items()
                       for lo, hi in rr)
    starts = [r[0] for r in allranges]
    census_starts = sorted(int(a, 16) for a in led)

    def body_owner(addr):
        """Ghidra entry whose true body range holds addr
        (addr not that body's entry), else None."""
        i = bisect_right(starts, addr) - 1
        while i >= 0 and allranges[i][0] > addr - 0x40000:
            lo, hi, e = allranges[i]
            if lo <= addr <= hi:
                return e
            i -= 1
        return None

    def decode_range(lo, hi):
        out = {}
        for ins in md.disasm(IMG[lo - BASE:hi - BASE + 1], lo):
            out[ins.address] = ins
        return out

    def classify(row):
        entry = int(row["address"], 16)
        ranges = [tuple(r) for r in row["ranges"]]
        insns = {}
        for lo, hi in ranges:
            insns.update(decode_range(lo, hi))
        if entry not in insns:
            return {"class": "undecodable",
                    "detail": "entry does not decode as Thumb "
                              "from the body start"}
        in_body = set()
        for lo, hi in ranges:
            a = lo
            while a <= hi:
                in_body.add(a)
                a += 2
        # reachable walk confined to body addresses
        seen = set()
        exits = []       # (kind, target) leaving the body
        returns = 0
        work = 0         # non-branch instructions executed
        stack = [entry]
        fall_exits = []
        while stack:
            a = stack.pop()
            if a in seen or a not in insns:
                continue
            seen.add(a)
            ins = insns[a]
            m = ins.mnemonic
            nxt = a + ins.size
            is_bx_lr = (m == "bx" and ins.op_str.strip() == "lr")
            is_pop_pc = (m.split(".")[0] in ("pop", "ldm", "ldmia")
                         and "pc" in ins.op_str)
            if is_bx_lr or is_pop_pc:
                returns += 1
                continue
            if m in ("bl", "blx"):
                # a call: leaves and returns; not an exit
                if nxt in insns:
                    stack.append(nxt)
                continue
            if m in ("b", "b.w") and ins.cc == 15:
                tgt = ins.operands[0].imm if ins.operands else None
                if tgt is not None and tgt in insns:
                    stack.append(tgt)
                elif tgt is not None:
                    exits.append(("branch", tgt))
                continue
            if m in ("tbb", "tbh"):
                # switch dispatch: targets are case bodies
                # inside the dispatcher's body, outside ours
                exits.append(("switch", None))
                continue
            if m == "bx":
                exits.append(("indirect", None))
                continue
            if m.startswith("b") or m in ("cbz", "cbnz"):
                tgt = ins.operands[-1].imm if ins.operands else None
                if tgt is not None and tgt in insns:
                    stack.append(tgt)
                elif tgt is not None:
                    exits.append(("cond-branch", tgt))
                if nxt in insns:
                    stack.append(nxt)
                continue
            work += 1
            if nxt in insns:
                stack.append(nxt)
            elif nxt <= max(hi for _, hi in ranges) + 1:
                fall_exits.append(nxt)
        sig = {"n_insns": len(seen), "work_insns": work,
               "returns": returns,
               "exits": [(k, hx(t) if t is not None else None)
                         for k, t in exits],
               "fall_exits": [hx(x) for x in fall_exits],
               "thunk_flag": row["thunk"]}
        branch_exits = [t for k, t in exits if k == "branch"]
        if returns:
            cls = "whole"
        elif len(seen) == 1 and branch_exits:
            cls = "thunk"
        elif any(k == "switch" for k, _ in exits):
            cls = "case-body"
        else:
            interior = []
            for t in branch_exits + [x for x in fall_exits]:
                o = body_owner(t)
                if o is not None and o != entry and t != o:
                    interior.append((t, o))
            entry_exits = [t for t in branch_exits
                           if t in bodies]
            if interior:
                cls = "case-body"
                sig["interior_targets"] = [
                    (hx(t), hx(o)) for t, o in interior]
            elif branch_exits and all(
                    t in bodies for t in branch_exits):
                cls = "tail" if work else "thunk"
            elif branch_exits:
                cls = "tail"
            elif fall_exits:
                o = body_owner(fall_exits[0])
                cls = "case-body" if o is not None else "tail"
                if o is not None:
                    sig["fall_into"] = hx(o)
            else:
                cls = "whole" if returns else "undecodable"
                if cls == "undecodable":
                    sig["detail"] = ("no return, no exit "
                                     "branch decoded")
        sig["targets"] = [hx(t) for t in branch_exits]
        return {"class": cls, **sig}

    out = {}
    for row in popB:
        out[row["address"]] = classify(row)
    print("B classes:", Counter(v["class"] for v in out.values()))
    for bucket, pred in ((">=64", lambda s: s >= 64),
                         ("16-63", lambda s: 16 <= s < 64),
                         ("<16", lambda s: s < 16)):
        sub = {a: out[a] for a in
               (r["address"] for r in popB if pred(r["size"]))}
        print(f"  {bucket}:", Counter(v["class"] for v in sub.values()))

    # ---- extent adjudication for the probe pool -------------------
    def try_func(addr, size):
        try:
            fn = gen_band.Func(addr, size, md)
        except gen_band.Unsupported as e:
            return None, str(e)
        except Exception as e:
            return None, f"{type(e).__name__}: {e}"
        return max(a + i.size for a, i in fn.insns.items()), None

    def next_bound(a):
        cands = []
        i = bisect_right(census_starts, a)
        if i < len(census_starts):
            cands.append(census_starts[i])
        j = bisect_right(gentries, a)
        if j < len(gentries):
            cands.append(gentries[j])
        return min(cands) if cands else a + 0x10000

    pool = {}
    extent = {}
    for row in popB:
        a = int(row["address"], 16)
        cls = out[row["address"]]["class"]
        big = row["size"] >= 64
        mid_whole = 16 <= row["size"] < 64 and cls == "whole"
        if row["ge_prior_gc"] or not (big or mid_whole):
            continue
        span = row["ghidra_span"]
        end, err = try_func(a, span)
        kind = None
        if err is None and end <= a + span:
            kind, adj = "closes-in-ghidra-span", end - a
        else:
            bound = next_bound(a)
            if bound > a + span:
                end2, err2 = try_func(a, bound - a)
                if err2 is None and end2 <= bound:
                    kind, adj = "closes-widened", end2 - a
                else:
                    kind, adj = "undecodable", None
                    err = f"span: {err}; widened: {err2}"
            else:
                kind, adj = "undecodable", None
        extent[row["address"]] = {
            "kind": kind, "ghidra_span": span,
            "adjudicated_span": adj, "detail": err,
            "class": cls}
        if adj:
            pool[row["address"]] = {
                "address": row["address"], "symbol": row["symbol"],
                "size": adj, "leaf": False,
                "extent_class": "ge-b",
                "confidence": "n/a", "has_literal_pool": False,
                "ge_extent": kind, "ge_class": cls,
                "ge_ghidra_size": row["size"]}
    print("B probe pool:", len(pool),
          Counter(v["ge_extent"] for v in pool.values()))
    (CW / "ge-classify-b.json").write_text(json.dumps(
        {"classes": out, "extent": extent}, indent=1))
    out_pop = {"programme": "Task GE population B probe pool: "
                            ">=64 B Ghidra-only entries (minus "
                            "the 20 GC-adjudicated heads) plus "
                            "mid-size entries classified whole, "
                            "at reachable-set adjudicated spans",
               "rule": "ge_classify extent adjudication",
               "count": len(pool),
               "functions": sorted(pool.values(),
                                   key=lambda r: r["address"])}
    (CW / "population-ge-b-big.json").write_text(
        json.dumps(out_pop, indent=1))
    print("wrote ge-classify-b.json / population-ge-b-big.json")


if __name__ == "__main__":
    main()
