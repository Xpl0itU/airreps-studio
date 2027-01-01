import json
CT = open('/home/hatch/workspace/airreps/apple-firmware/carved_Pro3_9B47/12_CTAB.bin','rb').read()
def lsb_bits(bts): return ''.join(f'{x:08b}'[::-1] for x in bts)
def rle(s):
    out=[]
    for ch in s:
        if out and out[-1][0]==ch: out[-1][1]+=1
        else: out.append([ch,1])
    return out
fo = json.load(open('/home/hatch/workspace/airreps/pl-scratch/w2/final_ops.json'))
FRONTS = {  # (ct_start, front_len, tail_values)
 'blob1': (0x4DB382, 18, [11,32,30]),
 'blob2': (0x4DB3EA, 19, [11,317,12,9,32,267,530]),
 'blob3': (0x4DB454, 21, [11,18,933,12,956,20,107,34,10]),
}
for name,(st,flen,tail) in FRONTS.items():
    front = CT[st:st+flen]
    bits = lsb_bits(front)
    ops = [(o['op'], o['len']) for o in fo[name]]
    sumL = sum(n for t,n in ops if t=='L'); sumC = sum(n for t,n in ops if t=='C')
    print(f"== {name}: front {flen}B={len(bits)} bits; parse ops={len(ops)} sumL={sumL} sumC={sumC} sum={sumL+sumC} surplus={len(bits)-sumL-sumC}")
    print("   front runs:", ' '.join(f"{c}{n}" for c,n in rle(bits)))
    print("   op lens   :", ' '.join(f"{t}{n}" for t,n in ops))
    # walk: consume unary run per op, report mismatch/gap
    pos=0; ok=True
    for idx,(t,n) in enumerate(ops):
        want = '1' if t=='L' else '0'
        got=0
        while pos+got < len(bits) and bits[pos+got]==want: got+=1
        if got!=n:
            print(f"   op{idx} {t}{n}: run at bit {pos} is {want}x{got} MISMATCH")
            ok=False
            # resync attempt: skip to next occurrence of want-run of length n? just stop detailed walk
            break
        pos+=n
    if ok: print(f"   walk consumed {pos} bits exactly; leftover {len(bits)-pos} bits: {bits[pos:][:64]}")
