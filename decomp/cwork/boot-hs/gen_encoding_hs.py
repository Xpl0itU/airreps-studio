import sys, json
sys.path.insert(0, 'decomp/cwork/boot-hs')
sys.path.insert(0, 'decomp/cwork/boot-hr')
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/tools')
from gen_encoding import S

sw = json.load(open('decomp/cwork/boot-hs/seed_sweep.json'))
chosen = json.load(open('decomp/cwork/boot-hs/chosen_pairs.json'))
out = []
out.append("# Task HS: seeded variants of the HR shapes above. The")
out.append("# directed-case mechanism ran every entry at the fixed seed")
out.append("# 12345, but the dispatch variance lives in the seeded")
out.append("# demand-page contents, so the HR exploration union (275/401)")
out.append("# sat 116 blocks above the gate figure. Each entry below is")
out.append("# one (shape, seeded case) pair from the exploration case")
out.append("# list (_stub_cases[:8]) chosen by a greedy set cover over")
out.append("# the gate's uncovered set (boot-hs/seed_sweep.py +")
out.append("# chosen_pairs.json); the \"seed\" key is honoured by")
out.append("# semantic_check_nonleaf (default 12345, as before).")
out.append("DIRECTED_CASES[0x08006BA8] += [")
for k in chosen:
    si, ci = (int(x) for x in k.split(':'))
    name, plan, pokes = S[si]
    v = sw[k]
    e = {"label": f"directed: hs {name} case{ci} seed",
         "regs": v["regs"], "seed": v["seed"],
         "pokes": [tuple(p) for p in pokes]}
    if plan:
        e["plan"] = plan
    out.append(f"    {e!r},")
out.append("]")
open('decomp/cwork/boot-hs/encoding_hs.py.txt', 'w').write("\n".join(out) + "\n")
print("entries:", len(chosen))
