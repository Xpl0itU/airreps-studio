#!/usr/bin/env python3
"""gt_assemble — Task GT: assemble adjudication-gt.json
covering the 1,358 band-6 census rows (>=512 B + sub-128 B, never
adjudicated) plus the non-census Ghidra unit heads the
extent adjudication probed, and stage promoted sources
into src/app/<band>/ with FG2-form proof headers
(syntax-checked at staging time).

Outcome precedence per probed record (the GC pattern):
formed chain > steer-confirmed > verify-confirmed >
verify extended-FAIL > steer/verify coverage-partial >
probe classification. Probe C-byte records promote on
the byte ladder directly. Formed promotions require the
standing bar: >=4 comparable cases, zero failures, full
block coverage. Swallowed rows (unit members, merged-
single claims) get unit verdicts from their head's
outcome.

Inputs (all in cwork/): extent-gt.json, triage-gt.json,
population-gt.json, results-gt-probe.json,
adjudication-gt-raw.json (verify),
adjudication-gt-steer.json, adjudication-gt-formed-raw-*.json,
ledger.json (decomp/).
Output: adjudication-gt.json + staged src files.
"""
import glob
import json
import subprocess
from pathlib import Path

HERE = Path(__file__).resolve().parent
CW = HERE.parent
DECOMP = CW.parent
GCC = (DECOMP.parent.parent / "decomp-tools" /
       "arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi" /
       "bin" / "arm-none-eabi-gcc")
DATE = "2026-12-25"


def load(p, default=None):
    p = Path(p)
    return json.loads(p.read_text()) if p.exists() else default


extent = load(CW / "extent-gt.json")
triage = load(CW / "triage-gt.json")
pop = {r["address"]: r
       for r in load(CW / "population-gt.json")["functions"]}
ledger = load(DECOMP / "ledger.json")
probe = load(CW / "results-gt-probe.json")["functions"]
verify = load(CW / "adjudication-gt-raw.json",
              {"adjudications": {}})["adjudications"]
steer = load(CW / "adjudication-gt-steer.json",
             {"adjudications": {}})["adjudications"]
formed = {}
for f in sorted(glob.glob(str(CW / "adjudication-gt-formed-raw-*.json"))):
    formed.update(load(f, {}))

EXCLUDED = {"0x082abc2c", "0x083084d4", "0x0834f888",
            "0x08361790"}  # verdicted by GJ (RESULTS-GJ §5)
POP = {r["address"]: ledger[r["address"]]
       for r in load(CW / "population-gj-band6.json")["functions"]
       if r["address"] not in EXCLUDED}
assert len(POP) == 1358, len(POP)

HEADER_SEM = """/*
 * app_fn_{addr} -- S865 stock function at 0x{ADDR}.
 *
 * C conversion (Task GT, {date}) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GT run, {date}): semantic PASS
 * ({build}, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage {cov} (full).{extra}
 * Candidate generated locally by {gen};
 * source of record for the proof is
 * {cand}.
 */
"""

HEADER_BYTE = """/*
 * app_fn_{addr} -- S865 stock function at 0x{ADDR}.
 *
 * C conversion (Task GT, {date}) -- promoted to C-byte
 * under the no-assembly rule: the candidate below compiles
 * byte-identical to the stock bytes over the adjudicated
 * span.
 * Proof (ae2_probe byte ladder, fresh Task GT run, {date}):
 * byte-identical builds: {passes}.
 * Candidate generated locally by {gen};
 * source of record for the proof is
 * {cand}.
 */
"""

HEADER_FORMED = """/*
 * app_fn_{addr} -- S865 stock function at 0x{ADDR}.
 *
 * C conversion (Task GT, {date}) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task GT run, {date}): the seeded flat-fill corpora
 * produced no comparable case for this record (the
 * original faults / never returns on flat inputs), or
 * left its coverage partial. Formed-input generation
 * (tools/ft_formed.py, with the Task FW build fixes, the
 * Task FY compare fixes, Task FZ joint steering and the
 * Task GI steering-vocabulary extensions enabled): the
 * input structure was derived from the function's own
 * instruction stream ({summary}); {comparable} formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage {cov} (full).{extra}
 * Candidate generated locally by {gen};
 * source of record for the proof is
 * {cand}.
 */
"""


def stage(addr, entry, cov=None, extra="", formed_raw=None,
          byte_passes=None):
    cand_rel = entry["source"]
    text = (DECOMP / cand_rel).read_text()
    body = text.split("*/", 1)[1].lstrip("\n")
    gen = ("tools/gen_band.py (%s backend)"
           % ("sim" if "/sim/" in cand_rel else "nat"))
    if byte_passes is not None:
        header = HEADER_BYTE.format(
            addr=addr[2:], ADDR=addr[2:].upper(), date=DATE,
            passes=", ".join(byte_passes), gen=gen, cand=cand_rel)
    elif formed_raw is not None:
        st = formed_raw.get("structure") or {}
        flds = st.get("fields") or {}
        summary = (f"{st.get('n_accesses', '?')} pointer-arg "
                   f"accesses, {len(flds)} arg fields, "
                   f"{len(st.get('globals') or {})} global fields")
        header = HEADER_FORMED.format(
            addr=addr[2:], ADDR=addr[2:].upper(), date=DATE,
            summary=summary,
            comparable=formed_raw["comparable"], cov=cov,
            extra=extra, gen=gen, cand=cand_rel)
    else:
        header = HEADER_SEM.format(
            addr=addr[2:], ADDR=addr[2:].upper(), date=DATE,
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
    if e is None:
        return {"probe_tier": None, "probe_source": None,
                "probe_semantic_build": None, "probe_detail": None}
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


def classify_probe_stay(addr, entry):
    detail = (entry.get("tier_detail") or "") if entry else ""
    if "no candidate generated" in detail:
        return ("no-candidate — generator produced no candidate "
                "for the adjudicated span; refusal recorded in "
                "the probe detail")
    if "probe-timeout" in detail:
        return ("probe-timeout — the ae2 ladder did not finish "
                "this record in 1500 s (cap-bound execution on "
                "the seeded cases); unconvicted at GT")
    if "VMA-runner retry: FAIL" in detail or \
            "VMA-runner verdict: FAIL" in detail:
        return ("divergence — the pipeline model was "
                "inconclusive, and the faithful VMA runner's "
                "decisive verdict is FAIL (see probe detail); "
                "unconvicted at GT")
    if "Invalid instruction" in detail:
        return ("candidate-invalid — the generated candidate "
                "faults (invalid instruction) where the "
                "original completes; unconvicted at GT")
    if "did not return" in detail:
        return ("candidate-nontermination — the generated "
                "candidate does not return (instruction cap "
                "or wild branch) on seeded cases the original "
                "completes; unconvicted at GT")
    if "0 comparable" in detail:
        return ("no-comparable-cases — the original faults / "
                "does not return on every synthetic input "
                "(0 comparable cases); the formed chain could "
                "not take this record (no usable candidate "
                "carried a semantic build); formed-input "
                "ceiling stands")
    if "differs" in detail or "differ" in detail:
        return ("divergence — candidate diverges from the "
                "original on the seeded probe cases (see "
                "probe detail); unconvicted at GT")
    return "probe-stay — see probe detail"


def formed_block(fr):
    return {"comparable": fr["comparable"],
            "blocks_total": fr["blocks_total"],
            "blocks_covered": fr["blocks_covered"],
            "blocks_uncovered": fr["blocks_uncovered"],
            "steering_tries": fr["steering_tries"],
            "joint_tries": fr["joint_tries"],
            "joint_diag": fr.get("joint_diag") or {},
            "gt_config": fr.get("gt_config"),
            "gt_formed_via": fr.get("gt_formed_via")}


def classify_formed_stay(addr, fr):
    if "error" in fr:
        return (f"tooling-error — the formed chain raised "
                f"({fr['error']}); unconvicted at GT")
    if fr["fail_detail"]:
        return (f"divergence (formed chain) — "
                f"{fr['fail_detail']}; unconvicted at GT")
    if fr["comparable"] == 0:
        return ("no-comparable-cases (formed chain) — the "
                "formed seeder produced no case the original "
                "completes; the record's input structure is "
                "outside the seeder's derived shapes (named "
                "ceilings in RESULTS-GT)")
    if fr["comparable"] < 4:
        return (f"thin (formed chain) — only "
                f"{fr['comparable']} comparable formed case(s), "
                f"below the 4-case promotion bar")
    return (f"coverage-partial (formed chain) — "
            f"{fr['comparable']} comparable cases, zero "
            f"failures, coverage "
            f"{fr['blocks_covered']}/{fr['blocks_total']} "
            f"(uncovered "
            f"{', '.join(fr['blocks_uncovered'])}); joint "
            f"steering drew {fr['joint_tries']} case(s) — the "
            f"remaining arms' reaching conditions are "
            f"outside the joint steering vocabulary (per-block "
            f"reasons in the formed block's joint_diag)")


def outcome(addr):
    """-> (verdict, staged_source_or_None, extra_blocks) for a
    probed pool record."""
    e = probe[addr]
    ent = {}
    if e["tier"] == "C-byte":
        passes = e.get("byte_passes") or []
        src = stage(addr, e, byte_passes=passes)
        return (f"PROMOTE C-byte: byte-identical: "
                f"{', '.join(passes)}", src, ent)
    fr = formed.get(addr)
    if fr is not None:
        ent["formed"] = formed_block(fr) if "error" not in fr \
            else {"error": fr["error"]}
        if "error" not in fr and fr["fail_detail"] is None \
                and fr["comparable"] >= 4 \
                and fr["blocks_covered"] == fr["blocks_total"]:
            cov = f"{fr['blocks_covered']}/{fr['blocks_total']}"
            src = stage(addr, e, cov=cov, formed_raw=fr)
            return ("PROMOTE C-semantic: confirmed C-semantic "
                    "(formed chain)", src, ent)
        return (f"STAY asm: {classify_formed_stay(addr, fr)}",
                None, ent)
    s, v = steer.get(addr), verify.get(addr)
    if s and s["adjudication"].startswith("confirmed"):
        ent["verify"] = verify_block(s)
        cov = f"{s['blocks_covered']}/{s['blocks_total']}"
        src = stage(addr, e, cov=cov)
        return ("PROMOTE C-semantic: confirmed C-semantic",
                src, ent)
    if v and v["adjudication"].startswith("confirmed"):
        ent["verify"] = verify_block(v)
        cov = f"{v['blocks_covered']}/{v['blocks_total']}"
        src = stage(addr, e, cov=cov)
        return ("PROMOTE C-semantic: confirmed C-semantic",
                src, ent)
    if v and v["extended_verdict"] == "FAIL":
        ent["verify"] = verify_block(v)
        return (f"STAY asm: divergence (extended differential) "
                f"— the 128-case extended run FAILs this record "
                f"({v['extended_detail']}); unconvicted at GT",
                None, ent)
    raw = s or v
    if raw and raw["extended_verdict"] == "PASS":
        ent["verify"] = verify_block(raw)
        return (f"STAY asm: coverage-partial — extended "
                f"differential PASS ({raw['extended_detail']}), "
                f"coverage "
                f"{raw['blocks_covered']}/{raw['blocks_total']} "
                f"(uncovered "
                f"{', '.join(raw['blocks_uncovered'])}); "
                f"steering did not close the remaining blocks",
                None, ent)
    if v:
        ent["verify"] = verify_block(v)
        return (f"STAY asm: extended-{v['extended_verdict'].lower()} "
                f"— {v['extended_detail']}; unconvicted at GT",
                None, ent)
    return (f"STAY asm: {classify_probe_stay(addr, e)}", None, ent)


payload = {}
head_outcome = {}   # pool addr -> (promoted?, outcome class)

for addr in sorted(pop):
    verdict, src, blocks = outcome(addr)
    e = probe[addr]
    ent = {"task": "GT", "band": 6}
    ent.update(probe_fields(e))
    ent["gt_triage"] = {
        "ghidra": triage[addr]["ghidra"]
        if addr in triage else None,
        "extent_class": triage[addr]["extent_class"]
        if addr in triage else None,
        "fragment_suspect": triage[addr]["fragment_suspect"]
        if addr in triage else None}
    ent["gt_extent"] = pop[addr].get("gt_extent")
    ent["census_row"] = addr in ledger
    ent["verdict"] = verdict
    if src:
        ent["source"] = src
    ent.update(blocks)
    prow = pop[addr]
    if addr in ledger and prow["size"] != ledger[addr]["size"]:
        ent["size_correction"] = {
            "census_span": ledger[addr]["size"],
            "adjudicated_span": prow["size"],
            "note": "Task GT extent adjudication (gen_band "
                    "reachable set; Ghidra extent as "
                    "hypothesis): the proof ran over the "
                    "adjudicated span"}
    payload[addr] = ent
    head_outcome[addr] = (verdict.startswith("PROMOTE"),
                          verdict.split("—")[0].strip())

# ---- swallowed rows: unit verdicts --------------------------------
swallowed = {}
for m_s, h_s in extent["swallowed_by_unit"].items():
    swallowed[m_s] = (h_s, "unit")
for m_s, h_s in extent["claimed_by_single"].items():
    swallowed[m_s] = (h_s, "single")
for addr in sorted(swallowed):
    head, kind = swallowed[addr]
    promoted, oclass = head_outcome[head]
    hrec = extent["units"].get(head) or extent["rows"].get(head)
    span = (hrec or {}).get("adjudicated_span")
    ent = {"task": "GT", "band": 6}
    ent.update(probe_fields(None))
    ent["gt_triage"] = {
        "ghidra": triage[addr]["ghidra"],
        "extent_class": triage[addr]["extent_class"],
        "fragment_suspect": triage[addr]["fragment_suspect"]}
    ent["census_row"] = True
    if promoted:
        ent["verdict"] = (
            f"STAY asm: unit — alternate entry inside the "
            f"adjudicated span of {head} (Task GT extent "
            f"adjudication: the row lies inside the unit and "
            f"the head's reachable set closes over it at the "
            f"adjudicated span of {span} B); the bytes convert "
            f"with the head's unit (promoted "
            f"{oclass.replace('PROMOTE ', '')}), this row is "
            f"not a distinct function entry — band-X "
            f"dissolution record")
    else:
        ent["verdict"] = (
            f"STAY asm: unit — alternate entry inside the "
            f"adjudicated span of {head} (Task GT extent "
            f"adjudication: the row lies inside the unit and "
            f"the head's reachable set closes over it at the "
            f"adjudicated span of {span} B); the head's unit "
            f"stays asm ({oclass}); this row remains a "
            f"mid-function slice of an unconverted unit")
    ent["gt_unit_head"] = head
    payload[addr] = ent

expect = set(POP) | set(pop) | set(swallowed)
assert set(payload) == expect and set(POP) <= set(payload), \
    (len(payload), len(expect))
(CW / "adjudication-gt.json").write_text(json.dumps(payload, indent=1))
from collections import Counter
print("payload rows:", len(payload))
print(Counter(v["verdict"].split(":")[0] for v in payload.values()))
print("promotions:",
      sum(1 for v in payload.values()
          if v["verdict"].startswith("PROMOTE")))
