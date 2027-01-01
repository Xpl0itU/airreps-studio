#!/usr/bin/env python3
# PN coordinator cross-check: candidate listing rules tested against the
# four encoder-true string parses (blob1 PN-W1, blob2 PM-W3, blob3 PM-W3,
# Pro2 PN-W2) and the deficit candidate against all attested deficit copies.
# Data transcribed from the shard reports (op order, len, dist/feasible, listed).
# Ambiguities carried as alternatives, never silently resolved:
#  - blob2: exactly one of {tm_hci(6,11), \0btm_(5,{11,22})} owns tail 11.
#  - blob3: commands region has two readings (i)/(ii) (PM-W3 s3.2).
#  - Pro2: exactly one of {c(1), \0conv(5,[12])} owns tail 12.

# Each copy: (len, dist_or_None_if_unlisted, feasible_set_or_None, note)
# dist for listed = tail value. For unlisted, feasible = known feasible dists
# (None = huge/unknown, nearest given in note).

blob1 = [  # PN-W1 table, op order (copies only)
    (7,  None, {10},            "run0 te\\0FSM first-copy"),
    (1,  None, None,            "a nearest10"),
    (8,  11,   None,            "LISTED enable"),
    (1,  None, None,            "a nearest11"),
    (1,  None, None,            "a nearest11"),
    (1,  None, None,            "s nearest11"),
    (18, 32,   None,            "LISTED Timestamp deficit16"),
    (7,  30,   None,            "LISTED sample"),
    (1,  None, None,            "s nearest11"),
    (1,  None, None,            "e nearest6"),
    (1,  None, None,            "\\0 nearest6"),
    (1,  None, None,            "\\0 nearest3"),
]
blob2 = [  # PM-W3 s1/s2.1, op order (copies only)
    (1,  None, None,            "C1"),
    (1,  None, None,            "C1"),
    (6,  11,   None,            "LISTED tm_hci (swap A)"),
    (5,  None, {11, 22},        "\\0btm_ (swap A: unlisted)"),
    (1,  None, None,            "C1"),
    (1,  None, None,            "C1"),
    (4,  317,  None,            "LISTED ry\\0b"),
    (9,  12,   None,            "LISTED 2X%02X\\0bv deficit8"),
    (4,  None, {8, 12, 20},     "%02X"),
    (6,  9,    None,            "LISTED %c%c%c"),
    (7,  32,   None,            "LISTED 2X%02X\\0"),
    (4,  267,  None,            "LISTED ase "),
    (5,  530,  None,            "LISTED ands\\0"),
    (1,  None, None,            "C1 t trailing"),
]
blob3_reading_ii = [  # PM-W3 s2.1/s3.2 reading (ii)
    (4,  None, {449},           "case FIRST, field-carried 449"),
    (4,  11,   None,            "LISTED dock"),
    (5,  18,   None,            "LISTED \\0dock"),
    (4,  933,  None,            "LISTED ead\\0"),
    (5,  12,   None,            "LISTED \\0conv"),
    (1,  None, None,            "d"),
    (2,  None, None,            "ec"),
    (1,  None, None,            "r"),
    (6,  956,  None,            "LISTED ation "),
    (6,  20,   None,            "LISTED detect"),
    (9,  None, {637},           "commands\\0 unlisted (reading ii)"),
    (1,  107,  None,            "LISTED \\0 (reading ii)"),
    (4,  34,   None,            "LISTED conv (reading ii, part of C5)"),
    (5,  34,   None,            "LISTED \\0conv -- placeholder dup, see note"),
    (7,  10,   None,            "LISTED _signal"),
]
# NOTE: blob3's tail-region segmentation is reading-dependent; the cross-check
# below uses only reading-independent rows for blob3: case, dock, \0dock,
# ead\0, \0conv(12), d, ec, r, ation, detect, _signal, and the commands copy
# under BOTH readings (listed-C8@107 in (i), unlisted-C9 in (ii)).
blob3_core = [
    (4,  None, {449},           "case FIRST"),
    (4,  11,   None,            "LISTED dock"),
    (5,  18,   None,            "LISTED \\0dock"),
    (4,  933,  None,            "LISTED ead\\0"),
    (5,  12,   None,            "LISTED \\0conv"),
    (1,  None, None,            "d"),
    (2,  None, None,            "ec"),
    (1,  None, None,            "r"),
    (6,  956,  None,            "LISTED ation "),
    (6,  20,   None,            "LISTED detect"),
    (7,  10,   None,            "LISTED _signal"),
]
pro2 = [  # PN-W2 s3, op order (copies only); assignment (a): c listed
    (1,  12,   {9, 12, 26},     "LISTED c (swap a)"),
    (5,  None, {12},            "\\0conv (swap a: unlisted, unique)"),
    (6,  819,  None,            "LISTED ation "),
    (6,  20,   None,            "LISTED detect"),
    (9,  None, {5749, 68227, 163568, 164081}, "commands\\0 deficit8"),
    (1,  107,  None,            "LISTED \\0"),
    (3,  34,   None,            "LISTED con"),
    (6,  4997, None,            "LISTED signal"),
    (8,  10,   {10},            "LISTED _signal\\0 unique"),
    (4,  None, None,            "ers\\0 nearest9581"),
    (4,  None, None,            "ing\\0 nearest3392"),
    (4,  None, None,            "ause nearest3898"),
    (1,  None, None,            "t nearest33"),
    (1,  None, None,            "a nearest10"),
    (1,  None, None,            "d nearest1"),
]
blocks = {"blob1": blob1, "blob2": blob2, "blob3": blob3_core, "pro2": pro2}

def listed(c): return c[1] is not None

def test(name, rule):
    """rule(copies, i) -> predicted listed bool. Returns list of violations."""
    bad = []
    for bname, copies in blocks.items():
        for i, c in enumerate(copies):
            pred = rule(copies, i)
            if pred != listed(c):
                bad.append(f"{bname}[{i}] {c[3]}: pred={'L' if pred else 'U'} actual={'L' if listed(c) else 'U'}")
    print(f"{name}: {'SURVIVES' if not bad else 'KILLED'} ({len(bad)} violations)")
    for v in bad[:6]:
        print("   ", v)
    return bad

# R1: listed iff len>=3
test("R1 len>=3", lambda cs, i: cs[i][0] >= 3)
# R2: listed iff len>=4
test("R2 len>=4", lambda cs, i: cs[i][0] >= 4)
# R3: first copy unlisted, else len>=3 listed
test("R3 first-unlisted + len>=3", lambda cs, i: i > 0 and cs[i][0] >= 3)
# R4: unlisted iff feasible contains previous copy's listed dist (rep)
def r4(cs, i):
    if i == 0: return True
    prev = cs[i-1][1]
    if prev is None: return True  # previous unlisted: no rep dist -> listed? (generous)
    feas = cs[i][2]
    if feas is not None and prev in feas: return False
    return True
test("R4 rep-prev-dist", r4)
# R5: unlisted iff any feasible dist equals an earlier listed dist
def r5(cs, i):
    feas = cs[i][2]
    if feas is None: return listed(cs[i])  # unknown feasible: cannot apply; skip via actual
    earlier = {c[1] for c in cs[:i] if c[1] is not None}
    return not (feas & earlier)
# R5 needs care: for copies with unknown feasible sets it defers to actual
# (marked), so violations only count where feasible is known.
bad5 = []
for bname, copies in blocks.items():
    for i, c in enumerate(copies):
        if c[2] is None: continue
        if r5(copies, i) != listed(c):
            bad5.append(f"{bname}[{i}] {c[3]}")
print(f"R5 dist-reuse: {'SURVIVES on known-feasible rows' if not bad5 else 'KILLED'} {bad5}")
# R6: listed iff dist <= T for some T: check separability on known dists
listed_dists = sorted({c[1] for cs in blocks.values() for c in cs if listed(c)})
unlisted_nearest = [10, 449, 5749, 9581, 3392, 3898]
print(f"R6 threshold: listed dists up to {max(listed_dists)}; unlisted forced/nearest {sorted(unlisted_nearest)}"
      f" -> separable only if max listed < min unlisted-hard: {max(listed_dists) < 449} (case=449 unlisted vs listed 530/933/956/4997) KILLED")
# R7: listed iff NOT longest-in-block
def r7(cs, i):
    mx = max(c[0] for c in cs)
    return cs[i][0] < mx
test("R7 not-longest", r7)
# R8: listed iff longest-in-block
test("R8 longest", lambda cs, i: cs[i][0] == max(c[0] for c in cs))
# R9: listed iff feasible set is a singleton (content-unique)
def r9(cs, i):
    if cs[i][2] is None: return listed(cs[i])
    return len(cs[i][2]) == 1
bad9 = []
for bname, copies in blocks.items():
    for i, c in enumerate(copies):
        if c[2] is None: continue
        if r9(copies, i) != listed(c):
            bad9.append(f"{bname}[{i}] {c[3]}")
print(f"R9 content-unique: {'SURVIVES on known rows' if not bad9 else 'KILLED'} {bad9}")

print()
print("=== Restricted battery: len>=3 copies only (len<=2 unlisted is proven) ===")
def listed3(c): return c[1] is not None
def test3(name, rule):
    bad = []
    for bname, copies in blocks.items():
        sub = [c for c in copies if c[0] >= 3]
        for i, c in enumerate(sub):
            if rule(sub, i) != listed3(c):
                bad.append(f"{bname}: {c[3]}")
    print(f"{name}: {'SURVIVES' if not bad else 'KILLED'} {bad[:5]}")
test3("S1 not-first-copy", lambda cs, i: i > 0)
test3("S2 dist-not-used-earlier (known-feasible rows defer)",
      lambda cs, i: True)  # placeholder replaced below
# S2 properly: unlisted iff some feasible dist was an earlier listed dist.
bad = []
for bname, copies in blocks.items():
    sub = [c for c in copies if c[0] >= 3]
    for i, c in enumerate(sub):
        if c[2] is None: continue
        earlier = {x[1] for x in sub[:i] if x[1] is not None}
        pred_unlisted = bool(c[2] & earlier)
        if pred_unlisted == listed3(c):
            bad.append(f"{bname}: {c[3]}")
print(f"S2 dist-reuse (known-feasible rows): {'SURVIVES' if not bad else 'KILLED'} {bad}")
# S3: listed iff content-unique (feasible singleton), known rows only.
bad = []
for bname, copies in blocks.items():
    for c in copies:
        if c[0] < 3 or c[2] is None: continue
        if (len(c[2]) == 1) != listed3(c):
            bad.append(f"{bname}: {c[3]}")
print(f"S3 content-unique (known rows): {'SURVIVES' if not bad else 'KILLED'} {bad}")
print("   (blob1 run0 is a TRUE singleton [10] in a unique parse -> the S3 kill is ambiguity-free;")
print("    blob3 case's feasible set is NOT a singleton ({449,52576,126929,...}); it does not kill S3.)")

print()
print("=== DEFICIT cross-check (all attested copies, corrected parses) ===")
# (block, len, run, deficit, listed?, dist-unique?, is-longest-copy?)
rows = [
    ("blob1 run12", 18, 2, 16, True,  True,  True),
    ("blob2 C9",     9, 1,  8, True,  True,  True),
    ("blob3 cmds(i)",8, 0,  8, True,  None,  True),   # reading (i), disfavoured
    ("blob3 cmds(ii)",9,1,  8, False, False, True),   # reading (ii)
    ("pro2 C9",      9, 1,  8, False, False, True),
    ("b3 D12",      12, 4,  8, None,  True,  True),   # table: no tail; unique=[16]
    ("b3 @0x1da",    9, 9,  0, None,  False, False),
    ("b3 @0x1ea p2", 9, 9,  0, None,  False, False),
    ("sbd p3 @0xfa", 9, 9,  0, None,  False, True),   # sbd's longest copy
]
print("W3 candidate 'deficit only on the listed/content-unique copy':")
for r in rows:
    # table blocks have no tail: 'listed' there means the content-unique copy.
    eff_listed = r[5] if r[4] is None else r[4]
    if r[3] > 0 and not (eff_listed is True and r[5] is True):
        print(f"   KILLED by {r[0]} (deficit {r[3]}, listed={r[4]}, unique={r[5]})")
print("   (clean kill: pro2 C9 — deficit 8, unlisted, feasible set non-singleton, secured parse.")
print("    blob3(ii) kills it too; blob3(i) leaves uniqueness unknown; b3 D12 does NOT kill it.)")
print("'deficit => longest copy':", all(r[6] for r in rows if r[3] > 0))
print("'longest copy => deficit': KILLED by sbd p3 @0xfa (longest, len 9, deficit 0) vs blob2 C9 (len 9, deficit 8)")
fav = [r for r in rows if r[3] > 0 and r[0] != "blob3 cmds(i)"]
print("tier 8*floor((len-1)/8), favoured readings only:",
      all(r[3] == 8 * ((r[1] - 1) // 8) for r in fav),
      "(sole exception: blob3 reading (i), independently disfavoured — run-0 copy at len 8)")
