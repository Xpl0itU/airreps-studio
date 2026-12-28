#!/usr/bin/env python3
"""fx_classify — Task FX: static pre-classification of the
2,552 FV no-comparable band-4 rows BEFORE the formed-input
run, so seeder ceilings are quantified across the whole
population from the classifier instead of discovered
record by record.

Per record (capstone linear sweep only — no emulation):
  * ft_formed.derive() input structure: arg accesses,
    fields (pointer/scalar/dynamic), globals, fnptr /
    depth3 flags;
  * the predicted no-comparable ceiling shape, using the
    same decision order as ft_assemble.classify_stay's
    zero-comparable branch;
  * span exit shape (linear scan): does the span contain
    a restoring return (pop {..pc} / bx lr / mov|ldr pc)?
    Which r4-r11 does it write? A span with no restoring
    return that writes callee-saved registers is at risk
    of the FW fragment exit-state shape if its formed
    cases diverge.
Output: fx-classify.json in cwork + printed counts.
Run with the decomp-tools venv python."""
import importlib.util
import json
import sys
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import cprobe  # noqa: E402


def _load(name, fn):
    spec = importlib.util.spec_from_file_location(name, HERE / fn)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


ft = _load("ft_formed", "ft_formed.py")

from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS  # noqa: E402
from capstone.arm import ARM_OP_REG  # noqa: E402

MD = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
MD.detail = True
FLASH = cprobe.FLASH_OF_RAW0


def ceiling_shape(st):
    """ft_assemble.classify_stay's zero-comparable decision
    order, applied to the derived structure alone."""
    fl = st["flags"]
    if fl["fnptr"]:
        return "fnptr-field"
    if fl["depth3"]:
        return "depth>=3"
    if st["n_accesses"] == 0 and not st["globals"]:
        return "no-structure"
    if st["n_accesses"] == 0 and st["globals"]:
        return "global-relation"
    if any(v.get("dyn") for v in st["args"].values()):
        return "dynamic-offset-walk"
    return "sentinel/length-relation"


def span_shape(addr, size, img):
    code = img[addr - FLASH: addr - FLASH + size]
    has_return = False
    writes = set()
    for ins in MD.disasm(code, addr):
        mn, ops = ins.mnemonic, ins.op_str
        if mn == "pop" and "pc" in ops:
            has_return = True
        if mn == "bx" and ops.strip() == "lr":
            has_return = True
        if mn in ("mov", "ldr") and \
                ops.split(",")[0].strip() == "pc":
            has_return = True
        if ins.operands:
            o0 = ins.operands[0]
            if o0.type == ARM_OP_REG:
                rn = ins.reg_name(o0.reg)
                if rn in {f"r{i}" for i in range(4, 12)} and \
                        mn not in ("cmp", "cmn", "tst", "str",
                                   "strb", "strh", "push"):
                    writes.add(rn)
    return {"has_restoring_return": has_return,
            "r4_11_written": sorted(writes)}


def main():
    fv = json.loads((HERE.parent / "adjudication-fv.json")
                    .read_text())
    pop = sorted(a for a, e in fv.items()
                 if "no-comparable" in (e.get("verdict") or ""))
    led = json.loads((DECOMP / "ledger.json").read_text())
    img = cprobe.IMAGE.read_bytes()
    out = {}
    for addr_s in pop:
        addr = int(addr_s, 16)
        size = led[addr_s]["size"]
        st = ft.derive(addr, size, img)
        sp = span_shape(addr, size, img)
        out[addr_s] = {
            "size": size,
            "ceiling_shape": ceiling_shape(st),
            "n_accesses": st["n_accesses"],
            "n_fields": len(st["fields"]),
            "n_globals": len(st["globals"]),
            "dyn_args": any(v.get("dyn")
                            for v in st["args"].values()),
            "fnptr": st["flags"]["fnptr"],
            "depth3": st["flags"]["depth3"],
            "fragment_risk": (not sp["has_restoring_return"]
                              and bool(sp["r4_11_written"])),
            "span": sp}
        if len(out) % 500 == 0:
            print(f"{len(out)}/{len(pop)}", flush=True)
    (HERE.parent / "fx-classify.json").write_text(
        json.dumps(out, indent=1))
    print(f"population: {len(out)}")
    print("ceiling shapes:",
          dict(Counter(v["ceiling_shape"] for v in out.values())))
    print("fragment-risk (no restoring return, writes "
          "r4-r11):",
          sum(1 for v in out.values() if v["fragment_risk"]))
    print("no restoring return at all:",
          sum(1 for v in out.values()
              if not v["span"]["has_restoring_return"]))
    print("no structure derived:",
          sum(1 for v in out.values() if v["n_accesses"] == 0
              and v["n_globals"] == 0))


if __name__ == "__main__":
    main()
