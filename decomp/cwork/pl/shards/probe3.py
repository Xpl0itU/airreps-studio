#!/usr/bin/env python3
"""PL coordinator step-3 probe 3: run-segment each table token and align runs
to W3's op list (literal runs must match in order). For every copy op report
the 0-run length in the token vs the op length and the feasible distance set
(from the plain FTAB), so any dist-carrying excess in the run is visible."""
import json, pathlib

BASE = pathlib.Path('/home/hatch/workspace/airreps/apple-firmware')
W3 = pathlib.Path('/home/hatch/workspace/airreps/pl-scratch/w3')
FILES = {'pro3': 'carved_Pro3_9B47/13_FTAB.bin', 'pro2': 'carved_Pro2_9B47/12_FTAB.bin'}
blocks = json.loads((W3/'blocks.json').read_text())
PINNED = {('pro3','header',0x5b):32, ('pro2','header',0x5b):32,
          ('pro3','b3',0x1d6):16, ('pro3','b4',0x235):16, ('pro2','b4',0x235):16,
          ('pro3','b4',0x278):128}

def lsb_bits(bts): return ''.join(f'{x:08b}'[::-1] for x in bts)

def runs_of(bits):
    out = []
    i = 0
    while i < len(bits):
        j = i
        while j < len(bits) and bits[j]==bits[i]: j += 1
        out.append((int(bits[i]), j-i)); i = j
    return out

def parse_ops(opstrs):
    ops = []
    for s in opstrs:
        s = s.strip().replace('[token-overlap]','')
        if not s: continue
        if s.startswith('L'): ops.append(('L', int(s[1:]), None))
        elif s.startswith('D'):
            n, off = s[1:].split('@'); ops.append(('D', int(n), int(off,16)))
    return ops

def feasible_dists(ft, off, n):
    pat = ft[off:off+n]; out = set(); start = 0
    while True:
        p = ft.find(pat, start, off)
        if p < 0: break
        out.add(off-p); start = p+1
    return sorted(out)

for bundle in ('pro3','pro2'):
    ft = (BASE/FILES[bundle]).read_bytes()
    print(f'===== {bundle} =====')
    for tok, opsj in zip(blocks[bundle]['tokens'], blocks['op_lists'][bundle]):
        label = tok['label']
        bits = lsb_bits(bytes.fromhex(tok['token_hex']))
        runs = runs_of(bits)
        ops = parse_ops(opsj['ops'])
        # align: choose run index r0 and require L ops to match 1-runs in order;
        # walk ops and runs together from every starting run offset, score L matches.
        best = None
        for r0 in range(len(runs)):
            ri = r0; score = 0; pairs = []
            for o in ops:
                # advance ri to next run of the right value
                while ri < len(runs) and runs[ri][0] != (1 if o[0]=='L' else 0): ri += 1
                if ri >= len(runs): break
                if o[0]=='L':
                    if runs[ri][1] == o[1]: score += 1
                    pairs.append((o, runs[ri][1]))
                else:
                    pairs.append((o, runs[ri][1]))
                ri += 1
            if best is None or score > best[0]: best = (score, r0, pairs)
        score, r0, pairs = best
        nl = sum(1 for o in ops if o[0]=='L')
        print(f'-- {label}: L-run match {score}/{nl} at run offset {r0}')
        for o, runlen in pairs:
            if o[0]=='D':
                fd = feasible_dists(ft, o[2], o[1])
                pin = PINNED.get((bundle, label, o[2]))
                print(f'   D{o[1]}@{o[2]:#x}: 0-run={runlen} len={o[1]} excess={runlen-o[1]} '
                      f'dists={fd[:6]}{"..." if len(fd)>6 else ""} pinned={pin}')
