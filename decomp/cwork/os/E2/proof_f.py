import sys, time, hashlib
sys.path.insert(0, ".")
import ae2run_host as h
t0 = time.perf_counter()
p = h.ensure_binary()
print(f"HEALED SERVED {p}")
print(f"HEALED MD5 {hashlib.md5(open(p,'rb').read()).hexdigest()}")
print(f"HEALED ELAPSED {time.perf_counter()-t0:.3f}s")
