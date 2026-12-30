#!/usr/bin/env python3
"""NX-R1 dossier generator: stock Capstone disasm + CFG + entry-state scan
+ RAM-copy triple scan, per placed record. Audit tooling only."""
import json, struct, sys
from pathlib import Path
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
from capstone.arm import ARM_OP_IMM, ARM_OP_MEM

WT = Path.home()/"workspace/airreps/nx-r1-wt"
RAW = Path.home()/"workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw"
APP_RAW, APP_BASE = 0xA8000, 0x081CA000
raw = RAW.read_bytes(); app = raw[APP_RAW:APP_RAW+0x19D000]
led = json.loads((WT/"decomp/ledger.json").read_text())
cen = {f["address"]: f for f in json.loads((WT/"decomp/census-s865.json").read_text())["functions"]}
pop = [l.strip() for l in (WT/"decomp/cwork/ns/placed-addrs.txt").read_text().splitlines()[:50] if l.strip()]
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB|CS_MODE_MCLASS); md.detail = True

# RAM-copy triple scan: aligned (src,dst,len) triples anywhere in segment
RAM_RANGES_T = [(0x20000000,0x24000000)]
triples = []
for off in range(0, len(app)-12, 4):
    s,d,l = struct.unpack_from("<III", app, off)
    if APP_BASE <= s < APP_BASE+len(app) and any(lo <= d < hi for lo,hi in RAM_RANGES_T) and 0 < l <= 0x40000 and l % 4 == 0 and s % 4 == 0 and d % 4 == 0 and s+l <= APP_BASE+len(app):
        triples.append((s,d,l,APP_BASE+off))

def blocks_for(addr, size):
    code = app[addr-APP_BASE:addr-APP_BASE+size]
    insns = list(md.disasm(code, addr))
    leaders = {addr}; rets = []
    for i, ins in enumerate(insns):
        m = ins.mnemonic
        if ins.group(1) or m.startswith('b') and m not in ('bic','bkpt') or m in ('cbz','cbnz','tbb','tbh'):
            for op in ins.operands:
                if op.type == ARM_OP_IMM and addr <= op.imm < addr+size:
                    leaders.add(op.imm)
            if i+1 < len(insns): leaders.add(insns[i+1].address)
        if m in ('pop','bx','pop.w') and ('pc' in ins.op_str or 'lr' in ins.op_str):
            rets.append(ins.address)
    bl = sorted(leaders)
    ranges = []
    for j,a in enumerate(bl):
        e = bl[j+1] if j+1 < len(bl) else addr+size
        ranges.append((a,e))
    return insns, ranges

summary = {}
for a_str in pop:
    addr = int(a_str, 16)
    size = led[a_str]["size"]
    insns, ranges = blocks_for(addr, size)
    # entry-state: linear scan, r4-r11 read-before-write (approx: text scan of operands)
    written = set(); livein = []
    for ins in insns:
        ops = ins.op_str.replace(' ','')
        dst = ins.reg_name(ins.operands[0].reg) if ins.operands and ins.mnemonic not in ('cmp','cmn','tst','teq','str','strb','strh','stm','push','b','bl','bx','cbz','cbnz') else None
        for r in range(4,12):
            rn = f"r{r}"
            if rn in ops.split(',')[0] and dst == rn: written.add(rn)
            elif rn in ops and rn not in written and rn not in livein and ins.mnemonic not in ('push','push.w','stm','stmdb','stmia'):
                # read of callee-saved before any write
                if any(tok == rn or tok.startswith(rn+']') or tok.startswith('['+rn) or ('['+rn) in tok or tok == '{'+rn for tok in ops.split(',')):
                    livein.append(rn)
        if ins.mnemonic in ('push','push.w') :
            for r in range(4,12):
                if f"r{r}" in ops: written.add(f"r{r}")
    ram = [t for t in triples if t[0] <= addr < t[0]+t[2]]
    txt = [f"# {a_str} stock size={size} census_conf={cen.get(addr,{}).get('confidence')} calls={[hex(c) for c in led[a_str].get('calls',[])]} caller_count={led[a_str].get('caller_count')}"]
    txt.append(f"BLOCKS {len(ranges)}: " + " ".join(f"{hex(a)}-{hex(e)}" for a,e in ranges))
    txt.append(f"ENTRY_LIVEIN_R4_R11_LINEARSCAN: {livein if livein else 'none'}")
    txt.append(f"RAM_COPY_TRIPLES_COVERING: {[(hex(s),hex(d),hex(l),hex(at)) for s,d,l,at in ram] if ram else 'none'}")
    for ins in insns:
        txt.append(f"{ins.address:#010x}: {ins.mnemonic:8s} {ins.op_str}")
    (WT/f"decomp/cwork/nx/r1/dossiers/{a_str}.txt").write_text("\n".join(txt)+"\n")
    summary[a_str] = {"size": size, "blocks": len(ranges), "ranges": [(hex(a),hex(e)) for a,e in ranges], "livein": livein, "ram": [(hex(s),hex(d),hex(l)) for s,d,l,_ in ram]}
(WT/"decomp/cwork/nx/r1/cfg-summary.json").write_text(json.dumps(summary, indent=1))
print("records", len(summary), "total blocks", sum(v["blocks"] for v in summary.values()), "total size", sum(v["size"] for v in summary.values()))
print("livein flags:", {k:v["livein"] for k,v in summary.items() if v["livein"]})
print("ram flags:", {k:v["ram"] for k,v in summary.items() if v["ram"]})
