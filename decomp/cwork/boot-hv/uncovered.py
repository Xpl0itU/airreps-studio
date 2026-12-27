import sys, json
sys.path.insert(0,'decomp/cwork/boot-ho'); sys.path.insert(0,'/home/hatch/.local/lib/python3.12/site-packages'); sys.path.insert(0,'decomp/tools'); sys.path.insert(0,'decomp/cwork/tools')
import ho, bootregion_probe as bp
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
e, lo, hi = (int(x,16) for x in sys.argv[1:4])
pth, m = ho.gen(e, lo, hi)
r = ho.probe_entry(e, lo, hi, pth)
cov = r['coverage']
print(f"{e:#x}: {r['verdict']} cov {cov['blocks_covered']}/{cov['blocks_total']} compared-detail: {r['detail'][:110]}")
unc = [int(x,16) for x in cov['uncovered']]
d_lo, d_hi = (int(x,16) for x in m['descent'])
orig = ho.BASELINE[d_lo-ho.BASE: d_hi-ho.BASE]
blocks, complete = bp.cfg_blocks(orig, d_lo, start=e)
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB|CS_MODE_MCLASS); md.detail=True
insns = {}
for i in md.disasm(orig, d_lo):
    insns[i.address] = i
# predecessors of uncovered blocks
for u in unc:
    preds = []
    for a, i in insns.items():
        if i.mnemonic.replace('.w','') in ('b','beq','bne','bcs','bhs','bcc','blo','bmi','bpl','bvs','bvc','bhi','bls','bge','blt','bgt','ble','cbz','cbnz') and i.operands and i.operands[-1].type == 2 and i.operands[-1].imm == u:
            preds.append(f"{a:#x}:{i.mnemonic} {i.op_str}")
    print(f"UNCOV {u:#x}..{blocks.get(u,0):#x} preds: {preds}")
    a = u
    while a < blocks.get(u, a) and a in insns:
        i = insns[a]; print(f"   {a:#x}: {i.mnemonic} {i.op_str}"); a += i.size
