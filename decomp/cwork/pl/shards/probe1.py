#!/usr/bin/env python3
"""PL coordinator step-3 probe: MANB-style bit parse of the 10 table blocks.
Uses W3's op lists (blocks.json) + plain FTABs. For each block: merge adjacent
literal ops, compute candidate distances for each deletion op from the plain
stream, walk the token bits (LSB-first) matching literal 1-runs in op order,
and tabulate the bit segment left for each copy op vs (len, dist)."""
import json, pathlib

BASE = pathlib.Path('/home/hatch/workspace/airreps/apple-firmware')
W3 = pathlib.Path('/home/hatch/workspace/airreps/pl-scratch/w3')
FILES = {'pro3': ('carved_Pro3_9B47/12_CTAB.bin', 'carved_Pro3_9B47/13_FTAB.bin'),
         'pro2': ('carved_Pro2_9B47/11_CTAB.bin', 'carved_Pro2_9B47/12_FTAB.bin')}
blocks = json.loads((W3/'blocks.json').read_text())

def lsb_bits(bts): return ''.join(f'{x:08b}'[::-1] for x in bts)

def parse_ops(opstrs):
    ops = []
    for s in opstrs:
        s = s.strip()
        if not s: continue
        overlap = '[token-overlap]' in s
        s = s.replace('[token-overlap]','')
        if s.startswith('L'):
            n = int(s[1:])
            if ops and ops[-1][0]=='L': ops[-1] = ('L', ops[-1][1]+n)
            else: ops.append(('L', n))
        elif s.startswith('D'):
            n, off = s[1:].split('@')
            ops.append(('D', int(n), int(off,16), overlap))
    return ops

def occurrences(ft, off, n):
    """all start positions p < off with ft[p:p+n]==ft[off:off+n], source fully before off (non-overlap) or overlapping"""
    pat = ft[off:off+n]; out = []
    start = 0
    while True:
        p = ft.find(pat, start, off)
        if p < 0: break
        out.append(p); start = p+1
    return out

for bundle in ('pro3','pro2'):
    ft = (BASE/FILES[bundle][1]).read_bytes()
    print(f'===== {bundle} =====')
    for tok, opsj in zip(blocks[bundle]['tokens'], blocks['op_lists'][bundle]):
        label = tok['label']
        bits = lsb_bits(bytes.fromhex(tok['token_hex']))
        ops = parse_ops(opsj['ops'])
        # literal 1-run sequence in token bits
        runs = []
        i = 0
        while i < len(bits):
            j = i
            while j < len(bits) and bits[j]==bits[i]: j += 1
            runs.append((int(bits[i]), j-i)); i = j
        ones = [n for b,n in runs if b==1]
        lits = [o[1] for o in ops if o[0]=='L']
        print(f'-- {label}: token {tok["token_len"]}B bits={len(bits)}')
        print(f'   L ops (merged): {lits}')
        print(f'   1-runs in token: {ones}')
        print(f'   match: {ones == lits}')
        # per-D-op candidate distances
        for o in ops:
            if o[0]=='D':
                _, n, off, ov = o
                occ = occurrences(ft, off, n)
                dists = sorted({off-p for p in occ})
                print(f'   D{n}@{off:#x} overlapflag={ov} occ={len(occ)} dists={dists[:8]}{"..." if len(dists)>8 else ""}')
