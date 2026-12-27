import sys, json, traceback
sys.path.insert(0, 'decomp/cwork/boot-ho')
import ho
RES = {}
try: RES = json.load(open('decomp/cwork/boot-ho/run-units.json'))
except Exception: pass
def save(): json.dump(RES, open('decomp/cwork/boot-ho/run-units.json','w'), indent=1)
UNITS = [
 ([0x08004a3e], 0x08004a3e, 0x08004a9c, 'F-4a3e'),
 ([0x080061d0, 0x080063ac, 0x08006424, 0x08006592], 0x080061d0, 0x080065f4, 'F-fpcluster'),
 ([0x080068b0, 0x080068e0], 0x080068b0, 0x08006ba8, 'F-68b0'),
 ([0x080084b4], 0x080084b4, 0x080084f0, 'F-84b4'),
 ([0x08008564, 0x080085d2], 0x08008564, 0x08008624, 'F-8564'),
 ([0x0800a3d0, 0x0800a400], 0x0800a3d0, 0x0800a40c, 'F-a3d0'),
 ([0x0800ac70], 0x0800ac70, 0x0800acf8, 'F-ac70'),
 ([0x0800b684, 0x0800b686], 0x0800b684, 0x0800b6bc, 'F-b684'),
 ([0x0800b6bc], 0x0800b6bc, 0x0800b7b8, 'F-b6bc'),
 ([0x0800b84c, 0x0800b8c0], 0x0800b84c, 0x0800b8d4, 'F-b84c'),
 ([0x0800ba4c], 0x0800ba4c, 0x0800bab4, 'F-ba4c'),
 ([0x08003000, 0x08003044], 0x08003000, 0x0800304e, 'F-3000'),
 ([0x08008bc4, 0x08008bc6], 0x08008bc4, 0x08008c08, 'F-8bc4'),
]
for entries, lo, hi, tag in UNITS:
    if tag in RES: continue
    try:
        r = ho.probe_unit(entries, lo, hi)
        RES[tag] = r
        for e in r['entries']:
            print(tag, e['entry'], e['verdict'], (e['detail'] or '')[:110], flush=True)
    except Exception as ex:
        RES[tag] = {'error': f'{type(ex).__name__}: {ex}', 'trace': traceback.format_exc()[-600:]}
        print(tag, 'ERROR', ex, flush=True)
    save()
print('done')
