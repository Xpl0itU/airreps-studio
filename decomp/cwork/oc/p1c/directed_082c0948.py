import sys, json
sys.path.insert(0, "/home/hatch/workspace/airreps/oc-p1c-wt/decomp/cwork/tools")
import fn_diff_test as fd
addr = 0x082C0948
reg = fd.registry(); led = fd.ledger()
rec = fd.resolve_record(addr, reg, led)
img = fd.ft.IMAGE.read_bytes()
orig, c_bytes, r_bytes = fd.compile_candidates(addr, rec, reg)
struct, _cases = fd.boundary_cases(addr, rec, img, 160)
fields = fd.ft._fields(struct)
print("field (0,56):", fields.get((0,56)), " field (0,58):", fields.get((0,58)))
regs0 = fd.ft.base_regs(struct)
print("base regs r0..r3:", [hex(x) for x in regs0[:4]])
BASE = 0x142423D0
def case(name, pokes=None, overrides=None):
    c = {"name": name, "overrides": overrides or {}}
    # output record bytes start all-ones so a clear is observable
    pp = {0x30001100: b"\xff", 0x30001101: b"\xff"}
    if pokes: pp.update(pokes)
    c["pokes"] = pp
    return c
cases = [
  # signed test 1: base[+3] vs input[+56]
  case("t1-both-neg", {BASE+3: b"\xff"}, {"scalar_overrides": {(0,56): 0xFF}}),
  case("t1-both-pos", {BASE+3: b"\x05"}, {"scalar_overrides": {(0,56): 5}}),
  case("t1-opp-np",   {BASE+3: b"\xff"}, {"scalar_overrides": {(0,56): 5}}),
  case("t1-opp-pn",   {BASE+3: b"\x05"}, {"scalar_overrides": {(0,56): 0xFF}}),
  # signed test 2: base[+5] vs input[+58]
  case("t2-both-neg", {BASE+5: b"\xff"}, {"scalar_overrides": {(0,58): 0xFF}}),
  case("t2-both-pos", {BASE+5: b"\x05"}, {"scalar_overrides": {(0,58): 5}}),
  case("t2-opp-np",   {BASE+5: b"\xff"}, {"scalar_overrides": {(0,58): 5}}),
  case("t2-opp-pn",   {BASE+5: b"\x05"}, {"scalar_overrides": {(0,58): 0xFF}}),
]
rows, div = fd.exec_cases(addr, orig, c_bytes, r_bytes, struct, cases, img)
for r in rows:
    print(json.dumps(r))
print("divergent:", len(div))
