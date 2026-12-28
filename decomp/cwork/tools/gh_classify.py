#!/usr/bin/env python3
"""GH classification: for each of the 54 GE candidate-nontermination
records, build the gcc13 -Os candidate two ways — cprobe.section_bytes
(the probe chain's leaf build) and ft_formed._link_extract (the linked
build) — scan the section bytes for relocation placeholders (a branch
whose target is its own address; ABS32 words that are 0 in the section
bytes but bound in the linked bytes), and run ae2.semantic_check_vma
(32 cases) on both. Checkpointed per record to gh-classify.json.

Usage: gh_classify.py [--only 0xADDR,...]
"""
import importlib.util
import json
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))


def _load(name, fname):
    spec = importlib.util.spec_from_file_location(name, HERE / fname)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


ae2 = _load("ae2_probe", "ae2_probe.py")
cprobe = _load("cprobe", "cprobe.py")
ftf = _load("ft_formed", "ft_formed.py")
gen_band = ae2.gen_band

from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS  # noqa: E402
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
md.detail = True

OUT = HERE.parent / "gh-classify.json"
OUT.parent.mkdir(parents=True, exist_ok=True)

ge = json.loads((HERE.parent / "adjudication-ge.json").read_text())
led = json.loads((DECOMP / "ledger.json").read_text())
popB = {e["address"]: e for e in
        json.loads((HERE.parent / "population-ge-b.json")
                   .read_text())["functions"]}

addrs = [a for a, e in ge.items()
         if "nontermination" in (e.get("verdict") or "")]
only = None
if len(sys.argv) > 2 and sys.argv[1] == "--only":
    only = {f"0x{int(x, 16):08x}" for x in sys.argv[2].split(",")}

done = {}
if OUT.exists():
    done = json.loads(OUT.read_text())

img = cprobe.IMAGE.read_bytes()
cfg = dict(cprobe.COMPILERS["gcc13"])
cfg["extra"] = list(cfg.get("extra", [])) + \
    ["-include", str(HERE / "ghidra_types.h")]

for addr_s in sorted(addrs):
    if only is not None and addr_s not in only:
        continue
    if addr_s in done:
        continue
    e = ge[addr_s]
    addr = int(addr_s, 16)
    pop = "B" if e.get("census_row") is False or \
        e.get("ge_population") == "B" else "A"
    if pop == "A":
        size = led[addr_s]["size"]
    else:
        sc = e.get("size_correction") or {}
        size = sc.get("adjudicated_span") or \
            (popB.get(addr_s) or {}).get("size") or e.get("size")
    src = DECOMP / e["probe_source"]
    symbol = f"fn_{addr:08x}"
    rec = {"address": addr_s, "population": pop, "size": size,
           "source": e["probe_source"]}
    try:
        fn = gen_band.Func(addr, size, md)
        rec["ext_calls"] = [f"0x{t:08x}" for t in sorted(fn.ext_calls)]
        rec["returns_value"] = not gen_band.r0_dead_at_exits(fn)
    except Exception as ex:
        rec["ext_calls"] = None
        rec["returns_value"] = True
        rec["gen_error"] = str(ex)[:200]
    orig = img[addr - cprobe.FLASH_OF_RAW0:
               addr - cprobe.FLASH_OF_RAW0 + size]
    tag = f"gh_{symbol}"
    try:
        obj = cprobe.compile_obj(cfg, src, "-Os", tag)
        r = subprocess.run([cfg["nm"], "-u", str(obj)],
                           capture_output=True, text=True)
        undef = [ln.split()[-1] for ln in r.stdout.splitlines()
                 if ln.split()]
        rec["undefined"] = undef
        sec = cprobe.section_bytes(cfg, obj, symbol, tag + "_x")
        rec["section_len"] = len(sec)
        # placeholder scan: branches in the section bytes whose
        # target is the branch's own address (the unlinked
        # R_ARM_THM_CALL/JUMP24 addend placeholder, offset -4)
        self_br = []
        for insn in md.disasm(sec, addr):
            if insn.mnemonic in ("bl", "b", "b.w", "blx") and \
                    insn.operands and \
                    insn.operands[0].type == 2:  # IMM
                if insn.operands[0].imm == insn.address:
                    self_br.append(f"0x{insn.address:08x}:{insn.mnemonic}")
        rec["self_branches"] = self_br
        try:
            lnk = ftf._link_extract(cfg, obj, symbol, addr, size,
                                    tag, addr)
            rec["linked_len"] = len(lnk)
            rec["linked_diff_bytes"] = sum(
                1 for i in range(min(len(sec), len(lnk)))
                if sec[i] != lnk[i]) + abs(len(sec) - len(lnk))
        except Exception as ex:
            lnk = None
            rec["linked_error"] = str(ex)[:300]
        rv = rec["returns_value"]
        v, d = ae2.semantic_check_vma(orig, sec, addr, cases=32,
                                      returns_value=rv)
        rec["section_verdict"] = v
        rec["section_detail"] = d[:300]
        if lnk is not None:
            v2, d2 = ae2.semantic_check_vma(orig, lnk, addr, cases=32,
                                            returns_value=rv)
            rec["linked_verdict"] = v2
            rec["linked_detail"] = d2[:300]
    except Exception as ex:
        rec["build_error"] = str(ex)[:300]
    done[addr_s] = rec
    OUT.write_text(json.dumps(done, indent=1))
    print(f"{addr_s} pop{pop} size={size} undef={rec.get('undefined')} "
          f"selfbr={rec.get('self_branches')} "
          f"sec={rec.get('section_verdict')} "
          f"lnk={rec.get('linked_verdict')} "
          f"{rec.get('build_error') or rec.get('linked_error') or ''}",
          flush=True)

print(f"classified {len(done)} records -> {OUT}")
