import sys, json
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/tools')
import bootregion_probe as bp
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
from pathlib import Path
BASE = 0x08000000
img = Path('decomp/build/bootregion/probe-baseline.bin').read_bytes()
E, SZ = 0x08006ba8, 6412
code = img[E-BASE:E-BASE+SZ]
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS); md.detail = True
# replicate cfg_blocks descent to harvest the insn dict
end = E + SZ
insns = {}
work = [E]; seen = set()
_IT = ("it","itt","ite","ittt","itte","itet","itttt","ittte","itete","ittee","ittet")
branches = {"b","beq","bne","bcs","bhs","bcc","blo","bmi","bpl","bvs","bvc","bhi","bls","bge","blt","bgt","ble"}
while work:
    a = work.pop(); it_arms = 0
    while E <= a < end and a not in seen:
        got = list(md.disasm(code[a-E:end-E], a, count=1))
        if not got: break
        i = got[0]; seen.add(a); insns[a] = i
        m = i.mnemonic.replace(".w",""); nxt = a + i.size
        predicated = it_arms > 0
        if m in _IT: it_arms = len(m)-1
        elif it_arms: it_arms -= 1
        if m in ("tbb","tbh"):
            idx = i.reg_name(i.operands[0].mem.index) if i.operands and i.operands[0].type==3 else None
            bound = bp._tbb_bound(insns, a, idx) if idx else None
            work.extend(bp._tbb_targets(code, E, a, m, bound)); break
        if m == "bx" and "lr" not in i.op_str and not predicated: break
        if m == "bx" or (m == "pop" and "pc" in i.op_str):
            if predicated: a = nxt; continue
            break
        if m.startswith("ldr") and i.op_str.startswith("pc,"):
            if predicated: a = nxt; continue
            break
        if m in branches:
            t = i.operands[-1].imm
            if E <= t < end: work.append(t)
            if i.cc == 15 and m == "b": break
            a = nxt; continue
        if m in ("cbz","cbnz"):
            t = i.operands[-1].imm
            if E <= t < end: work.append(t)
            a = nxt; continue
        a = nxt
with open('decomp/cwork/boot-hr/parser.asm','w') as f:
    for a in sorted(insns):
        i = insns[a]
        f.write(f"0x{a:08x}  {i.mnemonic:9s} {i.op_str}\n")
blocks, complete = bp.cfg_blocks(code, E)
print("insns:", len(insns), "blocks:", len(blocks), "complete:", complete)
json.dump({f"{a:#x}": [i.mnemonic, i.op_str] for a,i in insns.items()},
          open('decomp/cwork/boot-hr/parser-insns.json','w'))
