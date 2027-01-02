#!/usr/bin/env python3
"""PR-P1-W11 (Step 5): build the two PB modules at their allocated
extension caves in the v10 line.

teardown_log: PB-B2's recorded recipe (build_segment.py
build_teardown_log_module_rust) verbatim, except the link ORIGIN
is the allocated cave instead of 0. Boundary externs bound to the
same S865 stock addresses PB used (Thumb bit set): pb_syslog =
0x081FC311 (stock syslog logger 0x081FC310), pb_nvkey_write =
0x081E640D (stock NVKEY write 0x081E640C).

aacp_caps: PB-B3's module rode inside the MagicPairing module via
the C-ABI query entry mp_pb_caps_advertised in magicpairing.rs.
The v10 line's MP module is the C-source build, so here the same
module source is linked standalone at its own cave with the same
entry body (same name, same contract) as a thin build-glue crate
in this directory (aacp_entry.rs); no module logic is changed.
"""
import hashlib
import json
import os
import subprocess
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parents[3]
SRC = DECOMP / "src"
GCC = Path.home() / "workspace/airreps/mp-build/toolchains/gcc15/bin/arm-none-eabi-gcc"
RUSTC = Path.home() / ".cargo/bin/rustc"
WORK = HERE / "modules"
WORK.mkdir(exist_ok=True)

TEARDOWN_BASE = 0x08394000
AACP_BASE = 0x08394400  # teardown measured 0x400 B at 0x8394000


def run(cmd):
    print("+", " ".join(str(c) for c in cmd))
    subprocess.run([str(c) for c in cmd], check=True)


def rust_obj(src, obj):
    run([RUSTC, "--edition", "2021", "--crate-type", "lib",
         "--emit", "obj", "--target", "thumbv7em-none-eabi",
         "-C", "opt-level=z", "-C", "target-cpu=cortex-m4",
         "-C", "codegen-units=1", "-C", "panic=abort",
         "-C", "overflow-checks=off", "-C", "debuginfo=0",
         "-C", "llvm-args=-enable-machine-outliner=never",
         src, "-o", obj])
    objcopy = GCC.parent / "arm-none-eabi-objcopy"
    objdump = GCC.parent / "arm-none-eabi-objdump"
    out = subprocess.run([str(objdump), "-h", str(obj)],
                         capture_output=True, text=True).stdout
    for line in out.splitlines():
        parts = line.split()
        if len(parts) >= 3 and (parts[1].startswith(".ARM.exidx")
                                or parts[1].startswith(".ARM.extab")):
            run([objcopy, f"--remove-section={parts[1]}", obj])


def link(obj, base, extra_defs, keep_syms, name):
    elf = WORK / f"{name}.elf"
    raw = WORK / f"{name}.bin"
    script = "".join(f"{s} = {v:#x};\n" for s, v in extra_defs)
    script += (f"MEMORY {{ M (rwx) : ORIGIN = {base:#x}, LENGTH = 0x10000 }}\n"
               "SECTIONS {\n    .text : {\n        *(.text*)\n"
               "        *(.rodata*)\n        *(.data*)\n"
               "        . = ALIGN(4);\n    } > M\n"
               "    .bss : { *(.bss*) *(COMMON) . = ALIGN(4); } > M\n"
               "    /DISCARD/ : { *(.ARM.exidx*) *(.ARM.extab*) "
               "*(.ARM.attributes*) *(.comment*) *(.note*) }\n}\n")
    ld = WORK / f"{name}.ld"
    ld.write_text(script)
    cmd = [GCC, "-T", ld, obj, "-nostdlib", "-Wl,--build-id=none"]
    for sym in keep_syms:
        cmd.append(f"-Wl,-u,{sym}")
    cmd += ["-o", elf]
    run(cmd)
    run([GCC.parent / "arm-none-eabi-objcopy", "-O", "binary", elf, raw])
    return raw.read_bytes(), elf


# ---- teardown_log ----
tl_obj = WORK / "teardown_log_rust.o"
rust_obj(SRC / "rust" / "teardown_log.rs", tl_obj)
tl_bin, tl_elf = link(
    tl_obj, TEARDOWN_BASE,
    [("pb_syslog", 0x081FC311), ("pb_nvkey_write", 0x081E640D)],
    ["pb_log_teardown", "pb_register_sleep_wake",
     "pb_notify_sleep_wake", "pb_sleep_enter", "pb_wake",
     "pb_registry_reset"], "teardown_module")
tl_end = TEARDOWN_BASE + len(tl_bin)
aacp_base = (tl_end + 0xFF) & ~0xFF
assert aacp_base == AACP_BASE, (hex(aacp_base), hex(AACP_BASE))

# ---- aacp_caps (standalone, PB entry body as build glue) ----
(HERE / "aacp_entry.rs").write_text(
    "// PR-P1-W11 build glue: PB-B3's C-ABI query entry\n"
    "// (mp_pb_caps_advertised, magicpairing.rs in pb-tranche1)\n"
    "// over the unmodified PB aacp_caps module, so the module\n"
    "// can be linked standalone at its own cave in the v10 line\n"
    "// (whose MagicPairing module is the C-source build).\n"
    "#![no_std]\n"
    f'#[path = "{SRC}/rust/aacp_caps.rs"]\n'
    "mod aacp_caps;\n\n"
    "#[panic_handler]\n"
    "fn panic(_info: &core::panic::PanicInfo) -> ! { loop {} }\n\n"
    "/// AACP advertised-set query (PB-B3 entry, verbatim body):\n"
    "/// writes the evaluated (id, value) byte pairs for `flags`\n"
    "/// into `out` (capacity `out_cap`), returns bytes written.\n"
    "/// With aacp_caps::FLAGS_DEFAULT the output is the stock\n"
    "/// advertised set exactly.\n"
    "#[no_mangle]\n"
    "pub extern \"C\" fn mp_pb_caps_advertised(flags: u32, "
    "out: *mut u8, out_cap: u16) -> u16 {\n"
    "    if out.is_null() {\n        return 0;\n    }\n"
    "    // SAFETY: `out` is non-null (checked above) and\n"
    "    // `out_cap` is the caller's declared extent for it.\n"
    "    // The slice is formed once, used only inside\n"
    "    // `aacp_caps::evaluate`, and never retained; no other\n"
    "    // reference to the buffer exists here, so no aliasing\n"
    "    // arises (same contract as the PB entry).\n"
    "    let buf = unsafe { core::slice::from_raw_parts_mut(out, out_cap as usize) };\n"
    "    aacp_caps::evaluate(flags, buf) as u16\n"
    "}\n")
ac_obj = WORK / "aacp_entry.o"
rust_obj(HERE / "aacp_entry.rs", ac_obj)
ac_bin, ac_elf = link(ac_obj, aacp_base, [], ["mp_pb_caps_advertised"],
                      "aacp_module")

meta = {
    "teardown_log": {"base": hex(TEARDOWN_BASE), "bytes": len(tl_bin),
                     "sha256": hashlib.sha256(tl_bin).hexdigest(),
                     "elf": str(tl_elf)},
    "aacp_caps": {"base": hex(aacp_base), "bytes": len(ac_bin),
                  "sha256": hashlib.sha256(ac_bin).hexdigest(),
                  "elf": str(ac_elf)},
}
(HERE / "modules.json").write_text(json.dumps(meta, indent=1))
print(json.dumps(meta, indent=1))
