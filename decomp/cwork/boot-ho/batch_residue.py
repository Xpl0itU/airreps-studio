import sys, json, traceback
sys.path.insert(0, 'decomp/cwork/boot-ho')
import ho
RES = {}
def save(): json.dump(RES, open('decomp/cwork/boot-ho/run-residue.json','w'), indent=1)
led = json.load(open('decomp/ledger-bootregion.json'))['functions']
for a in (0x0800304e, 0x080032fc, 0x08003720):
    key = f"0x{a:08x}"
    try:
        p, m = ho.gen(a, a, a + led[key]['size'])
        r = ho.probe_entry(a, a, a + led[key]['size'], p)
        RES[key] = r
        print(key, r['verdict'], (r.get('detail') or '')[:120], flush=True)
    except Exception as ex:
        RES[key] = {'error': f'{type(ex).__name__}: {ex}'}
        print(key, 'ERROR', ex, flush=True)
    save()
print('done')
