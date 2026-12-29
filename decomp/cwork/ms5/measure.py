#!/usr/bin/env python3
"""Measure .text.<entry> size of a Rust port at the standing recipe
(opt-level=s, thumbv7em-none-eabi, cortex-m4) — mirrors
fw_opt_driver_rs.rust_compile + build_segment audited span."""
import re, subprocess, sys
from pathlib import Path
DECOMP = Path(__file__).resolve().parents[2]
RUSTC = str(Path.home() / ".cargo/bin/rustc")
OBJDUMP = str(Path.home() / "workspace/airreps/decomp-tools/arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi/bin/arm-none-eabi-objdump")
OUT = DECOMP / "cwork/ms5/obj"; OUT.mkdir(parents=True, exist_ok=True)
def measure(src_rel, entry, tag):
    src = DECOMP / src_rel
    target = "thumbv7em-none-eabihf" if re.search(r"\bf32\b|\bf64\b", src.read_text(errors="ignore")) else "thumbv7em-none-eabi"
    obj = OUT / f"{tag}.o"
    r = subprocess.run([RUSTC, "--edition", "2021", "--crate-type", "lib", "--emit", "obj",
                        "--target", target, "-C", "opt-level=s", "-C", "codegen-units=1",
                        "-C", "panic=abort", "-C", "overflow-checks=off", "-C", "debuginfo=0",
                        "-C", "target-cpu=cortex-m4", str(src), "-o", str(obj)],
                       capture_output=True, text=True)
    if r.returncode != 0:
        return {"error": r.stderr.strip().splitlines()[-1] if r.stderr else "rustc failed"}
    r = subprocess.run([OBJDUMP, "-h", str(obj)], capture_output=True, text=True)
    size = None; extra = []
    for ln in r.stdout.splitlines():
        p = ln.split()
        if len(p) >= 3 and p[1].startswith("."):
            try: sz = int(p[2], 16)
            except ValueError: continue
            if p[1] == f".text.{entry}": size = sz
            elif sz and p[1] not in (".comment", ".ARM.attributes", ".symtab", ".strtab", ".shstrtab") and not p[1].startswith((".debug", ".note")):
                extra.append(p[1])
    return {"size": size, "extra": extra, "obj": str(obj)}
if __name__ == "__main__":
    import json
    print(json.dumps(measure(sys.argv[1], sys.argv[2], sys.argv[3])))
