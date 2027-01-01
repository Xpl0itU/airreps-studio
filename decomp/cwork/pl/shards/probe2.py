#!/usr/bin/env python3
"""PL coordinator step-3 probe 2: strict op-order unary parse of table blocks.
Hypothesis (from ls block pair analysis): token bits after a block head encode
ops in order as L n -> 1^n, D n -> 0^n (the MANB unary law). For each block and
each head_skip in 0..48 bits, parse W3's op list strictly and report bits
consumed / first mismatch. Also a variant merging D1 ops away and a variant
where each D op may carry k extra trailing bits (dist field) for k in 0..16."""
import json, pathlib

BASE = pathlib.Path('/home/hatch/workspace/airreps/apple-firmware')
W3 = pathlib.Path('/home/hatch/workspace/airreps/pl-scratch/w3')
blocks = json.loads((W3/'blocks.json').read_text())

def lsb_bits(bts): return ''.join(f'{x:08b}'[::-1] for x in bts)

def parse_ops(opstrs, drop_d1=False):
    ops = []
    for s in opstrs:
        s = s.strip().replace('[token-overlap]','')
        if not s: continue
        if s.startswith('L'): ops.append(('L', int(s[1:])))
        elif s.startswith('D'):
            n, off = s[1:].split('@')
            if drop_d1 and int(n) == 1: continue
            ops.append(('D', int(n), int(off,16)))
    return ops

def strict_parse(bits, ops, head_skip, dist_bits=0):
    """returns (ops_consumed, bits_consumed, fail_info)"""
    p = head_skip
    for idx, o in enumerate(ops):
        want = '1' if o[0]=='L' else '0'
        n = o[1]
        seg = bits[p:p+n]
        if len(seg) < n or seg != want*n:
            return idx, p, f'op {idx} {o}: want {want}^{n} at bit {p}, got {seg!r}'
        p += n
        if o[0]=='D' and dist_bits:
            p += dist_bits
    return len(ops), p, 'OK'

for bundle in ('pro3','pro2'):
    print(f'===== {bundle} =====')
    for tok, opsj in zip(blocks[bundle]['tokens'], blocks['op_lists'][bundle]):
        label = tok['label']
        bits = lsb_bits(bytes.fromhex(tok['token_hex']))
        for variant, dd in (('raw', False), ('dropD1', True)):
            ops = parse_ops(opsj['ops'], drop_d1=dd)
            best = None
            for hs in range(0, 49):
                consumed, p, info = strict_parse(bits, ops, hs)
                score = (consumed, -abs(len(bits)-p))
                if best is None or score > best[0]:
                    best = (score, hs, consumed, p, info)
            _, hs, consumed, p, info = best
            print(f'{label} [{variant}]: ops={len(ops)} best head_skip={hs} consumed_ops={consumed} bits {p}/{len(bits)} :: {info}')
