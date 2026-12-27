import sys, json, traceback
sys.path.insert(0, 'decomp/cwork/boot-ho')
import ho
RES = {}
try: RES = json.load(open('decomp/cwork/boot-ho/run-entries.json'))
except Exception: pass
def save(): json.dump(RES, open('decomp/cwork/boot-ho/run-entries.json','w'), indent=1)
JOBS = [
 # tag, entries, orig_lo, orig_hi, gen_lo
 ('F-fpcluster2', [0x080061d0, 0x080063ac, 0x08006424, 0x08006592], 0x08005e64, 0x080065f4, 0x08005e64),
 ('F-sfcluster', [0x080060dc, 0x080060e6, 0x08006106, 0x08006152, 0x0800616c, 0x0800617c], 0x08005e64, 0x080061d0, 0x08005e64),
 ('E-326c', [0x0800326c], 0x0800326c, 0x080032d4, 0x0800326c),
 ('E-8b1c', [0x08008b1c], 0x08008b1c, 0x08008b38, 0x08008b1c),
 ('E-b684', [0x0800b684], 0x0800b684, 0x0800b6bc, 0x0800b684),
 ('E-b686', [0x0800b686], 0x0800b684, 0x0800b6bc, 0x0800b686),
]
for tag, entries, olo, ohi, glo in JOBS:
    if tag in RES: continue
    try:
        r = ho.probe_unit(entries, olo, ohi, lo=glo)
        RES[tag] = r
        for e in r['entries']:
            print(tag, e['entry'], e['verdict'], (e.get('detail') or '')[:110], flush=True)
    except Exception as ex:
        RES[tag] = {'error': f'{type(ex).__name__}: {ex}', 'trace': traceback.format_exc()[-600:]}
        print(tag, 'ERROR', ex, flush=True)
    save()
print('done')
