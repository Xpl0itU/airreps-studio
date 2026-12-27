import sys, json, traceback
sys.path.insert(0, 'decomp/cwork/boot-ho')
import ho
RES = {}
try: RES = json.load(open('decomp/cwork/boot-ho/run-directed2.json'))
except Exception: pass
def save(): json.dump(RES, open('decomp/cwork/boot-ho/run-directed2.json','w'), indent=1)
JOBS = [
 ('F-4a3e-d', [0x08004a3e], 0x08004a3e, 0x08004a9c, 0x08004a3e),
 ('F-84b4-d', [0x080084b4], 0x080084b4, 0x080084f0, 0x080084b4),
 ('F-8564-d', [0x08008564], 0x08008564, 0x08008624, 0x08008564),
 ('F-ac70-d', [0x0800ac70], 0x0800ac70, 0x0800acf8, 0x0800ac70),
 ('F-b6bc-d', [0x0800b6bc], 0x0800b6bc, 0x0800b7b8, 0x0800b6bc),
 ('F-b84c-d', [0x0800b84c, 0x0800b8c0], 0x0800b84c, 0x0800b8d4, 0x0800b84c),
 ('F-ba4c-d', [0x0800ba4c], 0x0800ba4c, 0x0800bab4, 0x0800ba4c),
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
