"""Directed leg for 0x08270758 (Task OZ P1-L3) — observes the
two paths ASM-AUDIT-P1K2 §2 convicted: the TBB code-3 arm
(0x0827080e-74) and code 0 with a0 == 0 (stock returns 0 at
0x08270872). OE / P1-C construction via fn_diff_test.run_pair
under identical pokes for stock and both candidates.

Cases (RAM: REC 0x04006100 = a0 object, MSG 0x04006200 = a1
message, SUB 0x04006300 = word[REC+12], P 0x04006400 =
word[MSG+8]):
  code3: byte[MSG]=4, half[P+4]=0x120, half[P+6]=0x20
         (diff 0x100, end ptr P+0x20), half[SUB+22]=0x55,
         half[REC+26]=0x66, half[REC+36]=0.
  code0-null: a0=0, byte[MSG]=1; word at 12 poked (stock
         reads [a0+12] unconditionally before dispatch).
  code0-live (sanity): a0=REC, byte[MSG]=1 -> ext_08279f18
         path, returns 0.
"""
import sys, json
sys.path.insert(0, "/home/hatch/workspace/airreps/oz-wt/decomp/cwork/tools")
import fn_diff_test as fd

addr = 0x08270758
REC, MSG, SUB, P = 0x04006100, 0x04006200, 0x04006300, 0x04006400

reg = fd.registry(); led = fd.ledger()
rec = fd.resolve_record(addr, reg, led)
print("record:", json.dumps(rec))
img = fd.ft.IMAGE.read_bytes()
orig, c_bytes, r_bytes = fd.compile_candidates(addr, rec, reg)
struct = fd.ft.derive(addr, rec["size"], img)
prof0 = dict(fd.ft.PROFILES)["all-zero"]
regs0 = fd.ft.base_regs(struct)

def hw(v): return v.to_bytes(2, "little")
def wd(v): return v.to_bytes(4, "little")

CASES = []
# code 3
image, pokes = fd.ft.build_case(struct, "all-zero", prof0, img)
pokes[MSG] = bytes([4]); pokes[MSG + 8] = wd(P)
pokes[P + 4] = hw(0x120); pokes[P + 6] = hw(0x20)
pokes[REC + 12] = wd(SUB); pokes[SUB + 22] = hw(0x55)
pokes[REC + 26] = hw(0x66); pokes[REC + 36] = hw(0)
r = list(regs0); r[0] = REC; r[1] = MSG
CASES.append(("code3 arm", r, image, pokes))
# code 0, a0 == 0
image, pokes = fd.ft.build_case(struct, "all-zero", prof0, img)
pokes[MSG] = bytes([1]); pokes[12] = wd(SUB)
r = list(regs0); r[0] = 0; r[1] = MSG
CASES.append(("code0 a0==0", r, image, pokes))
# code 0, a0 live (sanity)
image, pokes = fd.ft.build_case(struct, "all-zero", prof0, img)
pokes[MSG] = bytes([1]); pokes[REC + 12] = wd(SUB); pokes[REC + 36] = hw(0)
r = list(regs0); r[0] = REC; r[1] = MSG
CASES.append(("code0 a0 live (sanity)", r, image, pokes))

cid = [fd.CASE0 + 930000]
rows = []
for name, regs, image, pokes in CASES:
    cid[0] += 1
    sc, dc = fd.run_pair(orig, c_bytes, addr, regs, image, pokes, cid[0])
    sr, dr = fd.run_pair(orig, r_bytes, addr, regs, image, pokes, cid[0])
    row = {"case": name, "c_status": sc, "c_detail": dc[:200],
           "r_status": sr, "r_detail": dr[:200]}
    rows.append(row); print(json.dumps(row))
print(f"SUMMARY: cases {len(rows)}  C pass {sum(1 for x in rows if x['c_status']=='pass')}  RS pass {sum(1 for x in rows if x['r_status']=='pass')}")
