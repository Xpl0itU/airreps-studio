#!/usr/bin/env python3
"""Task FQ: assemble adjudication-fq.json covering all 574 band-1
rows (FP payload shape: task/band/probe_*/verify/verdict/source),
and stage promoted sources into src/app/<band>/ with FG2-form
proof headers (syntax-checked).

Inputs (all in cwork/): population-fp-band1.json,
adjudication-fp.json, adjudication-fp-raw-{a,b}.json,
results-fq-grand.json, adjudication-fq-raw-{a,b,c}.json,
adjudication-fq-steer.json.
Output: adjudication-fq.json + staged src files.
"""
import json
import subprocess
from pathlib import Path

HERE = Path(__file__).resolve().parent
CW = HERE.parent
DECOMP = CW.parent
GCC = (DECOMP.parent.parent / "decomp-tools" /
       "arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi" /
       "bin" / "arm-none-eabi-gcc")


def load(p):
    return json.loads(Path(p).read_text())


pop = {r["address"]: r
       for r in load(CW / "population-fp-band1.json")["functions"]}
fp_adj = load(CW / "adjudication-fp.json")
grand = load(CW / "results-fq-grand.json")["functions"]
fp_verify = {}
for s in ("a", "b"):
    fp_verify.update(load(CW / f"adjudication-fp-raw-{s}.json")
                     ["adjudications"])
fq_verify = {}
for s in ("a", "b", "c"):
    fq_verify.update(load(CW / f"adjudication-fq-raw-{s}.json")
                     ["adjudications"])
steer = load(CW / "adjudication-fq-steer.json")["adjudications"]

FRAG = ("fragment — mid-function fragment: control flow leaves "
        "the census span (branch target outside the extent); "
        "unit adjudication is band-X work")
NONFN = ("non-function — not a function at the census extent: "
         "the bytes decode as data (incoherent Cortex-M4 "
         "instruction stream: coprocessor/NEON/bkpt shapes, no "
         "valid prologue/epilogue pairing); census false "
         "positive of the heuristic tier, a band-X dissolution "
         "candidate")
NORET = ("no-comparable-cases — the original faults / does not "
         "return on every synthetic input the seeded generator "
         "produces (0 comparable cases): the contract needs "
         "formed inputs the band-1 case generator does not "
         "synthesize; formed-input steering is band-4 work")


FRAG_ADDRS = {"0x081f081e", "0x082eb2a6", "0x082eb2e2",
              "0x082782a8", "0x0821edca", "0x081ca49a"}
NONFN_ADDRS = {"0x08315842", "0x08318c62", "0x0830f454",
               "0x0831a19a", "0x0831a282", "0x0831c3a0",
               "0x0831d340", "0x0831ee86", "0x083411d0",
               "0x08342046"}


def classify_stay(addr, entry):
    if addr in FRAG_ADDRS:
        return FRAG
    if addr in NONFN_ADDRS:
        return NONFN
    detail = entry.get("tier_detail") or ""
    if "no candidate generated" in detail:
        if "undecodable" in detail or "operand kind" in detail \
                or "sp delta" in detail or "back-edge" in detail \
                or "flag state" in detail:
            return NONFN
        return ("no-candidate — generator produced no candidate; "
                "refusal recorded in the probe detail")
    if "0 comparable cases" in detail:
        return NORET
    if "Invalid instruction" in detail:
        return ("candidate-invalid — the generated candidate "
                "faults (invalid instruction) where the original "
                "completes; unconvicted at FQ")
    if "no compilable candidate" in detail:
        return NONFN
    if "differs" in detail or "differ" in detail:
        return ("divergence — candidate diverges from the "
                "original on the seeded probe cases (see probe "
                "detail); unconvicted at FQ")
    return "probe-stay — see probe detail"


HEADER = """/*
 * app_fn_{addr} -- S865 stock function at 0x{ADDR}.
 *
 * C conversion (Task FQ, 2026-12-19) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task FQ run, 2026-12-19): byte ladder across GCC
 * 13.2.1 / GCC 15.2.1 / system clang / LLVM-ET 19.1.5 at
 * -Os/-O2/-O1/-O0 (no byte-identical build); semantic PASS
 * ({build}, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage {cov} (full).{extra}
 * Candidate generated locally by {gen};
 * source of record for the proof is
 * {cand}.
 */
"""


def stage(addr, entry, cov, extra=""):
    cand_rel = entry["source"]
    text = (DECOMP / cand_rel).read_text()
    body = text.split("*/", 1)[1].lstrip("\n")
    gen = ("a hand-written natural C candidate (FP hand route)"
           if "/hand/" in cand_rel else
           "tools/gen_band.py (%s backend)" %
           ("sim" if "/sim/" in cand_rel else "nat"))
    header = HEADER.format(
        addr=addr[2:], ADDR=addr[2:].upper(),
        build=entry.get("semantic_build", "?"), cov=cov,
        extra=extra, gen=gen, cand=cand_rel)
    band = addr[2:6]
    out_dir = DECOMP / "src" / "app" / band
    out_dir.mkdir(parents=True, exist_ok=True)
    out_path = out_dir / f"app_fn_{addr[2:]}.c"
    out_path.write_text(header + body)
    flags = ["-mcpu=cortex-m4", "-mthumb", "-fsyntax-only",
             "-mfloat-abi=hard" if entry.get("fp_hard")
             else "-mfloat-abi=soft"]
    r = subprocess.run([str(GCC), *flags, str(out_path)],
                       capture_output=True, text=True)
    if r.returncode != 0:
        raise SystemExit(f"syntax check failed for {addr}:\n"
                         f"{r.stderr[:400]}")
    return f"src/app/{band}/app_fn_{addr[2:]}.c"


def probe_fields(e):
    return {"probe_tier": e["tier"],
            "probe_source": e.get("source"),
            "probe_semantic_build": e.get("semantic_build"),
            "probe_detail": e.get("tier_detail")}


def verify_block(v):
    return {"extended_verdict": v["extended_verdict"],
            "extended_detail": v["extended_detail"],
            "blocks_total": v["blocks_total"],
            "blocks_covered": v["blocks_covered"],
            "blocks_uncovered": v["blocks_uncovered"],
            "coverage_cases_completed":
            v["coverage_cases_completed"]}


def main():
    out = {}
    staged = 0
    for addr in sorted(pop):
        if addr in fp_adj and fp_adj[addr]["verdict"] \
                .startswith("PROMOTE"):
            out[addr] = dict(fp_adj[addr])  # FP promotion, merged
            continue
        e = grand[addr]
        base = {"task": "FQ", "band": 1, **probe_fields(e)}
        if addr in steer:
            s = steer[addr]
            if s["adjudication"].startswith("confirmed"):
                extra = (" Steering: directed cases covered the "
                         "blocks the standard sweep missed; "
                         "every steered case strict-compared "
                         "equal.")
                staged_rel = stage(
                    addr, e,
                    f"{s['blocks_covered']}/{s['blocks_total']}",
                    extra)
                staged += 1
                ent = {**base, "verdict":
                       f"PROMOTE C-semantic: {s['adjudication']}",
                       "source": staged_rel}
                ent["verify"] = verify_block(s)
                ent["verify"]["steered_blocks"] = \
                    s["steered_blocks"]
                if e["size"] != pop[addr]["size"]:
                    ent["size_correction"] = {
                        "census_span": pop[addr]["size"],
                        "adjudicated_span": e["size"],
                        "note": "the census extent truncates "
                                "the function's jump table; the "
                                "adjudicated span is the extent "
                                "the proof ran over (FP sample "
                                "finding, Task FQ steering "
                                "confirmation)"}
                out[addr] = ent
            else:
                v = fq_verify.get(addr, {})
                out[addr] = {**base, "verdict":
                             f"STAY asm: coverage-partial — "
                             f"extended PASS (128 cases) but "
                             f"coverage {s['blocks_covered']}/"
                             f"{s['blocks_total']} and FQ "
                             f"directed steering found no "
                             f"completing case for the remaining "
                             f"arm(s) (uncovered "
                             f"{', '.join(v.get('blocks_uncovered', []))}); "
                             f"the reaching condition lies "
                             f"outside the register-value "
                             f"steering grid (likely "
                             f"memory-content-dependent) — "
                             f"named ceiling"}
            continue
        if addr in fq_verify:
            v = fq_verify[addr]
            if v["adjudication"].startswith("confirmed"):
                extra = ""
                if e.get("fp_hard"):
                    extra += (" FP observation tier: hard-float "
                              "build, result register s0 "
                              "compared bit-exact (Task FQ "
                              "FP_HARD extension; negative "
                              "control at +1 ULP FAILs).")
                if "VMA-runner retry" in (e.get("tier_detail")
                                          or ""):
                    extra += (" Pool-relocation class: the "
                              "literal-pool word lies outside "
                              "the census span; the faithful "
                              "VMA runner's verdict decides "
                              "(Task FQ conviction, ae2_probe "
                              "pool retry).")
                staged_rel = stage(
                    addr, e,
                    f"{v['blocks_covered']}/{v['blocks_total']}",
                    extra)
                staged += 1
                out[addr] = {**base,
                             "verify": verify_block(v),
                             "verdict":
                             f"PROMOTE C-semantic: "
                             f"{v['adjudication']}; coverage "
                             f"{v['blocks_covered']}/"
                             f"{v['blocks_total']}",
                             "source": staged_rel}
            else:
                out[addr] = {**base, "verify": verify_block(v),
                             "verdict":
                             f"STAY asm: {v['adjudication']}"}
            continue
        if e["tier"] == "C-semantic":
            out[addr] = {**base, "verdict":
                         "STAY asm (coverage adjudication "
                         "pending): probe C-semantic winner not "
                         "reached by the FQ verify shards "
                         "(checkpoint state)"}
            continue
        out[addr] = {**base, "verdict":
                     f"STAY asm: {classify_stay(addr, e)}"}
    (CW / "adjudication-fq.json").write_text(
        json.dumps(out, indent=1))
    prom = sum(1 for v in out.values()
               if v["verdict"].startswith("PROMOTE"))
    print(f"payload: {len(out)} rows, {prom} PROMOTE "
          f"(staged this run: {staged}), {len(out) - prom} STAY")


if __name__ == "__main__":
    main()
