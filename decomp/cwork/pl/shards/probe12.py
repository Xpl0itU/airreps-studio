import json, re
bj = json.load(open('/home/hatch/workspace/airreps/pl-scratch/w3/blocks.json'))
def lsb_bits(bts): return ''.join(f'{x:08b}'[::-1] for x in bts)
oplines = {}
for line in open('/home/hatch/workspace/airreps/pl-scratch/coord/table_ops.txt'):
    m = re.match(r'(pro\d) (\S+) plain .*?((?:[LD]\d+(?:@0x[0-9a-f]+)?(?:\[token-overlap\])? ?)+)$', line.strip())
    if not m: continue
    ops=[]
    for tok in m.group(3).split():
        mm = re.match(r'([LD])(\d+)', tok)
        t,n = mm.group(1), int(mm.group(2))
        t = 'L' if t=='L' else 'C'
        if ops and ops[-1][0]==t: ops[-1]=(t, ops[-1][1]+n)
        else: ops.append((t,n))
    oplines[(m.group(1), m.group(2))] = ops
for bundle in ('pro3','pro2'):
    for b in bj[bundle]['tokens']:
        ops = oplines.get((bundle, b['label']))
        if not ops: print(bundle, b['label'], 'no ops'); continue
        bits = lsb_bits(bytes.fromhex(b['token_hex']))
        tot = sum(n for _,n in ops)
        best=None
        for h in range(0, 49):
            pos=h; cnt=0
            for t,n in ops:
                want='1' if t=='L' else '0'
                if bits[pos:pos+n]==want*n: pos+=n; cnt+=1
                else: break
            if best is None or cnt>best[0]: best=(cnt,h,pos)
        print(f"{bundle} {b['label']}: token {b['token_len']}B={len(bits)}b ops {len(ops)} sum {tot}b  best walk: {best[0]}/{len(ops)} ops from head {best[1]}, endpos {best[2]}, leftover {len(bits)-best[2]}b")
