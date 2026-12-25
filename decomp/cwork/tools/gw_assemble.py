#!/usr/bin/env python3
"""gw_assemble — Task GW: assemble adjudication-gw.json
from the GW pool run (population-gw.json +
gw-formed-raw-*.json).

Promoted sources are staged into src/app/<band>/ with
FG2-form proof headers (syntax-checked at staging);
headers declare the M1 materialisation forms the run
actually used (per-callsite return values / return
buffers), computed from the raw joint cases. The
gu_assemble pattern.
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


GW_CONFIG = {"frame_relativize": True, "entry_apsr": 0,
             "joint_steering": True, "fw_build_fixes": True,
             "gi_ext": True, "joint_max_depth": 12,
             "joint_budget": 48, "m1": True,
             "runner": "ae2run daemon (wired chain, GS/GV; "
                       "M1 contract admitted Task GW); "
                       "no Python adjudication (maintainer "
                       "directive 2026-12-25)"}

HEADER_FORMED = """/*
 * app_fn_{addr} -- S865 stock function at 0x{ADDR}.
 *
 * C conversion (Task GW, {date}) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task GW run, {date}): this
 * record entered Task GW in the M1 re-run pool (a
 * coverage-partial stay of Task GU whose recorded draws
 * and diagnosis implicated per-target call_model
 * ambiguity).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, with the Task FW build fixes, the
 * Task FY compare fixes, Task FZ joint steering, the
 * Task GI steering-vocabulary extensions and Task GW's
 * M1 per-callsite call_model enabled): the input
 * structure was derived from the function's own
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


def m1_forms(run):
    """M1 materialisation forms exercised by the run's
    joint cases, from the recorded assignment keys:
    'ret<tgt>@<site>' scalar returns are M1-only loc_strs;
    'retobj…' draws materialise per-(target, callsite)
    return buffers under M1."""
    forms = set()
    for c in run.get("cases", []):
        if not c.get("joint"):
            continue
        for k in (c.get("assignments") or {}):
            if re.match(r"ret([0-9a-fx]+|ind)@", k):
                forms.add("per-callsite callee-return "
                          "steering (M1)")
            elif k.startswith("retobj"):
                forms.add("per-callsite callret-object "
                          "return buffers (M1)")
            elif k.startswith("ptr("):
                forms.add("pointer-value steering "
                          "(E-PTRVAL)")
            elif k.startswith("garr") or \
                    k.startswith("poke"):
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
    forms = m1_forms(run)
    extra = ""
    if run.get("joint_tries"):
        extra = ("\n * Joint steering drew "
                 f"{run['joint_tries']} case(s) under the "
                 "extended search (depth 12, budget 48).")
        if forms:
            extra += ("\n * Steering provenance: "
                      + "; ".join(forms) + ".")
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


def verdict_for(addr, run):
    v = run["verdict"]
    if v == "C-semantic":
        return (("PROMOTE C-semantic: confirmed C-semantic "
                 "(formed chain, Task GW)"), "promote")
    if v == "coverage-partial":
        return ((f"STAY asm: coverage-partial (formed chain, "
                 f"Task GW) — {run['comparable']} "
                 f"comparable cases, zero failures, coverage "
                 f"{run['blocks_covered']}/{run['blocks_total']} "
                 f"(uncovered "
                 f"{', '.join(run['blocks_uncovered'])}); "
                 f"joint steering drew {run['joint_tries']} "
                 f"case(s)"), "partial")
    if v == "FAIL":
        return (("STAY asm: divergence (formed chain, "
                 "Task GW) — "
                 + str(run.get("fail_detail"))), "fail")
    if v == "ERROR":
        return (("STAY asm: Task GW run error — "
                 + str(run.get("error"))), "error")
    return ((f"STAY asm: {v} (formed chain, Task GW)"), v)


def main():
    out = {}
    counts = {}

    def bump(k):
        counts[k] = counts.get(k, 0) + 1

    pop = {r["address"]: r for r in
           load(CW / "population-gw.json")["functions"]}
    formed = {}
    for f in ("gw-formed-raw-0.json", "gw-formed-raw-1.json"):
        formed.update(load(CW / f, {}))
    for addr in sorted(pop):
        rec = pop[addr]
        prior = rec["prior"]
        run = formed.get(addr)
        entry = {"task": "GW", "pool_origin": rec.get("origin"),
                 "census_row": rec.get("census_row", True),
                 "gw_selection": rec.get("gw_selection"),
                 "probe_source": prior["probe_source"],
                 "probe_semantic_build":
                     prior["probe_semantic_build"]}
        if prior.get("size_correction"):
            entry["size_correction"] = prior["size_correction"]
        if run is None:
            entry["verdict"] = "NOT RUN (Task GW)"
            bump("not_run")
            out[addr] = entry
            continue
        entry["formed"] = {
            "comparable": run.get("comparable"),
            "blocks_total": run.get("blocks_total"),
            "blocks_covered": run.get("blocks_covered"),
            "blocks_uncovered": run.get("blocks_uncovered"),
            "steering_tries": run.get("steering_tries"),
            "joint_tries": run.get("joint_tries"),
            "joint_diag": run.get("joint_diag"),
            "gw_config": GW_CONFIG,
            "gw_m1_forms": m1_forms(run),
            "gw_formed_via": "gi_formed.adjudicate_sized"}
        text, kind = verdict_for(addr, run)
        if kind == "promote":
            entry["source"] = stage(addr, run, prior)
        entry["verdict"] = text
        bump(kind)
        out[addr] = entry

    (CW / "adjudication-gw.json").write_text(
        json.dumps(out, indent=1))
    print("counts:", counts)
    print("total:", len(out))


if __name__ == "__main__":
    main()
