import sys, json, traceback
sys.path.insert(0, 'decomp/cwork/boot-ho')
import ho
RES = {}
try: RES = json.load(open('decomp/cwork/boot-ho/run-directed.json'))
except Exception: pass
def save(): json.dump(RES, open('decomp/cwork/boot-ho/run-directed.json','w'), indent=1)
JOBS = [
 ('F-sfcluster-d', [0x080060dc, 0x080060e6, 0x08006106, 0x08006152, 0x0800616c, 0x0800617c], 0x08005e64, 0x080061d0, 0x08005e64),
 ('E-326c-d', [0x0800326c], 0x0800326c, 0x080032d4, 0x0800326c),
]
for tag, entries, olo, ohi, glo in JOBS:
    if tag in RES: continue
    try:
        r = ho.probe_unit(entries, olo, ohi, lo=glo)
        RES[tag] = r
        for e in r['entries']:
            print(tag, e['entry'], e['verdict'], (e.get('detail') or '')[:130], flush=True)
    except Exception as ex:
        RES[tag] = {'error': f'{type(ex).__name__}: {ex}', 'trace': traceback.format_exc()[-600:]}
        print(tag, 'ERROR', ex, flush=True)
    save()
print('done')
