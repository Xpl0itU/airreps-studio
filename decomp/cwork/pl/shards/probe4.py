#!/usr/bin/env python3
"""PL coordinator probe 4: exact bit neighbourhood of the D12 anomaly in b3
(both bundles) and of the pinned dist-128 span in P3 b4. Prints token bits with
run boundaries and the W3 op list, so the segment carrying each op is visible."""
import json, pathlib

W3 = pathlib.Path('/home/hatch/workspace/airreps/pl-scratch/w3')
blocks = json.loads((W3/'blocks.json').read_text())

def lsb_bits(bts): return ''.join(f'{x:08b}'[::-1] for x in bts)

def runs_of(bits):
    out = []; i = 0
    while i < len(bits):
        j = i
        while j < len(bits) and bits[j]==bits[i]: j += 1
        out.append((int(bits[i]), j-i, i)); i = j
    return out

for bundle, label in (('pro3','b3'), ('pro2','b3'), ('pro3','b4')):
    tok = next(t for t in blocks[bundle]['tokens'] if t['label']==label)
    opsj = next(o for o in blocks['op_lists'][bundle] if o['block']==label)
    bits = lsb_bits(bytes.fromhex(tok['token_hex']))
    print(f'===== {bundle} {label} token={tok["token_hex"]}')
    print('ops:', ' '.join(opsj['ops']))
    print('runs (value,len,@bit):')
    print('  ' + ' '.join(f'{v}^{n}@{p}' for v,n,p in runs_of(bits)))
    print()
