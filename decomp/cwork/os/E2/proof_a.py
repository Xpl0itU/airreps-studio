import sys, time, hashlib, random
sys.path.insert(0, ".")
import ae2run_host as h
t0 = time.perf_counter()
p = h.ensure_binary()
el = time.perf_counter() - t0
print(f"WARM SERVED {p}")
print(f"WARM MD5 {hashlib.md5(open(p,'rb').read()).hexdigest()}")
print(f"WARM ELAPSED {el:.3f}s")
# smoke: one ae2run_formed.run_case_rs call on a real parity record
import parity as P
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS); md.detail = True
rec = P.build_sample(2)[0]
addr = int(rec["address"], 16)
orig, cand, rv, fp = P.build_cand(rec, md)
rng = random.Random(addr)
scratch = bytes(rng.randrange(256) for _ in range(4096)) + b"\x00" * (0x10000 - 4096)
regs = [rng.randrange(0, 256) for _ in range(13)]
import ae2run_formed as F
t1 = time.perf_counter()
status, detail = F.run_case_rs(orig, cand, addr, regs, scratch, None, 0)
print(f"SMOKE run_case_rs addr={rec['address']} -> status={status!r} detail={detail!r} ({time.perf_counter()-t1:.3f}s)")
