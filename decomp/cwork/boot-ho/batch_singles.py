import sys, json, traceback
sys.path.insert(0, 'decomp/cwork/boot-ho')
sys.path.insert(0, 'decomp/tools')
import ho, bootregion_probe as bp
from pathlib import Path
OOS = {0x08003048, 0x080045e0, 0x08006ba8, 0x08008a2a, 0x08008c80,
       0x0800b5e8, 0x0800bb28, 0x0800c008}
SPLIT = {0x080065f4, 0x0800b16c}
groups = json.load(open('decomp/cwork/boot-ho/groups.json'))
led = json.load(open('decomp/ledger-bootregion.json'))['functions']
SINGLES = []
for fam in groups:
    ms = fam['members']
    if len(ms) != 1: continue
    a = int(ms[0]['addr'], 16)
    if a in OOS or a in SPLIT: continue
    if ms[0]['form'] != 'asm': continue
    SINGLES.append(a)
print('singles derived:', len(SINGLES), flush=True)
RES = {}
try: RES = json.load(open('decomp/cwork/boot-ho/run-singles.json'))
except Exception: pass
def save(): json.dump(RES, open('decomp/cwork/boot-ho/run-singles.json','w'), indent=1)
BASELINE = bp.BASELINE.read_bytes()
for a in SINGLES:
    key = f"0x{a:08x}"
    if key in RES: continue
    size = led[key]['size']; hi = a + size
    try:
        p, m = ho.gen(a, a, hi)
        fn = {"address": key, "callees": m['ext_calls'],
              "group": "ho-single", "leaf": len(m['ext_calls'])==0,
              "returns_value": m['returns_value'], "size": size,
              "source": str(Path(p).resolve()), "symbol": f"boot_{a:08x}"}
        r = bp.probe(fn, ['gcc13','gcc15','llvm-et'], True, BASELINE)
        RES[key] = {"probe": r, "meta": m}
        sem = r.get('semantic') or {}
        print(key, r['tier'], (sem.get('detail') or '')[:100],
              'exit_r1:', m['exit_r1_writes'], flush=True)
    except Exception as ex:
        RES[key] = {"error": f"{type(ex).__name__}: {ex}", "trace": traceback.format_exc()[-500:]}
        print(key, 'ERROR', ex, flush=True)
    save()
print('done')
