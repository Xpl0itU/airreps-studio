import sys, json
sys.path.insert(0, 'decomp/cwork/boot-hr')
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/tools')
import bootregion_probe as bp
from shapes import SHAPES, F100A, F103A, f100, segtable, R1, R3, T3_POKES

def with_target(plan, addr, val):
    p = {"writes": dict(plan["writes"]), "by_key": dict(plan["by_key"]),
         "by_target": dict(plan["by_target"])}
    p["by_target"] = dict(p["by_target"]); p["by_target"][addr] = val
    return p

def drop_key(plan, key=None, target=None):
    p = {"writes": dict(plan["writes"]), "by_key": dict(plan["by_key"]),
         "by_target": dict(plan["by_target"])}
    if key is not None:
        del p["writes"][key]; del p["by_key"][key]
    if target is not None:
        del p["by_target"][target]
    return p

S = [(name, plan, list(pokes)) for name, plan, pokes in SHAPES]
S.append(("B808->0", {"by_target": {0x0800B808: 0}}, []))
S.append(("DUP key", None, [(0x08000030, 4, 0)]))
S.append(("DUMM@1", None, [(0x08000030, 4, 0x4D4D5544),
                           (0x08000034, 4, 0x444E4559),
                           (0x04006184, 4, 0), (0x04006188, 4, 0)]))
S.append(("F103c", {"writes": {(0x08004A9C, 0): [(1, 0, 2, 0x103)],
                               (0x080048C0, 0): [(0, 0, 1, 1)]},
                    "by_target": {0x080048C0: 0}}, []))
S.append(("F100c 48c0 ident", drop_key(F100A, key=(0x080048C0, 0)), []))
S.append(("F100d 8b48 ident", drop_key(F100A, target=0x08008B48), []))
S.append(("F100e 5984 ident", drop_key(F100A, target=0x08005984), []))
_pf = {"writes": dict(F100A["writes"]), "by_key": dict(F100A["by_key"]),
       "by_target": dict(F100A["by_target"])}
_pf["writes"] = dict(_pf["writes"])
_pf["writes"][(0x08004104, 0)] = [(1, 0, 1, 0x22), (1, 1, 1, 0),
                                  (1, 2, 1, 0x0A), (1, 3, 1, 0)]
S.append(("F100f bad magic", _pf, []))
_p0 = with_target(F100A, 0x08005DC6, 0)
S.append(("A6 4a3e->0", with_target(F100A, 0x08004A3E, 0), segtable(1, R1)))
S.append(("A7 small +0", F100A, segtable(1, [(0x8000, 0x1000, 0x08014000)])))
S.append(("A8 5dc6->0 len0/len1000", _p0,
          segtable(2, [(0x08014000, 0, 0x08014000),
                       (0x08016000, 0x1000, 0x08016000)])))
S.append(("A9 5dc6->0 len1000", _p0, segtable(1, R1)))
S.append(("A10 mode3", F100A, segtable(1, R1, mode=3)))
S.append(("A11 mode3 5dc6->0", _p0, segtable(1, R1, mode=3)))
S.append(("A12 overlap", F100A,
          segtable(2, [(0x08014000, 0x8000, 0x08014000),
                       (0x08016000, 0x1000, 0x08016000)])))
S.append(("A13 sort2 swap", F100A,
          segtable(3, [(0x08018000, 0x1000, 0x08014000),
                       (0x08014000, 0x1000, 0x08016000),
                       (0x08016000, 0x1000, 0x08018000)])))
S.append(("DUMM@2", None, [(0x08000060, 4, 0x4D4D5544),
                           (0x08000064, 4, 0x444E4559),
                           (0x04006184, 4, 0), (0x04006188, 4, 8)]))
S.append(("BIG4 mode0 5dc6->0", _p0,
          segtable(1, [(0x08014000, 0x801000, 0x08014000)], span=0x900000)))
_pg = with_target(F100A, 0x080040A4, 0)
_ph = with_target(_pg, 0x08004DB2, 0)
S.append(("F100g 40a4->0", _pg, segtable(1, R1, mode=2)))
S.append(("F100h 4db2->0", _ph, segtable(1, R1, mode=2)))
S.append(("B84C->0", {"by_target": {0x0800B84C: 0}}, []))
S.append(("BIG mode2 tbl", F100A,
          segtable(1, [(0x08014000, 0x801000, 0x08014000)], mode=2,
                   span=0x900000)))
S.append(("E all-len0 N=1", _p0, segtable(1, [(0x08014000, 0, 0x08014000)])))
SB = [(0x040093B0, 4, 0x08004A3F)]
S.append(("F100h sb", _ph, segtable(1, R1, mode=2) + SB))
S.append(("spin DUMM@0", None, [(0x08000000, 4, 0x4D4D5544),
                                (0x08000004, 4, 0x444E4559)]))
S.append(("e12 byte446", {"by_target": {0x0800B84C: 0}}, [(0x04015446, 1, 1)]))
# session: planted name-table record at 0x04005f8a (length byte at -1)
for ln in (10, 3):
    pk = [(0x04005F89, 1, ln)] + [(0x04005F8A + i, 1, b)
                                  for i, b in enumerate(b"0123456789"[:ln])]
    S.append((f"session name len{ln}", None, pk))
def stream(recs):
    pk = [(0x04005F89, 1, 3)] + [(0x04005F8A + i, 1, b)
                                 for i, b in enumerate(b"012")]
    return pk + [(0x040070F4 + i, 1, b) for i, b in enumerate(recs)]
S.append(("session stream tst-arm", None,
          stream([1, 4, 5, 0, 0, 0, 1, 4, 5, 0x10, 0, 0, 3, 0, 4, 0])))
S.append(("session stream tag3", None,
          stream([1, 4, 5, 0, 0, 0, 1, 4, 5, 0, 0, 0, 3, 0, 4, 0])))

cases = bp._stub_cases(0x08006BA8)
regs_variants = [list(cases[0][0]), list(cases[3][0])]
out = []
out.append("# Task HR: 0x08006ba8 (boot service dispatcher) directed")
out.append("# shapes — the HR campaign's winning orig-only shapes,")
out.append("# transcribed from decomp/cwork/boot-hr (shapes.py, camp9-12,")
out.append("# session plants). Each shape runs under two seeded register")
out.append("# variants; the sysram zero state is in ENTRY_POKES above.")
out.append("DIRECTED_CASES[0x08006BA8] = [")
for name, plan, pokes in S:
    for vi, regs in enumerate(regs_variants):
        e = {"label": f"directed: hr {name} v{vi}", "regs": regs,
             "pokes": [tuple(p) for p in pokes]}
        if plan:
            e["plan"] = plan
        out.append(f"    {e!r},")
out.append("]")
open('decomp/cwork/boot-hr/encoding.py.txt', 'w').write("\n".join(out) + "\n")
print("shapes:", len(S), "directed cases:", len(S) * len(regs_variants))
