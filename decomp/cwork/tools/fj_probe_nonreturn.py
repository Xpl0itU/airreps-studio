#!/usr/bin/env python3
"""FJ probe: classify a non-return case by cap escalation.

Usage: fj_probe_nonreturn.py <addr> <std|gen|gen2> <idx> [cap]
Std-case generation replicates semantic_check_vma exactly
(one master draw consumed per preceding case)."""
import sys, random
sys.path.insert(0, '/home/hatch/workspace/airreps/fork-rewrite/decomp/cwork/tools')
import verify_ej  # declarations
import importlib.util
def _load(n, f):
    s = importlib.util.spec_from_file_location(n, f)
    m = importlib.util.module_from_spec(s); s.loader.exec_module(m); return m
T = '/home/hatch/workspace/airreps/fork-rewrite/decomp/cwork/tools/'
vdn = _load('verify_dn', T + 'verify_dn.py')
vdo = _load('verify_do', T + 'verify_do.py')
vdp = _load('verify_dp', T + 'verify_dp.py')
vdz = _load('verify_dz', T + 'verify_dz.py')
gdp = _load('gen_dp', T + 'gen_dp.py')
ae2 = vdp.ae2
import cprobe

ADDR = int(sys.argv[1], 16)
SPAN = vdz.span_of(sys.argv[1])
KIND = sys.argv[2]
IDX = int(sys.argv[3])
CAP = int(sys.argv[4]) if len(sys.argv) > 4 else 5000000
img = cprobe.IMAGE.read_bytes()
orig = img[ADDR - cprobe.FLASH_OF_RAW0: ADDR - cprobe.FLASH_OF_RAW0 + SPAN]
gdp.gen(ADDR, SPAN, lo=vdz.LO.get(sys.argv[1]))
cand = vdn.build_cand(f'func_{ADDR:08x}',
                      f'cwork/dp/func_{ADDR:08x}__{ADDR:08x}.c',
                      ADDR, SPAN, False)

if KIND == 'std':
    rng_master = random.Random(ADDR)
    case = IDX
    _seed = None
    for _c in range(case + 1):
        _seed = rng_master.randrange(1 << 30) + _c
    rng = random.Random(_seed)
    zero_ram = (case % 4 == 3)
    scratch = b"\x00" * 0x10000 if zero_ram else \
        bytes(rng.randrange(256) for _ in range(4096)) + \
        b"\x00" * (0x10000 - 4096)
    family = case % 3
    if family == 0:
        regs = [rng.randrange(0, 256) for _ in range(13)]
    elif family == 1:
        base = ae2.VMA_SCRATCH + 0x100
        offs = sorted(rng.randrange(0, 0x40) * 4 for _ in range(4))
        regs = [base + o for o in offs] + \
            [rng.randrange(0, 256) for _ in range(9)]
    else:
        regs = []
        for _ in range(13):
            kind = rng.randrange(4)
            if kind == 0: regs.append(rng.randrange(0, 64))
            elif kind == 1: regs.append(ae2.VMA_SCRATCH + rng.randrange(0, 0x800) * 4)
            elif kind == 2: regs.append(rng.randrange(0, 2 ** 32))
            else: regs.append(ae2.VMA_SCRATCH + rng.randrange(0, 0x1000))
    cs = {"regs": regs, "scratch_in": scratch, "case": case,
          "zero_ram": zero_ram, "pokes": None, "call_model": None}
elif KIND == 'gen':
    cs = vdo.generic_cases(ADDR, SPAN)[IDX]
else:
    cs = vdo.generic_cases2(ADDR, SPAN)[IDX]

def counted_run(code):
    for cap in (40000, 300000, 1000000, 6000000, CAP):
        r, err, _ = vdp.dn_run_cap(code, ADDR, cs["regs"],
                                   cs["scratch_in"], cs["case"],
                                   zero_ram=cs["zero_ram"],
                                   pokes=cs.get("pokes"),
                                   call_model=cs.get("call_model"),
                                   cap=cap)
        if r is not None:
            return r, f"completed at cap {cap}"
    return None, f"not completed at cap {CAP}: {err}"

o, onote = counted_run(orig)
print(f"orig: {onote}")
c, cnote = counted_run(cand)
print(f"cand: {cnote}")
if o is not None and c is not None:
    why = vdn.compare(o, c, True)
    print('compare:', 'PASS' if not why else why)
