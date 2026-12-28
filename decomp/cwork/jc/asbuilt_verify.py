#!/usr/bin/env python3
"""JC2 as-built verification for placed Rust records.

Raw relocatable-object bytes are NOT the linked bytes (the link
resolves ext_<addr> bindings), so the checks are:
 1. segment.bin slice == segment.elf section bytes (extraction
    integrity of the binary leg);
 2. segment slice differs from the build object's raw .text only
    inside that object's relocation sites (readelf -r) — the link
    patched exactly the declared bindings, nothing else;
 3. informational: build object vs the independent JC census
    object (sources edited after the census legitimately differ;
    the build object is the artefact of record).
Behavioural standing is each record's IR formed-chain proof.
"""
import json
import re
import subprocess
import sys

TC = ("/home/hatch/workspace/airreps/decomp-tools/"
      "arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi/bin")
OBJDUMP = f"{TC}/arm-none-eabi-objdump"
READELF = f"{TC}/arm-none-eabi-readelf"
WT = "/home/hatch/workspace/airreps/jc2-wt/decomp"
MAIN = "/home/hatch/workspace/airreps/fork-rewrite/decomp"
OUT = f"{WT}/build/segment/865-custom"
BASE = 0x081CA000

report = json.load(open(f"{OUT}/report.json"))
seg = open(f"{OUT}/segment.bin", "rb").read()
cen = json.load(open(f"{WT}/census-s865.json"))
sizes = {f["address"]: f["size"] for f in cen["functions"]}
adj = {int(a, 16): new
       for a, old, new in report["span_adjustments_census_to_section"]}
census_rows = {}
for line in open(f"{MAIN}/cwork/jc/census-rows.jsonl"):
    row = json.loads(line)
    census_rows[int(row["addr"], 16)] = row


def section_bytes(tool_out):
    data = bytearray()
    for line in tool_out.splitlines():
        m = re.match(r"\s*[0-9a-f]+ ((?:[0-9a-f]{2,8} )+) ", line)
        if m:
            for tok in m.group(1).split():
                data += bytes.fromhex(tok)
    return bytes(data)


def obj_section(obj, section):
    out = subprocess.run([OBJDUMP, "-s", "-j", section, obj],
                         capture_output=True, text=True).stdout
    return section_bytes(out)


def reloc_offsets(obj):
    out = subprocess.run([READELF, "-r", obj],
                         capture_output=True, text=True).stdout
    offs = []
    for line in out.splitlines():
        m = re.match(r"([0-9a-f]{8})\s", line.strip())
        if m:
            offs.append(int(m.group(1), 16))
    return offs


ok = bad = census_same = census_diff = 0
problems = []
for x in report["rust_ports"]["placed"]:
    if "not_placed" in x:
        continue
    addr = int(x["addr"], 16)
    entry = x["entry"]
    size = adj.get(addr, sizes[addr])
    in_seg = seg[addr - BASE:addr - BASE + size]
    in_elf = obj_section(f"{OUT}/segment.elf", f".text.{entry}")
    obj_name = re.sub(r"[^A-Za-z0-9]+", "_", x["source"]) + ".o"
    obj = f"{OUT}/obj/{obj_name}"
    raw = obj_section(obj, f".text.{entry}")
    crow = census_rows[addr]
    cobj = (f"{MAIN}/cwork/jc/obj/"
            + crow["source"].rsplit("/", 1)[-1].replace(".rs", ".o"))
    craw = obj_section(cobj, f".text.{entry}")
    if craw == raw:
        census_same += 1
    else:
        census_diff += 1
    if in_seg != in_elf or len(in_seg) != size or len(raw) != size:
        bad += 1
        problems.append((x["addr"], "ELF/bin slice mismatch"))
        continue
    offs = reloc_offsets(obj)
    diffs = [i for i in range(size) if in_seg[i] != raw[i]]
    uncovered = [i for i in diffs
                 if not any(o <= i < o + 4 for o in offs)]
    if uncovered:
        bad += 1
        problems.append((x["addr"],
                         f"{len(uncovered)} diff bytes outside "
                         f"relocation sites, first at {uncovered[0]}"))
    else:
        ok += 1
print(f"as-built verification: {ok} OK, {bad} BAD "
      f"(of {ok + bad} placed Rust records)")
print(f"census-object comparison (informational): {census_same} "
      f"identical, {census_diff} differ (post-census source edits)")
for a, why in problems:
    print("BAD", a, why)
sys.exit(1 if bad else 0)
