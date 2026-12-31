#!/usr/bin/env python3
"""OW relayout experiment — shifted-layout build of the region
0x08203db8-0x08203e68 (6 C records, see region.json).

The region's six C sources are compiled with the standing gate
recipe (gcc13 @ -Os, cprobe CPU_FLAGS, ghidra_types.h include,
Task FW flags) and linked TOGETHER at a shifted base
(stock base + 0x800 = 0x082045b8) in stock record order, at
their natural compiled sizes — the layout is the linker's,
not the census's. Two passes:

  pass 1: link with every ext_<addr> bound to its stock
          address; read the placed entry addresses from the
          ELF symbol table.
  pass 2: regenerate the linker script with build-generated
          equates: ext_ symbols naming region-internal
          callees are bound to the pass-1 SHIFTED entry
          addresses; ext_ symbols naming outside callees keep
          their stock addresses. Relink; assert the layout
          (every entry address) is identical to pass 1.

No byte of any output is edited after the link; region.ld,
region-shifted.elf, region-shifted.bin and layout.json are
all build output. Verification (in this script): no undefined
symbols remain; objdump of fn_08203df0's disassembly shows its
three internal BL targets equal to the shifted sibling
entries and its two external BL targets equal to the stock
addresses.

Run: decomp-tools venv python build_shifted.py
"""
import json
import re
import subprocess
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent.parent
DT = Path.home() / "workspace/airreps/decomp-tools" / \
    "arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi/bin"
GCC, LD, NM, OBJDUMP, OBJCOPY = (str(DT / t) for t in (
    "arm-none-eabi-gcc", "arm-none-eabi-ld", "arm-none-eabi-nm",
    "arm-none-eabi-objdump", "arm-none-eabi-objcopy"))
BUILD = HERE / "build"
SHIFT = 0x800
BASE = 0x08203DB8 + SHIFT

RECORDS = [  # (stock addr, entry symbol, source rel to DECOMP)
    (0x08203DB8, "fn_08203db8", "src/app/0820/app_fn_08203db8.c"),
    (0x08203DC8, "fn_08203dc8", "src/app/0820/app_fn_08203dc8.c"),
    (0x08203DD8, "fn_08203dd8", "src/app/0820/app_fn_08203dd8.c"),
    (0x08203DF0, "fn_08203df0", "src/app/0820/app_fn_08203df0.c"),
    (0x08203E40, "ret_const_0_app_20",
     "src/app/0820/ret_const_0_app_20.c"),
    (0x08203E44, "fn_08203e44", "src/app/0820/app_fn_08203e44.c"),
]
INTERNAL_EXT = {  # ext_ name -> stock addr of region sibling
    "ext_08203db8": 0x08203DB8,
    "ext_08203dc8": 0x08203DC8,
    "ext_08203dd8": 0x08203DD8,
}
CPU = ["-mcpu=cortex-m4", "-mthumb", "-mfloat-abi=soft",
       "-fno-builtin", "-ffunction-sections", "-fdata-sections",
       "-nostdlib", "-Wall"]
EXTRA = ["-include", str(DECOMP / "cwork/tools/ghidra_types.h"),
         "-fno-isolate-erroneous-paths-dereference",
         "-fno-delete-null-pointer-checks"]


def run(cmd):
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0:
        raise RuntimeError(f"{cmd[0]} failed: {r.stderr[-2000:]}")
    return r.stdout


def compile_all():
    BUILD.mkdir(parents=True, exist_ok=True)
    objs = []
    for addr, sym, rel in RECORDS:
        obj = BUILD / f"{sym}.o"
        run([GCC, *CPU, *EXTRA, "-Os", "-c", str(DECOMP / rel),
             "-o", str(obj)])
        objs.append(obj)
    return objs


def undefined(objs):
    out = set()
    for o in objs:
        for line in run([NM, "-u", str(o)]).splitlines():
            p = line.split()
            if p:
                out.add(p[-1])
    return sorted(out)


def link(objs, equates, tag):
    secs = []
    for i, (addr, sym, rel) in enumerate(RECORDS):
        loc = f"{BASE:#x}" if i == 0 else "."
        secs.append(f"  .text.{sym} {loc} : "
                    f"{{ *(.text.{sym}) }}")
    script = "\n".join(equates) + "\nSECTIONS {\n" + \
        "\n".join(secs) + \
        "\n  /DISCARD/ : { *(.ARM.attributes) *(.comment)" \
        " *(.note*) }\n}\n"
    ld = BUILD / f"region-{tag}.ld"
    ld.write_text(script)
    elf = BUILD / f"region-{tag}.elf"
    run([LD, "-T", str(ld), "-o", str(elf)] +
        [str(o) for o in objs])
    return elf, script


def entry_addrs(elf):
    out = {}
    for line in run([NM, str(elf)]).splitlines():
        p = line.split()
        if len(p) == 3 and p[1] in ("T", "t"):
            out[p[2]] = int(p[0], 16) & ~1
    return out


def main():
    objs = compile_all()
    undef = undefined(objs)
    stock_equates = [f"{s} = 0x{int(s[4:], 16):x};"
                     for s in undef]
    elf1, _ = link(objs, stock_equates, "pass1")
    placed = entry_addrs(elf1)
    sym_of = {a: s for a, s, _ in RECORDS}
    equates = []
    binding = {}
    for s in undef:
        tgt = int(s[4:], 16)
        if s in INTERNAL_EXT:
            new = placed[sym_of[tgt]]
            equates.append(f"{s} = 0x{new:x};")
            binding[s] = {"kind": "internal-recomputed",
                          "stock": f"0x{tgt:08x}",
                          "bound": f"0x{new:08x}"}
        else:
            equates.append(f"{s} = 0x{tgt:x};")
            binding[s] = {"kind": "external-stock",
                          "stock": f"0x{tgt:08x}",
                          "bound": f"0x{tgt:08x}"}
    elf2, script = link(objs, equates, "pass2")
    placed2 = entry_addrs(elf2)
    assert placed2 == placed, (placed, placed2)
    left = run([NM, "-u", str(elf2)]).strip()
    assert not left, f"undefined remain: {left}"
    (HERE / "region.ld").write_text(script)
    run([OBJCOPY, "-O", "binary", str(elf2),
         str(HERE / "region-shifted.bin")])
    (HERE / "region-shifted.elf").write_bytes(elf2.read_bytes())

    # objdump verification of df0's BL targets in the final ELF
    dis = run([OBJDUMP, "-d", str(elf2)])
    df0 = placed["fn_08203df0"]
    seg = dis.split(f"{df0:08x} <fn_08203df0>:")[1] \
        .split("\n\n")[0]
    # call targets = BL + tail-call B.W whose target leaves
    # df0's own span (intra-span B.W branches are df0's own
    # control flow, not calls)
    df0_size = 0x90
    bl_targets = sorted(set(
        int(m, 16) for m in
        re.findall(r"(?:bl|b\.w)\s+([0-9a-f]+)\s", seg)
        if not (df0 <= int(m, 16) < df0 + df0_size)))
    expect_internal = sorted(placed[sym_of[a]]
                             for a in INTERNAL_EXT.values())
    expect_external = [0x082030DC, 0x08221B84]
    assert bl_targets == sorted(expect_internal +
                                expect_external), \
        (bl_targets, expect_internal, expect_external)

    layout = {"shift": f"0x{SHIFT:x}",
              "stock_base": "0x08203db8",
              "shifted_base": f"0x{BASE:08x}",
              "bindings": binding,
              "df0_bl_targets_verified": [f"0x{t:08x}"
                                          for t in bl_targets],
              "records": []}
    binb = (HERE / "region-shifted.bin").read_bytes()
    for addr, sym, rel in RECORDS:
        # compiled text size from the object
        hdr = run([OBJDUMP, "-h", str(BUILD / f"{sym}.o")])
        m = re.search(rf"\.text\.{re.escape(sym)}\s+([0-9a-f]+)",
                      hdr)
        size = int(m.group(1), 16)
        layout["records"].append({
            "stock_addr": f"0x{addr:08x}", "symbol": sym,
            "source": rel, "shifted_addr": f"0x{placed[sym]:08x}",
            "compiled_text_bytes": size,
            "blob_off": placed[sym] - BASE})
    layout["region_bin_bytes"] = len(binb)
    (HERE / "layout.json").write_text(json.dumps(layout, indent=1))
    print(json.dumps(layout, indent=1))


if __name__ == "__main__":
    main()
