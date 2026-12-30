#!/usr/bin/env python3
"""NX-CV: three-way disassembly for the 5 extreme-ratio placed records.
Stock: fresh Capstone disasm of the verified plaintext image
(cprobe IMAGE, FLASH_OF_RAW0 base). C: chain recipe gcc13@-Os
(cprobe CPU_FLAGS + fw-opt BUILD_EXTRA_FLAGS), .text.<sym> section.
Rust: fw_opt_driver_rs.rust_compile recipe (rustc 1.100.1,
thumbv7em-none-eabi, opt-level=s, cortex-m4), .text.<sym> section.
AUDIT ONLY - builds into cv/build/, touches nothing else."""
import json, subprocess, sys
from pathlib import Path
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parents[2]
DT = Path.home() / "workspace/airreps/decomp-tools/arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi/bin"
GCC = str(DT / "arm-none-eabi-gcc"); OBJCOPY = str(DT / "arm-none-eabi-objcopy")
RUSTC = str(Path.home() / ".cargo/bin/rustc")
IMAGE = Path.home() / "workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw"
FLASH = 0x08122000
BUILD = HERE / "build"; BUILD.mkdir(exist_ok=True)
CPU = ["-mcpu=cortex-m4", "-mthumb", "-mfloat-abi=soft", "-fno-builtin",
       "-ffunction-sections", "-fdata-sections", "-nostdlib", "-Wall",
       "-fno-isolate-erroneous-paths-dereference",
       "-fno-delete-null-pointer-checks"]
RECS = [
    ("0x081d1738", 76, "cwork/mj/csrc/return_first_arg.c", "return_first_arg",
     "src/rust/return_first_arg__081d1738.rs", "return_first_arg__081d1738"),
    ("0x082131d4", 62, "cwork/mj/csrc/table_find_word_entry__082131d4.c",
     "table_find_word_entry__082131d4",
     "src/rust/table_find_word_entry__082131d4.rs", "table_find_word_entry__082131d4"),
    ("0x0828ca60", 3120, "cwork/mj/csrc/fn_0828ca60.c", "fn_0828ca60",
     "src/rust/fn_0828ca60.rs", "fn_0828ca60"),
    ("0x08294d14", 976, "cwork/mj/csrc/fn_08294d14.c", "fn_08294d14",
     "src/rust/fn_08294d14.rs", "fn_08294d14"),
    ("0x08364062", 50, "cwork/mj/csrc/fn_08364062.c", "fn_08364062",
     "src/rust/first_set_bit.rs", "first_set_bit"),
]
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB); md.detail = False

def disasm(code, base):
    return [(i.address, i.mnemonic, i.op_str, i.size) for i in md.disasm(code, base)]

def dump(path, title, insns, raw_len):
    lines = [f"# {title} bytes={raw_len} insns={len(insns)}"]
    for a, m, o, s in insns:
        lines.append(f"0x{a:08x}: {m:<10} {o}")
    path.write_text("\n".join(lines) + "\n")

def section(obj, sym, tag):
    out = BUILD / f"{tag}.bin"
    r = subprocess.run([OBJCOPY, "-O", "binary", f"--only-section=.text.{sym}", str(obj), str(out)],
                       capture_output=True, text=True)
    if r.returncode != 0: raise RuntimeError(r.stderr)
    return out.read_bytes()

img = IMAGE.read_bytes()
res = {}
for addr_s, size, csrc, csym, rssrc, rssym in RECS:
    addr = int(addr_s, 16); tag = addr_s[2:]
    stock = img[addr - FLASH: addr - FLASH + size]
    si = disasm(stock, addr)
    dump(HERE / f"{addr_s}-stock.txt", f"STOCK {addr_s} size={size}", si, len(stock))
    # C
    cobj = BUILD / f"{tag}_c.o"
    r = subprocess.run([GCC, *CPU, "-Os", "-c", str(DECOMP / csrc), "-o", str(cobj)],
                       capture_output=True, text=True)
    assert r.returncode == 0, r.stderr
    cb = section(cobj, csym, f"{tag}_c")
    ci = disasm(cb, addr)
    dump(HERE / f"{addr_s}-c.txt", f"C {csrc} gcc13@-Os sym={csym}", ci, len(cb))
    # Rust
    robj = BUILD / f"{tag}_rs.o"
    r = subprocess.run([RUSTC, "--edition", "2021", "--crate-type", "lib", "--emit", "obj",
                        "--target", "thumbv7em-none-eabi", "-C", "opt-level=s",
                        "-C", "codegen-units=1", "-C", "panic=abort",
                        "-C", "overflow-checks=off", "-C", "debuginfo=0",
                        "-C", "target-cpu=cortex-m4", str(DECOMP / rssrc), "-o", str(robj)],
                       capture_output=True, text=True)
    assert r.returncode == 0, r.stderr
    rb = section(robj, rssym, f"{tag}_rs")
    ri = disasm(rb, addr)
    dump(HERE / f"{addr_s}-rs.txt", f"RUST {rssrc} rustc1.100.1 opt-level=s sym={rssym}", ri, len(rb))
    res[addr_s] = {"stock_bytes": len(stock), "stock_insns_decoded": len(si),
                   "c_bytes": len(cb), "c_insns": len(ci),
                   "rs_bytes": len(rb), "rs_insns": len(ri)}
    print(addr_s, res[addr_s])
(HERE / "static-counts.json").write_text(json.dumps(res, indent=1) + "\n")
