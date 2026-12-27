import sys, json, traceback
sys.path.insert(0, 'decomp/cwork/boot-ho')
import ho
RES = {}
def save(): json.dump(RES, open('decomp/cwork/boot-ho/run-splits2.json','w'), indent=1)
JOBS = [
 ('P-6692-d', [0x08006694, 0x0800669c, 0x080066a0], 0x08006692, 0x08006834, 0x08006692),
 ('P-b16c-d', [0x0800b16c], 0x0800b16c, 0x0800b1ac, 0x0800b16c),
 ('P-b1ac-d', [0x0800b1ac], 0x0800b1ac, 0x0800b358, 0x0800b1ac),
 ('P-b358-d', [0x0800b358], 0x0800b358, 0x0800b5e8, 0x0800b358),
]
for tag, entries, olo, ohi, glo in JOBS:
    try:
        r = ho.probe_unit(entries, olo, ohi, lo=glo)
        RES[tag] = r
        for e in r['entries']:
            print(tag, e['entry'], e['verdict'], (e.get('detail') or '')[:130], flush=True)
    except Exception as ex:
        RES[tag] = {'error': f'{type(ex).__name__}: {ex}', 'trace': traceback.format_exc()[-500:]}
        print(tag, 'ERROR', ex, flush=True)
    save()
print('done')
