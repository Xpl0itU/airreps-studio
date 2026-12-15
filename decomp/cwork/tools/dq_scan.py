#!/usr/bin/env python3
"""dq_scan — Task DQ item 3 prologue-scan re-extent.

For each deferred fragment in fragments-dp.json: the enclosing
function starts at the fragment's recorded enclosing row, or at
the greatest ledger boundary below the fragment. A start counts
as a function start only if its first instruction is a plausible
prologue (push / push.w / stmdb sp! / sub sp,#imm / mov with a
stack adjustment pattern). The unit extent runs from the start
through the later of (start + ledger size, fragment + ledger
size). Prints a table sorted by span; writes dq/scan.json.
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import cprobe  # noqa: E402
import gen_band  # noqa: E402

IMG = cprobe.IMAGE.read_bytes()
LED = json.loads((DECOMP / "ledger.json").read_text())
FRAGS = json.loads((DECOMP / "cwork/fragments-dp.json").read_text())
ADDRS = sorted(int(a, 16) for a in LED.keys())

PROLOGUES = ("push", "push.w", "stmdb", "sub", "str")


def first_insn(addr):
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    got = list(md.disasm(IMG[addr - cprobe.FLASH_OF_RAW0:
                             addr - cprobe.FLASH_OF_RAW0 + 8],
                         addr, count=2))
    return got


def is_prologue(addr):
    ins = first_insn(addr)
    if not ins:
        return False, "undecodable"
    i = ins[0]
    if i.mnemonic in ("push", "push.w"):
        return True, f"{i.mnemonic} {i.op_str}"
    if i.mnemonic == "stmdb" and "sp!" in i.op_str:
        return True, f"{i.mnemonic} {i.op_str}"
    if i.mnemonic == "sub" and i.op_str.startswith("sp, sp"):
        return True, f"{i.mnemonic} {i.op_str}"
    if i.mnemonic in ("str", "str.w") and "[sp" in i.op_str and \
            len(ins) > 1 and ins[1].mnemonic in ("push", "push.w",
                                                 "sub"):
        return True, f"{i.mnemonic} {i.op_str}; {ins[1].mnemonic}"
    return False, f"{i.mnemonic} {i.op_str}"


def prev_boundary(addr):
    import bisect
    k = bisect.bisect_left(ADDRS, addr)
    return ADDRS[k - 1] if k else None


def main():
    rows = []
    for r in FRAGS["fragments"]:
        if not r["dp_disposition"].startswith("deferred"):
            continue
        frag = int(r["frag"], 16)
        frow = LED[r["frag"]]
        fend = frag + frow["size"]
        start = int(r["enclosing"], 16) if r["enclosing"] \
            else prev_boundary(frag)
        srow = LED[f"0x{start:08x}"]
        send = start + srow["size"]
        end = max(send, fend)
        ok, why = is_prologue(start)
        rows.append({"frag": r["frag"], "shape": r["shape"],
                     "enclosing": r["enclosing"],
                     "start": f"0x{start:08x}", "end": f"0x{end:08x}",
                     "span": end - start, "prologue": ok,
                     "prologue_insn": why,
                     "start_tier": srow.get("tier"),
                     "start_conv": (srow.get("c_conversion") or {})
                     .get("form")})
    rows.sort(key=lambda x: x["span"])
    out = DECOMP / "cwork/dq/scan.json"
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(json.dumps(rows, indent=1))
    for r in rows:
        print(f"{r['frag']} span={r['span']:6d} start={r['start']} "
              f"pro={r['prologue']!s:5} conv={r['start_conv']} "
              f"tier={r['start_tier']} :: {r['prologue_insn']}")


if __name__ == "__main__":
    main()
