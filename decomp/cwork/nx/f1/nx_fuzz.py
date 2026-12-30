#!/usr/bin/env python3
"""nx_fuzz — adversarial differential mutation fuzzing (Task NX-F1).

TEST ONLY. Builds on fn_diff_test's execution path: seeds are the
record's corpus-(b) boundary pack (ft_formed-derived: scalar field
boundary values, nulled pointer fields, argument register sweeps,
stack-window gradients — the same formed profile the gate corpus
(a) adjudicates), mutated in the formed profile's legal space
(bit flips, byte swaps, length extremes, pointer-field
nulling/variation, scalar boundary values). Every case runs
candidate-vs-stock per leg through ft_formed.run_case, which
adjudicates in the ae2run daemon — this driver never adjudicates
in Python. A Rust-vs-C divergence = exactly one candidate passes
against stock (fn_diff_test.case_outcome). Joint fails (both
candidates fail against stock) are counted separately.

A divergence counts as a FINDING only after a determinism
re-run and minimisation (dropping mutated fields toward the
seed while the divergence persists). Divergences that do not
survive the re-run are FLAKY.

Usage:
  nx_fuzz.py --pop placed|pool --budget N [--limit K] [--offset K]
Appends one CSV row per record to results.csv (resumable: records
already present are skipped) and writes minimised-case JSONs to
findings/. Run with AE2RUN_BIN pinned to the NX v2 daemon and
AE2RUN_HOST_OFF=1.
"""
import argparse
import csv
import json
import random
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
TOOLS = HERE.parent.parent / "tools"
sys.path.insert(0, str(TOOLS))

import fn_diff_test as fdt  # noqa: E402

ft = fdt.ft
OUT = HERE
CSV_PATH = OUT / "results.csv"
FIND = OUT / "findings"
HANDOVER = {"0x082954dc", "0x08295d64", "0x0827cbd8"}
BOUNDARY = [0, 1, 2, 3, 0x7F, 0x80, 0xFF, 0x100, 0x7FFF, 0x8000,
            0xFFFF, 0x10000, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF,
            0xFFFFFFFE, 0x14, 0x15, 0x20]


def populations():
    led = fdt.ledger()
    placed = [x.strip() for x in
              (fdt.DECOMP / "cwork" / "ns" / "placed-addrs.txt")
              .read_text().split() if x.strip()]
    pool_all = [a for a, r in sorted(led.items())
                if str((r.get("c_conversion") or {})
                       .get("source", "")).endswith(".rs")]
    ps = set(placed)
    non = [a for a in pool_all
           if a not in ps and a not in HANDOVER]
    return placed, non[:170]


def mutate(seed, rng, scalar_fields, pointer_fields):
    """One mutated case from a seed case (fn_diff boundary shape)."""
    case = {"name": seed["name"] + "+mut",
            "overrides": dict(seed.get("overrides", {}))}
    if seed.get("reg"):
        case["reg"] = seed["reg"]
    if seed.get("pokes"):
        case["pokes"] = dict(seed["pokes"])
    if seed.get("image_fill"):
        case["image_fill"] = seed["image_fill"]
    ov = dict(case["overrides"].get("scalar_overrides", {}))
    nf = set(case["overrides"].get("null_fields", frozenset()))
    nmut = rng.randint(1, 3)
    for _ in range(nmut):
        kind = rng.randrange(6)
        if kind == 0 and scalar_fields:
            # scalar field: boundary / bitflip / random / byte swap
            key = rng.choice(scalar_fields)
            base = ov.get(key, rng.choice(BOUNDARY))
            op = rng.randrange(4)
            if op == 0:
                v = rng.choice(BOUNDARY)
            elif op == 1:
                v = base ^ (1 << rng.randrange(32))
            elif op == 2:
                v = rng.getrandbits(32)
            else:
                v = int.from_bytes(base.to_bytes(4, "little")[::-1],
                                   "little")
            ov[key] = v & 0xFFFFFFFF
        elif kind == 1:
            # argument register sweep mutation
            k = rng.randrange(4)
            op = rng.randrange(3)
            if op == 0:
                v = rng.choice(BOUNDARY)
            elif op == 1 and case.get("reg"):
                v = case["reg"][1] ^ (1 << rng.randrange(32))
            else:
                v = rng.getrandbits(32)
            case["reg"] = (k, v & 0xFFFFFFFF)
        elif kind == 2 and pointer_fields:
            # pointer-field nulling / un-nulling
            key = rng.choice(pointer_fields)
            if key in nf:
                nf.discard(key)
            else:
                nf.add(key)
        elif kind == 3 and case.get("pokes"):
            # poke mutation: flip bytes in a few entries, or
            # truncate the poke range (length extremes)
            pokes = dict(case["pokes"])
            if rng.random() < 0.5 and len(pokes) > 8:
                items = sorted(pokes.items())
                pokes = dict(items[:len(items) // 2]) \
                    if rng.random() < 0.5 else dict(items[len(items) // 2:])
            else:
                for a in rng.sample(sorted(pokes),
                                    min(4, len(pokes))):
                    b = bytearray(pokes[a])
                    for i in range(len(b)):
                        if rng.random() < 0.3:
                            b[i] ^= 1 << rng.randrange(8)
                    pokes[a] = bytes(b)
            case["pokes"] = pokes
        elif kind == 4:
            case["image_fill"] = "pos" \
                if case.get("image_fill") != "pos" else "zero"
            if case["image_fill"] == "zero":
                case.pop("image_fill", None)
        elif kind == 5 and scalar_fields:
            # length-extreme: set two scalar fields at once
            for key in rng.sample(scalar_fields,
                                  min(2, len(scalar_fields))):
                ov[key] = rng.choice([0, 0xFFFFFFFF, 0x10000,
                                      0x7FFFFFFF])
    if ov:
        case["overrides"]["scalar_overrides"] = ov
    if nf:
        case["overrides"]["null_fields"] = frozenset(nf)
    return case


def case_spec(case):
    ov = case.get("overrides", {})
    return {
        "name": case["name"],
        "scalar_overrides": {f"{a},{o}": v for (a, o), v in
                             ov.get("scalar_overrides", {}).items()},
        "null_fields": sorted(f"{a},{o}" for (a, o) in
                              ov.get("null_fields", frozenset())),
        "reg": list(case["reg"]) if case.get("reg") else None,
        "n_pokes": len(case.get("pokes", {})),
        "pokes_sha": None,
        "image_fill": case.get("image_fill"),
    }


class Runner:
    def __init__(self, addr, orig, c_bytes, r_bytes, struct, img):
        self.addr = addr
        self.orig = orig
        self.c = c_bytes
        self.r = r_bytes
        self.struct = struct
        self.img = img
        self.prof0 = dict(ft.PROFILES)["all-zero"]
        self.regs0 = ft.base_regs(struct)
        self.cid = [fdt.CASE0 + 900000]

    def build(self, case):
        if case.get("image_fill") == "pos":
            image = bytes(bytearray((i >> 2) & 0xFF
                                    for i in range(0x10000)))
            _im, pokes = ft.build_case(self.struct, "all-zero",
                                       self.prof0, self.img,
                                       **case["overrides"])
        else:
            image, pokes = ft.build_case(self.struct, "all-zero",
                                         self.prof0, self.img,
                                         **case["overrides"])
        if case.get("pokes"):
            pokes = {**pokes, **case["pokes"]}
        regs = list(self.regs0)
        if case.get("reg"):
            regs[case["reg"][0]] = case["reg"][1]
        return regs, image, pokes

    def run_one(self, case):
        regs, image, pokes = self.build(case)
        self.cid[0] += 1
        # Same case id on both legs (daemon seeds RAM fills
        # from the case id — fn_diff_test §6 lesson).
        sc, dc = fdt.run_pair(self.orig, self.c, self.addr, regs,
                              image, pokes, self.cid[0])
        sr, dr = fdt.run_pair(self.orig, self.r, self.addr, regs,
                              image, pokes, self.cid[0])
        return sc, dc, sr, dr

    def is_div(self, case):
        sc, dc, sr, dr = self.run_one(case)
        comp, div, joint = fdt.case_outcome(sc, sr)
        return comp, div, joint, sc, dc, sr, dr

    def minimise(self, case):
        cur = {"name": case["name"],
               "overrides": dict(case.get("overrides", {}))}
        if case.get("reg"):
            cur["reg"] = case["reg"]
        if case.get("pokes"):
            cur["pokes"] = dict(case["pokes"])
        if case.get("image_fill"):
            cur["image_fill"] = case["image_fill"]
        tries = 0
        changed = True
        while changed and tries < 24:
            changed = False
            tries += 1
            variants = []
            ov = cur.get("overrides", {})
            if ov.get("scalar_overrides"):
                o2 = dict(ov)
                o2.pop("scalar_overrides")
                variants.append({**cur, "overrides": o2})
                # drop one scalar override at a time
                so = ov["scalar_overrides"]
                if len(so) > 1:
                    for k in sorted(so):
                        o3 = dict(ov)
                        o3["scalar_overrides"] = {
                            kk: vv for kk, vv in so.items()
                            if kk != k}
                        variants.append({**cur, "overrides": o3})
            if ov.get("null_fields"):
                o2 = dict(ov)
                o2.pop("null_fields")
                variants.append({**cur, "overrides": o2})
            if cur.get("reg") and cur["reg"][1] not in (0, 1):
                variants.append({**cur, "reg": (cur["reg"][0], 1)})
                variants.append({**cur, "reg": (cur["reg"][0], 0)})
            if cur.get("pokes") and len(cur["pokes"]) > 8:
                items = sorted(cur["pokes"].items())
                variants.append(
                    {**cur, "pokes": dict(items[:len(items) // 2])})
                variants.append(
                    {**cur, "pokes": dict(items[len(items) // 2:])})
            if cur.get("image_fill"):
                v = dict(cur)
                v.pop("image_fill")
                variants.append(v)
            for v in variants:
                _c, div, _j, *_ = self.is_div(v)
                if div:
                    cur = v
                    changed = True
                    break
        return cur


def fuzz_record(addr, pop, budget, reg, led):
    t0 = time.time()
    row = {"record": f"0x{addr:08x}", "population": pop,
           "seeds": 0, "cases_run": 0, "comparable": 0,
           "divergences": 0, "joint_fail": 0, "flaky": 0,
           "findings_ref": "", "untestable_reason": ""}
    rec = fdt.resolve_record(addr, reg, led)
    if "untestable" in rec:
        row["untestable_reason"] = rec["untestable"]
        return row, []
    if not rec.get("c_src"):
        row["untestable_reason"] = "no C counterpart in tree/history"
        return row, []
    if not rec.get("rs_src"):
        row["untestable_reason"] = "no Rust port"
        return row, []
    img = ft.IMAGE.read_bytes()
    try:
        orig, c_bytes, r_bytes = fdt.compile_candidates(addr, rec, reg)
    except Exception as e:
        row["untestable_reason"] = f"compile error: {type(e).__name__}: {e}"[:200]
        return row, []
    if c_bytes is None or r_bytes is None:
        row["untestable_reason"] = ("compile refusal: "
                                    f"C={'ok' if c_bytes else 'None'} "
                                    f"RS={'ok' if r_bytes else 'None'}")
        return row, []
    struct = ft.derive(addr, rec["size"], img)
    fields = ft._fields(struct)
    scalar_fields = sorted(k for k, v in fields.items()
                           if v["scalar"] and not v["pointer"])
    pointer_fields = sorted(k for k, v in fields.items()
                            if v["pointer"])
    _s, seeds = fdt.boundary_cases(addr, rec, img, 100000)
    row["seeds"] = len(seeds)
    if not seeds:
        row["untestable_reason"] = "no boundary seeds derivable"
        return row, []
    rng = random.Random(addr ^ 0x4E58)
    runner = Runner(addr, orig, c_bytes, r_bytes, struct, img)
    cases = []
    for i in range(budget):
        if i < len(seeds):
            cases.append(seeds[i])  # unmutated seed first pass
        else:
            cases.append(mutate(seeds[i % len(seeds)], rng,
                                scalar_fields, pointer_fields))
    findings = []
    for case in cases:
        comp, div, joint, sc, dc, sr, dr = runner.is_div(case)
        row["cases_run"] += 1
        if comp:
            row["comparable"] += 1
        if joint:
            row["joint_fail"] += 1
        if div:
            # determinism re-run before it counts
            _c2, div2, _j2, *_ = runner.is_div(case)
            if not div2:
                row["flaky"] += 1
                continue
            row["divergences"] += 1
            if len(findings) < 6:
                mini = runner.minimise(case)
                _c3, div3, _j3, sc3, dc3, sr3, dr3 = runner.is_div(mini)
                spec = case_spec(mini)
                spec.update({
                    "seed": case["name"],
                    "deterministic": bool(div3),
                    "stock_result": "stock is the reference leg of "
                                    "run_case pair adjudication",
                    "c_status": sc3, "r_status": sr3,
                    "c_detail": dc3[:200], "r_detail": dr3[:200]})
                findings.append(spec)
    if findings:
        FIND.mkdir(parents=True, exist_ok=True)
        p = FIND / f"{addr:08x}.json"
        p.write_text(json.dumps(findings, indent=1) + "\n")
        row["findings_ref"] = f"findings/{addr:08x}.json"
    if row["comparable"] == 0 and not row["untestable_reason"]:
        row["untestable_reason"] = "no comparable mutated case"
    row["secs"] = round(time.time() - t0, 1)
    return row, findings


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--pop", required=True,
                    choices=["placed", "pool"])
    ap.add_argument("--budget", type=int, required=True)
    ap.add_argument("--offset", type=int, default=0)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--csv", default=str(CSV_PATH))
    args = ap.parse_args()
    globals()["CSV_PATH"] = Path(args.csv)
    placed, pool = populations()
    addrs = placed if args.pop == "placed" else pool
    addrs = addrs[args.offset:]
    if args.limit:
        addrs = addrs[:args.limit]
    done = set()
    if CSV_PATH.exists():
        for r in csv.DictReader(CSV_PATH.open()):
            done.add((r["record"], r["population"]))
    new_file = not CSV_PATH.exists()
    fh = CSV_PATH.open("a", newline="")
    w = csv.writer(fh)
    if new_file:
        w.writerow(["record", "population", "seeds", "cases_run",
                    "comparable", "divergences", "joint_fail",
                    "flaky", "findings_ref", "untestable_reason",
                    "secs"])
        fh.flush()
    reg = fdt.registry()
    led = fdt.ledger()
    for a in addrs:
        addr = int(a, 16)
        if (f"0x{addr:08x}", args.pop) in done:
            continue
        row, _f = fuzz_record(addr, args.pop, args.budget, reg, led)
        w.writerow([row[k] for k in
                    ["record", "population", "seeds", "cases_run",
                     "comparable", "divergences", "joint_fail",
                     "flaky", "findings_ref", "untestable_reason",
                     "secs"]])
        fh.flush()
        print(f"{row['record']} {args.pop} cases={row['cases_run']} "
              f"comp={row['comparable']} div={row['divergences']} "
              f"joint={row['joint_fail']} flaky={row['flaky']} "
              f"{row['untestable_reason']} {row.get('secs', '')}s",
              flush=True)
    fh.close()
    return 0


if __name__ == "__main__":
    sys.exit(main())
