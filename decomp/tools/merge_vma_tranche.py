#!/usr/bin/env python3
"""Task U merge: land the VMA-linked high-interest tranche into the
module tree.

Input: the staging batch produced by tools/gen_asm_vma.py --tags
(decomp/build/pipeline/vma-staging/: report.json verdicts, facts.json
pool facts, func_<addr>.S bodies). Every staging PASS was verified
byte-identical over its full structural span (code + pad + literal
pool) by the generator's own assemble/link/compare.

Before merging, each PASS was cross-checked against an independent
Ghidra function map of the same segment (build/ghidra_functions.txt,
7,279 functions): a PASS whose structural extent contains a separate
Ghidra function entry has absorbed a neighbouring function and is
HELD at identified/bounded (DEMOTE below, with the neighbour named);
its ledger row gets a promotion_note instead. The seven staging
RESISTs were all verified census false positives (mid-function
fragments and data regions); their ledger rows get promotion_notes
too (tools/pipeline.py preserves unknown row keys).

For each merged function this tool:
  * appends a STYLE.md header + section block (staging body verbatim)
    to its module file (attribution per tools/restructure.py),
  * adds its src/modules.json entry {file, symbol: func_<addr>,
    module, attribution, basis, vma_span},
  * adds its names.json entry from tools/task_u_authorship.json.

Run without --apply for the validation pass (authorship coverage,
name uniqueness, evidence-string presence, per-file span-overlap
pre-check). The byte gate itself is tools/pipeline.py, run after.
"""
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent
SRC = DECOMP / "src"
STAGING = DECOMP / "build" / "pipeline" / "vma-staging"
APP_BASE = 0x081CA000

sys.path.insert(0, str(HERE))
import restructure  # noqa: E402  (attribute / module_file / evidence)

# PASSes held back by the Ghidra cross-check: addr -> absorbed
# neighbour description for the ledger promotion_note.
DEMOTE = {
    0x08273CDC: "a separate function at 0x08273D44 (186 B Ghidra body)",
    0x08277E0C: "a separate function at 0x08277E78 (108 B Ghidra body)",
    0x0828BC80: "a separate function at 0x0828BCBC (26 B Ghidra body)",
    0x0828D568: "two 8-byte constant getters at 0x0828D684 and 0x0828D68C",
    0x0828D7DC: "a separate function at 0x0828D80C (64 B Ghidra body)",
    0x0829271C: "a separate function at 0x082927A0 (450 B Ghidra body)",
    0x08293718: "separate functions at 0x08293850, 0x08293870 and 0x082938E0",
    0x08295D64: "a separate function at 0x08295DF8 (104 B Ghidra body)",
    0x08296754: "two 8-byte constant getters at 0x0829678C and 0x08296794",
}

# Staging RESISTs: verified census false positives.
RESIST = {
    0x0827891A: "census entry is a mid-function fragment (no prologue); "
                "not a standalone function",
    0x0828937C: "census entry is a mid-function fragment (branches into "
                "0x082892F8/0x082892B6; extent runs into a literal pool); "
                "not a standalone function",
    0x0830E876: "census false positive: the span is string data "
                "('RESET'/'bootreason_init'), not code",
    0x0830F8EC: "census false positive: the span is string data "
                "('bt_debug_log'), not code",
    0x08340524: "census false positive: the span is a pointer/callback "
                "table (12-byte records, thumb-bit pointers), not code",
    0x08310D2C: "census false positive: the span is a string table "
                "('common'/'local'/'back'), not code",
    0x08338862: "census false positive: the span is a zero-filled data "
                "region, not code",
}


def regs_line(body_lines):
    push = None
    ret = None
    for ln in body_lines:
        s = ln.strip()
        if push is None and re.match(r"push(\.w)?\s", s):
            push = s
        if re.search(r"\bpop(\.w)?\s.*\bpc\b", s):
            ret = s
    if push and ret:
        return f"saves {push.split(None, 1)[1]}; returns via {ret.split(None, 1)[1]}"
    if push:
        return f"saves {push.split(None, 1)[1]}; returns per the body"
    return "in/out: per the instruction sequence in the body"


def main():
    apply = "--apply" in sys.argv
    report = json.loads((STAGING / "report.json").read_text())
    facts = json.loads((STAGING / "facts.json").read_text())
    auth = json.loads((HERE / "task_u_authorship.json").read_text())
    tags = json.loads((DECOMP / "tags-high-interest.json").read_text())
    census = json.loads((DECOMP / "census-s865.json").read_text())["functions"]
    census_size = {f["address"]: f["size"] for f in census}
    names = json.loads((DECOMP / "names.json").read_text())
    manifest = json.loads((SRC / "modules.json").read_text())
    image = restructure.IMAGE.read_bytes()
    direct = restructure.direct_string_evidence(census, image)

    subs = {}
    for sname, lst in tags["subsystems"].items():
        for e in lst:
            subs.setdefault(int(e["address"], 16), []).append(sname)

    passes = []
    for key, v in sorted(report.items()):
        if v.get("verdict") == "PASS":
            passes.append((int(key, 16), v))
    merge = [(a, v) for a, v in passes if a not in DEMOTE]
    print(f"staging PASS {len(passes)}; demoted {len(passes) - len(merge)}; "
          f"merging {len(merge)}")

    # ---- validation -------------------------------------------------
    problems = []
    used_names = {}
    for a, e in names.items():
        used_names.setdefault(e["name"], a)
    plan = []
    for a, v in merge:
        ak = f"0x{a:08x}"
        au = auth.get(ak)
        if au is None:
            problems.append(f"{ak}: no authorship entry")
            continue
        nm = au["name"]
        if nm in used_names and used_names[nm] != ak:
            problems.append(f"{ak}: name {nm} already used by {used_names[nm]}")
        if ak in manifest["functions"]:
            problems.append(f"{ak}: already in manifest")
        if ak in names:
            problems.append(f"{ak}: already in names.json")
        if au["confidence"] == "evidence":
            strs = [s for _va, s in facts.get(ak, {}).get("strs", [])]
            if not any(nm in s for s in strs):
                problems.append(f"{ak}: evidence name {nm} not in pool strings {strs}")
        module, grade, basis = restructure.attribute(a, direct)
        rel = restructure.module_file(module, a)
        plan.append({"addr": a, "extent": v["extent"],
                     "census": v["census_size"], "name": nm,
                     "confidence": au["confidence"], "summary": au["summary"],
                     "module": module, "grade": grade, "basis": basis,
                     "file": rel, "subsystems": subs.get(a, [])})
    # per-file overlap pre-check (existing manifest spans vs new spans)
    by_file = {}
    for key, ent in manifest["functions"].items():
        a = int(key, 16)
        span = ent.get("vma_span") or census_size.get(a, 0)
        by_file.setdefault(ent["file"], []).append((a, a + span, "existing"))
    for p in plan:
        by_file.setdefault(p["file"], []).append(
            (p["addr"], p["addr"] + p["extent"], "new"))
    for rel, spans in sorted(by_file.items()):
        spans.sort()
        for (s0, e0, k0), (s1, e1, k1) in zip(spans, spans[1:]):
            if s1 < e0 and (k0 == "new" or k1 == "new"):
                problems.append(
                    f"{rel}: span overlap {s0:#x}-{e0:#x} ({k0}) vs "
                    f"{s1:#x}-{e1:#x} ({k1})")
    for p in problems:
        print("PROBLEM:", p)
    if problems:
        print("validation failed; nothing written")
        return 1
    print("validation clean")
    if not apply:
        print("dry run; re-run with --apply")
        return 0

    # ---- write blocks ----------------------------------------------
    by_target = {}
    for p in plan:
        by_target.setdefault(p["file"], []).append(p)
    for rel, ps in sorted(by_target.items()):
        path = SRC / rel
        if not path.exists():
            print(f"NOTE: creating new module file {rel}")
            title = restructure.MODULES[ps[0]["module"]][0]
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(
                f"/*\n * {title} — module file (decomp/src/{rel}).\n *\n"
                " * Each function keeps its own .text.func_<addr> section;\n"
                " * tools/pipeline.py byte-compares every section against\n"
                " * the original image. See decomp/MODULES.md, STYLE.md.\n"
                " */\n    .thumb\n    .syntax unified\n"
                "    .fpu fpv4-sp-d16\n")
        blocks = []
        for p in sorted(ps, key=lambda x: x["addr"]):
            a = p["addr"]
            body = (STAGING / f"func_{a:08x}.S").read_text().rstrip("\n")
            body_lines = body.splitlines()
            if p["confidence"] == "evidence":
                strs = [s for _va, s in facts[f"0x{a:08x}"]["strs"]]
                hit = next(s for s in strs if p["name"] in s)
                naming = (f"the function's own literal pool references "
                          f"its name string '{hit}'")
            elif a == 0x082651F4:
                naming = ("own literal pool references the string "
                          "'bt_customer_config_get_gap_config' (possibly "
                          "a callee's name; cited as role evidence only); "
                          "systematic pattern name (STYLE.md)")
            else:
                naming = ("systematic pattern name from the "
                          "instruction/body pattern (STYLE.md); "
                          "no identity claimed")
            subs_txt = ", ".join(p["subsystems"]) or "high-interest set"
            blocks.append(
                "/*\n"
                f" * {p['name']} — flash 0x{a:08X} "
                f"(app+0x{a - APP_BASE:X}), {p['extent']} bytes "
                f"(code + literal pool; census extent {p['census']} B), "
                "non-leaf.\n"
                " *\n"
                f" * Behaviour: {p['summary']}\n"
                f" * Registers: {regs_line(body_lines)}; other clobbers "
                "per the body.\n"
                f" * Naming: {naming} [confidence: {p['confidence']}]\n"
                f" * High-interest: {subs_txt} — double-connection tag "
                "set (decomp/high-interest.md).\n"
                " *\n"
                " * Promoted by the VMA-linked route "
                "(tools/gen_asm_vma.py); verified byte-identical over "
                "the full span by\n"
                " * tools/pipeline.py. See decomp/STYLE.md.\n"
                " */\n"
                f"    .section .text.func_{a:08x}, \"ax\", %progbits\n"
                f"    .global {p['name']}\n"
                f"    .type {p['name']}, %function\n"
                f"{p['name']}:\n"
                f"    .global func_{a:08x}\n"
                f"    .type func_{a:08x}, %function\n"
                f"func_{a:08x}:\n"
                f"{body}\n"
                f"    .size {p['name']}, .-{p['name']}\n")
        with path.open("a") as fh:
            fh.write("\n" + "\n".join(blocks))
        print(f"{rel}: +{len(ps)} functions")

    # ---- manifest + names -------------------------------------------
    for p in plan:
        ak = f"0x{p['addr']:08x}"
        manifest["functions"][ak] = {
            "attribution": p["grade"], "basis": p["basis"],
            "file": p["file"], "module": p["module"],
            "symbol": f"func_{p['addr']:08x}", "vma_span": p["extent"]}
        if p["confidence"] == "evidence":
            strs = [s for _va, s in facts[ak]["strs"]]
            hit = next(s for s in strs if p["name"] in s)
            evidence = f"own literal pool references the name string '{hit}'"
        elif p["addr"] == 0x082651F4:
            evidence = ("own literal pool references "
                        "'bt_customer_config_get_gap_config' (possibly a "
                        "callee name; role evidence only)")
        else:
            evidence = "systematic pattern name from the body pattern"
        names[ak] = {
            "attribution": p["grade"], "confidence": p["confidence"],
            "evidence": evidence, "module": p["module"],
            "name": p["name"], "source": f"src/{p['file']}",
            "summary": p["summary"]}
    (SRC / "modules.json").write_text(
        json.dumps(manifest, indent=1, sort_keys=True))
    (DECOMP / "names.json").write_text(
        json.dumps(names, indent=1, sort_keys=True))
    print(f"manifest functions: {len(manifest['functions'])}; "
          f"names: {len(names)}")

    # ---- ledger promotion notes (demoted + resists) ------------------
    ledger = json.loads((DECOMP / "ledger.json").read_text())
    noted, missing = 0, []
    for a, what in DEMOTE.items():
        row = ledger["functions"].get(f"0x{a:08x}")
        if row is None:
            missing.append(a)
            continue
        row["promotion_note"] = (
            f"Task U: staging byte-compare PASS over {report[f'0x{a:08x}']['extent']} B, "
            f"but the Ghidra cross-check (build/ghidra_functions.txt) places "
            f"{what} inside the structural extent, i.e. the extent absorbs "
            "a neighbouring function; held at identified/bounded pending "
            "a trimmed-extent promotion.")
        noted += 1
    for a, why in RESIST.items():
        row = ledger["functions"].get(f"0x{a:08x}")
        if row is None:
            missing.append(a)
            continue
        row["promotion_note"] = f"Task U: VMA promotion resisted — {why}."
        noted += 1
    (DECOMP / "ledger.json").write_text(
        json.dumps(ledger, indent=1, sort_keys=True))
    print(f"ledger promotion_notes: {noted}; missing rows: "
          f"{[hex(x) for x in missing]}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
