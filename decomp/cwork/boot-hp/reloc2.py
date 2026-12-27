import sys, json
sys.path.insert(0, 'decomp/cwork/boot-ho')
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/tools')
import ho, bootregion_probe as bp
from pathlib import Path
ENTRY = 0x08006424; RELOC = 0x0800d000
pth, meta = ho.gen(ENTRY, 0x08005e64, 0x080065f4)
src = Path(pth).read_text()
src = src.replace('.text.func_08006424', '.text.func_0800d000').replace('boot_08006424', 'boot_0800d000')
rp = Path('decomp/cwork/boot-hp/cand_08006424_reloc.c'); rp.write_text(src)
cfg = bp.COMPILERS['gcc13']
obj = bp.compile_obj(cfg, rp, '-Os', f'hpreloc_{ENTRY:08x}')
cand = bp.vma_bytes(cfg, obj, 'boot_0800d000', RELOC, f'hpreloc_{ENTRY:08x}')
print("relocated cand len", len(cand))
case = json.load(open('decomp/cwork/boot-hp/divcase-08006424.json'))
regs, seed = case['regs'], case['seed']
out = bp._run_stubbed(cand, RELOC, ho.BASELINE, regs, seed, frozenset([0x08006592]))
import json as _j; open("decomp/cwork/boot-hp/reloc2-out.json","w").write(_j.dumps([hex(x) for x in out[0][0][:6]]))
# also verify the BL in the relocated bytes targets 0x08006592 absolute
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
for ins in md.disasm(bytes(cand), RELOC):
    if ins.mnemonic == 'bl':
        print(f"bl at {ins.address:#x} -> {ins.op_str}")
