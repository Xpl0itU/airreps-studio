#!/usr/bin/env python3
"""fw_test_fixes — Task FW Phase 3: minimal hypothesis tests.

TEST A (TRAP): recompile 0x08310e84's candidate with
-fno-isolate-erroneous-paths-dereference; the udf must vanish
and FT's formed cases must compare.

TEST B (POOLMIS): recompile 0x0831828a's candidate with a
2-byte section prefix inserted at assembly time (GAS then
computes pc-relative displacements for a 2-mod-4 section
base), strip the prefix; exit r0 must become the adr
constant 0x08318290 on the all-zero case (r4 will still
differ — that record is also ABIEXIT).

Run with the decomp-tools venv python."""
import importlib.util
import json
import subprocess
import sys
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


ae2 = _load("ae2_probe", "ae2_probe.py")
ft = _load("ft_formed", "ft_formed.py")
fc = _load("fw_classify", "fw_classify.py")

BUILD = cprobe.BUILD


def cfg_for(prior, extra_flags=()):
    cname, opt = prior["probe_semantic_build"].split("@")
    cfg = dict(cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(HERE / "ghidra_types.h")] + list(extra_flags)
    return cfg, opt


def compile_prefixed(cfg, src, opt, symbol, tag):
    """Compile via -S, insert a 2-byte nop prefix at the head
    of .text.<symbol> (before the function label), assemble,
    extract the section and strip the prefix. GAS computes
    every pc-relative displacement with the function at
    section offset 2, which is exactly the geometry of a
    2-mod-4 placement."""
    BUILD.mkdir(parents=True, exist_ok=True)
    asm = BUILD / f"{tag}.s"
    cmd = [cfg["cc"], *cfg.get("extra", []), *cprobe.CPU_FLAGS,
           opt, "-S", str(src), "-o", str(asm)]
    cprobe.run(cmd)
    lines = asm.read_text().splitlines(keepends=True)
    out = []
    inserted = False
    sec = f".text.{symbol}"
    for ln in lines:
        out.append(ln)
        if not inserted and ln.strip().startswith(".section") and \
                sec in ln:
            out.append("\t.short 0xbf00\n")
            inserted = True
    if not inserted:
        raise RuntimeError(f"section {sec} not found in {asm}")
    asm2 = BUILD / f"{tag}_p.s"
    asm2.write_text("".join(out))
    obj = BUILD / f"{tag}_p.o"
    cprobe.run([cfg["cc"], *cprobe.CPU_FLAGS, "-c", str(asm2),
                "-o", str(obj)])
    data = cprobe.section_bytes(cfg, obj, symbol, f"{tag}_p_x")
    assert data[:2] == b"\x00\xbf", data[:4].hex()
    return data[2:]


def ft_cases(addr, size, img):
    struct = ft.derive(addr, size, img)
    regs0 = ft.base_regs(struct)
    cases = []
    for name, prof in ft.PROFILES:
        image, pokes = ft.build_case(struct, name, prof, img)
        cases.append({"name": name, "regs": list(regs0),
                      "image": image, "pokes": pokes})
    return struct, cases


def run_all(orig, cand, addr, cases):
    res = []
    for i, cs in enumerate(cases):
        st, detail = ft.run_case(orig, cand, addr, cs["regs"],
                                 cs["image"], cs["pokes"], 1000 + i)
        res.append((cs["name"], st, detail))
    return res


def main():
    img = cprobe.IMAGE.read_bytes()
    FLASH = cprobe.FLASH_OF_RAW0
    led = json.loads((DECOMP / "ledger.json").read_text())
    priors = {}
    for f in ("adjudication-fq.json", "adjudication-fr.json",
              "adjudication-fs.json"):
        priors.update(json.loads((HERE.parent / f).read_text()))

    # ---------- TEST A: 0x08310e84 trap flag
    a = "0x08310e84"
    addr = int(a, 16)
    prior = priors[a]
    size = led[a]["size"]
    orig = img[addr - FLASH: addr - FLASH + size]
    cfg, opt = cfg_for(prior)
    symbol = f"fn_{addr:08x}"
    obj = cprobe.compile_obj(cfg, DECOMP / prior["probe_source"],
                             opt, f"fwta_{symbol}")
    cand0 = cprobe.section_bytes(cfg, obj, symbol, f"fwta_{symbol}_x")
    cfgF, _ = cfg_for(prior, ["-fno-isolate-erroneous-paths-dereference",
                              "-fno-delete-null-pointer-checks"])
    objF = cprobe.compile_obj(cfgF, DECOMP / prior["probe_source"],
                              opt, f"fwtf_{symbol}")
    candF = cprobe.section_bytes(cfgF, objF, symbol, f"fwtf_{symbol}_x")
    print(f"A {a}: udf base={fc.cand_static(cand0, addr)['has_udf']} "
          f"flag={fc.cand_static(candF, addr)['has_udf']} "
          f"len {len(cand0)}->{len(candF)}")
    _, cases = ft_cases(addr, size, img)
    print("  base:", run_all(orig, cand0, addr, cases))
    print("  flag:", run_all(orig, candF, addr, cases))

    # ---------- TEST B: 0x0831828a prefix surgery
    a = "0x0831828a"
    addr = int(a, 16)
    prior = priors[a]
    size = led[a]["size"]
    orig = img[addr - FLASH: addr - FLASH + size]
    cfg, opt = cfg_for(prior)
    symbol = f"fn_{addr:08x}"
    obj = cprobe.compile_obj(cfg, DECOMP / prior["probe_source"],
                             opt, f"fwtb_{symbol}")
    cand0 = cprobe.section_bytes(cfg, obj, symbol, f"fwtb_{symbol}_x")
    candP = compile_prefixed(cfg, DECOMP / prior["probe_source"],
                             opt, symbol, f"fwtp_{symbol}")
    print(f"B {a}: len {len(cand0)}->{len(candP)}")
    _, cases = ft_cases(addr, size, img)
    print("  base:", run_all(orig, cand0, addr, cases)[:2])
    print("  pfx :", run_all(orig, candP, addr, cases)[:2])


if __name__ == "__main__":
    main()
