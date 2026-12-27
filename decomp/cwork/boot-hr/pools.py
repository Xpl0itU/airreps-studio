import json, struct, sys
from pathlib import Path
img = Path('decomp/build/bootregion/probe-baseline.bin').read_bytes()
BASE=0x08000000
insns = {int(k,16): v for k,v in json.load(open('decomp/cwork/boot-hr/parser-insns.json')).items()}
want = [int(x,16) for x in sys.argv[1:]]
for a in sorted(insns):
    mn, ops = insns[a]
    if mn.startswith('ldr') and '[pc,' in ops:
        import re
        m = re.search(r'#0x([0-9a-f]+)\]', ops)
        if not m: continue
        pc = (a + 4) & ~3
        tgt = pc + int(m.group(1),16)
        if want and tgt not in want: continue
        w = struct.unpack_from('<I', img, tgt-BASE)[0]
        print(f"0x{a:08x}  {mn} {ops}  -> [0x{tgt:08x}] = 0x{w:08x}")
