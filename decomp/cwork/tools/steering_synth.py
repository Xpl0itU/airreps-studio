#!/usr/bin/env python3
"""steering_synth — Task ED: coverage-steering synthesis.

The conversion programme's remaining asm population is dominated
by coverage-partial records: a candidate exists and passes every
case thrown at it, but the corpora reach only part of the
function's blocks. Closing each record used to mean hand-built
steering corpora (Tasks DQ/DR/DW/DY/DZ) — artisanal per-record
work, and the tranche yields show it (+39, +11, +6, +2, +1).
This tool automates the *search* half of that work: given a
record and its uncovered block list, it mines the branch
conditions guarding each uncovered block and synthesises
runner-ready steering cases aimed at it.

Method (CQ machinery, re-targeted): the condition miner is
Task CP/CQ's directed search from cp_recovery.py, imported and
reused, not reimplemented — ObjAI provenance analysis (tested
abstract values: argument scalars, object fields reached from
argument/global/callee roots, callee returns, stack fields),
per-edge satisfying-value solving over the derivation chains
(edge_options), channel-sharing constraint propagation, and
conflict-directed backjumping at combination time (assemble).
For each uncovered block the tool enumerates CFG paths from the
entry (cp.enum_paths: simple paths, then one-loop-unroll paths),
solves every conditional edge on a path *as a unit*, and
translates the assembled assignment into a directed-runner case
(the verify_dn/verify_dp case dict: entry registers, pokes,
callee return models, zero scratch). Execution feedback is used
only to select among solved combinations — a combination whose
run does not reach the target advances the odometer from the
diverging edge, exactly as in CP — never to search randomly:
every emitted case carries the condition chain it satisfies.

Per emitted case the output declares: the target block, the
condition chain (one entry per conditional edge on the chosen
path: block, condition kind/code, tested provenance, comparison
constant, wanted outcome, and the concrete assignments chosen),
and the hit set the confirming run on the ORIGINAL produced.
Cases are emitted only when that confirming run reaches the
target block. This tool makes no promotion claims; conversion
tranches consume its cases through the normal ladder.

Runner-ready form: the JSON output encodes pokes as
{hex-address: hex-bytes} and scratch as the token "zeros"
(the cases carry all seed bytes as pokes, applied after window
seeding by the runners). load_cases() converts an output file
back into the exact dicts verify_dn.directed_run /
verify_dp.directed_run_cap consume.

Known limitations (see also the per-target notes in the
output):
  * Tested values whose provenance ObjAI cannot channel —
    demand-page / peripheral reads (e.g. the A204 word whose
    seeded value depends on the harness page seed), values
    produced by unmodelled environment mutation, and
    two-source derivations outside edge_options' enumerated
    pool — yield "no satisfying assignment" notes, not cases.
  * Occurrence-keyed callee plans whose unspecified
    occurrences would need the identity (unsteered) return
    cannot be expressed in the directed case format (a spec
    list repeats its last entry); such combinations are
    reported inexpressible and skipped.
  * Loop-carried conditions beyond one unroll, and conditions
    on state written by callees (other than modelled returns),
    are outside the miner's path model.

Usage:
  steering_synth.py <addr-hex> --uncovered 0x..,0x.. [--span N]
                    [--lo 0x..] [--out out.json]
                    [--max-iter N] [--paths N] [--pathlen N]
                    [--cap N] [--seed-base N]
  steering_synth.py <addr-hex> --uncovered-from adjudication.json
Run with the decomp-tools venv python, cwd = decomp/.
"""
import argparse
import importlib.util
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))
sys.path.insert(0, str(DECOMP))

import cprobe  # noqa: E402
import gen_band  # noqa: E402
import cp_recovery as cp  # noqa: E402

sr = cp.sr


def _load(name, fn):
    spec = importlib.util.spec_from_file_location(name, HERE / fn)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


vdp = _load("verify_dp", "verify_dp.py")
ae2 = vdp.ae2
S = ae2.VMA_SCRATCH

CC_NAME = {0: "never", 1: "eq", 2: "ne", 3: "cs", 4: "cc",
           5: "mi", 6: "pl", 7: "vs", 8: "vc", 9: "hi",
           10: "ls", 11: "ge", 12: "lt", 13: "gt", 14: "le",
           15: "al"}


def hx(v):
    return f"0x{v:08x}"


# ------------------------------------------------------------ case form

def plan_to_call_model(plan, fn):
    """Translate a steer_recovery Plan into the directed
    runners' call_model dict {target: [spec, ...]} (the last
    spec repeats). Returns (call_model, inexpressible_targets):
    an occurrence-keyed plan whose unspecified occurrences
    would need the identity return cannot be expressed (a spec
    list has no identity entry), so those targets are reported
    and the combination is skipped by the caller."""
    cm = {}
    if plan.default is not None:
        for t in fn.ext_calls:
            cm[t] = [plan.default]
    for t, v in plan.by_target.items():
        cm[t] = [v]
    by_t = {}
    for (t, occ), v in plan.by_key.items():
        by_t.setdefault(t, {})[occ] = v
    inexpressible = []
    for t, occs in by_t.items():
        lst = []
        ok = True
        for i in range(max(occs) + 1):
            if i in occs:
                lst.append(occs[i])
            elif t in plan.by_target:
                lst.append(plan.by_target[t])
            elif plan.default is not None:
                lst.append(plan.default)
            else:
                ok = False
                break
        if ok:
            cm[t] = lst
        else:
            inexpressible.append(t)
    return cm, inexpressible


def case_to_json(case):
    return {
        "regs": case["regs"],
        "scratch_in": "zeros",
        "case": case["case"],
        "zero_ram": case["zero_ram"],
        "pokes": {hx(a): bytes(d).hex()
                  for a, d in (case["pokes"] or {}).items()},
        "call_model": (
            {hx(t) if isinstance(t, int) else t: list(v)
             for t, v in case["call_model"].items()}
            if case["call_model"] else None),
        "target_block": case["target_block"],
        "condition_chain": case["condition_chain"],
        "assignments": case["assignments"],
        "hit_blocks": case["hit_blocks"],
    }


def load_cases(path, addr_s=None):
    """Inverse of the JSON output: runner-ready case dicts
    (bytes restored) for verify_dn.directed_run /
    verify_dp.directed_run_cap."""
    data = json.loads(Path(path).read_text())
    if addr_s is not None:
        data = data[addr_s] if isinstance(data, dict) and \
            addr_s in data else data
    out = []
    for c in data["cases"]:
        cm = None
        if c["call_model"]:
            cm = {}
            for t, v in c["call_model"].items():
                key = int(t, 16) if t.startswith("0x") else t
                cm[key] = list(v)
        out.append({
            "regs": list(c["regs"]),
            "scratch_in": b"\x00" * 0x10000,
            "case": c["case"],
            "zero_ram": c["zero_ram"],
            "pokes": {int(a, 16): bytes.fromhex(d)
                      for a, d in c["pokes"].items()} or None,
            "call_model": cm,
        })
    return out


# ------------------------------------------------------------ conditions

def _av_text(av):
    return repr(av)


def describe_edge(edge):
    """The declared condition for one path edge: what is
    tested, under which condition code, against what, and
    which outcome the path needs."""
    info = edge["info"]
    kind = edge["kind"]
    d = {"block": hx(edge["block"]), "kind": kind,
         "taken": edge["taken"]}
    if kind in ("cbz", "cbnz"):
        d["tested"] = sorted(_av_text(a)
                             for a in (info.get("avs") or set()))
        d["condition"] = f"{kind} on the tested value"
    elif kind in ("bcond", "pred"):
        flag = info.get("oflag") or {}
        cc = info.get("cc")
        d["flag_kind"] = flag.get("kind")
        d["cc"] = cc
        d["cc_name"] = CC_NAME.get(cc)
        d["imm"] = flag.get("imm")
        d["tested"] = sorted(_av_text(a)
                             for a in (flag.get("avs") or set()))
        d["tested_second"] = sorted(
            _av_text(a) for a in (flag.get("avs2") or set()))
        if flag.get("kind") == "arith":
            d["arith_op"] = flag.get("op")
        d["condition"] = (
            f"{flag.get('kind')} {CC_NAME.get(cc)} "
            f"imm={flag.get('imm')}")
    return d


def _assignments_of(edges, chosen):
    """Concrete (channel, value) pairs the chosen options
    demand, per edge — the human-readable half of the chain."""
    out = []
    for e, oi in zip(edges, chosen):
        if e["kind"] == "other":
            continue
        opts = e["options"]
        if oi >= len(opts):
            continue
        for ch, v in opts[oi]:
            out.append({"edge_block": hx(e["block"]),
                        "channel": repr(ch), "value": v})
    return out


# ------------------------------------------------------------ synthesis

class Synthesizer:
    def __init__(self, addr, span, lo=None, cap=150000,
                 max_iter=24, paths=4, pathlen=18, seed_base=91000):
        self.addr = addr
        self.span = span
        self.lo = lo
        self.cap = cap
        self.max_iter = max_iter
        self.paths_n = paths
        self.pathlen = pathlen
        self.seed_base = seed_base
        self.img = cprobe.IMAGE.read_bytes()
        self.orig = self.img[addr - cprobe.FLASH_OF_RAW0:
                             addr - cprobe.FLASH_OF_RAW0 + span]
        from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, \
            CS_MODE_MCLASS
        md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
        md.detail = True
        self.fn = gen_band.Func(addr, span, md, lo=lo)
        self.objai = cp.ObjAI(self.fn, self.img)
        self.layout = cp.SeedLayout(self.objai) \
            if self.objai.access else None
        if self.layout is not None and \
                not self.layout.has_objects():
            self.layout = None
        if self.layout is not None:
            _ov, _pk, _pbt, _d = self.layout.emit(chain_len=2,
                                                  fill="zero")
            self.layout.head_values = {
                ("arg", r): v for r, v in _ov.items()}
            self.layout.head_values.update({
                ("call", t): v for t, v in _pbt.items()})
        _slo = lo if lo is not None else addr
        self.callees = frozenset(
            (i.operands[0].imm & ~1)
            for i in self.fn.insns.values()
            if i.mnemonic.replace(".w", "") in ("bl", "blx")
            and i.operands and i.operands[0].type == 2
            and not (_slo <= (i.operands[0].imm & ~1)
                     < addr + span))
        self.case_no = 0
        self.runs = 0
        self._sr_analysis = None

    @property
    def sr_analysis(self):
        """steer_recovery's tag provenance (Task CA machinery):
        a second, independent provenance view used by the
        fallback solver when ObjAI loses a tested value."""
        if self._sr_analysis is None:
            self._sr_analysis = sr.Analysis(self.fn, self.img)
        return self._sr_analysis

    # -- one confirming run on the original ------------------
    def _run_orig(self, case):
        hit = set()
        kw = {"regs": case["regs"],
              "scratch_in": b"\x00" * 0x10000,
              "case": case["case"], "zero_ram": False,
              "pokes": case["pokes"], "call_model":
              case["call_model"], "hit": hit, "cap": self.cap,
              "lo": self.lo, "callees": self.callees}
        regs = kw.pop("regs")
        state, _err, _calls = vdp.dn_run_cap(
            self.orig, self.addr, regs, **kw)
        self.runs += 1
        covered = set()
        for b, blk in self.fn.blocks.items():
            bend = blk[-1].address + blk[-1].size
            if any(b <= h < bend for h in hit):
                covered.add(b)
        return state is not None, covered

    def _make_case(self, ov, pokes, cm, target, chain,
                   assignments):
        regs = [S + 0x100 + 4 * k for k in range(13)]
        for r, v in ov.items():
            regs[r] = v
        self.case_no += 1
        return {"regs": regs,
                "case": self.seed_base + self.case_no,
                "zero_ram": False,
                "pokes": {a: bytes(d) for a, d in pokes} or None,
                "call_model": cm or None,
                "target_block": hx(target),
                "condition_chain": chain,
                "assignments": assignments,
                "hit_blocks": []}

    def _translate(self, assembled, target, edges, chosen):
        plan, ov, pokes = assembled
        cm, inexpressible = plan_to_call_model(plan, self.fn)
        if inexpressible:
            return None, inexpressible
        case = self._make_case(
            ov, pokes, cm, target,
            [describe_edge(e) for e in edges
             if e["kind"] != "other"],
            _assignments_of(edges, chosen))
        return case, []

    # -- valid-object seed cases (CP Phase S) -----------------
    def _seed_cases(self, target, notes):
        """The ObjAI seed graph materialised as cases: every
        argument/global/callee object the function touches is
        laid out in scratch with plausible field content
        (SeedLayout.emit, chain lengths 1-3, zero/seq fills)
        and callee-returned objects bound by plan. These are
        the cases Task CP's Phase S ran before its directed
        search; they reach blocks gated on object *shape*
        (pointer chains, field presence) that value solving
        alone does not assemble."""
        if self.layout is None:
            return None
        for chain_len in (2, 3, 1):
            for fill in ("zero", "seq"):
                ov, pokes, pbt, _desc = self.layout.emit(
                    chain_len=chain_len, fill=fill)
                plan = sr.Plan(by_target=pbt,
                               label=f"seed cl{chain_len} {fill}")
                cm, inexpressible = plan_to_call_model(plan,
                                                       self.fn)
                if inexpressible:
                    continue
                chain = [{"method": "valid-object-seed",
                          "chain_len": chain_len, "fill": fill}]
                assigns = [{"channel": f"('arg', {r})",
                            "value": v}
                           for r, v in sorted(ov.items())]
                assigns += [{"channel": f"('plan', {hx(t)})",
                             "value": v}
                            for t, v in sorted(pbt.items())]
                case = self._make_case(ov, pokes, cm, target,
                                       chain, assigns)
                completed, covered = self._run_orig(case)
                if completed and target in covered:
                    case["hit_blocks"] = [hx(b) for b in
                                           sorted(covered)]
                    notes.append(f"solved by valid-object seed "
                                 f"(cl{chain_len}/{fill})")
                    return case
        return None

    # -- fallback: CA tag-provenance proposals ----------------
    def _fallback_specs(self, target, notes):
        """When ObjAI provenance loses a tested value (the
        shape that defeated CQ's own solver on 0x08263328 —
        'provenance unk not steerable' in its adjudication),
        fall back to steer_recovery's directed_specs: tag
        provenance (arg / callee return / known-address memory)
        over a shortest path, with candidate values rotated
        through the branch's own compare constants. The
        proposals are still condition-derived — the candidate
        values come from value_candidates() over the path's
        flag immediates — and each is confirmed on the
        original before emission, like every other case."""
        specs, gating = sr.directed_specs(
            self.fn, self.sr_analysis, {target})
        notes.append("fallback (CA tag provenance): " +
                     gating.get(target, ""))
        for plan, ov, pokes, label in specs:
            cm, inexpressible = plan_to_call_model(plan, self.fn)
            if inexpressible:
                continue
            chain = [{"method": "ca-tag-provenance",
                      "label": label,
                      "gating": gating.get(target, "")}]
            assigns = [{"channel": f"('arg', {r})", "value": v}
                       for r, v in sorted(ov.items())]
            assigns += [{"channel": f"('poke', {hx(a)})",
                         "value": bytes(d).hex()}
                        for a, d in pokes]
            assigns += [{"channel": f"('plan', {hx(t)})",
                         "value": v}
                        for t, v in sorted(
                            plan.by_target.items())]
            case = self._make_case(ov, pokes, cm, target, chain,
                                   assigns)
            completed, covered = self._run_orig(case)
            if completed and target in covered:
                case["hit_blocks"] = [hx(b) for b in
                                       sorted(covered)]
                return case
        return None

    # -- per-target synthesis --------------------------------
    def synth_target(self, target):
        fn, objai = self.fn, self.objai
        notes = []
        paths = cp.enum_paths(fn, target, self.paths_n,
                              self.pathlen)
        if not paths:
            return [], ["no CFG path from entry"]
        for path in paths:
            for seed_ctx in (self.layout, None):
                got = self._attempt_path(path, seed_ctx, notes)
                if got is not None:
                    return [got], notes
        got = self._seed_cases(target, notes)
        if got is not None:
            return [got], notes
        got = self._fallback_specs(target, notes)
        if got is not None:
            return [got], notes
        return [], notes

    def _attempt_path(self, path, seed_ctx, notes):
        target = path[-1]
        edges = []
        for k in range(len(path) - 1):
            b, s = path[k], path[k + 1]
            info = self.objai.branch_info.get(b, {})
            kind = info.get("kind")
            if kind in ("cbz", "cbnz", "bcond"):
                edges.append({"block": b, "kind": kind,
                              "info": info,
                              "taken": s == info["target"]})
            else:
                edges.append({"block": b, "kind": "other",
                              "info": info, "taken": True})
            pred = self.objai.pred_info.get(b)
            if pred is not None:
                edges.append({"block": b, "kind": "pred",
                              "info": {"oflag": pred["oflag"],
                                       "cc": pred["cc"]},
                              "taken": True})
        for e in edges:
            if e["kind"] == "other":
                e["options"] = [[]]
        cond_edges = [e for e in edges if e["kind"] != "other"]
        if not cond_edges:
            notes.append(f"path {'/'.join(hx(b) for b in path)}: "
                         "unconditional (entry conditions only)")
            return None
        for e in cond_edges:
            opts, enotes = cp.edge_options(e, self.objai,
                                           self.layout)
            seen_o, ded = set(), []
            for opt in opts:
                k = repr(sorted((repr(c), v) for c, v in opt))
                if k not in seen_o:
                    seen_o.add(k)
                    ded.append(opt)
            e["options"] = ded
            e["notes"] = enotes
        if any(not e["options"] for e in cond_edges):
            bad = [e for e in cond_edges if not e["options"]]
            notes.append("; ".join(
                f"edge {hx(e['block'])}: " +
                ("; ".join(e["notes"]) or
                 "no satisfying assignment") for e in bad))
            return None
        stats = {"pruned": 0, "self_conflict": 0}
        if not cp.propagate(cond_edges, stats):
            notes.append("channel-sharing propagation emptied "
                         "an edge: no jointly consistent option "
                         "set on this path")
            return None
        chosen = [0] * len(edges)

        def advance(j):
            """Odometer advance from edge j backwards (CP's
            divergence step). False when exhausted."""
            while j >= 0:
                if edges[j]["kind"] == "other":
                    j -= 1
                    continue
                if chosen[j] + 1 < len(edges[j]["options"]):
                    chosen[j] += 1
                    return True
                chosen[j] = 0
                j -= 1
            return False

        for _it in range(self.max_iter):
            assembled, conflict = cp.assemble(edges, chosen,
                                              seed_ctx)
            if assembled is None:
                j = conflict[1] if conflict is not None \
                    else len(edges) - 1
                # conflict-directed backjumping: reset deeper
                # choices, advance at the later conflicting edge
                for k2 in range(j + 1, len(edges)):
                    chosen[k2] = 0
                if not advance(j):
                    notes.append("combination space exhausted "
                                 "on conflicts")
                    return None
                continue
            case, inexpressible = self._translate(
                assembled, target, edges, chosen)
            if case is None:
                notes.append(
                    "callee plan inexpressible in the directed "
                    "case format (occurrence-keyed identity "
                    "return needed for " +
                    ", ".join(hx(t) for t in inexpressible) + ")")
                if not advance(len(edges) - 1):
                    return None
                continue
            completed, covered = self._run_orig(case)
            if completed and target in covered:
                case["hit_blocks"] = [hx(b) for b in
                                      sorted(covered)]
                return case
            # divergence: longest path prefix traversed
            pref = 0
            for b in path:
                if b in covered:
                    pref += 1
                else:
                    break
            d = min(pref, len(edges) - 1) if edges else 0
            if not advance(d):
                notes.append("combination space exhausted; "
                             f"last divergence at {hx(path[d])}")
                return None
        notes.append(f"combination search hit the "
                     f"{self.max_iter}-iteration cap")
        return None

    # -- whole record -----------------------------------------
    def synthesize(self, uncovered, run_budget=None):
        targets = {}
        cases = []
        for u in sorted(uncovered):
            if run_budget is not None and self.runs >= run_budget:
                targets[hx(u)] = {
                    "status": "not-attempted",
                    "notes": [f"confirming-run budget "
                              f"({run_budget}) exhausted"],
                    "cases": []}
                continue
            got, notes = self.synth_target(u)
            targets[hx(u)] = {
                "status": "solved" if got else "unsolved",
                "notes": notes,
                "cases": [c["case"] for c in got]}
            cases.extend(case_to_json(c) for c in got)
        return {"address": hx(self.addr), "span": self.span,
                "lo": hx(self.lo) if self.lo is not None else None,
                "targets": targets, "cases": cases,
                "confirming_runs": self.runs}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("addr")
    ap.add_argument("--uncovered",
                    help="comma-separated block addresses")
    ap.add_argument("--uncovered-from",
                    help="adjudication JSON holding this "
                         "record's 'uncovered' list")
    ap.add_argument("--span", type=int, default=None)
    ap.add_argument("--lo", default=None)
    ap.add_argument("--out", default=None)
    ap.add_argument("--max-iter", type=int, default=24)
    ap.add_argument("--paths", type=int, default=4)
    ap.add_argument("--pathlen", type=int, default=18)
    ap.add_argument("--cap", type=int, default=150000)
    ap.add_argument("--seed-base", type=int, default=91000)
    args = ap.parse_args()
    addr_s = args.addr.lower()
    addr = int(addr_s, 16)
    if args.uncovered:
        uncovered = [int(x, 16)
                     for x in args.uncovered.split(",") if x]
    elif args.uncovered_from:
        data = json.loads(Path(args.uncovered_from).read_text())
        uncovered = [int(x, 16)
                     for x in data[addr_s]["uncovered"]]
    else:
        ap.error("--uncovered or --uncovered-from required")
    led = json.loads((DECOMP / "ledger.json").read_text())
    span = args.span if args.span is not None \
        else led[addr_s]["size"]
    lo = int(args.lo, 16) if args.lo else None
    synth = Synthesizer(addr, span, lo=lo, cap=args.cap,
                        max_iter=args.max_iter, paths=args.paths,
                        pathlen=args.pathlen,
                        seed_base=args.seed_base)
    out = synth.synthesize(uncovered)
    text = json.dumps(out, indent=1) + "\n"
    if args.out:
        Path(args.out).write_text(text)
    print(text)


if __name__ == "__main__":
    main()
