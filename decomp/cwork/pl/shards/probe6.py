import json
CT = open('/home/hatch/workspace/airreps/apple-firmware/carved_Pro3_9B47/12_CTAB.bin','rb').read()
def lsb_bits(bts): return ''.join(f'{x:08b}'[::-1] for x in bts)
FRONTS = {'blob1': (0x4DB382, 18, [11,32,30]),
          'blob2': (0x4DB3EA, 19, [11,317,12,9,32,267,530]),
          'blob3': (0x4DB454, 21, [11,18,933,12,956,20,107,34,10])}
for name,(st,flen,tail) in FRONTS.items():
    fr = CT[st:st+flen]
    print(name, 'front hex:', fr.hex())
    print('   u16LE:', [int.from_bytes(fr[i:i+2],'little') for i in range(0,flen-1,2)], ' tailcount:', len(tail))
# blob3 narrative ops (W2 report section 1), listed flags from tail order
# ops: (type, len, listed)
b3 = [('L',4,0),('C',4,0),('L',12,0),('C',4,1),('L',2,0),('C',5,1),('L',3,0),('C',1,0),
      ('L',7,0),('C',4,1),('L',25,0),('C',2,0),('L',1,0),('C',5,1),('L',1,0),('C',1,0),
      ('L',1,0),('C',6,1),('C',6,1),('L',2,0),('C',8,1),('L',4,0),('C',5,1),('L',10,0),('C',7,1)]
bits = lsb_bits(CT[0x4DB454:0x4DB454+21])
print('blob3 front bits len', len(bits))
# DP: state (op_idx, bitpos) -> min inserted-bits cost; transitions:
#  op consumes exactly len of its bit; optionally before any op, insert k bits (k in 1..16) cost 1 per insertion event
#  head: start at any bitpos h in 0..40 with cost 0 (head bits free); end: after last op, remaining bits <= 16 free (pad)
from functools import lru_cache
import sys
sys.setrecursionlimit(10000)
N=len(b3)
best={}
# BFS/DP over (i,pos) with cost = (n_insert_events, total_inserted_bits)
from heapq import heappush, heappop
start=[(0,0,h,()) for h in range(0,41)]
seen={}
pq=[]
for c0 in start: heappush(pq,(0,0,c0[1],c0[2],c0[3]))
target=None
while pq:
    ev,ib,i,pos,path = heappop(pq)
    key=(i,pos)
    if key in seen and seen[key]<=(ev,ib): continue
    seen[key]=(ev,ib)
    if i==N:
        if len(bits)-pos<=24: target=(ev,ib,pos,path); break
        continue
    t,n,listed = b3[i]
    want='1' if t=='L' else '0'
    # consume run
    if bits[pos:pos+n]==want*n:
        heappush(pq,(ev,ib,i+1,pos+n,path+((i,pos,'run'),)))
    # insert k bits before this op (k=1..16), then consume run
    for k in range(1,17):
        np_=pos+k
        if bits[np_:np_+n]==want*n:
            heappush(pq,(ev+1,ib+k,i+1,np_+n,path+((i,pos,f'ins{k}'),)))
print('blob3 DP result:', target[:3] if target else None)
if target:
    print('path:', target[3])
