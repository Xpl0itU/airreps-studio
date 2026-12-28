#!/usr/bin/env python3
"""gi_assemble — Task GI: assemble adjudication-gi.json
over the coverage-partial successor pool
(population-gi.json, 514 records) from the GI formed
runs (gi-formed-raw-*.json), and stage promoted sources
into src/app/<band>/ with FG2-form proof headers noting
the steering provenance (syntax-checked at staging
time). The gc_assemble pattern.

Outcome per record, from the GI formed run alone (the
pool's prior verdict was coverage-partial by
construction):
  C-semantic run verdict -> PROMOTE C-semantic
  coverage-partial       -> STAY with the GI joint_diag
  FAIL                   -> DIVERGENCE lead (named, not
                            hidden)
  no-comparable / ERROR  -> STAY with the reason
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
DATE = "2026-12-23"


def load(p, default=None):
    p = Path(p)
    return json.loads(p.read_text()) if p.exists() else default


pop = {r["address"]: r for r in
       load(CW / "population-gi.json")["functions"]}
formed = {}
for f in sorted(glob.glob(str(CW / "gi-formed-raw-*.json"))):
    formed.update(load(f, {}))
ledger = load(DECOMP / "ledger.json")

GI_CONFIG = {"frame_relativize": True, "entry_apsr": 0,
             "joint_steering": True, "fw_build_fixes": True,
             "gi_ext": True, "joint_max_depth": 12,
             "joint_budget": 48}

HEADER_FORMED = """/*
 * app_fn_{addr} -- S865 stock function at 0x{ADDR}.
 *
 * C conversion (Task GI, {date}) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task GI run, {date}): this record entered Task GI as a
 * coverage-partial PASS of the GC/GE/GH formed runs.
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
    """GI steering forms exercised by the record's joint
    cases, from their recorded assignment keys."""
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


def main():
    out = {}
    counts = {}
    for addr in sorted(pop):
        rec = pop[addr]
        prior = rec["prior"]
        run = formed.get(addr)
        entry = {"task": "GI", "pool_origin": rec["origin"],
                 "census_row": rec["census_row"],
                 "probe_source": prior["probe_source"],
                 "probe_semantic_build":
                     prior["probe_semantic_build"]}
        if run is None:
            entry["verdict"] = "NOT RUN (Task GI)"
            counts["not_run"] = counts.get("not_run", 0) + 1
            out[addr] = entry
            continue
        fblock = {"comparable": run.get("comparable"),
                  "blocks_total": run.get("blocks_total"),
                  "blocks_covered": run.get("blocks_covered"),
                  "blocks_uncovered":
                      run.get("blocks_uncovered"),
                  "steering_tries": run.get("steering_tries"),
                  "joint_tries": run.get("joint_tries"),
                  "joint_diag": run.get("joint_diag"),
                  "gi_config": GI_CONFIG,
                  "gi_extensions_used": extensions_used(run),
                  "gi_formed_via": "gi_formed.adjudicate_sized"}
        entry["formed"] = fblock
        v = run["verdict"]
        if v == "C-semantic":
            staged = stage(addr, run, prior)
            entry["verdict"] = ("PROMOTE C-semantic: "
                                "confirmed C-semantic "
                                "(formed chain, Task GI "
                                "steering vocabulary)")
            entry["source"] = staged
            counts["promote"] = counts.get("promote", 0) + 1
        elif v == "coverage-partial":
            entry["verdict"] = (
                f"STAY: coverage-partial (formed chain, "
                f"Task GI) — {run['comparable']} comparable "
                f"cases, zero failures, coverage "
                f"{run['blocks_covered']}/{run['blocks_total']} "
                f"(uncovered "
                f"{', '.join(run['blocks_uncovered'])}); "
                f"joint steering drew {run['joint_tries']} "
                f"case(s)")
            counts["partial"] = counts.get("partial", 0) + 1
        elif v == "FAIL":
            entry["verdict"] = (
                "DIVERGENCE (formed chain, Task GI): "
                + str(run.get("fail_detail")))
            counts["fail"] = counts.get("fail", 0) + 1
        elif v == "ERROR":
            entry["verdict"] = ("STAY: Task GI run error — "
                                + str(run.get("error")))
            counts["error"] = counts.get("error", 0) + 1
        else:
            entry["verdict"] = (
                f"STAY: {v} (formed chain, Task GI)")
            counts[v] = counts.get(v, 0) + 1
        out[addr] = entry
    (CW / "adjudication-gi.json").write_text(
        json.dumps(out, indent=1))
    print("counts:", counts)
    print("total:", len(out))


if __name__ == "__main__":
    main()
