#!/usr/bin/env python3
"""gu_assemble — Task GU: assemble adjudication-gu.json
from the GU runs:

  - the coverage-partial successor pool
    (population-gu.json, 2,115 records with harvestable
    priors) from gu-formed-raw-{0,1}.json;
  - the item-1 fix set (population-gu-fix.json, 16
    records) from the per-record runs
    (gu-fix-one-<addr>.json; 0x0820ca18 from
    gu-fix-redo-0x0820ca18.json, re-run after the
    fix-(iii) conversion landed; 0x08294f04 classed
    from its contained 360 s timeout);
  - the 141 pool rows without a harvestable prior
    (population-gu.json no_prior_addrs): unit rows
    follow their unit head's GU outcome; the rest are
    classed standing with the reason stated;
  - the item-3 record 0x082355bc (population-B,
    census_row false) with its conviction entry.

Promoted sources are staged into src/app/<band>/ with
FG2-form proof headers (syntax-checked at staging).
The gc/gi_assemble pattern.
"""
import glob
import json
import re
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


GU_CONFIG = {"frame_relativize": True, "entry_apsr": 0,
             "joint_steering": True, "fw_build_fixes": True,
             "gi_ext": True, "joint_max_depth": 12,
             "joint_budget": 48,
             "runner": "ae2run daemon (wired chain, GS/GV); "
                       "no Python adjudication (maintainer "
                       "directive 2026-12-25)"}

HEADER_FORMED = """/*
 * app_fn_{addr} -- S865 stock function at 0x{ADDR}.
 *
 * C conversion (Task GU, {date}) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task GU run, {date}): this
 * record entered Task GU in the coverage-partial successor
 * pool (a diagnosed stay of an earlier tranche).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, with the Task FW build fixes, the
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


def extensions_used(run):
    forms = set()
    for c in run.get("cases", []):
        if not c.get("joint"):
            continue
        for k in (c.get("assignments") or {}):
            if k.startswith("ptr("):
                forms.add("pointer-value steering "
                          "(E-PTRVAL)")
            elif k.startswith("retobj"):
                forms.add("callee-return object field "
                          "steering (E-PROV callret)")
            elif k.startswith("garr"):
                forms.add("global-array field steering "
                          "(E-PROV arr)")
            elif k.startswith("poke"):
                forms.add("global-array field steering "
                          "(E-PROV arr)")
    return sorted(forms)


def stage(addr, run, prior):
    import ft_formed as ft
    cand_rel = prior["probe_source"]
    text = (DECOMP / cand_rel).read_text()
    body = text.split("*/", 1)[1].lstrip("\n")
    gen = ("tools/gen_band.py (%s backend)"
           % ("sim" if "/sim/" in cand_rel else "nat"))
    img = ft.IMAGE.read_bytes()
    size = run["size"]
    st = ft.derive(int(addr, 16), size, img)
    summary = (f"{st.get('n_accesses', '?')} pointer-arg "
               f"accesses, {len(st.get('fields') or {})} "
               f"arg fields, "
               f"{len(st.get('globals') or {})} global fields")
    ext = extensions_used(run)
    extra = ""
    if run.get("joint_tries"):
        extra = ("\n * Joint steering drew "
                 f"{run['joint_tries']} case(s) under the "
                 "extended search (depth 12, budget 48).")
        if ext:
            extra += ("\n * Steering provenance (Task GI "
                      "extensions): " + "; ".join(ext) + ".")
    header = HEADER_FORMED.format(
        addr=addr[2:], ADDR=addr[2:].upper(), date=DATE,
        summary=summary, comparable=run["comparable"],
        cov=f"{run['blocks_covered']}/{run['blocks_total']}",
        extra=extra, gen=gen, cand=cand_rel)
    band = addr[2:6]
    out_dir = DECOMP / "src" / "app" / band
    out_dir.mkdir(parents=True, exist_ok=True)
    out_path = out_dir / f"app_fn_{addr[2:]}.c"
    out_path.write_text(header + body)
    flags = ["-mcpu=cortex-m4", "-mthumb", "-fsyntax-only",
             "-mfloat-abi=soft"]
    r = subprocess.run([str(GCC), *flags, str(out_path)],
                       capture_output=True, text=True)
    if r.returncode != 0:
        raise SystemExit(f"syntax check failed for {addr}:\n"
                         f"{r.stderr[:400]}")
    return f"src/app/{band}/app_fn_{addr[2:]}.c"


FIX_CLASS = {
    "0x081dd6e8": ("i", "__aeabi FP-helper class"),
    "0x081e1900": ("i", "__aeabi FP-helper class"),
    "0x082440f8": ("i", "__aeabi FP-helper class"),
    "0x082452a4": ("i", "__aeabi FP-helper class"),
    "0x0825f434": ("i", "__aeabi FP-helper class"),
    "0x082613ec": ("i", "__aeabi FP-helper class"),
    "0x0833f590": ("i", "__aeabi FP-helper class"),
    "0x081f3d74": ("ii", "negative-literal class"),
    "0x0823ae2a": ("ii", "negative-literal class"),
    "0x0823d41c": ("ii", "negative-literal class"),
    "0x08246e18": ("ii", "negative-literal class"),
    "0x082c3a3c": ("ii", "negative-literal class"),
    "0x0830fb50": ("ii", "negative-literal class"),
    "0x0820ca18": ("iii", "UC_ERR_WRITE_UNMAPPED class"),
    "0x08303d38": ("iii", "UC_ERR_WRITE_UNMAPPED class"),
    "0x08294f04": ("runaway", "non-terminating formed run"),
}


def verdict_for(addr, run, task_label="GU"):
    """(verdict_text, kind) from a gu_run raw entry."""
    v = run["verdict"]
    if v == "C-semantic":
        return (("PROMOTE C-semantic: confirmed C-semantic "
                 f"(formed chain, Task {task_label})"), "promote")
    if v == "C-byte":
        return (("PROMOTE C-byte: confirmed C-byte "
                 f"(formed chain, Task {task_label})"), "promote")
    if v == "coverage-partial":
        return ((f"STAY asm: coverage-partial (formed chain, "
                 f"Task {task_label}) — {run['comparable']} "
                 f"comparable cases, zero failures, coverage "
                 f"{run['blocks_covered']}/{run['blocks_total']} "
                 f"(uncovered "
                 f"{', '.join(run['blocks_uncovered'])}); "
                 f"joint steering drew {run['joint_tries']} "
                 f"case(s)"), "partial")
    if v == "FAIL":
        return (("STAY asm: divergence (formed chain, "
                 f"Task {task_label}) — "
                 + str(run.get("fail_detail"))), "fail")
    if v == "ERROR":
        return ((f"STAY asm: Task {task_label} run error — "
                 + str(run.get("error"))), "error")
    return ((f"STAY asm: {v} (formed chain, Task {task_label})"
             ), v)


def formed_block(run):
    return {"comparable": run.get("comparable"),
            "blocks_total": run.get("blocks_total"),
            "blocks_covered": run.get("blocks_covered"),
            "blocks_uncovered": run.get("blocks_uncovered"),
            "steering_tries": run.get("steering_tries"),
            "joint_tries": run.get("joint_tries"),
            "joint_diag": run.get("joint_diag"),
            "gu_config": GU_CONFIG,
            "gi_extensions_used": extensions_used(run),
            "gu_formed_via": "gi_formed.adjudicate_sized"}


def main():
    out = {}
    counts = {}

    def bump(k):
        counts[k] = counts.get(k, 0) + 1

    ledger = load(DECOMP / "ledger.json")

    # ---- main pool
    pop_gu = load(CW / "population-gu.json")
    pool = {r["address"]: r for r in pop_gu["functions"]}
    formed = {}
    for f in sorted(glob.glob(str(CW / "gu-formed-raw-*.json"))):
        formed.update(load(f, {}))
    for addr in sorted(pool):
        rec = pool[addr]
        prior = rec["prior"]
        run = formed.get(addr)
        entry = {"task": "GU", "pool_origin": rec["origin"],
                 "census_row": True,
                 "probe_source": prior["probe_source"],
                 "probe_semantic_build":
                     prior["probe_semantic_build"]}
        if prior.get("size_correction"):
            entry["size_correction"] = prior["size_correction"]
        if run is None:
            entry["verdict"] = "NOT RUN (Task GU)"
            bump("not_run")
            out[addr] = entry
            continue
        entry["formed"] = formed_block(run)
        text, kind = verdict_for(addr, run)
        if kind == "promote":
            entry["source"] = stage(addr, run, prior)
        entry["verdict"] = text
        bump(kind)
        out[addr] = entry

    # ---- item-1 fix set
    fixpop = {r["address"]: r for r in
              load(CW / "population-gu-fix.json")["functions"]}
    for addr in sorted(fixpop):
        rec = fixpop[addr]
        prior = rec["prior"]
        cls, cls_name = FIX_CLASS[addr]
        entry = {"task": "GU", "pool_origin": rec["origin"],
                 "census_row": True,
                 "probe_source": prior["probe_source"],
                 "probe_semantic_build":
                     prior["probe_semantic_build"],
                 "gu_fix_class": f"({cls}) {cls_name}"}
        if prior.get("size_correction"):
            entry["size_correction"] = prior["size_correction"]
        if addr == "0x08294f04":
            entry["verdict"] = (
                "STAY asm: tooling-limit (formed chain, "
                "Task GU) — the formed run does not "
                "terminate (contained at the 360 s "
                "per-record wall clock, as in Task GJ); "
                "no verdict on the merits")
            bump("fix_timeout")
            out[addr] = entry
            continue
        if addr == "0x0820ca18":
            run = load(CW / "gu-fix-redo-0x0820ca18.json")[addr]
        else:
            run = load(CW / f"gu-fix-one-{addr}.json")[addr]
        entry["formed"] = formed_block(run)
        text, kind = verdict_for(addr, run)
        if kind == "promote":
            entry["source"] = stage(addr, run, prior)
            text += (f"; unblocked by the Task GU fix "
                     f"({cls}) for the {cls_name} "
                     f"(RESULTS-GU §2)")
        elif cls == "iii":
            text += ("; the record now adjudicates on the "
                     "merits under the Task GU fix (iii) "
                     "outcome conversion (RESULTS-GU §2)")
        else:
            text += (f"; unblocked by the Task GU fix "
                     f"({cls}) for the {cls_name} "
                     f"(RESULTS-GU §2)")
        entry["verdict"] = text
        bump("fix_" + kind)
        out[addr] = entry

    # ---- no-prior rows
    noprior_pop = {r["address"]: r for r in
                   load(CW / "population-gu-noprior.json",
                        {"functions": []})["functions"]}
    noprior_runs = load(CW / "gu-noprior-raw.json", {})
    for addr in pop_gu["no_prior_addrs"]:
        if addr in out:
            continue
        row = ledger[addr]
        cc = row.get("c_conversion") or {}
        reason = cc.get("reason") or cc.get("proof") or ""
        if addr in noprior_pop and addr in noprior_runs:
            prior = noprior_pop[addr]["prior"]
            run = noprior_runs[addr]
            entry = {"task": "GU",
                     "pool_origin": cc.get("by"),
                     "census_row": True,
                     "probe_source": prior["probe_source"],
                     "probe_semantic_build":
                         prior["probe_semantic_build"],
                     "gu_prior_recovered": (
                         "candidate recovered from the "
                         "on-disk generator output (the "
                         "origin tranche recorded no prior)")}
            entry["formed"] = formed_block(run)
            text, kind = verdict_for(addr, run)
            if kind == "promote":
                entry["source"] = stage(addr, run, prior)
            entry["verdict"] = text
            bump("noprior_" + kind)
            out[addr] = entry
            continue
        entry = {"task": "GU",
                 "pool_origin": cc.get("by"),
                 "census_row": True,
                 "probe_source": None,
                 "probe_semantic_build": None}
        m = re.search(r"0x[0-9a-fA-F]{8}", reason) \
            if "unit" in reason else None
        if "unit" in reason:
            head = None
            hm = re.findall(r"0x[0-9a-fA-F]{8}", reason)
            for h in hm:
                if h.lower() != addr.lower():
                    head = h.lower()
                    break
            head_out = None
            if head and head in out:
                head_out = out[head]["verdict"]
            entry["unit_head"] = head
            entry["verdict"] = (
                f"STAY asm: unit — alternate entry inside "
                f"{head} (Task GU: follows the unit head; "
                + (f"the head's Task GU outcome: {head_out}"
                   if head_out else
                   "the head was not in the Task GU pool")
                + ")")
            bump("unit")
        else:
            entry["verdict"] = (
                "STAY asm: coverage-partial (Task GU class "
                "standing) — no harvestable candidate prior "
                "was recorded by the origin tranche "
                f"({cc.get('by')}), so the formed chain had "
                "no candidate to adjudicate; the recorded "
                "coverage-partial diagnosis stands unchanged")
            bump("no_prior")
        out[addr] = entry

    # ---- item 3
    out["0x082355bc"] = {
        "task": "GU", "pool_origin": "GH",
        "census_row": False,
        "probe_source": "cwork/fp-band1/sim/"
                        "fn_082355bc__082355bc.c",
        "probe_semantic_build": "gcc13@-Os",
        "verdict": (
            "DIVERGENCE CONVICTED — compare-environment "
            "shape (Task GU, RESULTS-GU §4): the pipeline "
            "and formed FAILs (case 0: orig r0=0xFFFFFFF1, "
            "cand r0=0x20007B60) arise only when the "
            "function's two in-range callees (0x08235620, "
            "0x082357f0) are NOT declared: the original "
            "then executes the real callee code while the "
            "candidate's ext_ bindings take the harness "
            "stub. Under the declared model (GH "
            "configuration: 816-byte span, linked "
            "candidate, callees declared, frame "
            "relativized) the record PASSes identically "
            "on both backends (109 comparable cases, 19 "
            "skipped — the adjudication-gh-x.json result "
            "reproduced exactly). Not a candidate defect "
            "and not original-side behaviour; the "
            "194-byte span in the GI population also "
            "truncates the 816-byte function (entry "
            "trampoline at 0x082355bc, body at "
            "0x08235834). The record is population-B "
            "(not a census row); its standing verdict "
            "remains the GH coverage-partial stay under "
            "the declared model."),
    }
    bump("item3")

    (CW / "adjudication-gu.json").write_text(
        json.dumps(out, indent=1))
    print("counts:", counts)
    print("total:", len(out))


if __name__ == "__main__":
    main()
