#!/usr/bin/env python3
"""PM coordinator probe: walk each table token's front (bit 32, LSB-first)
guided by the W3 op list; record per-op run lengths vs op lens and the
bit position where the walk ends vs the token window size."""
import json, re, sys

B = json.load(open('/home/hatch/workspace/airreps/pl-scratch/w3/blocks.json'))

def bits_of(hexs):
    out = []
    for byte in bytes.fromhex(hexs):
        for i in range(8):
            out.append((byte >> i) & 1)
    return out

for bundle in ('pro3', 'pro2'):
    toks = {t['label']: t for t in B[bundle]['tokens']}
    for blk in B['op_lists'][bundle]:
        label = blk['block']
        t = toks[label]
        bits = bits_of(t['token_hex'])
        ops = []
        for o in blk['ops']:
            m = re.match(r'([LD])(\d+)', o)
            ops.append((m.group(1), int(m.group(2))))
        pos = 32
        rows = []
        ok = True
        for typ, ln in ops:
            want = 1 if typ == 'L' else 0
            run = 0
            while pos + run < len(bits) and bits[pos + run] == want:
                run += 1
            rows.append((typ, ln, run, run - ln))
            pos += run
            if run == 0:
                ok = False
                break
        endpos = pos
        leftover = len(bits) - endpos
        tail_bits = ''.join(str(x) for x in bits[endpos:endpos+40]) if leftover > 0 else ''
        deficits = [(t_, l, r) for (t_, l, r, d) in rows if d != 0]
        print(f"{bundle} {label}: token {t['token_len']}B={len(bits)} bits, walk ends {endpos}, leftover {leftover}, ok={ok}")
        print(f"   deficits (typ,oplen,run): {deficits}")
        if leftover > 0:
            print(f"   leftover bits: {tail_bits}")
        if not ok:
            print(f"   WALK BROKE at op idx {len(rows)-1} {rows[-1] if rows else ''}")
    print()
