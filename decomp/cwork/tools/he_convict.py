#!/usr/bin/env python3
"""he_convict — Task HE: per-record conviction tests on the
captured first diverging case (from he_trace's spies).
Self-declaring gate harness (AE2RUN_GROUND_TRUTH=1):
these are conviction experiments on the Python reference
runner, never adjudications.

For each record, three independent tests on the captured
case (equality = the chain's own compare: CMP_REGS
r0+r4..r11, sp, non-stack memory, frame relativization
allowed):
  A (extent): orig re-run at the fuller extent (GZ
     oracle span, else candidate-source header span);
     if the case now passes, the adjudicated span
     truncated the true function — class (c) extent.
  B (callees): both sides re-run at the adjudicated
     extent with the original's out-of-span direct call
     targets declared (ae2 callees) — class (c1).
  C (table): candidate re-run with its own .rodata
     section bytes poked at their linked VMAs (from the
     candidate ELF) — class (c2).
Tests run in order A, B, C; the first that makes the
captured case fully equal convicts the record. A record
may need A+B etc. — combos AB, AC, BC, ABC are tried if
singles fail.

Usage: he_convict.py gx|hb 0xADDR [...]
Output: decomp/cwork/he-convictions.json (checkpointed).
"""
import json
import os
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
os.environ["AE2RUN_CHAIN"] = "0"
os.environ["AE2RUN_GROUND_TRUTH"] = "1"

import ft_formed as ft  # noqa: E402
import gi_formed  # noqa: E402
import fw_readjudicate as fwr  # noqa: E402
import cprobe  # noqa: E402
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB  # noqa: E402

ft.BUILD_EXTRA_FLAGS = [
    "-fno-isolate-erroneous-paths-dereference",
    "-fno-delete-null-pointer-checks"]
ft.PREFIX_MOD4_2 = True
ft.VMA_LINK = True
ft.FRAME_RELATIVIZE = True
ft.ENTRY_APSR = 0
ft.JOINT_STEERING = True
ft.JOINT_MAX_DEPTH = 12
ft.JOINT_BUDGET = 48
ft.GI_EXT = True
ft.M1 = False

MODE = sys.argv[1]
ADDRS = sys.argv[2:]
ae2 = ft.ae2
IMG = ft.IMAGE.read_bytes()
ORACLE = json.loads((HERE.parent / "extent-oracle-gz.json")
                    .read_text())["extents"]

if MODE == "hb":
    import ha_produce  # noqa: E402
    ft.HA_EXT = True
    POP = {r["address"]: r for r in json.loads(
        (HERE.parent / "population-hb.json").read_text())["functions"]}
else:
    POP = {r["address"]: r for r in json.loads(
        (HERE.parent / "population-gx-formed.json")
        .read_text())["functions"]}

# ---- capture (same spies as he_trace) ----
VMA_CALLS = []
_real_run_vma = ft.ae2._run_vma


def vma_spy(code, addr, regs_in, scratch_in, case, **kw):
    VMA_CALLS.append({"code": code, "addr": addr,
                      "regs_in": regs_in, "scratch_in": scratch_in,
                      "case": case, "kw": kw})
    return _real_run_vma(code, addr, regs_in, scratch_in,
                         case, **kw)


ft.ae2._run_vma = vma_spy
CAP = {}
_orig_run_case = ft.run_case


def spy(orig, cand, addr, regs, image, pokes, case, cap=40000,
        call_model=None, **kw):
    start = len(VMA_CALLS)
    st, det = _orig_run_case(orig, cand, addr, regs, image,
                             pokes, case, cap=cap,
                             call_model=call_model)
    if st in ("fail", "nonreturn") and "case" not in CAP:
        pair = {}
        for call in VMA_CALLS[start:]:
            if call["code"] == orig:
                pair["orig"] = call
            elif call["code"] == cand:
                pair["cand"] = call
        if "orig" in pair and "cand" in pair:
            CAP.update(pair=pair, detail=det, status=st,
                       case=case)
    return st, det


ft.run_case = spy
gi_formed.run_case = spy

_md = Cs(CS_ARCH_ARM, CS_MODE_THUMB)
_md.detail = True
_md.skipdata = True
CMP_REGS = [0] + list(range(4, 12))


def call_targets(code, base):
    out = set()
    for ins in _md.disasm(code, base):
        if ins.mnemonic.startswith("bl") and ins.operands \
                and ins.operands[0].type == 2:
            out.add(ins.operands[0].imm)
    return out


def equal(o, c):
    if o is None or c is None:
        return False
    if any(o[0][i] != c[0][i] for i in CMP_REGS):
        if ae2.frame_delta_explains(o, c, CMP_REGS) is None:
            return False
        # frame delta explains regs; still need sp + mem
    if o[1] != c[1]:
        return False
    om = {k: v for k, v in o[2].items() if k != "stack"}
    cm = {k: v for k, v in c[2].items() if k != "stack"}
    if om != cm:
        if ae2.frame_delta_explains(o, c, CMP_REGS) is None:
            return False
    return True


def run_pair(ocall, ccall, okw, ckw):
    o, _, _ = _real_run_vma(ocall["code"], ocall["addr"],
                            ocall["regs_in"],
                            ocall["scratch_in"], ocall["case"],
                            **okw)
    c, _, _ = _real_run_vma(ccall["code"], ccall["addr"],
                            ccall["regs_in"],
                            ccall["scratch_in"], ccall["case"],
                            **ckw)
    return o, c


def cand_rodata(addr, rec):
    """Rebuild the candidate and read its .rodata* sections
    (VMA, bytes) from the linked ELF."""
    src = Path(HERE.parent) / rec["prior"]["probe_source"] \
        if not str(rec["prior"]["probe_source"]).startswith(
            "decomp") else Path(rec["prior"]["probe_source"])
    if not src.exists():
        src = HERE.parent.parent / rec["prior"]["probe_source"]
    cname, opt = rec["prior"]["probe_semantic_build"].split("@")
    cfg = dict(cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(HERE / "ghidra_types.h")] + \
        list(ft.BUILD_EXTRA_FLAGS)
    symbol = f"fn_{addr:08x}"
    ft.compile_candidate(cfg, src, opt, symbol, addr,
                         rec["size"], f"ft_{symbol}_{cname}")
    elf = cprobe.BUILD / f"ft_{symbol}_{cname}_vma.elf"
    if not elf.exists():
        return {}
    r = subprocess.run([cfg["readelf"] if "readelf" in cfg
                        else cfg["nm"][:-2] + "readelf",
                        "-x", ".rodata", str(elf)],
                       capture_output=True, text=True)
    # Simpler: objcopy each rodata-like section to binary
    out = {}
    r2 = subprocess.run([cfg["nm"][:-2] + "readelf", "-S",
                         str(elf)], capture_output=True,
                        text=True)
    secs = re.findall(r"\]\s+(\.rodata\S*)\s+\w+\s+"
                      r"([0-9a-f]{8})", r2.stdout)
    for name, vma_s in secs:
        vma = int(vma_s, 16)
        if vma == 0:
            continue
        tmp = cprobe.BUILD / "he_rodata.bin"
        subprocess.run([cfg["objcopy"], "-O", "binary",
                        f"--only-section={name}", str(elf),
                        str(tmp)], capture_output=True)
        if tmp.exists() and tmp.stat().st_size:
            out[vma] = tmp.read_bytes()
    return out


OUT = HERE.parent / "he-convictions.json"
done = {}
if OUT.exists():
    done = json.loads(OUT.read_text())

for ADDR_S in ADDRS:
    addr = int(ADDR_S, 16)
    key = f"0x{addr:08x}"
    if key in done:
        print(f"{key}: already convicted, skip", flush=True)
        continue
    CAP.clear()
    rec = POP[key]
    size = rec["size"]
    sc = rec["prior"].get("size_correction")
    if sc:
        size = sc.get("adjudicated_span") or size
    if MODE == "hb":
        tsize = size
        table, _p, _e = ha_produce.analyse(addr, tsize, IMG)
        ft.HA_ENTRY = table
    res = gi_formed.adjudicate_sized(key, rec["prior"], IMG,
                                     fwr.MD, rec["size"])
    entry = {"address": key, "mode": MODE,
             "adjudicated_span": size}
    if "pair" not in CAP:
        entry["class"] = "NO-CAPTURE"
        entry["note"] = ("no failing case in fresh "
                         "adjudication; fail_detail="
                         f"{res['fail_detail']}, comparable="
                         f"{res['comparable']}, blocks "
                         f"{res['blocks_covered']}/"
                         f"{res['blocks_total']}")
        done[key] = entry
        OUT.write_text(json.dumps(done, indent=1))
        print(f"{key}: NO-CAPTURE", flush=True)
        continue
    ocall, ccall = CAP["pair"]["orig"], CAP["pair"]["cand"]
    base_kw = dict(ocall["kw"])
    # fuller extent
    full = ORACLE.get(key, {}).get("span")
    hdr = None
    srcp = Path(HERE.parent) / rec["prior"]["probe_source"]
    if not srcp.exists():
        srcp = Path(rec["prior"]["probe_source"])
    if srcp.exists():
        m = re.search(r"flash 0x[0-9A-Fa-f]+, (\d+) bytes",
                      srcp.read_text(errors="ignore")[:600])
        if m:
            hdr = int(m.group(1))
    full = max([x for x in (full, hdr, size) if x])
    entry["full_span"] = full
    fullbytes = IMG[addr - ft.FLASH: addr - ft.FLASH + full]
    targets = {t for t in call_targets(fullbytes, addr)
               if not (addr <= t < addr + full)}
    entry["ext_targets"] = [f"0x{t:08x}" for t in sorted(targets)]
    rod = None

    def test(extent=False, callees=False, table=False):
        okw = dict(base_kw)
        ckw = dict(base_kw)
        oc = dict(ocall)
        if extent and full > len(ocall["code"]):
            oc = dict(ocall)
            oc["code"] = IMG[addr - ft.FLASH:
                             addr - ft.FLASH + full]
        if callees and targets:
            okw["callees"] = tuple(sorted(targets))
            ckw["callees"] = tuple(sorted(targets))
        if table:
            global rod
            if rod is None:
                rod = cand_rodata(addr, rec)
            if rod:
                pk = dict(ccall["kw"].get("pokes") or {})
                for vma, data in rod.items():
                    pk[vma] = data
                ckw["pokes"] = pk
        o, c = run_pair(oc, ccall, okw, ckw)
        return equal(o, c)

    verdict = None
    for name, kw in (("A extent", {"extent": True}),
                     ("B callees", {"callees": True}),
                     ("C table", {"table": True}),
                     ("AB", {"extent": True, "callees": True}),
                     ("AC", {"extent": True, "table": True}),
                     ("BC", {"callees": True, "table": True}),
                     ("ABC", {"extent": True, "callees": True,
                              "table": True})):
        try:
            if test(**kw):
                verdict = name
                break
        except Exception as e:
            entry.setdefault("test_errors", []).append(
                f"{name}: {type(e).__name__}: {e}")
    entry["class"] = verdict or "UNRESOLVED"
    done[key] = entry
    OUT.write_text(json.dumps(done, indent=1))
    print(f"{key}: {entry['class']} (span {size} -> full "
          f"{full}, targets {len(targets)})", flush=True)
print("he_convict done", flush=True)
