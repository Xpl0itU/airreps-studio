#!/usr/bin/env python3
"""Generalised VMA tranche promotion (Task Y).

Extends the Task U route (tools/gen_asm_vma.py +
tools/merge_vma_tranche.py) into a repeatable tranche tool:

Selection modes, in programme priority order:
  --held      the 9 high-interest functions Task U held because their
              structural extents absorbed a neighbouring function.
              The extent is now capped at the neighbour's entry
              (Ghidra cross-check, build/ghidra_functions.txt); in
              every case the function's own literal pool ends exactly
              at the neighbour, so the trimmed span is the whole
              function and nothing else.
  --adjacent  remaining connection/RHO/AWS/profile-adjacent functions:
              census callees and callers of the 101-function
              high-interest tag set, most-adjacent first.
  --largest   largest-coverage wins: remaining census entries by
              census size, descending.

Guards (a candidate must pass all of them; failures are RESISTs,
recorded in the staging report, never forced):
  * the structural walk (gen_asm_vma.analyse) is capped at the next
    known function start — the minimum of the next census entry and
    the next Ghidra entry — so an extent can never absorb a
    neighbour again (the Task U failure mode);
  * no Ghidra function entry lies strictly inside the extent;
  * the extent does not overlap any already-promoted span;
  * the entry is independently corroborated: it is a Ghidra function
    entry, or census-confirmed (call target / root);
  * assemble + link at the real VMA + byte-compare over the full
    span (code + jump tables + pad + literal pool) is exact.
    This is a staging gate only — the ledger verdict still comes
    from tools/pipeline.py, run after the merge.

Naming follows STYLE.md: an evidence name only when the function's
own literal pool references that exact name string; otherwise a
pattern name from the held-tranche authorship table below, or
fn_<addr> [confidence: unresolved] for bulk tranches. Summaries for
bulk tranches state only mechanically-derived facts (callees, pool
strings); no identity is claimed.

Usage (decomp-tools venv python, for capstone):
  tranche_vma.py --held [--apply]
  tranche_vma.py --adjacent --limit N [--apply]
  tranche_vma.py --largest --limit N [--apply]
Without --apply: staging + report only (build/pipeline/tranche-y/).
With --apply: merge PASSes into the module tree + manifest + names.
"""
import argparse
import bisect
import json
import re
import struct
import sys
import tempfile
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent
SRC = DECOMP / "src"
STAGING = DECOMP / "build" / "pipeline" / "tranche-y"
APP_BASE = 0x081CA000
APP_END = APP_BASE + 0x19D000

sys.path.insert(0, str(HERE))
import gen_asm_vma as G  # noqa: E402
import pipeline as P  # noqa: E402
import restructure  # noqa: E402

# Task U held set: addr -> neighbouring function entry the untrimmed
# extent absorbed (merge_vma_tranche.DEMOTE).
HELD = {
    0x08273CDC: 0x08273D44,
    0x08277E0C: 0x08277E78,
    0x0828BC80: 0x0828BCBC,
    0x0828D568: 0x0828D684,
    0x0828D7DC: 0x0828D80C,
    0x0829271C: 0x082927A0,
    0x08293718: 0x08293850,
    0x08295D64: 0x08295DF8,
    0x08296754: 0x0829678C,
}

# Authorship for the held tranche. Names/summaries start from
# tools/task_u_authorship.json but are corrected where the trimmed
# body shows the Task U summary described the absorbed neighbour:
#  - 0x0829271C: the bt_avrcp_partner_set_rho_data name string sits in
#    the neighbour's pool (0x082927A0), not this function's, so the
#    evidence name does not belong here; pattern name instead.
#  - 0x08296754: the aws_mce_lib_vern strings sit in the two constant
#    getters after it; the trimmed body is a callback-table walk.
#  - 0x08293718: 312 B trimmed, not 832 B.
HELD_AUTH = {
    0x08273CDC: ("gap_le_adv_config__08273cdc", "pattern",
                 "GAP LE advertising configuration helper: logs, validates "
                 "the configuration argument and applies the advertising "
                 "parameters (copy via 0x08283798, helper 0x0826BFB0)."),
    0x08277E0C: ("bt_gap_send_auth_operation", "evidence",
                 "Sends a GAP authentication operation for a connection: "
                 "builds the auth request from the connection record and "
                 "submits it through the CM helpers (0x0826C668, "
                 "0x082824B0)."),
    0x0828BC80: ("bt_hfp_util_alloc_channel", "evidence",
                 "Allocates an HFP channel block from the HFP channel "
                 "pool (0x082828F4) and initialises it; logs through "
                 "the '][HFP]' module strings."),
    0x0828D568: ("bt_hsp_rho_update_context", "evidence",
                 "HSP profile's RHO context update: packs the HSP "
                 "channel state into the RHO context block during a "
                 "role handover (the HSP library's per-profile "
                 "rho_update_context callback)."),
    0x0828D7DC: ("bt_a2dp_remove_a2dp_node", "evidence",
                 "Removes an A2DP stream node from the A2DP list and "
                 "releases its resources (helper 0x0828298C)."),
    0x0829271C: ("rho_data_forward__0829271c", "pattern",
                 "Forwards profile RHO data into the L2CAP RHO context "
                 "update (bt_l2cap_rho_update_context_internal "
                 "0x0827CBD8, type 0x40) for each of two profile "
                 "records fetched via 0x082914AC. The "
                 "bt_avrcp_partner_set_rho_data name string is "
                 "referenced by the following function (0x082927A0), "
                 "not by this one."),
    0x08293718: ("profile_msg_send__08293718", "pattern",
                 "Profile message builder/sender (312 B trimmed): "
                 "assembles a profile event message (message id 0x110E "
                 "at the head of the body) from the connection struct "
                 "and posts it through the message layer "
                 "(0x082832D0/0x082832EC)."),
    0x08295D64: ("aws_mce_partner_state_query__08295d64", "pattern",
                 "Queries the AWS partner state for the RHOS layer: "
                 "reads the AWS global partner bytes (+8, where 0x40 "
                 "marks the AWS link up, and +9), consults the channel "
                 "table (id 0xD via 0x08282898) and returns a status "
                 "word. The RHOS retry check (0x081FA390) calls this "
                 "and treats the return value 0x03FFFFFA as 'partner "
                 "present'."),
    0x08296754: ("callback_table_dispatch__08296754", "pattern",
                 "Walks a 0x58-byte table of 8-byte {key, callback} "
                 "records (table base from its literal pool) and "
                 "invokes the callback whose key matches the first "
                 "argument, returning its result. The "
                 "[aws_mce_lib_vern] strings belong to the two "
                 "constant getters that follow it (0x0829678C, "
                 "0x08296794)."),
}

NAME_RE = re.compile(r"^(bt|aws|gap|rhos|hf|sink|profile|a2dp|avrcp|hfp|hsp)"
                     r"[a-z0-9_]*[a-z0-9]$")


def load_state():
    census = json.loads(P.CENSUS.read_text())["functions"]
    cen = {f["address"]: f for f in census}
    ledger = json.loads(P.LEDGER.read_text())["functions"]
    manifest = json.loads((SRC / "modules.json").read_text())
    names = json.loads((DECOMP / "names.json").read_text())
    ghidra = {}
    gh_path = DECOMP / "build" / "ghidra_functions.txt"
    if gh_path.exists():
        for line in gh_path.read_text().splitlines():
            parts = line.split()
            if len(parts) >= 3:
                ghidra[int(parts[0], 16)] = int(parts[2], 16)
    return cen, ledger, manifest, names, ghidra


def promoted_spans(manifest, cen):
    spans = []
    for key, ent in manifest["functions"].items():
        a = int(key, 16)
        span = ent.get("vma_span") or cen.get(a, {}).get("size", 0)
        spans.append((a, a + span))
    return sorted(spans)


def pool_strings(an, image):
    out = []
    for pa, w in sorted(an["pool"].items()):
        if w != 4:
            continue
        v = struct.unpack("<I", G.img_bytes(image, pa, 4))[0] & ~1
        off = v - P.FLASH_OF_RAW0
        if not (0 <= off < len(image)):
            continue
        end = image.find(b"\x00", off, off + 160)
        if end < 0:
            continue
        try:
            t = image[off:end].decode()
        except UnicodeDecodeError:
            continue
        if t and all(32 <= ord(c) < 127 for c in t):
            out.append(t)
    return out


def attempt(addr, cen, image, cap, ghidra, spans, workdir):
    """Returns (lines, analysis, strings) or raises G.Resist."""
    entry = cen[addr]
    # Held entries are corroborated by the high-interest tag set and
    # their Task U staging PASS; 0x0828D568 additionally carries its
    # own name string in its pool (Ghidra missed the entry entirely).
    if (addr not in HELD and addr not in ghidra
            and entry["confidence"] != "confirmed"):
        raise G.Resist(f"uncorroborated entry (confidence "
                       f"{entry['confidence']}, no Ghidra function)")
    lines, an = G.promote_candidate(addr, entry, image, cap, workdir)
    end = addr + an["extent"]
    if cap is not None and end > cap:
        raise G.Resist(f"extent {an['extent']} overruns next function "
                       f"start 0x{cap:08X}")
    inside = [g for g in ghidra if addr < g < end]
    if inside:
        raise G.Resist(f"Ghidra function 0x{min(inside):08X} inside extent")
    for s, e in spans:
        if addr < e and s < end:
            raise G.Resist(f"extent overlaps promoted span "
                           f"0x{s:08X}-0x{e:08X}")
    return lines, an, pool_strings(an, image)


def select(mode, limit, cen, ledger, manifest=None):
    promoted = {int(k, 16) for k, v in ledger.items()
                if v["tier"] == "byte-identical-recompiled"}
    if manifest:
        promoted |= {int(k, 16) for k in manifest["functions"]}
    if mode == "held":
        return [a for a in sorted(HELD) if a not in promoted]
    if mode == "adjacent":
        tags = json.loads((DECOMP / "tags-high-interest.json").read_text())
        hi = set()
        for items in tags["subsystems"].values():
            for it in items:
                hi.add(int(it["address"], 16))
        adj = Counter()
        for a in hi:
            row = ledger.get(f"0x{a:08x}")
            if row:
                for c in row.get("calls", []):
                    if c in cen and c not in hi:
                        adj[c] += 1
        for f in cen.values():
            if f["address"] in hi:
                continue
            hits = sum(1 for c in f["calls"] if c in hi)
            if hits:
                adj[f["address"]] += hits
        cand = [a for a in adj if a not in promoted
                and ledger[f"0x{a:08x}"]["tier"] == "identified/bounded"]
        cand.sort(key=lambda a: (-adj[a], -cen[a]["size"]))
        return cand[:limit] if limit else cand
    # largest
    cand = [f["address"] for f in cen.values()
            if f["address"] not in promoted
            and ledger[f"0x{f['address']:08x}"]["tier"]
            == "identified/bounded"]
    cand.sort(key=lambda a: -cen[a]["size"])
    return cand[:limit] if limit else cand


def regs_line(body_lines):
    push = ret = None
    for ln in body_lines:
        s = ln.strip()
        if push is None and re.match(r"push(\.w)?\s", s):
            push = s
        if re.search(r"\bpop(\.w)?\s.*\bpc\b", s):
            ret = s
    if push and ret:
        return (f"saves {push.split(None, 1)[1]}; returns via "
                f"{ret.split(None, 1)[1]}")
    if push:
        return f"saves {push.split(None, 1)[1]}; returns per the body"
    return "in/out: per the instruction sequence in the body"


def authorship(addr, an, strings, used_names):
    if addr in HELD_AUTH:
        return HELD_AUTH[addr]
    for s in strings:
        if NAME_RE.match(s) and s not in used_names:
            return (s, "evidence",
                    "Non-leaf function whose own literal pool references "
                    f"its name string '{s}'; body promoted asm-exact, "
                    "behaviour per the instruction sequence.")
    exts = ", ".join(f"0x{t:08X}" for t in sorted(an["externs"])[:8])
    strs = "; ".join(f"'{s}'" for s in strings[:4])
    summary = ("Non-leaf function promoted asm-exact; identity not yet "
               "established. "
               + (f"Calls/branches to {exts}. " if exts else "")
               + (f"Literal pool references {strs}." if strs else
                  "No pool strings."))
    return (f"fn_{addr:08x}", "unresolved", summary)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--held", action="store_true")
    ap.add_argument("--adjacent", action="store_true")
    ap.add_argument("--largest", action="store_true")
    ap.add_argument("--limit", type=int, default=0,
                    help="max candidates attempted (0 = all selected)")
    ap.add_argument("--target", type=int, default=0,
                    help="stop after this many PASSes (0 = no target)")
    ap.add_argument("--apply", action="store_true")
    args = ap.parse_args()
    mode = ("held" if args.held else
            "adjacent" if args.adjacent else "largest")

    cen, ledger, manifest, names, ghidra = load_state()
    image = P.IMAGE.read_bytes()
    census_starts = sorted(cen)
    ghidra_starts = sorted(ghidra)
    spans = promoted_spans(manifest, cen)
    used_names = {e["name"] for e in names.values()}

    todo = select(mode, args.limit, cen, ledger, manifest)
    print(f"{mode}: {len(todo)} candidates")
    STAGING.mkdir(parents=True, exist_ok=True)
    report = {}
    passes = []
    with tempfile.TemporaryDirectory() as td:
        wd = Path(td)
        for a in todo:
            if args.target and len(passes) >= args.target:
                break
            caps = []
            i = bisect.bisect_right(census_starts, a)
            if i < len(census_starts):
                caps.append(census_starts[i])
            j = bisect.bisect_right(ghidra_starts, a)
            if j < len(ghidra_starts):
                caps.append(ghidra_starts[j])
            if a in HELD:
                caps.append(HELD[a])
            cap = min(caps) if caps else None
            try:
                lines, an, strings = attempt(a, cen, image, cap, ghidra,
                                             spans, wd)
            except G.Resist as e:
                report[f"0x{a:08x}"] = {"verdict": "RESIST",
                                        "reason": str(e),
                                        "census_size": cen[a]["size"],
                                        "mode": mode}
                print(f"0x{a:08X}: RESIST {e}")
                continue
            (STAGING / f"func_{a:08x}.S").write_text(
                "\n".join(lines) + "\n")
            report[f"0x{a:08x}"] = {
                "verdict": "PASS", "extent": an["extent"],
                "census_size": cen[a]["size"], "mode": mode,
                "pool_words": len(an["pool"]),
                "externs": sorted(f"0x{t:08x}" for t in an["externs"]),
                "strings": strings}
            passes.append((a, an, strings))
            spans.append((a, a + an["extent"]))
            spans.sort()
            print(f"0x{a:08X}: PASS extent={an['extent']} "
                  f"(census {cen[a]['size']})")
    rep_path = STAGING / f"report-{mode}.json"
    if rep_path.exists():
        old = json.loads(rep_path.read_text())
        old.update(report)
        report = old
    rep_path.write_text(json.dumps(report, indent=1, sort_keys=True))
    nbytes = sum(an["extent"] for _, an, _ in passes)
    print(f"{mode}: {len(passes)} PASS ({nbytes} B), "
          f"{sum(1 for r in report.values() if r['verdict'] == 'RESIST')}"
          f" RESIST in report")
    if not args.apply or not passes:
        return 0

    # ---- merge ------------------------------------------------------
    census_list = list(cen.values())
    direct = restructure.direct_string_evidence(census_list, image)
    plan = []
    for a, an, strings in passes:
        ak = f"0x{a:08x}"
        if ak in manifest["functions"]:
            print(f"SKIP {ak}: already in manifest")
            continue
        name, confidence, summary = authorship(a, an, strings, used_names)
        used_names.add(name)
        module, grade, basis = restructure.attribute(a, direct)
        rel = restructure.module_file(module, a)
        plan.append({"addr": a, "extent": an["extent"],
                     "census": cen[a]["size"], "name": name,
                     "confidence": confidence, "summary": summary,
                     "module": module, "grade": grade, "basis": basis,
                     "file": rel, "strings": strings, "mode": mode})
    by_target = {}
    for p in plan:
        by_target.setdefault(p["file"], []).append(p)
    for rel, ps in sorted(by_target.items()):
        path = SRC / rel
        if not path.exists():
            title = restructure.MODULES[ps[0]["module"]][0]
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(
                f"/*\n * {title} — module file (decomp/src/{rel}).\n *\n"
                " * Each function keeps its own .text.func_<addr> section;\n"
                " * tools/pipeline.py byte-compares every section against\n"
                " * the original image. See decomp/MODULES.md, STYLE.md.\n"
                " */\n    .thumb\n    .syntax unified\n"
                "    .fpu fpv4-sp-d16\n")
            print(f"NOTE: creating new module file {rel}")
        blocks = []
        for p in sorted(ps, key=lambda x: x["addr"]):
            a = p["addr"]
            body = (STAGING / f"func_{a:08x}.S").read_text().rstrip("\n")
            if p["confidence"] == "evidence":
                naming = ("the function's own literal pool references "
                          f"its name string '{p['name']}'")
            elif p["confidence"] == "pattern":
                naming = ("systematic pattern name from the "
                          "instruction/body pattern (STYLE.md); "
                          "no identity claimed")
            else:
                naming = ("identity not yet established (STYLE.md); "
                          "signature/callees per the body")
            origin = ("Task Y held-tranche trimmed-extent promotion"
                      if p["mode"] == "held" else
                      f"Task Y {p['mode']} tranche promotion")
            blocks.append(
                "/*\n"
                f" * {p['name']} — flash 0x{a:08X} "
                f"(app+0x{a - APP_BASE:X}), {p['extent']} bytes "
                f"(code + literal pool; census extent {p['census']} B), "
                "non-leaf.\n"
                " *\n"
                f" * Behaviour: {p['summary']}\n"
                f" * Registers: {regs_line(body.splitlines())}; other "
                "clobbers per the body.\n"
                f" * Naming: {naming} [confidence: {p['confidence']}]\n"
                " *\n"
                f" * {origin} by the VMA-linked route "
                "(tools/tranche_vma.py over tools/gen_asm_vma.py, "
                "extent capped at the next known function start);\n"
                " * verified byte-identical over the full span by\n"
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
    for p in plan:
        ak = f"0x{p['addr']:08x}"
        manifest["functions"][ak] = {
            "attribution": p["grade"], "basis": p["basis"],
            "file": p["file"], "module": p["module"],
            "symbol": f"func_{p['addr']:08x}", "vma_span": p["extent"]}
        if p["confidence"] == "evidence":
            evidence = ("own literal pool references the name string "
                        f"'{p['name']}'")
        elif p["confidence"] == "pattern":
            evidence = "systematic pattern name from the body pattern"
        else:
            evidence = "identity not yet established"
        names[ak] = {"attribution": p["grade"],
                     "confidence": p["confidence"],
                     "evidence": evidence, "module": p["module"],
                     "name": p["name"], "source": f"src/{p['file']}",
                     "summary": p["summary"]}
    (SRC / "modules.json").write_text(
        json.dumps(manifest, indent=1, sort_keys=True))
    (DECOMP / "names.json").write_text(
        json.dumps(names, indent=1, sort_keys=True))
    print(f"merged {len(plan)}; manifest {len(manifest['functions'])}; "
          f"names {len(names)}")
    print("run tools/pipeline.py for the ledger verdict")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
