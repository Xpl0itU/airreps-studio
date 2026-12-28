#!/usr/bin/env python3
"""fx_cov — Task FX: static reachability split for the
coverage-partial stays. For each such record, linear-
disassemble the adjudicated span and build the set of
in-span successor addresses (fall-through after every
instruction that can fall through, plus every static
branch/call target). An uncovered block that is in the
successor set is reachable in principle — its ceiling is
input formation / steering. An uncovered block that is
NOT any instruction's successor is statically
unreachable in-span: dead code, a table-dispatched
(tbb/tbh) target the linear sweep cannot resolve, or a
block entered only from outside the span (extent /
tail-entry shape). Output: fx-cov.json.
Run with the decomp-tools venv python."""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import cprobe  # noqa: E402

from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS  # noqa: E402
from capstone.arm import ARM_OP_IMM  # noqa: E402

MD = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
MD.detail = True
FLASH = cprobe.FLASH_OF_RAW0
NO_FALL = ("b", "b.w", "bx", "pop", "udf", "svc")


def main():
    pay = json.loads((HERE.parent / "adjudication-fx.json")
                     .read_text())
    raw = {}
    for k in range(3):
        raw.update(json.loads(
            (HERE.parent / f"adjudication-fx-raw-{k}.json")
            .read_text()))
    led = json.loads((DECOMP / "ledger.json").read_text())
    img = cprobe.IMAGE.read_bytes()
    out = {}
    for addr_s, e in sorted(pay.items()):
        if "coverage-partial" not in e["verdict"]:
            continue
        addr = int(addr_s, 16)
        size = led[addr_s]["size"]
        sc = e.get("size_correction")
        if sc:
            size = sc.get("adjudicated_span") or size
        code = img[addr - FLASH: addr - FLASH + size]
        succ = set()
        for ins in MD.disasm(code, addr):
            mn = ins.mnemonic
            if not (mn in NO_FALL or
                    (mn in ("mov", "ldr") and
                     ins.op_str.split(",")[0].strip() == "pc")):
                succ.add(ins.address + ins.size)
            if ins.operands and \
                    ins.operands[-1].type == ARM_OP_IMM and \
                    (mn.startswith("b") or mn in ("cbz", "cbnz")):
                succ.add(ins.operands[-1].imm)
        unc = [int(x, 16) for x in
               raw[addr_s]["blocks_uncovered"]]
        reach = [u for u in unc if u in succ or u == addr]
        stat = [u for u in unc if u not in succ and u != addr]
        out[addr_s] = {"uncovered": len(unc),
                       "reachable_in_span": len(reach),
                       "static_unreachable": len(stat)}
    (HERE.parent / "fx-cov.json").write_text(
        json.dumps(out, indent=1))
    tr = sum(v["reachable_in_span"] for v in out.values())
    ts = sum(v["static_unreachable"] for v in out.values())
    allr = sum(1 for v in out.values()
               if v["static_unreachable"] == 0)
    alls = sum(1 for v in out.values()
               if v["reachable_in_span"] == 0)
    print(f"coverage-partial records: {len(out)}")
    print(f"uncovered blocks: {tr + ts} — reachable-in-span "
          f"{tr}, statically unreachable {ts}")
    print(f"records all-reachable: {allr}, "
          f"all-static-unreachable: {alls}, mixed: "
          f"{len(out) - allr - alls}")


if __name__ == "__main__":
    main()
