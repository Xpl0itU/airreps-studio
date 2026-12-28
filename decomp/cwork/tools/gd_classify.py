#!/usr/bin/env python3
"""gd_classify — Task GD: classify all 46 GC fragment-parent
divergences by full exit-state diff on the GC-named failing
formed case (default all-zero): are the diffs confined to
candidate-restored callee-saved registers (r4-r11) with SP
and memory equal (the Task FW fragment exit-state test)?
Plus a static scan: does the span contain a restoring
return (pop {..,pc} / bx lr / mov pc,lr)?

Output: cwork/gd-classify.json. Diagnosis only."""
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import gd_diag  # noqa: E402  (configures the GC fix set)
import cprobe  # noqa: E402
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB  # noqa: E402

ft = gd_diag.ft
CW = DECOMP / "cwork"
MD = Cs(CS_ARCH_ARM, CS_MODE_THUMB)


def has_restoring_return(orig, addr):
    for i in MD.disasm(orig, addr):
        if i.mnemonic == "pop" and "pc" in i.op_str:
            return True
        if i.mnemonic in ("bx", "mov") and "lr" in i.op_str \
                and ("pc" in i.op_str or i.mnemonic == "bx"):
            return True
    return False


def main():
    gc = json.loads((CW / "adjudication-gc.json").read_text())
    led = json.loads((DECOMP / "ledger.json").read_text())
    img = cprobe.IMAGE.read_bytes()
    FLASH = cprobe.FLASH_OF_RAW0
    out = {}
    targets = [a for a, e in gc.items()
               if e.get("gc_population") == "B-parent"
               and "divergence" in e["verdict"].lower()]
    if "--only" in sys.argv:
        want = sys.argv[sys.argv.index("--only") + 1].split(",")
        targets = [a for a in targets if a in want]
    for addr_s in sorted(targets):
        e = gc[addr_s]
        m = re.search(r"case ([\w-]+):", e["verdict"])
        case_name = m.group(1) if m else "all-zero"
        rec = {"gc_verdict": e["verdict"],
               "fragment": e.get("gc_fragment"),
               "size": led[addr_s]["size"]}
        try:
            addr, size, orig, cand, struct, cases, prior = \
                gd_diag.build(addr_s)
            rec["restoring_return"] = has_restoring_return(
                orig, addr)
            case = cases.get(case_name) or cases["all-zero"]
            rec["case"] = case_name if case_name in cases \
                else "all-zero"
            o, oerr, _ = gd_diag.full_run(orig, addr, case)
            c, cerr, _ = gd_diag.full_run(cand, addr, case)
            if o is None:
                rec["class"] = "orig-malformed"
                rec["detail"] = str(oerr)
            elif c is None:
                rec["class"] = "cand-nonreturn"
                rec["detail"] = str(cerr)
            else:
                diffs = [i for i in ft.CMP_REGS
                         if o[0][i] != c[0][i]]
                o_mem = {k: v for k, v in o[2].items()
                         if k != "stack"}
                c_mem = {k: v for k, v in c[2].items()
                         if k != "stack"}
                rec["reg_diffs"] = {
                    gd_diag.REGNAMES[i]: [o[0][i], c[0][i]]
                    for i in diffs}
                rec["sp_equal"] = o[1] == c[1]
                rec["mem_equal"] = o_mem == c_mem
                if not diffs and o[1] == c[1] and o_mem == c_mem:
                    rec["class"] = "passes-named-case"
                elif diffs and all(4 <= i <= 11 for i in diffs) \
                        and o[1] == c[1] and o_mem == c_mem:
                    rec["class"] = "fragment-exit-state"
                else:
                    rec["class"] = "other-diff"
        except Exception as ex:  # tooling / build error per record
            rec["class"] = "error"
            rec["detail"] = f"{type(ex).__name__}: {ex}"
        out[addr_s] = rec
        print(addr_s, rec["class"],
              rec.get("reg_diffs", ""), flush=True)
    (CW / "gd-classify.json").write_text(json.dumps(out, indent=1))
    from collections import Counter
    print(Counter(r["class"] for r in out.values()))


if __name__ == "__main__":
    main()
