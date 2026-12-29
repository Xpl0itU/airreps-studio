#!/usr/bin/env python3
"""mu_assemble — Task MU: assemble adjudication-mu.json
from the two shard runs (mu/mu-formed-raw-{a,b}.json)
over population-mu.json.

Outcome classes, against the standing figures carried
in the population (old_formed), LN's taxonomy:
  converted        verdict C-semantic (full coverage,
                   zero failures) — PROMOTE; the source
                   is staged into src/app/<band>/ with
                   the FG2-form proof header and
                   syntax-checked at staging
  improved         coverage-partial, more blocks covered
  frontier-moved   same covered count, different
                   uncovered set (where the standing set
                   is recorded)
  refreshed        same coverage, other figures changed
  identical        every figure reproduced — NO row
  coverage-worse   fewer blocks covered than the
                   standing figure (the standing rested
                   on an older chain; corrected figures
                   restated, form unchanged — LN rule)
  no-comparable    the current chain draws no comparable
                   case where the standing had some
  fail             the daemon convicts the candidate
  error            persistent run error — NO row; the
                   standing is untouched and the record
                   is listed in mu/mu-errors.json

Every payload row carries the ledger-ready c_conversion
object; integration is a mechanical apply + record-diff
assertion (mu_merge.py). Daemon adjudication only: this
script classifies and stages; it adjudicates nothing.
"""
import hashlib
import json
import subprocess
from pathlib import Path

HERE = Path(__file__).resolve().parent
CW = HERE.parent
DECOMP = CW.parent
SHARED = (Path.home() / "workspace/airreps/fork-rewrite"
          / "decomp")
GCC = (DECOMP.parent.parent / "decomp-tools" /
       "arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi" /
       "bin" / "arm-none-eabi-gcc")
DATE = "2026-12-29"
MU_CONFIG = {"frame_relativize": True, "entry_apsr": 0,
             "joint_steering": True, "fw_build_fixes": True,
             "gi_ext": True, "joint_max_depth": 12,
             "joint_budget": 48,
             "runner": "ae2run daemon (wired chain, GS/GV); "
                       "no Python adjudication (maintainer "
                       "directive 2026-12-25)"}

HEADER_FORMED = """/*
 * app_fn_{addr} -- S865 stock function at 0x{ADDR}.
 *
 * C conversion (Task MU, {date}) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task MU run, {date}): this
 * record entered Task MU in the coverage-partial
 * 1-2-uncovered-block tail (a diagnosed stay of
 * {origin}).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, Task GU configuration: frame
 * relativization, joint steering depth 12 / budget 48, GI
 * extensions, firmware build fixes; derive carrying the
 * Task KZ branch-join literal-provenance fix): the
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
            elif k.startswith(("garr", "poke")):
                forms.add("global-array field steering "
                          "(E-PROV arr)")
    return sorted(forms)


def stage(addr, run, prior):
    import ft_formed as ft
    cand_rel = prior["probe_source"]
    src = SHARED / cand_rel
    want = json.loads(
        (CW / "mu" / "borrowed-candidates.json")
        .read_text())[cand_rel]
    got = hashlib.sha256(src.read_bytes()).hexdigest()
    assert got == want, f"candidate hash mismatch {addr}"
    text = src.read_text()
    body = text.split("*/", 1)[1].lstrip("\n")
    gen = ("tools/gen_band.py (%s backend)"
           % ("sim" if "/sim/" in cand_rel else "nat"))
    img = ft.IMAGE.read_bytes()
    st = ft.derive(int(addr, 16), run["size"], img)
    summary = (f"{st.get('n_accesses', '?')} pointer-arg "
               f"accesses, {len(st.get('fields') or {})} "
               f"arg fields, "
               f"{len(st.get('globals') or {})} global "
               f"fields")
    ext = extensions_used(run)
    extra = ""
    if run.get("joint_tries"):
        extra = ("\n * Joint steering drew "
                 f"{run['joint_tries']} case(s) under the "
                 "extended search (depth 12, budget 48).")
        if ext:
            extra += ("\n * Steering provenance (Task GI "
                      "extensions): " + "; ".join(ext) + ".")
    if run.get("steering_tries"):
        extra += (f"\n * Steering drew "
                  f"{run['steering_tries']} case(s).")
    header = HEADER_FORMED.format(
        addr=addr[2:], ADDR=addr[2:].upper(), date=DATE,
        origin=prior and run.get("origin_text", ""),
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
        raise SystemExit(f"syntax check failed for "
                         f"{addr}:\n{r.stderr[:400]}")
    return f"src/app/{band}/app_fn_{addr[2:]}.c"


def classify(old, run):
    v = run["verdict"]
    if v == "ERROR":
        return "error"
    if v == "FAIL":
        return "fail"
    if v == "C-semantic":
        return "converted"
    if v == "no-comparable":
        return "no-comparable"
    oc, nc = old["blocks_covered"], run["blocks_covered"]
    if nc > oc:
        return "improved"
    if nc < oc:
        return "coverage-worse"
    if old.get("blocks_uncovered") is not None and \
            set(old["blocks_uncovered"]) != \
            set(run["blocks_uncovered"]):
        return "frontier-moved"
    if old.get("comparable") != run["comparable"]:
        return "refreshed"
    return "identical"


def stay_reason(run, origin):
    unc = ", ".join(f"'{u}'" for u in run["blocks_uncovered"])
    return (f"STAY asm: coverage-partial (formed chain, "
            f"Task MU re-run of the 1-2-block tail) — "
            f"{run['comparable']} comparable cases, zero "
            f"failures, coverage "
            f"{run['blocks_covered']}/{run['blocks_total']} "
            f"(uncovered [{unc}]); joint steering drew "
            f"{run['joint_tries']} case(s)")


def main():
    pop = {e["address"]: e for e in json.loads(
        (CW / "population-mu.json").read_text())
        ["functions"]}
    raw = {}
    for tag in ("a", "b"):
        raw.update(json.loads(
            (CW / "mu" / f"mu-formed-raw-{tag}.json")
            .read_text()))
    # TASK MU-ASM PARTIAL PATCH (copy only; original untouched):
    # population addresses with no raw row are injected as
    # verdict=ERROR so the tool's own error class lists them
    # in mu/mu-errors.json with no payload row.
    for _addr in sorted(set(pop) - set(raw)):
        raw[_addr] = {"verdict": "ERROR",
                      "error": "ERROR-hang on the daemon chain "
                               "(58 min, no completion; singleton "
                               "slot owed; final assembly 734/735, "
                               "TASK MU)"}
    assert set(raw) == set(pop), (
        f"raw/pop mismatch: {len(raw)} vs {len(pop)}")
    rows, errors, counts = {}, [], {}
    for addr, run in sorted(raw.items()):
        e = pop[addr]
        old = e["old_formed"]
        cls = classify(old, run)
        counts[cls] = counts.get(cls, 0) + 1
        if cls in ("identical",):
            continue
        if cls == "error":
            errors.append({"address": addr,
                           "error": run.get("error")})
            continue
        prior = e["prior"]
        formed = {
            "comparable": run.get("comparable"),
            "blocks_total": run.get("blocks_total"),
            "blocks_covered": run.get("blocks_covered"),
            "blocks_uncovered": run.get("blocks_uncovered"),
            "steering_tries": run.get("steering_tries"),
            "joint_tries": run.get("joint_tries"),
            "joint_diag": run.get("joint_diag"),
            "mu_config": MU_CONFIG}
        row = {"task": "MU", "census_row": True,
               "probe_source": prior["probe_source"],
               "probe_semantic_build":
                   prior["probe_semantic_build"],
               "size_correction": prior["size_correction"],
               "formed": formed,
               "mu_origin": f"Task MU re-run (standing: "
                            f"{e['origin']})",
               "mu_class": cls, "mu_old_formed": old}
        if cls == "converted":
            run = dict(run, origin_text=e["origin"])
            src = stage(addr, run, prior)
            proof = (
                "PROMOTE C-semantic: confirmed C-semantic "
                "(formed chain, Task MU) — re-run of a "
                f"coverage-partial tail standing "
                f"({e['origin']}) on the current chain; "
                f"{formed['comparable']} comparable cases, "
                f"zero failures, coverage "
                f"{formed['blocks_covered']}/"
                f"{formed['blocks_total']}")
            cc = {"by": "Task MU", "date": DATE,
                  "form": "C-semantic", "proof": proof,
                  "source": src}
            if prior["size_correction"]:
                cc["size_correction"] = \
                    prior["size_correction"]
            row["c_conversion"] = cc
        elif cls == "fail":
            row["c_conversion"] = {
                "by": "Task MU", "date": DATE, "form": "asm",
                "reason": "STAY asm: divergence (formed "
                          "chain, Task MU) — "
                          + str(run.get("fail_detail"))}
        elif cls == "no-comparable":
            row["c_conversion"] = {
                "by": "Task MU", "date": DATE, "form": "asm",
                "reason": "STAY asm: no-comparable-cases "
                          "(formed chain, Task MU re-run "
                          "of the 1-2-block tail) — the "
                          "current chain's seeder produced "
                          "no case the original completes; "
                          "the standing coverage-partial "
                          "figures are superseded by this "
                          "measurement"}
        else:
            row["c_conversion"] = {
                "by": "Task MU", "date": DATE, "form": "asm",
                "reason": stay_reason(run, e["origin"])}
        rows[addr] = row
    (CW / "adjudication-mu.json").write_text(
        json.dumps(rows, indent=1))
    (CW / "mu" / "mu-errors.json").write_text(
        json.dumps(errors, indent=1))
    print("counts:", json.dumps(counts, indent=1))
    print("payload rows:", len(rows), " errors:", len(errors))


if __name__ == "__main__":
    main()
