import sys, time, hashlib, json
sys.path.insert(0, ".")
import ae2run_host as h
t0 = time.perf_counter()
p = h.ensure_binary()
el = time.perf_counter() - t0
md5 = hashlib.md5(open(p, "rb").read()).hexdigest()
print(f"SERVED {p}")
print(f"MD5 {md5}")
print(f"ELAPSED {el:.3f}s")
print(f"HOSTSIG {h.hostsig()}")
