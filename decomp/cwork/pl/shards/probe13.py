import json, re
bj = json.load(open('/home/hatch/workspace/airreps/pl-scratch/w3/blocks.json'))
def msb_bits(bts): return ''.join(f'{x:08b}' for x in bts)
def lsb_bits(bts): return ''.join(f'{x:08b}'[::-1] for x in bts)
oplines = {}
for line in open('/home/hatch/workspace/airreps/pl-scratch/coord/table_ops.txt'):
    m = re.match(r'(pro\d) (\S+) plain .*?((?:[LD]\d+(?:@0x[0-9a-f]+)?(?:\[token-overlap\])? ?)+)$', line.strip())
    if not m: continue
    ops=[]
    for tok in m.group(3).split():
        mm = re.match(r'([LD])(\d+)', tok)
        t = 'L' if mm.group(1)=='L' else 'C'; n=int(mm.group(2))
        if ops and ops[-1][0]==t: ops[-1]=(t, ops[-1][1]+n)
        else: ops.append((t,n))
    oplines[(m.group(1), m.group(2))] = ops
def bestwalk(bits, ops):
    best=(0,0,0)
    for h in range(0, 65):
        pos=h; cnt=0
        for t,n in ops:
            want='1' if t=='L' else '0'
            if bits[pos:pos+n]==want*n: pos+=n; cnt+=1
            else: break
        if cnt>best[0]: best=(cnt,h,pos)
    return best
for bundle in ('pro3','pro2'):
    for b in bj[bundle]['tokens']:
        ops = oplines.get((bundle, b['label']))
        if not ops: continue
        tb = bytes.fromhex(b['token_hex'])
        print(bundle, b['label'], 'MSB best:', bestwalk(msb_bits(tb), ops), 'of', len(ops))
# string blobs MSB for contrast
fo = json.load(open('/home/hatch/workspace/airreps/pl-scratch/w2/final_ops.json'))
CT = open('/home/hatch/workspace/airreps/apple-firmware/carved_Pro3_9B47/12_CTAB.bin','rb').read()
for name,(st,flen) in {'blob1':(0x4DB382,18),'blob2':(0x4DB3EA,19),'blob3':(0x4DB454,21)}.items():
    ops=[(o['op'],o['len']) for o in fo[name]]
    print(name, 'MSB best:', bestwalk(msb_bits(CT[st:st+flen]), ops), 'of', len(ops))
