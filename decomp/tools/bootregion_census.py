#!/usr/bin/env python3
"""Boot-region census (evidence side — feeds the source generator).

Runs over the recovered reconstruction (decomp/build/bootregion/
reconstruction.bin) and characterises the code extent
[0x3000, 0xC4F0) of flash phys [0, 0x14000):

  * the string table extent — measured by parsing consecutive
    NUL-terminated printable strings from 0x918C until the parse
    fails (the table is dense rodata; code resumes after it);
  * the trailing data block — measured from the end: the version
    stamps and tables at [?, 0xC4F0); its start is the first
    offset after the last function span that reaches it;
  * function entries — the region entry (0x3000), every in-region
    BL target, and every push/stmdb-with-lr site outside the
    data extents;
  * function spans — each entry owns the bytes up to the next
    boundary (next entry or data extent), so the spans + data
    extents + erased extents partition the region exactly;
  * per-function calls (BL targets), literal-pool presence and
    the uncertain (ambiguous-hole) bytes inside the span.

Output: decomp/census-bootregion.json, schema mirroring
decomp/census-s865.json ({summary, functions[]}), plus a
"layout" section the source generator consumes. Confidence is
"bounded" (span-partition census), not "confirmed": entries are
evidence-based but span ends are partition boundaries, the same
honesty tier as the app census's heuristic functions.

Usage: bootregion_census.py [--dir decomp/build/bootregion]
"""
import argparse
import json
import sys
from pathlib import Path

from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS, CS_OP_IMM, CS_OP_MEM

HERE = Path(__file__).resolve().parent
XIP = 0x08000000
CODE_LO, CODE_HI = 0x3000, 0xC4F0
STRINGS_START = 0x918C

md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
md.detail = True


def string_table_end(region):
    off = STRINGS_START
    while off < CODE_HI:
        end = region.find(b"\x00", off)
        if end < 0 or end == off:
            break
        s = region[off:end]
        if not all(0x20 <= b <= 0x7E or b in (0x0D, 0x0A, 0x09) for b in s):
            break
        off = end + 1
    return off


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--dir", type=Path, default=HERE.parent / "build" / "bootregion")
    ap.add_argument("--out", type=Path, default=HERE.parent / "census-bootregion.json")
    args = ap.parse_args()

    region = (args.dir / "reconstruction.bin").read_bytes()
    holes = json.loads((args.dir / "holes.json").read_text())["holes"]
    uncertain = {h["offset"] for h in holes if h["status"] == "ambiguous"}

    # Sweep decode.
    lat = {}
    off = CODE_LO
    while off < CODE_HI:
        insns = list(md.disasm(region[off:off + 4], XIP + off))
        if not insns:
            off += 2
            continue
        lat[off] = insns[0]
        off += insns[0].size

    str_end = string_table_end(region)
    data_extents = [{"kind": "strings", "start": STRINGS_START, "end": str_end}]

    def in_data(o):
        return any(d["start"] <= o < d["end"] for d in data_extents)

    # Entries.
    entries = {CODE_LO}
    calls = {}
    for o, ins in lat.items():
        if in_data(o):
            continue
        if ins.mnemonic == "bl" and ins.operands and ins.operands[0].type == CS_OP_IMM:
            t = ins.operands[0].imm - XIP
            if CODE_LO <= t < CODE_HI and not in_data(t):
                entries.add(t)
                calls.setdefault(o, set()).add(t)
        if ins.mnemonic in ("push", "stmdb") and "lr" in ins.op_str:
            entries.add(o)
    entries = sorted(entries)

    # Trailing data block: the last entry whose span would run
    # into the version/table block. Find the largest offset T such
    # that [T, CODE_HI) contains no entry and no BL target and the
    # bytes from T parse as data (the block holds the version
    # strings); operationally: walk entries from the end — the
    # block starts at the end of the last function that contains
    # a return instruction before the block. We approximate with:
    # the last entry + its decoded extent (to its first return)
    # + trailing pool; anything past the final function's pool
    # end with no entries is the block.
    def func_extent_end(entry, limit):
        o = entry
        end = entry
        while o < limit:
            ins = lat.get(o)
            if ins is None:
                break
            end = o + ins.size
            if (ins.mnemonic in ("pop", "ldmia") and "pc" in ins.op_str) or \
               (ins.mnemonic == "bx" and ins.op_str.strip() == "lr"):
                # extend over trailing literal pool words referenced
                # by this function's ldr-literals and lying right here
                pool_end = end
                for oo in range(entry, end, 2):
                    i2 = lat.get(oo)
                    if i2 and i2.mnemonic.startswith("ldr") and "[pc" in i2.op_str:
                        for op in i2.operands:
                            if op.type == CS_OP_MEM:
                                ea = ((i2.address + 4) & ~3) + op.mem.disp - XIP
                                if end <= ea < limit:
                                    pool_end = max(pool_end, ea + 4)
                return pool_end
            o += ins.size
        return end

    last = entries[-1]
    last_end = func_extent_end(last, CODE_HI)
    if last_end < CODE_HI:
        data_extents.append({"kind": "trailing-data", "start": last_end,
                             "end": CODE_HI})
    data_extents.sort(key=lambda d: d["start"])

    # Spans by partition.
    bounds = sorted({CODE_LO, CODE_HI} | set(entries) |
                    {d["start"] for d in data_extents} |
                    {d["end"] for d in data_extents})
    functions = []
    for e in entries:
        nxt = min(b for b in bounds if b > e)
        span_calls = sorted({t for site, ts in calls.items()
                             if e <= site < nxt for t in ts})
        fns_uncertain = sorted(u for u in uncertain if e <= u < nxt)
        has_pool = False
        o = e
        while o < nxt:
            ins = lat.get(o)
            if ins is None:
                o += 2
                continue
            if ins.mnemonic.startswith("ldr") and "[pc" in ins.op_str:
                has_pool = True
            o += ins.size
        # leaf = no BL in span
        functions.append({
            "address": XIP + e,
            "size": nxt - e,
            "leaf": not span_calls,
            "calls": [XIP + t for t in span_calls],
            "called_by_sites": 0,
            "evidence": ["entry"] if e == CODE_LO else
                        (["bl-target"] if any(e in ts for ts in calls.values())
                         else ["prologue"]),
            "confidence": "bounded",
            "pointer_refs": 0,
            "has_literal_pool": has_pool,
            "name": f"boot_{XIP + e:08x}",
            "caller_count": 0,
            "uncertain_bytes": fns_uncertain,
        })
    for f in functions:
        for t in f["calls"]:
            for g in functions:
                if g["address"] == t:
                    g["caller_count"] += 1

    # Gap sweep: any interval of the code extent owned by neither
    # a function span nor a declared data extent (e.g. the pattern
    # tables between the string table and the next function) is a
    # measured data extent of its own — the partition must cover
    # the extent exactly or the source build would silently zero it.
    items = sorted([(f["address"] - XIP, f["address"] - XIP + f["size"])
                    for f in functions] +
                   [(d["start"], d["end"]) for d in data_extents])
    cursor = CODE_LO
    for s, e in items:
        if s > cursor:
            data_extents.append({"kind": "gap-data", "start": cursor, "end": s})
        cursor = max(cursor, e)
    if cursor < CODE_HI:
        data_extents.append({"kind": "gap-data", "start": cursor, "end": CODE_HI})
    data_extents.sort(key=lambda d: d["start"])

    layout = {
        "region": {"phys_base": 0, "length": 0x14000, "xip_base": XIP},
        "registry": {"start": 0, "end": 0x240,
                     "note": "records + DUMMYEND terminator; source asset "
                             "decomp/src/data/bootregion-registry.json"},
        "erased": [{"start": 0x240, "end": CODE_LO},
                   {"start": CODE_HI, "end": 0x14000}],
        "code": {"start": CODE_LO, "end": CODE_HI},
        "data_extents_in_code": data_extents,
        "functions_partition_code": True,
    }
    summary = {
        "segment": {"base": XIP, "length": CODE_HI - CODE_LO,
                    "raw_offset": CODE_LO,
                    "image": "bootregion reconstruction (S865)"},
        "function_count_total": len(functions),
        "leaf_count": sum(1 for f in functions if f["leaf"]),
        "uncertain_bytes_total": len(uncertain),
        "uncertain_bytes_in_code": sum(len(f["uncertain_bytes"]) for f in functions),
        "data_extents": data_extents,
    }
    out = {"summary": summary, "layout": layout, "functions": functions}
    args.out.write_text(json.dumps(out, indent=1) + "\n")
    print(f"functions: {len(functions)} (leaves {summary['leaf_count']})")
    print(f"string table: [0x{STRINGS_START:x}, 0x{str_end:x})")
    for d in data_extents:
        print(f"data extent: {d['kind']} [0x{d['start']:x}, 0x{d['end']:x})")
    print(f"uncertain bytes in code spans: {summary['uncertain_bytes_in_code']}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
