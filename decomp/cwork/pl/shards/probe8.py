import json, itertools
CT = open('/home/hatch/workspace/airreps/apple-firmware/carved_Pro3_9B47/12_CTAB.bin','rb').read()
def lsb_bits(bts): return ''.join(f'{x:08b}'[::-1] for x in bts)
def walk(bits, ops, head, maxskip=0):
    # returns (n_ops_matched, endpos, skips_used) greedy with optional skip search via DP
    from functools import lru_cache
    import sys; sys.setrecursionlimit(100000)
    @lru_cache(maxsize=None)
    def go(i, pos, skips_left):
        if i==len(ops): return (0, pos, ())
        t,n = ops[i]; want='1' if t=='L' else '0'
        best=None
        for k in range(0, (skips_left if maxskip else 0)+1):
            np_=pos+k
            if bits[np_:np_+n]==want*n:
                r=go(i+1, np_+n, skips_left-k)
                if r is not None:
                    cand=(r[0]+1, r[1], ((i,k),)+r[2] if k else r[2])
                    if best is None or cand[0]>best[0]: best=cand
        if best: return best
        return (0, pos, ())
    return go(0, head, maxskip)

# 1) blob3 tail region DP: ops 19..24, bits from 126, allow total skip <= 8
bits3 = lsb_bits(CT[0x4DB454:0x4DB454+21])
tail_ops = [('L',2),('C',8),('L',4),('C',5),('L',10),('C',7)]
r = walk(bits3[126:], tail_ops, 0, maxskip=8)
print('blob3 tail DP (skip<=8): matched', r[0], 'of', len(tail_ops), 'endpos', r[1], 'skips', r[2])

# 2) blob2 walk from various heads, no skips
fo = json.load(open('/home/hatch/workspace/airreps/pl-scratch/w2/final_ops.json'))
ops2 = [(o['op'], o['len']) for o in fo['blob2']]
bits2 = lsb_bits(CT[0x4DB3EA:0x4DB3EA+19])
for h in range(0, 49):
    r = walk(bits2, ops2, h, 0)
    if r[0] >= 8: print(f'blob2 head {h}: matched {r[0]}/{len(ops2)} endpos {r[1]}')
# 3) blob1 walk (ops from parse; start uncertain) heads 0..48
ops1 = [(o['op'], o['len']) for o in fo['blob1']]
bits1 = lsb_bits(CT[0x4DB382:0x4DB382+18])
for h in range(0, 49):
    r = walk(bits1, ops1, h, 0)
    if r[0] >= 8: print(f'blob1 head {h}: matched {r[0]}/{len(ops1)} endpos {r[1]}')

# 4) table blocks: W3 op lists, walk token bits from heads {0,16,32}
bj = json.load(open('/home/hatch/workspace/airreps/pl-scratch/w3/blocks.json'))
print(type(bj), list(bj)[:3] if isinstance(bj, dict) else len(bj))
