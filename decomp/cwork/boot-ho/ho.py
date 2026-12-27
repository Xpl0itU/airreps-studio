#!/usr/bin/env python3
"""Task HO driver: per-entry candidate generation (gen_band SIM with a
descent floor at the family span base, the Task DW mechanism) and
per-entry proofs over shared-body unit spans (bootregion_probe's
entry form). Evidence-side tooling; verdicts land via the ledger."""
import json, re, subprocess, sys
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/cwork/tools')
sys.path.insert(0, 'decomp/tools')
from pathlib import Path
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
import gen_band
import bootregion_probe as bp

BASE = 0x08000000
gen_band.IMAGE = Path('decomp/build/bootregion/probe-baseline.bin')
gen_band.FLASH_OF_RAW0 = BASE
BASELINE = gen_band.IMAGE.read_bytes()
CAND = Path('decomp/cwork/boot-ho/cand'); CAND.mkdir(parents=True, exist_ok=True)
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS); md.detail = True

def gen(entry, span_lo, span_hi, pair=False):
    """SIM-render one entry over [entry, span_hi) with descent floor
    span_lo. Returns (path, meta)."""
    fn = gen_band.Func(entry, span_hi - entry, md, lo=span_lo)
    sim = gen_band.Sim(fn)
    name = f"boot_{entry:08x}"
    body, helpers = sim.render(name)
    if pair:
        body = body.replace(f"uint32_t {name}(", f"uint64_t {name}(", 1)
        body = body.replace("    return r0;", "    return ((uint64_t)r1 << 32) | r0;")
    body = body.replace(f"uint32_t {name}(" if not pair else f"uint64_t {name}(",
                        f'__attribute__((section(".text.func_{entry:08x}"), used))\n'
                        + (f"uint64_t {name}(" if pair else f"uint32_t {name}("), 1)
    extdecls = "".join(
        f"uint32_t ext_{t:08x}(uint32_t, uint32_t, uint32_t, uint32_t);\n"
        for t in sorted(fn.ext_calls))
    dis = "\n".join(f" *   0x{i.address:08x}  {i.mnemonic} {i.op_str}"
                    for _, i in sorted(fn.insns.items()))
    src = f"""/*
 * {name} — boot region, flash 0x{entry:08X}, entry of shared-body
 * unit span [0x{span_lo:08X}, 0x{span_hi:08X}).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
{dis}
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

{extdecls}{gen_band.HELPERS if helpers else ''}{body}"""
    path = CAND / f"{name}.c"
    path.write_text(src)
    # r1 writes in exit blocks (pair-return evidence)
    exit_r1 = []
    for baddr, blk in fn.blocks.items():
        if any(gen_band.base_mnemonic(i) in ("bx", "pop") and
               ("lr" in i.op_str or "pc" in i.op_str) for i in blk):
            for i in blk:
                if i.operands and i.operands[0].type == 1 and \
                        gen_band.reg_idx(i, i.operands[0]) == 1 and \
                        gen_band.base_mnemonic(i) not in ("cmp", "cmn", "tst", "teq", "push", "pop"):
                    exit_r1.append(f"{i.address:#x}:{i.mnemonic}")
    d_lo = min(fn.blocks) if fn.blocks else entry
    d_hi = max(i.address + i.size for i in fn.insns.values()) if fn.insns else span_hi
    meta = {"entry": f"{entry:#x}", "span": [f"{span_lo:#x}", f"{span_hi:#x}"],
            "descent": [f"{d_lo:#x}", f"{d_hi:#x}"],
            "blocks": len(fn.blocks), "insns": len(fn.insns),
            "ext_calls": [f"{t:#x}" for t in sorted(fn.ext_calls)],
            "returns_value": not gen_band.r0_dead_at_exits(fn),
            "exit_r1_writes": exit_r1, "source": str(path)}
    return path, meta

def compile_cand(path, entry, tag):
    cfg = bp.COMPILERS['gcc13']
    obj = bp.compile_obj(cfg, Path(path), '-Os', tag)
    return bp.vma_bytes(cfg, obj, f"boot_{entry:08x}", entry, tag + '_Os')

def probe_entry(entry, span_lo, span_hi, cand_path, pair=False, rv=None):
    _, meta = gen(entry, span_lo, span_hi, pair=pair)
    cand = compile_cand(cand_path, entry, f"ho_{entry:08x}")
    d_lo, d_hi = (int(x, 16) for x in meta["descent"])
    orig = BASELINE[d_lo - BASE: d_hi - BASE]
    callees = [int(t, 16) for t in meta["ext_calls"]]
    verdict, detail, cov = bp.semantic_check_nonleaf(
        orig, cand, d_lo, BASELINE, callees,
        meta["returns_value"] if rv is None else rv, pair,
        entry=entry, cand_addr=entry)
    return {"entry": f"{entry:#x}", "verdict": verdict, "detail": detail,
            "coverage": cov, "candidate": "gcc13@-Os", "meta": meta}

def link_unit(entries, span_lo, span_hi, src_paths):
    """Link all entry sections at their VMAs into one span image."""
    cfg = bp.COMPILERS['gcc13']
    objs = []
    for e, p in zip(entries, src_paths):
        objs.append(bp.compile_obj(cfg, Path(p), '-Os', f"hou_{e:08x}"))
    # undefined-symbol bindings, union over objects
    assigns = []
    seen = set()
    for obj in objs:
        r = subprocess.run([cfg["nm"], "-u", str(obj)], capture_output=True, text=True)
        for line in r.stdout.splitlines():
            parts = line.split()
            if not parts: continue
            sym = parts[-1]
            m = re.fullmatch(r"(?:boot|ext)_([0-9a-f]{8})", sym)
            if not m: raise RuntimeError(f"unbindable symbol {sym}")
            if sym not in seen:
                seen.add(sym); assigns.append(f"{sym} = 0x{m.group(1)};")
    secs = "\n".join(
        f"  .text.func_{e:08x} {e:#x} : {{ *(.text.func_{e:08x}) }}" for e in entries)
    script = bp.BUILD / "ho_unit.ld"
    script.write_text("\n".join(assigns) + "\nSECTIONS {\n" + secs +
                      "\n  /DISCARD/ : { *(.ARM.attributes) *(.comment) *(.note*) }\n}\n")
    elf = bp.BUILD / "ho_unit.elf"
    bp.run([cfg["ld"], "-T", str(script), "-o", str(elf)] + [str(o) for o in objs])
    out = bp.BUILD / "ho_unit.bin"
    bp.run([cfg["objcopy"], "-O", "binary", str(elf), str(out)])
    img = out.read_bytes()
    # objcopy binary starts at the lowest section address (the head
    # entry = span_lo) and runs to the highest section end; the
    # compiled image is normally LONGER than the original span and
    # must not be trimmed — the runner overlays it whole.
    return img

def probe_unit(entries, span_lo, span_hi, pairs=None, rvs=None, lo=None):
    """Per-entry proofs over a shared-body span (the parent decision:
    ONE unit at the whole parent extent, every entry proven as an
    entry, coverage over the union body, per-entry cases separate).
    Each entry's candidate renders the whole reachable body from the
    descent floor `lo` (default span_lo); the original runs over
    [span_lo, span_hi) started at the entry."""
    pairs = pairs or {}
    lo = span_lo if lo is None else lo
    results = []
    hit_union = set()
    for e in entries:
        try:
            pth, m = gen(e, lo, span_hi, pair=pairs.get(e, False))
            r = probe_entry(e, span_lo, span_hi, pth,
                            pair=pairs.get(e, False),
                            rv=(rvs or {}).get(e))
            r["meta"] = m
        except Exception as ex:
            import traceback
            r = {"entry": f"{e:#x}", "verdict": "ERROR",
                 "detail": f"{type(ex).__name__}: {ex}",
                 "trace": traceback.format_exc()[-500:]}
        if r.get("coverage"):
            hit_union |= set(r["coverage"].get("hit_addrs", []))
        results.append(r)
    return {"span": [f"{span_lo:#x}", f"{span_hi:#x}"],
            "entries": results, "hit_union": sorted(hit_union)}

if __name__ == "__main__":
    cmd = sys.argv[1]
    if cmd == "gen":
        e, lo, hi = (int(x, 16) for x in sys.argv[2:5])
        p, m = gen(e, lo, hi, pair=(len(sys.argv) > 5 and sys.argv[5] == "pair"))
        print(json.dumps(m, indent=1))
    elif cmd == "probe-entry":
        e, lo, hi = (int(x, 16) for x in sys.argv[2:5])
        pair = len(sys.argv) > 5 and sys.argv[5] == "pair"
        p, _ = gen(e, lo, hi, pair=pair)
        print(json.dumps(probe_entry(e, lo, hi, p, pair=pair), indent=1))
    elif cmd == "probe-unit":
        lo, hi = int(sys.argv[2], 16), int(sys.argv[3], 16)
        entries = [int(x, 16) for x in sys.argv[4:]]
        print(json.dumps(probe_unit(entries, lo, hi), indent=1))
