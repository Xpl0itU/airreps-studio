# RESULTS-MSF — Programme MS Phase 1 follow-on (Task MS-F): the two guard holes MS-D convicted, closed

Date: 2026-12-29. Tree: msf-wt (branch msf, base origin/main
4845929e6 — MS-E had not landed when the closing numbers were
measured; origin/main was still 4845929e6 at report time).
Approval: the maintainer's plain go-ahead 2026-12-29 07:57 on
top of the standing authorization in ~/AGENTS.md. Directive:
v5 working 100%, blockers fixed not excluded, nothing waived.

## 1. Hole 1 — unconverted victims were unguarded (fixed)

`contained_entry_violations` (decomp/tools/build_segment.py)
now takes as victims EVERY census entry strictly inside a
candidate's audited span, of any form — C-semantic/C-byte,
asm/STAY, or no ledger row at all. The admissibility criterion
is unchanged (LW): a contained entry is admissible only on
positive evidence — at least one reference site found (aligned
pointer words + hand-rolled Thumb branch decode over the stock
image) AND every site inside the span; no findable sites, or
any outside site, refuses the container by name. Other Rust
candidates stay excluded (guard A's remit). The discriminator
is entry independence, never span size, per MS-D's binding
warning. The TRUNCATE recovery's G now also comes from the
first victim of any form, so a truncated placement leaves
stock bytes from the first contained census entry on.

Unit proof (test_lw.py leg 4): 0x081d6a90 (audited span
286 B) is refused with victims exactly {0x081d6b08,
0x081d6b70} — MS-D's two unconverted victims. Leg 3's
0x081de474 victim set grows by the two asm entries inside its
span (0x081de548, 0x081de5c8), named in the test.

## 2. Hole 2 — recovery routes (fixed)

(a) `standing_placement_refusal(row)` — a ledger row carrying
a `placement` block with status "refused" blocks recovery.
The check sits in the contained-guard recovery branch, the
single point every recovery route passes through today
(TRUNCATE); a blocked record's refusal reason names the block.
(b) `truncate_proof` additionally returns None when the
compiled section contains a TBB/TBH instruction (computed
dispatch into the tail is unenumerable — fail-closed). The
proof text recorded for surviving placements now states the
no-TBB/TBH leg. Verified on 0x08339684 itself: its compiled
port contains `tbb [pc, r0]` (objdump, offset 0x20), so BOTH
new rules independently block its re-placement. Unit proof:
synthetic assembled objects — the b.w control passes the
proof, the identical object with tbb refuses.

## 3. Measured delta (ON build, this tree, report.json both runs)

Baseline ON build on the unmodified tree reproduced MS-A/MS-D
exactly (segment sha256 f67dfcf3…, confinement PASS).

| stage | before | after | delta |
|---|---|---|---|
| candidates | 480 | 480 | 0 |
| placed (report list) | 195 | 116 | −79 |
| real placements (list minus inert alternate entry) | 194 | 116 | −78 |
| refused total | 285 | 364 | +79 |
| contained-entry guard refusals | 207 | 286 | +79 |
| guard-A displacement refusals | 63 | 63 | 0 |
| audit refusals (allocated sections) | 15 | 15 | 0 |
| truncated placements | 15 | 17 | +2 (1 fell, 3 gained, §4) |

ON segment sha256 after: 6d7fe6c516d9d56e7173fe3007039d6d1259dd0a5d0a785c8388006246425ca1,
confinement PASS.

Newly refused (79) = the 2 MS-D-convicted records
(0x081d6a90 by the extended guard, §1; 0x08339684 by both
recovery rules, §2/§4) + 77 members of MS-D's admissible-193,
each named in §5 with its victim and site evidence. Per
MS-D's instruction the admissible set is RESTATED by this
report (§6), not silently shrunk: the restated set is the
after-build's own placed list, 116 records, machine-readable
in decomp/cwork/msf/placed-after.json. Full per-victim site
lists for every guard-refused record (303 records, 357 victim
pairs, incl. the truncated placements' pre-truncation
violations) are in decomp/cwork/msf/violations-after.json.

Note on the 77: each carries exactly one inadmissible victim,
an asm-form census entry (alternate/independent entry in the
stock census) with at least one reference site outside the
container's span (pointer-table words at 0x0834xxxx and
0x0832exxx recur) or, for 5 records, no findable sites
(fail-closed). These are the records MS-D's audit counted as
"~80 contain an unconverted entry" — under the specified
criterion most are NOT benign alternates: their victims are
referenced from outside the span. Their per-record gate
standings are not impugned; this is a placement-level fact,
the same class as LO's and MS-D's convictions. Recovery for
them is the standing routes (restate-to-fit under the gate,
or a UNIT case proven per record), not a criterion change.

## 4. TRUNCATE re-audit (admissible-193's truncated subset, 15)

- Fallen: **0x08339684 only** — blocked by the standing
  placement refusal on its ledger row AND by the TBB rule
  (its compiled section contains `tbb [pc, r0]`).
- Surviving 14: all still truncated-placed, every G and
  victim byte-identical to the before build (0x81dbf6c
  G=112, 0x81fc234 G=60, 0x8256e44 G=44, 0x82864c4 G=56,
  0x8294d14 G=4, 0x829d42c G=116, 0x82abf16 G=54, 0x82b99c8
  G=192, 0x82c0948 G=188, 0x82ddb98 G=44, 0x833d9ee G=46,
  0x83555cc G=116, 0x835e978 G=64, 0x836341c G=388), and
  every one passes the new proof including the no-TBB/TBH
  leg (a TBB/TBH anywhere in the section fails the proof,
  so a passing proof is the evidence).
- Gained (contained-refused before, truncated now, because
  G is set by the first any-form victim): 0x81dbc1c
  (S=92, G=84, victim 0x81dbc70), 0x828ca60 (S=14, G=4,
  victim 0x828ca64), 0x82afe70 (S=136, G=86, victim
  0x82afec6). Total truncated placements 17.

## 5. The 77 newly refused admissible-193 members, named

Victim form is the victim's ledger c_conversion form ("asm" =
unconverted STAY/residue row). Sites/outside are the LW
reference-site index over the stock image; full lists in
msf/violations-after.json.

| container | victim | victim form | sites | outside sites |
|---|---|---|---|---|
| 0x81d8d58 | 0x81d8dd8 | asm | sites 2: 0x82fb130, 0x82fcbe8 | outside 2: 0x82fb130, 0x82fcbe8 |
| 0x81dc1c0 | 0x81dc224 | asm | sites 1: 0x81dc414 | outside 1: 0x81dc414 |
| 0x81e5378 | 0x81e53fc | asm | sites 1: 0x826b2e6 | outside 1: 0x826b2e6 |
| 0x81e7abc | 0x81e7b60 | asm | sites 3: 0x81e648a, 0x8230f6e, 0x8235554 | outside 3: 0x81e648a, 0x8230f6e, 0x8235554 |
| 0x81e7d04 | 0x81e7d54 | asm | sites 1: 0x81e9090 | outside 1: 0x81e9090 |
| 0x81e95cc | 0x81e9638 | asm | sites 1: 0x834040c | outside 1: 0x834040c |
| 0x81e9ff8 | 0x81ea04c | asm | sites 1: 0x834041c | outside 1: 0x834041c |
| 0x81eaea8 | 0x81eaef4 | asm | sites 1: 0x834045c | outside 1: 0x834045c |
| 0x81eb1b8 | 0x81eb238 | asm | sites 12: 0x81ea576, 0x81ea718, 0x81eb29c, 0x81eb434... | outside 12: 0x81ea576, 0x81ea718, 0x81eb29c, 0x81eb434... |
| 0x81ed070 | 0x81ed0a4 | asm | sites 3: 0x81ef08a, 0x81efaa6, 0x81efb64 | outside 3: 0x81ef08a, 0x81efaa6, 0x81efb64 |
| 0x81f061c | 0x81f0654 | asm | sites 3: 0x81f0bd0, 0x81f0d20, 0x81f6218 | outside 3: 0x81f0bd0, 0x81f0d20, 0x81f6218 |
| 0x81f67d4 | 0x81f6834 | asm | sites 1: 0x830f340 | outside 1: 0x830f340 |
| 0x81fcf2c | 0x81fcfac | asm | sites 2: 0x81fd0aa, 0x81fd0cc | outside 2: 0x81fd0aa, 0x81fd0cc |
| 0x8201074 | 0x82010f0 | asm | sites 3: 0x8201152, 0x82011b6, 0x8201250 | outside 3: 0x8201152, 0x82011b6, 0x8201250 |
| 0x82030dc | 0x8203194 | asm | sites 1: 0x8203054 | outside 1: 0x8203054 |
| 0x82096c0 | 0x82096f4 | asm | sites 3: 0x820a020, 0x820b546, 0x820bcdc | outside 3: 0x820a020, 0x820b546, 0x820bcdc |
| 0x8210f54 | 0x8210fc4 | asm | sites 1: 0x8211412 | outside 1: 0x8211412 |
| 0x82124a4 | 0x82124d8 | asm | sites 1: 0x821252c | outside 1: 0x821252c |
| 0x82131d4 | 0x8213220 | asm | sites 2: 0x8213590, 0x8213b82 | outside 2: 0x8213590, 0x8213b82 |
| 0x82156e4 | 0x82157a0 | asm | sites 10: 0x82158f2, 0x82159f6, 0x8217c68, 0x8217df8... | outside 10: 0x82158f2, 0x82159f6, 0x8217c68, 0x8217df8... |
| 0x821c274 | 0x821c2dc | asm | sites 2: 0x821d1f6, 0x821d328 | outside 2: 0x821d1f6, 0x821d328 |
| 0x82383c8 | 0x8238404 | asm | sites 1: 0x8315614 | outside 1: 0x8315614 |
| 0x8239dc0 | 0x8239e06 | asm | sites 2: 0x8239572, 0x8239ec8 | outside 2: 0x8239572, 0x8239ec8 |
| 0x823d220 | 0x823d258 | asm | sites 1: 0x823d388 | outside 1: 0x823d388 |
| 0x823f23c | 0x823f268 | asm | sites 6: 0x823f38a, 0x823f3b2, 0x823f3f2, 0x823f412... | outside 6: 0x823f38a, 0x823f3b2, 0x823f3f2, 0x823f412... |
| 0x8244bec | 0x8244c20 | asm | sites 3: 0x82455f2, 0x824563c, 0x8245906 | outside 3: 0x82455f2, 0x824563c, 0x8245906 |
| 0x8248f90 | 0x8248fdc | asm | sites 1: 0x8247950 | outside 1: 0x8247950 |
| 0x825a0fc | 0x825a148 | asm | sites 1: 0x825b000 | outside 1: 0x825b000 |
| 0x825d288 | 0x825d2d8 | asm | sites 1: 0x8241d90 | outside 1: 0x8241d90 |
| 0x825ef5c | 0x825ef5e | asm | sites 0:  | outside 0:  |
| 0x82609b8 | 0x8260a10 | asm | sites 1: 0x8260d98 | outside 1: 0x8260d98 |
| 0x8264e64 | 0x8264ec4 | asm | sites 1: 0x83417e8 | outside 1: 0x83417e8 |
| 0x8266a08 | 0x8266a58 | asm | sites 10: 0x8266c7e, 0x8266ca8, 0x8266cc6, 0x8266cd4... | outside 10: 0x8266c7e, 0x8266ca8, 0x8266cc6, 0x8266cd4... |
| 0x826ef6c | 0x826f000 | asm | sites 1: 0x832c118 | outside 1: 0x832c118 |
| 0x8270758 | 0x8270826 | asm | sites 3: 0x83345f0, 0x83345f4, 0x83346f4 | outside 3: 0x83345f0, 0x83345f4, 0x83346f4 |
| 0x827d4c0 | 0x827d62c | asm | sites 1: 0x827a278 | outside 1: 0x827a278 |
| 0x827eeb0 | 0x827ef3c | asm | sites 2: 0x827f0c2, 0x827f160 | outside 2: 0x827f0c2, 0x827f160 |
| 0x82867b0 | 0x828682c | asm | sites 3: 0x8286a5a, 0x8286ca8, 0x8286e0a | outside 3: 0x8286a5a, 0x8286ca8, 0x8286e0a |
| 0x828b604 | 0x828b6b8 | asm | sites 2: 0x828a18a, 0x828a3b6 | outside 2: 0x828a18a, 0x828a3b6 |
| 0x8290f52 | 0x8290f84 | asm | sites 3: 0x829057a, 0x8290796, 0x8290db6 | outside 3: 0x829057a, 0x8290796, 0x8290db6 |
| 0x8294bc0 | 0x8294c04 | asm | sites 3: 0x82947d4, 0x8294bbc, 0x8294bfc | outside 2: 0x82947d4, 0x8294bbc |
| 0x8294ecc | 0x8294f04 | asm | sites 1: 0x832e454 | outside 1: 0x832e454 |
| 0x829ed10 | 0x829ed74 | asm | sites 1: 0x832ecb0 | outside 1: 0x832ecb0 |
| 0x829f4e8 | 0x829f550 | asm | sites 1: 0x832ec4c | outside 1: 0x832ec4c |
| 0x82a1484 | 0x82a14ae | asm | sites 1: 0x832ed5c | outside 1: 0x832ed5c |
| 0x82a2698 | 0x82a2704 | asm | sites 1: 0x832eb34 | outside 1: 0x832eb34 |
| 0x82a5498 | 0x82a553c | asm | sites 1: 0x832f2d0 | outside 1: 0x832f2d0 |
| 0x82a7b70 | 0x82a7ba4 | asm | sites 1: 0x832f56c | outside 1: 0x832f56c |
| 0x82a8278 | 0x82a82bc | asm | sites 1: 0x832f5a8 | outside 1: 0x832f5a8 |
| 0x82a9d28 | 0x82a9d64 | asm | sites 1: 0x832f66c | outside 1: 0x832f66c |
| 0x82b3e56 | 0x82b3e94 | asm | sites 1: 0x82b4266 | outside 1: 0x82b4266 |
| 0x82b8484 | 0x82b84b0 | asm | sites 1: 0x83307e4 | outside 1: 0x83307e4 |
| 0x82bef30 | 0x82befd4 | asm | sites 1: 0x8330ad4 | outside 1: 0x8330ad4 |
| 0x82c7ce8 | 0x82c7d98 | asm | sites 1: 0x8330924 | outside 1: 0x8330924 |
| 0x82c84b0 | 0x82c8504 | asm | sites 1: 0x8330c94 | outside 1: 0x8330c94 |
| 0x82d057c | 0x82d05bc | asm | sites 3: 0x82aad60, 0x82ab04c, 0x82ab3da | outside 3: 0x82aad60, 0x82ab04c, 0x82ab3da |
| 0x82d890c | 0x82d8966 | asm | sites 1: 0x83664d4 | outside 1: 0x83664d4 |
| 0x82de19c | 0x82de23c | asm | sites 1: 0x83313b0 | outside 1: 0x83313b0 |
| 0x82dec90 | 0x82decbc | asm | sites 1: 0x8331420 | outside 1: 0x8331420 |
| 0x82e28c4 | 0x82e28fc | asm | sites 1: 0x8331324 | outside 1: 0x8331324 |
| 0x82e6690 | 0x82e66ec | asm | sites 1: 0x82a2c78 | outside 1: 0x82a2c78 |
| 0x82e8370 | 0x82e8420 | asm | sites 2: 0x8238326, 0x8238342 | outside 2: 0x8238326, 0x8238342 |
| 0x82e8c66 | 0x82e8c90 | asm | sites 1: 0x82eb05a | outside 1: 0x82eb05a |
| 0x82ec2de | 0x82ec35c | asm | sites 2: 0x82eda50, 0x82eda5c | outside 2: 0x82eda50, 0x82eda5c |
| 0x82edcaa | 0x82edd0c | asm | sites 1: 0x82ee8c4 | outside 1: 0x82ee8c4 |
| 0x82fcbe4 | 0x82fcc38 | asm | sites 2: 0x82fdf06, 0x82fe03c | outside 2: 0x82fdf06, 0x82fe03c |
| 0x833bed8 | 0x833bf2c | asm | sites 0:  | outside 0:  |
| 0x833cab0 | 0x833cb00 | asm | sites 0:  | outside 0:  |
| 0x834a2cc | 0x834a300 | asm | sites 1: 0x835e33e | outside 1: 0x835e33e |
| 0x834ab7c | 0x834abc4 | asm | sites 1: 0x83556c8 | outside 1: 0x83556c8 |
| 0x8353534 | 0x83535d0 | asm | sites 0:  | outside 0:  |
| 0x835833c | 0x83583fc | asm | sites 1: 0x83586aa | outside 1: 0x83586aa |
| 0x835b994 | 0x835ba28 | asm | sites 1: 0x835bd30 | outside 1: 0x835bd30 |
| 0x835f558 | 0x835f5d4 | asm | sites 0:  | outside 0:  |
| 0x8360c94 | 0x8360d90 | asm | sites 2: 0x836023c, 0x836077c | outside 2: 0x836023c, 0x836077c |
| 0x836173c | 0x8361790 | asm | sites 9: 0x834cdd0, 0x834e33e, 0x83599a8, 0x8359cb4... | outside 9: 0x834cdd0, 0x834e33e, 0x83599a8, 0x8359cb4... |
| 0x8364062 | 0x8364094 | asm | sites 3: 0x834be08, 0x834dfde, 0x8362c2a | outside 3: 0x834be08, 0x834dfde, 0x8362c2a |

## 6. Restated admissible / placed set

116 records — the after-build's placed list exactly
(decomp/cwork/msf/placed-after.json, each entry flagged
truncated or not; 17 truncated, 99 full-span). It equals
admissible-193 minus the 77 named in §5, and it is the set
the closing boot (§7) ran on — the boot leg used the build's
own output, not a subset file.

## 7. Closing boot (full ON build on this tree, JV packaging path, audits skipped, internal evidence only)

| | stock | MS-F placed set (116) |
|---|---|---|
| segment sha256 | — (OFF 3996c307…) | 6d7fe6c516d9d56e… |
| package sha256 | — | 56a796a630a0921a… |
| stop reason | budget | budget |
| cycles | 50,000,001 | 50,000,002 |
| instructions | 24,002,595 | 24,002,669 (+74, explained) |
| end PC | 0x4000920 | 0x4000920 |
| fault events | exactly one: cycle 6,938,006, BusFault read of 0x1c20b608 at PC 0x081e50d2 | exactly one: cycle 6,938,000, BusFault read of 0x1c20b608 at PC 0x081e50d2 |

Verdict: identical-or-explained vs stock. The +74 delta is
the same one MS-D measured on admissible-193 (placed ports
on the boot path execute marginally different instruction
counts; every fault event is stock's own) — the 77 newly
refused records contribute no boot-path execution difference
at this profile, consistent with their damage class being
placed bytes, not executed logic. No new divergence; no
bisection was needed and nothing was waived.

## 8. Ledger payload

None. No ledger rows need new placement facts: the two
convicted records already carry their MS-D placement blocks
(which rule 2a now enforces in the build itself), and the
77 new refusals are build-report facts under the extended
guard, recorded here and in msf/violations-after.json.
adjudication-msf.json is therefore not delivered. Ledger and
census files untouched by MS-F.

## §gates

- (a) All counts re-derived from the two builds' own
  report.json files (before/after) in this run; the baseline
  ON build reproduces MS-A/MS-D's segment sha f67dfcf3…
  byte-for-byte before any change.
- (b) test_lw.py: ALL PASS, 28 checks (the original 21 with
  leg-2/leg-3 expectations restated for the extended victim
  set, + 7 MS-F checks: 3 standing-refusal, 1 MS-D record
  with exact unconverted victims, 1 TBB refusal + its b.w
  control, and the synthetic-set check now covering the
  asm/no-row victims).
- (c) OFF build reproduces the standing segment sha256
  3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148
  byte-for-byte; ON confinement PASS.
- (d) Closing boot on the build's own placed set: §7,
  identical-or-explained vs stock.
- (e) Name scrub: this file, build_segment.py, test_lw.py
  and the msf/ lists grepped against the pattern in
  ~/workspace/.scrub-name: 0 hits.
- (f) Nothing published as a package, nothing flashed. The
  boot package is internal evidence only.
