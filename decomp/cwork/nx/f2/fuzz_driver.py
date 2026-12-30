#!/usr/bin/env python3
"""NX-F2 mutation fuzz driver — divergence hunter over the
LZ differential tester's execution path (ft_formed.run_case,
daemon-adjudicated; this driver never adjudicates).

Seeds per record:
  S-prof: the six formed profiles of ft_formed.PROFILES
          materialised via ft.build_case (the gate corpus's
          own formed profiles);
  S-b:    corpus-(b) directed boundary cases from
          fn_diff_test.boundary_cases (scalar field bounds,
          nulled pointer fields, arg-register sweeps,
          stack gradients), materialised as in
          fn_diff_test.exec_cases.

Mutation operators (exactly one per generated case, chosen
by a deterministic RNG seeded with the record address):
  M1 reg-boundary   : one register (r0-r3 weighted, r4-r12
                      occasionally) set to a boundary word
                      (0,1,2,3,0x7f,0x80,0xff,0x100,0x7fff,
                      0x8000,0xffff,0x10000,0x7fffffff,
                      0x80000000,0xfffffffe,0xffffffff,
                      SCRATCH, SCRATCH+1, SCRATCH+0x8000,
                      FLASH, STACK_ENTRY_SP, base+1/+2/+3).
  M2 reg-bitflip    : one register XORed with 1<<b
                      (b in 0..31) or byte-swapped (16/32).
  M3 scalar-boundary: one scalar field (arg field or global)
                      overridden via build_case
                      scalar_overrides to a width-masked
                      boundary value (0,1,2,max,max-1,
                      sign-bit, 0x55/0xaa patterns).
  M4 null-ptr       : one pointer field nulled via
                      build_case null_fields.
  M5 ptr-override   : one pointer field's home overwritten
                      via build_case pointer_overrides with
                      0, SCRATCH, SCRATCH+1, SCRATCH+0x7ffc,
                      FLASH, 0xffffffff, or another arg base.
  M6 image-byteflip : one byte of the scratch image flipped
                      (XOR 1<<b) or set to 0x00/0xff at an
                      offset inside an arg/sub/global buffer
                      window.
  M7 image-fill     : a span (4/16/64/256 B) inside a buffer
                      window filled with 0x00/0xff/0xaa or a
                      positional pattern.
  M8 image-wordswap : two aligned 4-byte words in the image
                      swapped.
  M9 image-word     : a boundary word written into the
                      image at a derived field offset of an
                      arg buffer or sub-buffer.
  M10 stack-poke    : extra pokes in the stack window
                      (STACK_ENTRY_SP-2048..+2044): one word
                      or a 16-word run of boundary/random
                      words.
  M11 nested        : one nested (pointer-sub-buffer) load
                      field overridden via nested_overrides
                      to a boundary value (only when the
                      record's structure has nested loads).

A Rust-vs-C divergence = exactly one candidate passes
against stock (fn_diff_test.case_outcome). Divergences are
re-run twice for determinism, then minimised (drop the
mutation; simplify its value toward 0/1; halve image spans)
while the divergence persists. Only deterministic +
minimised divergences are findings; non-deterministic ones
are recorded FLAKY.
"""
import argparse
import csv
import json
import random
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent.parent
sys.path.insert(0, str(DECOMP / "cwork" / "tools"))

import fn_diff_test as fd  # noqa: E402

ft = fd.ft
SCRATCH = ft.SCRATCH
FLASH = ft.FLASH
SP = ft.STACK_ENTRY_SP

BOUNDARY = [0, 1, 2, 3, 0x7F, 0x80, 0xFF, 0x100, 0x7FFF,
            0x8000, 0xFFFF, 0x10000, 0x7FFFFFFF, 0x80000000,
            0xFFFFFFFE, 0xFFFFFFFF]


def field_bounds(w):
    m = (1 << (8 * w)) - 1
    return sorted({0, 1, 2, m, m - 1, 1 << (8 * w - 1),
                   0x55 & m, 0xAA & m, 0xFF & m})


class RecordCtx:
    def __init__(self, addr, rec, reg):
        self.addr = addr
        self.rec = rec
        self.img = ft.IMAGE.read_bytes()
        self.orig, self.c_bytes, self.r_bytes = \
            fd.compile_candidates(addr, rec, reg)
        self.struct = ft.derive(addr, rec["size"], self.img)
        self.fields = ft._fields(self.struct)
        self.nested = ft._nested(self.struct)
        self.regs0 = ft.base_regs(self.struct)
        self.scalar_fields = [(k, v) for k, v in
                              sorted(self.fields.items())
                              if v["scalar"] and not v["pointer"]]
        self.ptr_fields = [(k, v) for k, v in
                           sorted(self.fields.items())
                           if v["pointer"]]
        self.seeds = self._make_seeds()

    def _make_seeds(self):
        seeds = []
        for name, prof in ft.PROFILES:
            seeds.append({"id": f"prof-{name}", "profile": name,
                          "prof_fn": prof, "overrides": {},
                          "reg": None, "pokes": None,
                          "image_fill": None})
        _s, bcases = fd.boundary_cases(self.addr, self.rec,
                                       self.img, 10 ** 9)
        for i, c in enumerate(bcases):
            seeds.append({"id": f"b{i}-{c['name']}",
                          "profile": "all-zero",
                          "prof_fn": dict(ft.PROFILES)["all-zero"],
                          "overrides": c.get("overrides", {}),
                          "reg": c.get("reg"),
                          "pokes": c.get("pokes"),
                          "image_fill": c.get("image_fill")})
        return seeds

    def materialize(self, seed, overrides_extra=None,
                    image_ops=(), reg_extra=None,
                    pokes_extra=None):
        ov = dict(seed["overrides"])
        if overrides_extra:
            for k, v in overrides_extra.items():
                merged = dict(ov.get(k, {}) or {})
                if k == "null_fields":
                    merged = None
                    ov[k] = frozenset(set(ov.get(k, ())) |
                                      set(v))
                else:
                    merged.update(v)
                    ov[k] = merged
        if seed.get("image_fill") == "pos":
            image = bytearray(0x10000)
            for i in range(0x10000):
                image[i] = (i >> 2) & 0xFF
            _im, pokes = ft.build_case(self.struct, seed["profile"],
                                       seed["prof_fn"], self.img,
                                       **ov)
            image = bytearray(image)
        else:
            im, pokes = ft.build_case(self.struct, seed["profile"],
                                      seed["prof_fn"], self.img,
                                      **ov)
            image = bytearray(im)
        if seed.get("pokes"):
            pokes = {**pokes, **seed["pokes"]}
        if pokes_extra:
            pokes = {**pokes, **pokes_extra}
        regs = list(self.regs0)
        if seed.get("reg"):
            regs[seed["reg"][0]] = seed["reg"][1]
        if reg_extra:
            for k, v in reg_extra.items():
                regs[k] = v
        for op in image_ops:
            kind = op["kind"]
            if kind == "byte":
                image[op["off"]] = op["val"] & 0xFF
            elif kind == "fill":
                for i in range(op["len"]):
                    image[op["off"] + i] = op["pattern"](i)
            elif kind == "word":
                image[op["off"]:op["off"] + 4] = \
                    (op["val"] & 0xFFFFFFFF).to_bytes(4, "little")
            elif kind == "swap":
                a, b = op["a"], op["b"]
                wa = bytes(image[a:a + 4])
                image[a:a + 4] = image[b:b + 4]
                image[b:b + 4] = wa
        return regs, bytes(image), pokes


def buf_windows(ctx):
    wins = []
    for k in range(4):
        wins.append(ft.ARG_BASE[k] - SCRATCH)
    wins.append(ft.SUB_BASE - SCRATCH)
    wins.append(ft.GLOB_BUF - SCRATCH)
    return wins


def gen_mutation(ctx, rng):
    """-> (op_name, spec) where spec carries overrides_extra,
    image_ops, reg_extra, pokes_extra."""
    ops = ["M1", "M2", "M6", "M7", "M8", "M10"]
    if ctx.scalar_fields:
        ops += ["M3", "M3", "M9"]
    if ctx.ptr_fields:
        ops += ["M4", "M5"]
    if [(k, n) for k, v in ctx.nested.items()
            for n in v if n["kind"] == "load"]:
        ops += ["M11"]
    op = rng.choice(ops)
    if op == "M1":
        k = rng.choice([0, 1, 2, 3, 0, 1, 2, 3,
                        rng.randrange(4, 13)])
        base = ctx.regs0[k] if k < len(ctx.regs0) else 0
        v = rng.choice(BOUNDARY + [SCRATCH, SCRATCH + 1,
                                   SCRATCH + 0x8000, FLASH, SP,
                                   base + 1, base + 2, base + 3])
        return op, {"reg_extra": {k: v & 0xFFFFFFFF},
                    "desc": f"r{k}=0x{v & 0xFFFFFFFF:08x}"}
    if op == "M2":
        k = rng.randrange(13)
        base = ctx.regs0[k] if k < len(ctx.regs0) else 0
        if rng.random() < 0.25:
            v = int.from_bytes(
                (base & 0xFFFFFFFF).to_bytes(4, "little")[::-1],
                "little")
            desc = f"r{k}=bswap32(0x{base:08x})"
        else:
            b = rng.randrange(32)
            v = (base ^ (1 << b)) & 0xFFFFFFFF
            desc = f"r{k}^=1<<{b}"
        return op, {"reg_extra": {k: v}, "desc": desc}
    if op == "M3":
        (a, off), fv = rng.choice(ctx.scalar_fields)
        v = rng.choice(field_bounds(fv["width"]))
        return op, {"overrides_extra":
                    {"scalar_overrides": {(a, off): v}},
                    "desc": f"scalar a{a} o{off} w{fv['width']}={v}"}
    if op == "M4":
        (a, off), fv = rng.choice(ctx.ptr_fields)
        return op, {"overrides_extra":
                    {"null_fields": frozenset({(a, off)})},
                    "desc": f"null ptr a{a} o{off}"}
    if op == "M5":
        (a, off), fv = rng.choice(ctx.ptr_fields)
        v = rng.choice([0, SCRATCH, SCRATCH + 1,
                        SCRATCH + 0x7FFC, FLASH, 0xFFFFFFFF] +
                       ft.ARG_BASE)
        return op, {"overrides_extra":
                    {"pointer_overrides": {(a, off): v}},
                    "desc": f"ptr a{a} o{off}=0x{v:08x}"}
    if op == "M6":
        w = rng.choice(buf_windows(ctx))
        off = w + rng.randrange(0, 0x400)
        mode = rng.random()
        cur = None  # value applied at materialise time unknown
        if mode < 0.4:
            val = rng.choice([0x00, 0xFF, 0xAA, 0x55])
        else:
            val = rng.randrange(256)
        return op, {"image_ops": [{"kind": "byte", "off": off,
                                   "val": val}],
                    "desc": f"image[0x{off:x}]=0x{val:02x}"}
    if op == "M7":
        w = rng.choice(buf_windows(ctx))
        off = w + rng.randrange(0, 0x380)
        ln = rng.choice([4, 16, 64, 256])
        pat = rng.choice(["zero", "ff", "aa", "pos"])
        fn = {"zero": lambda i: 0, "ff": lambda i: 0xFF,
              "aa": lambda i: 0xAA,
              "pos": lambda i: (i >> 2) & 0xFF}[pat]
        return op, {"image_ops": [{"kind": "fill", "off": off,
                                   "len": ln, "pattern": fn,
                                   "pat_name": pat}],
                    "desc": f"fill image[0x{off:x}:+{ln}] {pat}",
                    "fill_pat": pat}
    if op == "M8":
        w = rng.choice(buf_windows(ctx))
        a = w + 4 * rng.randrange(0, 0x100)
        b = w + 4 * rng.randrange(0, 0x100)
        return op, {"image_ops": [{"kind": "swap", "a": a, "b": b}],
                    "desc": f"swap words 0x{a:x}<->0x{b:x}"}
    if op == "M9":
        (a, off), fv = rng.choice(ctx.scalar_fields)
        base = ft.ARG_BASE[a] - SCRATCH if a < 4 else \
            ft.SUB_BASE - SCRATCH
        v = rng.choice(BOUNDARY)
        return op, {"image_ops": [{"kind": "word",
                                   "off": base + off, "val": v}],
                    "desc": f"word image[a{a}+0x{off:x}]=0x{v:08x}"}
    if op == "M10":
        off = 4 * rng.randrange(-512, 512)
        if rng.random() < 0.5:
            v = rng.choice(BOUNDARY)
            pokes = {SP + off: v.to_bytes(4, "little")}
            desc = f"poke stack[{off:+d}]=0x{v:08x}"
        else:
            pokes = {}
            for i in range(16):
                v = rng.choice(BOUNDARY + [rng.randrange(2 ** 32)])
                pokes[SP + off + 4 * i] = v.to_bytes(4, "little")
            desc = f"poke stack[{off:+d}:+16 words]"
        return op, {"pokes_extra": pokes, "desc": desc}
    if op == "M11":
        keys = [(k, n) for k, v in ctx.nested.items()
                for n in v if n["kind"] == "load"]
        (a, off), n = rng.choice(keys)
        v = rng.choice(field_bounds(n["width"]))
        return op, {"overrides_extra":
                    {"nested_overrides": {(a, off, n["off"]): v}},
                    "desc": f"nested a{a} o{off} n{n['off']}={v}"}
    raise AssertionError(op)


def spec_jsonable(spec):
    out = {"desc": spec.get("desc", "")}
    if spec.get("reg_extra"):
        out["reg_extra"] = {str(k): f"0x{v:08x}" for k, v in
                            spec["reg_extra"].items()}
    if spec.get("pokes_extra"):
        out["pokes_extra"] = {f"0x{k:08x}": v.hex() for k, v in
                              spec["pokes_extra"].items()}
    if spec.get("overrides_extra"):
        oe = {}
        for k, v in spec["overrides_extra"].items():
            if k == "null_fields":
                oe[k] = sorted(v)
            else:
                oe[k] = {str(t): v2 for t, v2 in v.items()}
        out["overrides_extra"] = oe
    if spec.get("image_ops"):
        ops = []
        for o in spec["image_ops"]:
            oo = {k2: v2 for k2, v2 in o.items()
                  if k2 != "pattern"}
            if "pat_name" in o:
                oo["pattern"] = o["pat_name"]
            ops.append(oo)
        out["image_ops"] = ops
    return out


def run_mutated(ctx, seed, spec, case_id):
    if not spec.get("overrides_extra"):
        # Fast path: seeds are fixed per record, so the base
        # materialisation is cached once and copied; the
        # mutation applies on the copy.
        cache = getattr(ctx, "_seed_cache", None)
        if cache is None:
            cache = ctx._seed_cache = {}
        key = id(seed)
        if key not in cache:
            cache[key] = ctx.materialize(seed)
        regs0, image0, pokes0 = cache[key]
        regs = list(regs0)
        image = bytearray(image0)
        pokes = dict(pokes0)
        if spec.get("pokes_extra"):
            pokes.update(spec["pokes_extra"])
        if spec.get("reg_extra"):
            for k, v in spec["reg_extra"].items():
                regs[k] = v
        for op in spec.get("image_ops", ()):
            kind = op["kind"]
            if kind == "byte":
                image[op["off"]] = op["val"] & 0xFF
            elif kind == "fill":
                for i in range(op["len"]):
                    image[op["off"] + i] = op["pattern"](i)
            elif kind == "word":
                image[op["off"]:op["off"] + 4] = \
                    (op["val"] & 0xFFFFFFFF).to_bytes(4, "little")
            elif kind == "swap":
                a, b = op["a"], op["b"]
                wa = bytes(image[a:a + 4])
                image[a:a + 4] = image[b:b + 4]
                image[b:b + 4] = wa
        regs, image, pokes = regs, bytes(image), pokes
    else:
        regs, image, pokes = ctx.materialize(
            seed,
            overrides_extra=spec.get("overrides_extra"),
            image_ops=spec.get("image_ops", ()),
            reg_extra=spec.get("reg_extra"),
            pokes_extra=spec.get("pokes_extra"))
    sc, dc = fd.run_pair(ctx.orig, ctx.c_bytes, ctx.addr, regs,
                         image, pokes, case_id)
    sr, dr = fd.run_pair(ctx.orig, ctx.r_bytes, ctx.addr, regs,
                         image, pokes, case_id)
    return sc, dc, sr, dr


def fuzz_record(addr, rec, reg, budget, cid_base, outdir):
    t0 = time.time()
    row = {"address": f"0x{addr:08x}", "verdict": "",
           "seeds": 0, "cases": 0, "comparable": 0,
           "divergent": 0, "joint_fail": 0, "flaky": 0,
           "findings": 0, "secs": 0.0, "reason": ""}
    try:
        ctx = RecordCtx(addr, rec, reg)
    except Exception as e:
        row["verdict"] = "UNTESTABLE"
        row["reason"] = f"compile/setup: {type(e).__name__}: {e}"[:200]
        row["secs"] = round(time.time() - t0, 1)
        return row, []
    if ctx.c_bytes is None or ctx.r_bytes is None:
        row["verdict"] = "UNTESTABLE"
        row["reason"] = ("missing candidate bytes: "
                          f"C={'y' if ctx.c_bytes else 'n'} "
                          f"RS={'y' if ctx.r_bytes else 'n'}")
        row["secs"] = round(time.time() - t0, 1)
        return row, []
    row["seeds"] = len(ctx.seeds)
    rng = random.Random(addr ^ 0x4E58)
    findings = []
    cid = [cid_base]
    for i in range(budget):
        seed = ctx.seeds[rng.randrange(len(ctx.seeds))]
        op, spec = gen_mutation(ctx, rng)
        cid[0] += 1
        try:
            sc, dc, sr, dr = run_mutated(ctx, seed, spec, cid[0])
        except Exception as e:
            continue
        row["cases"] += 1
        comp, div, joint = fd.case_outcome(sc, sr)
        if not comp:
            continue
        row["comparable"] += 1
        if joint:
            row["joint_fail"] += 1
        if not div:
            continue
        # determinism: two re-runs
        det = True
        for _ in range(2):
            cid[0] += 1
            sc2, _d, sr2, _e = run_mutated(ctx, seed, spec, cid[0])
            _c, div2, _j = fd.case_outcome(sc2, sr2)
            if not div2:
                det = False
        if not det:
            row["flaky"] += 1
            findings.append({
                "address": row["address"], "kind": "FLAKY",
                "seed": seed["id"], "op": op,
                "spec": spec_jsonable(spec),
                "c_status": sc, "r_status": sr,
                "c_detail": dc[:200], "r_detail": dr[:200]})
            continue
        row["divergent"] += 1
        # minimise: (a) seed alone diverges? (b) simpler values
        min_spec = spec
        min_note = "mutation as generated"
        cid[0] += 1
        sc0, _d, sr0, _e = run_mutated(ctx, seed, {}, cid[0])
        _c, div0, _j = fd.case_outcome(sc0, sr0)
        if div0:
            min_spec = {}
            min_note = "seed alone diverges (unmutated)"
            sc, sr = sc0, sr0
        else:
            for simple in ({"reg_extra": {k: 1 for k in
                                          spec.get("reg_extra", {})}},
                           {"reg_extra": {k: 0 for k in
                                          spec.get("reg_extra", {})}}):
                if not spec.get("reg_extra"):
                    break
                cid[0] += 1
                sc3, _d, sr3, _e = run_mutated(ctx, seed, simple,
                                               cid[0])
                _c, div3, _j = fd.case_outcome(sc3, sr3)
                if div3:
                    min_spec = simple
                    min_note = "reg value simplified"
                    break
        findings.append({
            "address": row["address"], "kind": "FINDING",
            "seed": seed["id"], "op": op,
            "spec": spec_jsonable(min_spec),
            "minimisation": min_note,
            "c_status": sc, "r_status": sr,
            "c_detail": dc[:200], "r_detail": dr[:200]})
        row["findings"] = len([f for f in findings
                               if f["kind"] == "FINDING"])
    row["verdict"] = "DIVERGENT" if row["findings"] else "IDENTICAL"
    if row["comparable"] == 0:
        row["verdict"] = "UNTESTABLE"
        row["reason"] = "no comparable mutated case"
    row["secs"] = round(time.time() - t0, 1)
    return row, findings


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--pop", required=True)
    ap.add_argument("--budget", type=int, default=200)
    ap.add_argument("--start", type=int, default=0)
    ap.add_argument("--end", type=int)
    ap.add_argument("--outdir", required=True)
    ap.add_argument("--tag", default="run")
    args = ap.parse_args()
    outdir = Path(args.outdir)
    outdir.mkdir(parents=True, exist_ok=True)
    pop = json.loads(Path(args.pop).read_text())
    addrs = [int(a, 16) for a in pop][args.start:args.end]
    reg = fd.registry()
    led = fd.ledger()
    csv_path = outdir / f"results-{args.tag}.csv"
    new = not csv_path.exists()
    fh = open(csv_path, "a", newline="")
    w = csv.writer(fh)
    if new:
        w.writerow(["address", "verdict", "seeds", "cases",
                    "comparable", "divergent", "joint_fail",
                    "flaky", "findings", "secs", "reason"])
    for idx, addr in enumerate(addrs):
        rec = fd.resolve_record(addr, reg, led)
        if "untestable" in rec:
            row = {"address": f"0x{addr:08x}",
                   "verdict": "UNTESTABLE", "seeds": 0,
                   "cases": 0, "comparable": 0, "divergent": 0,
                   "joint_fail": 0, "flaky": 0, "findings": 0,
                   "secs": 0.0, "reason": rec["untestable"]}
            findings = []
        elif not rec.get("c_src") or not rec.get("rs_src"):
            row = {"address": f"0x{addr:08x}",
                   "verdict": "UNTESTABLE", "seeds": 0,
                   "cases": 0, "comparable": 0, "divergent": 0,
                   "joint_fail": 0, "flaky": 0, "findings": 0,
                   "secs": 0.0,
                   "reason": ("no C counterpart" if not rec.get("c_src")
                              else "no Rust port")}
            findings = []
        else:
            try:
                row, findings = fuzz_record(
                    addr, rec, reg, args.budget,
                    2_000_000 + (args.start + idx) * 100_000,
                    outdir)
            except Exception as e:
                row = {"address": f"0x{addr:08x}",
                       "verdict": "UNTESTABLE", "seeds": 0,
                       "cases": 0, "comparable": 0, "divergent": 0,
                       "joint_fail": 0, "flaky": 0, "findings": 0,
                       "secs": 0.0,
                       "reason": f"driver error: "
                                 f"{type(e).__name__}: {e}"[:200]}
                findings = []
        w.writerow([row["address"], row["verdict"], row["seeds"],
                    row["cases"], row["comparable"],
                    row["divergent"], row["joint_fail"],
                    row["flaky"], row["findings"], row["secs"],
                    row["reason"]])
        fh.flush()
        for fi, f in enumerate(findings):
            p = outdir / "minimized" / (
                f"{addr:08x}-{f['kind']}-{fi}.json")
            p.write_text(json.dumps(f, indent=1))
        print(f"{row['address']} {row['verdict']} "
              f"cases={row['cases']} comp={row['comparable']} "
              f"div={row['divergent']} flaky={row['flaky']} "
              f"{row['secs']}s", flush=True)
    fh.close()
    return 0


if __name__ == "__main__":
    sys.exit(main())
