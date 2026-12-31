#!/usr/bin/env python3
"""Task JV4 Phase 0: derive the exact placed populations from the
authority documents, programmatically. Sources:
- JV3 placed set: origin/jv3 decomp/cwork/jv3/placed-set-2.json (189)
- NX verdicts: origin/main decomp/cwork/nx/nx-master-account.csv
- Placeable 60: RESULTS-NX2 s8 (59, transcribed) + 0x082d4e24 (OE-CHECK)
- R1 batch membership: RESULTS-OC s5 (transcribed)
- Rescue 44: origin/nxoi-validation decomp/cwork/nxoi/oa-rescue-tier1-44.json
- Tier-2: 0x082a13e4 (RESULTS-NXOA s8 / RESULTS-NXOI s6)
"""
import csv, io, json, subprocess, sys

R = ["git", "-C", "/home/hatch/workspace/airreps/fork-rewrite"]
def show(ref, path):
    return subprocess.run(R + ["show", f"{ref}:{path}"],
                          capture_output=True, text=True, check=True).stdout

placed = json.loads(show("origin/jv3", "decomp/cwork/jv3/placed-set-2.json"))["placed"]
placed = [a.lower() for a in placed]
csv_text = show("origin/main", "decomp/cwork/nx/nx-master-account.csv")
rows = {r["record"].lower(): r for r in csv.DictReader(io.StringIO(csv_text))}

nx2_validated = """0x081cf064 0x081d7508 0x081dbf6c 0x081e4fa0 0x081f41bc 0x081f4838
0x081f8a20 0x08222f38 0x0822f010 0x08240a0c 0x08245604 0x08254a7c 0x082551bc
0x0825b18a 0x0825e02c 0x0825e8fc 0x0826378c 0x08267e78 0x082821ec 0x0828662c
0x0828d7dc 0x0828f5a4 0x0829d42c 0x082ac034 0x082b08f8 0x082b09b8 0x082b54c4
0x082b8f64 0x082b99c8 0x082bb9d0 0x082bd16c 0x082c0948 0x082cab84 0x082d4914
0x082d4994 0x082de19c 0x082eb60e 0x082ec204 0x082f3108 0x0833f324 0x0835be7c
0x08361df4 0x0836248c 0x083652c8""".split()
nx2_residue = """0x081d1738 0x081e31bc 0x081e4da8 0x081e61a8 0x081f2e9c 0x0820fc80
0x082131d4 0x0826369c 0x0828b0ec 0x0828be94 0x082cacec 0x082eb4f2 0x08308ad0
0x0833fa28 0x08357fac""".split()
placeable60 = sorted(set(nx2_validated + nx2_residue + ["0x082d4e24"]))

batches = {
 "oc-p1a": "0x081cf064 0x081d1738 0x081d7508 0x081dbf6c 0x081e31bc 0x081e4da8 0x081e4fa0 0x081e61a8 0x081f2e9c 0x081f41bc 0x081f4838 0x081f8a20 0x0820fc80 0x082131d4 0x08222f38".split(),
 "oc-p1b": "0x0822f010 0x08240a0c 0x08245604 0x08254a7c 0x082551bc 0x0825b18a 0x0825e02c 0x0825e8fc 0x0826369c 0x0826378c 0x08267e78 0x082821ec 0x0828662c 0x0828b0ec 0x0828be94".split(),
 "oc-p1c": "0x0828d7dc 0x0828f5a4 0x0829d42c 0x082ac034 0x082b08f8 0x082b09b8 0x082b54c4 0x082b8f64 0x082b99c8 0x082bb9d0 0x082bd16c 0x082c0948 0x082cab84 0x082cacec 0x082d4914 0x082d4994 0x082d4e24 0x082de19c".split(),
 "oc-p1d": "0x082eb4f2 0x082eb60e 0x082ec204 0x082f3108 0x08308ad0 0x0833f324 0x0833fa28 0x08357fac 0x0835be7c 0x08361df4 0x0836248c 0x083652c8".split(),
}
r1_all = sorted(a for v in batches.values() for a in v)

rescue = json.loads(show("origin/nxoi-validation",
                         "decomp/cwork/nxoi/oa-rescue-tier1-44.json"))
rescue_entries = sorted(e["entry"].lower() for e in rescue)
tier2 = ["0x082a13e4"]
pulled16 = """0x081cc2ac 0x081d014c 0x081d9e5c 0x081dec34 0x081df6e0 0x08226c14
0x0823ca1c 0x0823cce8 0x0825d514 0x082827a8 0x082d901c 0x082deafc 0x082dec90
0x08309870 0x0833b188 0x08361c0c""".split()

P = set(placed)
assert len(P) == 189, len(P)
v6 = {a for a, r in rows.items() if r["in_v6_placed"] == "True"}
assert v6 == P, (len(v6), len(P), sorted(v6 ^ P)[:5])
classes = {}
for a in P:
    classes.setdefault(rows[a]["class"], []).append(a)
failed = sorted(classes.get("FAILED", []))
validated = sorted(classes.get("VALIDATED", []))
residue = sorted(a for k, v in classes.items() if k not in ("FAILED", "VALIDATED") for a in v)
print("class keys:", {k: len(v) for k, v in classes.items()})
assert len(failed) == 76, len(failed)
assert len(placeable60) == 60 and placeable60 == r1_all, (
    sorted(set(placeable60) ^ set(r1_all)))
fixed_back = sorted(set(failed) & set(placeable60))
out = sorted(set(failed) - set(placeable60))
s_in = sorted(P - set(out))
print(f"placed189=189 failed={len(failed)} validated={len(validated)} "
      f"residue-class={len(residue)}")
print(f"fixed-back-in={len(fixed_back)} out={len(out)} S_in={len(s_in)}")
assert "0x081cbf6c" not in P
assert "0x0822f010" not in P and "0x0822f010" in placeable60
assert not (set(pulled16) & set(s_in)), sorted(set(pulled16) & set(s_in))
# 0x082d4b00 (BLOCKER, fix parked fail-closed) IS in the 189 and
# FAILED; it must land in `out`, with the 16 PULLED:
assert sorted(set(out) - set(pulled16)) == ["0x082d4b00"], out
assert set(pulled16) <= set(out)
assert len(rescue_entries) == 44
assert not (set(rescue_entries) & P), sorted(set(rescue_entries) & P)
assert not (set(rescue_entries) & set(placeable60))
assert not (set(tier2) & P) and not (set(tier2) & set(rescue_entries))
oi5 = ["0x0821283c", "0x08298d18", "0x082d49f8", "0x082b3e56", "0x0825644c"]
assert all(a in rescue_entries for a in oi5)
nxoa39 = sorted(set(rescue_entries) - set(oi5))
assert len(nxoa39) == 39

out_json = {
 "base_main": "2e444ad9a23190bbcdf11525400e9969f3007c25",
 "placed189": sorted(P),
 "nx_failed_in_189": failed,
 "nx_validated_in_189": validated,
 "nx_residue_in_189": residue,
 "placeable60": placeable60,
 "fixed_back_in": fixed_back,
 "out_convicted_not_fixed": out,
 "s_in": s_in,
 "rescue44": rescue_entries,
 "nxoa39": nxoa39,
 "oi5": oi5,
 "tier2": tier2,
 "batch_of_record": {a: b for b, v in batches.items() for a in v},
}
json.dump(out_json, open("populations.json", "w"), indent=1, sort_keys=True)
print("populations.json written: S_in", len(s_in), "+ rescue44 + tier2")
