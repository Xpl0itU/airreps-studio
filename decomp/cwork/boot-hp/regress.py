import sys, json
sys.path.insert(0, 'decomp/cwork/boot-ho')
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/tools')
import ho
# (entry, span_lo, span_hi) per each tranche's own probe geometry
JOBS = [
    (0x08003110, 0x08003110, 0x08003174),   # HN regression pair
    (0x0800a360, 0x0800a360, 0x0800a40c),   # HN regression pair
    (0x08005e64, 0x08005e64, 0x080061d0),   # CN head of the sf unit
    (0x080060dc, 0x08005e64, 0x080061d0),   # HO union-coverage entry
    (0x080048c0, 0x080048c0, 0x0800495a),   # CN directed+pokes entry
    (0x080065f4, 0x080065f4, 0x08006834),   # HO promoted head
]
for e, lo, hi in JOBS:
    pth, m = ho.gen(e, lo, hi)
    r = ho.probe_entry(e, lo, hi, pth)
    print(f"{e:#x}: {r['verdict']} | {r['detail'][:130]}", flush=True)
