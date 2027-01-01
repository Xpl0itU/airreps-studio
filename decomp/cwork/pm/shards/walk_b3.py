#!/usr/bin/env python3
"""PM coordinator probe 3: strict guided front walk of the two b3 tokens
(the only blocks whose decisive op is a fully pinned (3,16)) over all
head sizes 0..64 and both bit orders. An op scores EXACT if its run ==
op len, DEF8 if it is a copy with run == len-8, SPLIT if run differs by
<=2 (difflib zero-run split freedom), else BAD. Report the best heads."""
import json, re

B = json.load(open('/home/hatch/workspace/airreps/pl-scratch/w3/blocks.json'))

def bits_of(hexs, lsb=True):
    out = []
    for byte in bytes.fromhex(hexs):
        rng = range(8) if lsb else range(7, -1, -1)
        for i in rng:
            out.append((byte >> i) & 1)
    return out

for bundle in ('pro3', 'pro2'):
    toks = {t['label']: t for t in B[bundle]['tokens']}
    blk = [b for b in B['op_lists'][bundle] if b['block'] == 'b3'][0]
    ops = []
    for o in blk['ops']:
        m = re.match(r'([LD])(\d+)', o)
        ops.append((m.group(1), int(m.group(2))))
    t = toks['b3']
    print(f"== {bundle} b3 token {t['token_hex']} ({t['token_len']}B), {len(ops)} ops")
    for lsb in (True, False):
        bits = bits_of(t['token_hex'], lsb)
        scored = []
        for head in range(0, 65):
            pos = head
            exact = def8 = split = bad = 0
            d12 = None
            for idx, (typ, ln) in enumerate(ops):
                want = 1 if typ == 'L' else 0
                run = 0
                while pos + run < len(bits) and bits[pos + run] == want:
                    run += 1
                if run == ln:
                    exact += 1
                elif typ == 'D' and run == ln - 8:
                    def8 += 1
                elif abs(run - ln) <= 2 and run > 0:
                    split += 1
                else:
                    bad += 1
                if typ == 'D' and ln == 12:
                    d12 = (run, pos)
                pos += run
                if run == 0:
                    break
            scored.append((bad, -def8, -exact, head, exact, def8, split, len(bits) - pos, d12))
        scored.sort()
        for s in scored[:3]:
            bad, _, _, head, exact, def8, split, leftover, d12 = s
            print(f"  lsb={lsb} head={head}: exact {exact} def8 {def8} split {split} bad {bad}, leftover {leftover} bits, D12 run/pos {d12}")
    print()
