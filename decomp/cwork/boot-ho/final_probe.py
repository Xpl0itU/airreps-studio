import sys, json, traceback
sys.path.insert(0, 'decomp/cwork/boot-ho')
sys.path.insert(0, 'decomp/tools')
import ho, bootregion_probe as bp
from pathlib import Path
built = json.load(open('decomp/cwork/boot-ho/built.json'))
RES = {}
try: RES = json.load(open('decomp/cwork/boot-ho/run-final.json'))
except Exception: pass
def save(): json.dump(RES, open('decomp/cwork/boot-ho/run-final.json','w'), indent=1)
cfg = bp.COMPILERS['gcc13']
for key, info in built.items():
    if key in RES: continue
    e = int(key, 16)
    unit = int(info['unit'], 16)
    src = Path(f"decomp/src/boot/boot_{unit:08x}.c")
    m = info['meta']
    try:
        obj = bp.compile_obj(cfg, src, '-Os', f"fin_{e:08x}")
        cand = bp.vma_bytes(cfg, obj, f"boot_{e:08x}", e, f"fin_{e:08x}_Os")
        d_lo, d_hi = (int(x, 16) for x in m['descent'])
        orig = ho.BASELINE[d_lo - 0x08000000: d_hi - 0x08000000]
        callees = [int(t, 16) for t in m['ext_calls']]
        verdict, detail, cov = bp.semantic_check_nonleaf(
            orig, cand, d_lo, ho.BASELINE, callees,
            m['returns_value'], False, entry=e, cand_addr=e)
        RES[key] = {'verdict': verdict, 'detail': detail, 'coverage': cov,
                    'source': f"src/boot/boot_{unit:08x}.c", 'meta': m}
        print(key, verdict, (detail or '')[:110], flush=True)
    except Exception as ex:
        RES[key] = {'verdict': 'ERROR', 'detail': f'{type(ex).__name__}: {ex}',
                    'trace': traceback.format_exc()[-400:]}
        print(key, 'ERROR', ex, flush=True)
    save()
print('done', sum(1 for v in RES.values() if v['verdict'] == 'PASS'), 'PASS of', len(RES))
