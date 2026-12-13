"""Coverage recovery pass: re-measure block coverage for downgraded
functions with the FULL original coverage case set (96 seeded-family
cases + 29-value directed sweeps in both RAM variants = 328 runs of
the original). If a function reaches full block coverage, upgrade its
adjudication to 'confirmed C-semantic' (its 128-case semantic PASS is
already recorded). Crash-safe: run per-function via the driver."""
import sys, json, random
sys.path.insert(0, 'cwork/tools')
import importlib.util
spec = importlib.util.spec_from_file_location(
    'vb', 'cwork/tools/verify_band.py')
vb = importlib.util.module_from_spec(spec)
spec.loader.exec_module(vb)
import cprobe, gen_band
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS, \
    UC_HOOK_CODE, UC_HOOK_MEM_INVALID, UcError
from unicorn.arm_const import UC_ARM_REG_PC
from ae2_probe import VMA_SCRATCH

def full_cases(addr):
    rng_master = random.Random(addr ^ 0xC0FFEE)
    cases = []
    for case in range(96):
        rng = random.Random(rng_master.randrange(1 << 30) + case)
        zero_ram = (case % 4 == 3)
        family = case % 3
        if family == 0:
            regs = [rng.randrange(0, 256) for _ in range(13)]
        elif family == 1:
            base = VMA_SCRATCH + 0x100
            offs = sorted(rng.randrange(0, 0x40) * 4 for _ in range(4))
            regs = [base + o for o in offs] + \
                [rng.randrange(0, 256) for _ in range(9)]
        else:
            regs = []
            for _ in range(13):
                kind = rng.randrange(4)
                if kind == 0:
                    regs.append(rng.randrange(0, 64))
                elif kind == 1:
                    regs.append(VMA_SCRATCH + rng.randrange(0, 0x800) * 4)
                elif kind == 2:
                    regs.append(rng.randrange(0, 2 ** 32))
                else:
                    regs.append(VMA_SCRATCH + rng.randrange(0, 0x1000))
        cases.append((regs, zero_ram))
    sweep = [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 12, 16, 20, 24, 32,
             48, 64, 100, 127, 128, 200, 255, 256, 512, 1024,
             0x7FFFFFFF, 0x80000000, 0xFFFFFFFF]
    for r in range(4):
        for v in sweep:
            regs = [VMA_SCRATCH + 0x100 + 4 * k for k in range(4)] + \
                [0] * 9
            regs[r] = v
            cases.append((regs, False))
            regs2 = [0, 0, 0, 0] + [0] * 9
            regs2[r] = v
            cases.append((regs2, True))
    return cases

def main():
    addr_s = sys.argv[1]
    addr = int(addr_s, 16)
    merged = json.loads(open('cwork/results-band2.json').read())
    rec = merged['functions'][addr_s]
    size = rec['size']
    img = cprobe.IMAGE.read_bytes()
    orig = img[addr - cprobe.FLASH_OF_RAW0:
               addr - cprobe.FLASH_OF_RAW0 + size]
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    fn = gen_band.Func(addr, size, md)
    # monkeypatch the case generator used by block_coverage
    vb.coverage_cases = full_cases
    covered, uncovered, completed = vb.block_coverage(fn, orig)
    print(json.dumps({"address": addr_s, "covered": len(covered),
                      "total": len(fn.blocks),
                      "uncovered": [hex(u) for u in uncovered],
                      "completed": completed}))
if __name__ == '__main__':
    main()
