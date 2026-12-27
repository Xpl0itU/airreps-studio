import sys, json, traceback
sys.path.insert(0, 'decomp/cwork/boot-ho')
import ho
RES = {}
def save(): json.dump(RES, open('decomp/cwork/boot-ho/run-splits3.json','w'), indent=1)
JOBS = [
 ('P-6692A-d', [0x08006694, 0x0800669c], 0x08006692, 0x080067e0, 0x08006692),
 ('P-67e0', [0x080067e0, 0x08006800, 0x08006808, 0x08006818, 0x08006824, 0x0800682c], 0x080067e0, 0x080068b0, 0x080067e0),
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
