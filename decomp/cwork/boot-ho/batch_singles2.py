import sys, json, traceback
sys.path.insert(0, 'decomp/cwork/boot-ho')
import ho
RES = {}
def save(): json.dump(RES, open('decomp/cwork/boot-ho/run-singles2.json','w'), indent=1)
led = json.load(open('decomp/ledger-bootregion.json'))['functions']
for a in (0x0800406c, 0x08005118, 0x08005954, 0x08005d64, 0x08005d96,
          0x080087e0, 0x080086b4, 0x08004fe8, 0x08004db2, 0x0800b910):
    key = f"0x{a:08x}"
    try:
        p, m = ho.gen(a, a, a + led[key]['size'])
        r = ho.probe_entry(a, a, a + led[key]['size'], p)
        RES[key] = r
        print(key, r['verdict'], (r.get('detail') or '')[:130], flush=True)
    except Exception as ex:
        RES[key] = {'error': f'{type(ex).__name__}: {ex}', 'trace': traceback.format_exc()[-400:]}
        print(key, 'ERROR', ex, flush=True)
    save()
print('done')
