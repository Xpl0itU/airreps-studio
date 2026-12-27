#!/usr/bin/env python3
"""Task HV driver: tail sweep under the current probe. Reuses the
HO per-entry machinery (boot-ho/ho.py) unchanged."""
import json, sys
sys.path.insert(0, 'decomp/cwork/boot-ho')
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/tools')
sys.path.insert(0, 'decomp/cwork/tools')
import ho
import bootregion_probe as bp

def probe(entry, lo, hi, pair=False):
    try:
        pth, m = ho.gen(entry, lo, hi, pair=pair)
        r = ho.probe_entry(entry, lo, hi, pth, pair=pair)
        r['meta'] = m
        return r
    except Exception as ex:
        import traceback
        return {"entry": f"{entry:#x}", "verdict": "ERROR",
                "detail": f"{type(ex).__name__}: {ex}",
                "trace": traceback.format_exc()[-800:]}

if __name__ == '__main__':
    jobs = json.loads(sys.argv[1])
    out = {}
    for e, lo, hi in [(int(a,16), int(b,16), int(c,16)) for a,b,c in jobs]:
        r = probe(e, lo, hi)
        out[f"{e:#x}"] = r
        cov = r.get('coverage') or {}
        print(f"{e:#x}: {r['verdict']} | cov {cov.get('blocks_covered')}/{cov.get('blocks_total')} | {r['detail'][:160]}", flush=True)
    dest = sys.argv[2] if len(sys.argv) > 2 else 'decomp/cwork/boot-hv/stage1.json'
    json.dump(out, open(dest, 'w'), indent=1)
