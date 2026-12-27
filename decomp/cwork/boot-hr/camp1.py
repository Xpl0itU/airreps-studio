import sys, json
sys.path.insert(0, 'decomp/cwork/boot-hr')
import hr_lib as H
import bootregion_probe as bp

hits, compared, skipped, bad = H.run_pair(None, H.ZERO_POKES)
cov = H.covered_of(hits)
unc = sorted(set(H.BLOCKS) - cov)
print(f"campaign A (zero-state): compared {compared} skipped {skipped} bad {bad[:3]}")
print(f"covered {len(cov)}/{len(H.BLOCKS)}")
clusters = []
for b in unc:
    if clusters and b - clusters[-1][-1] <= 0x40: clusters[-1].append(b)
    else: clusters.append([b])
print("uncovered clusters:", [(hex(c[0]), len(c)) for c in clusters])
json.dump({"covered": len(cov), "uncovered": [hex(x) for x in unc]},
          open('decomp/cwork/boot-hr/campA.json', 'w'), indent=1)
