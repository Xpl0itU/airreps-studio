# RESULTS-PH — Task PH final report

Task PH, 2027-01-01. Three follow-ups from Task PC's
Phase 3/4 findings. Shard reports: RESULTS-PH-I1.md
(in-tree, this directory), RESULTS-PH-I2.md and
RESULTS-PH-I3.md (~/workspace/airreps/ph-scratch/).
Emulator/harness work only; nothing flashed, nothing
published, no v7 package bytes altered.

## Item 1 — 0x0828f5bc FIXED, gated clean, landed

Baseline reproduced exactly (production Blood daemon,
OJ pin, md5 3244bc5e4d067de62ddc5fd1552c4347, no
fallback; control 0x0834615c IDENTICAL [a:35]):
DIVERGENT — corpus a 95 comparable / 17 divergent /
0 joint_fail, corpus b 142/0/0 — PC's tallies.

Diagnosis (triple-source; stock asm = C twin everywhere,
NO C-side finding). Two divergences at the 0x0828f5a4
call:

- Gate-observable: on the already-nonzero-halfword
  path the Rust port emitted the initialiser call as an
  exit tail branch (pop + `b.w`) where stock/C use
  `bl`. Under the runner's tail-arrival rule the callee
  body executes instead of the call abstraction — real
  0x0828f5a4 writes +36/+41/+42/+45 and tail-calls
  0x0828f420. Ground truth on the `all-one` case:
  stock/C r0=0x30002100, pre-fix Rust r0=0x03fffff1.
- Latent, asm-proven: stock `mov.w r3,#0x102` at
  0x0828f60c sets arg3=0x102 on the zero-halfword path;
  the port kept the prior arg3. Unobservable under the
  call abstraction; fixed in the same diff on the asm
  evidence and stated as such.

Fix: decomp/src/rust/fn_0828f5bc.rs only, +17/−6 —
arg3=0x102 in the zero branch, and an unconditional
volatile re-read of the +140 halfword after the call,
which pins the call out of tail position on every path
(a plain conditional-write restructure was tried first;
LLVM re-split and tail-branched the nonzero copy.
Final candidate disassembly: both 0x0828f5a4 sites are
`bl`, no tail branch). The re-read is unobservable:
0x0828f5a4 never writes +140; only writes are compared.
No new helpers, no dependencies, no unsafe.

Gate after fix: **IDENTICAL — corpus a 95/0/0,
corpus b 142/0/0, 237 comparable, divergent 0,
joint_fail 0.** The 16 corpus-asymmetry rows are
resolved, not residue: corpus-a steering is
coverage-driven and only runs when the leg has no
failure (`gi_formed` gates steering on
`fail_detail is None`), so the failing Rust leg never
generated its steered cases; with the leg clean, the
rows vanish. PC's literal landing rule is met.

Landed on origin/main: commit 193fe2378 (FF push
37fc7270e..193fe2378, first attempt). Verified BY
CONTENT: sha256 of the gated file = sha256 of
`git show origin/main:decomp/src/rust/fn_0828f5bc.rs`
= 4179c43db16cce47df02ffb117f1fc1db5b71e2834ce72d7b9
cf76d8216a6670.

## Item 2 — packaged entry corruption: mechanism traced, affected set is 3

Mechanism, traced end to end. Placed neighbour
0x0828f5a4 (rs recipe json) compiled to a 26 B section
against its 22 B census span. Its form ends in a B.W
at offsets 22–25 (`ff f7 31 bf`); the second halfword
`31bf` lands exactly on 0x0828f5bc's entry, replacing
stock `f7b5`. The builder (decomp/tools/
build_segment.py) wrote the full audited span and
declared it in the change_set (span 26), so
confinement passed blind. The guard failure is a
coverage gap between the two guards: the
contained-entry guard excludes victims that are ledger
Rust candidates ("guard A covers them"), while guard
A's victim set is only Rust entries *attempted in this
build* — 0x0828f5bc was allowlist-refused by name and
never entered `rentries`. A non-placed Rust candidate
is protected by neither guard. First appearance:
JV4 Phase 3b recipe build segment-recipe.bin
(sha 8ba85548…), carried byte-identical through the
3c/3d joint segment (815cd3b5…) into packaged A, and
into B (28310fdb…). Not a packaging corruption — the
bytes were wrong from the recipe build on.

Whole-set audit (mechanised, full census; script
audit_entries.py, ph-scratch/i2/): v7 A — 170/170
placed audited, relocation thunks 54/54 decode to
manifest caves, 11,480/11,480 non-placed census
entries checked. v7 B — 171/171 placed, thunks 55/55,
11,479 checked. **Affected set: 3 records, identical
in A and B, all the same guard-gap class:**

| Victim entry | Owner (span census→audited) | Bytes differ | Stock → packaged entry word | Outside sites |
|---|---|---:|---|---|
| 0x0828f5bc | 0x0828f5a4 (22→26) | 2 B | `f7b50746` → `31bf0746` | 0x8290068 |
| 0x08263814 | 0x0826378c (114→138) | 2 B | `f0b5314b` → `f7e7314b` | 0x8264b30 |
| 0x082aeb40 | 0x082aeae2 (92→114) | 20 B | `042811d8` → `02213d70` | 0x829c0f6, 0x82a707e |

Listed separately in the shard report (NOT defects):
1 guard-admitted contained alternate (0x081cb2d4, all
reference sites inside the owner span — intended by
the build's own rule) and 9 MagicPairing module-slot
superseded entries (declared module region, intended).
Exposure note: 65 in-span records per artefact have
audited span > census span; 61 of them overrun only
into residue today — the class is live wherever a
future build's overrun reaches a live entry.

For Task OZ (the successor build), in consumable
form: fix in build_segment.py — the two guards'
victim sets must union to every census entry (evaluate
non-placed Rust candidates in the contained-entry
guard, or take guard A's candidate set from the
ledger, not `rentries`); proof check = the shard's
audit_entries.py run post-build on the packaged
segment (non-placed, non-alternate, non-superseded
census entries must carry stock entry bytes; Class-1
count must be 0).

Note on 0x082aeb40: its tree sources are the PC-landed
fixes and its standing (PC Phase 2, RE-VALIDATED
210/210) is a source standing; the corruption is in
the shipped v7 bytes only, via neighbour 0x082aeae2's
overrun. The successor build carries the corrected
form under the guard fix above.

## Item 3 — 0x081cc2ac joint-fail case: adjudicated corpus/harness artefact; NOT landed

Reproduction exact (production Blood daemon, md5
verified; OY oy_fndiff.py formed model; OC-P1A / NX R4
F1 transcription re-applied semantically — PC's gated
file texts survive nowhere on disk; gate outcome
identical): corpus a 107 cases / 105 comparable /
0 divergent / 1 joint_fail, corpus b 130/130/0/0,
headline IDENTICAL. Control 0x0834615c IDENTICAL
[a:35]. Exactly PC's tallies.

The case, in full: `joint@081cc2f0:arg0=0x4,
ret0x81cc254=0x1` — entry r0=0x4, r1=0x30003C00,
r2=0x30004000, r3=0x30004400, r4–r12=0, no pokes,
call model {0x081CC254:[1], 0x081E4F7A:[0]}. Stock
completes (orig-vs-orig pass) with r0 ≠ branch-point
index (the return-index diagnostic fails on
`r0 differs`). C leg: `nonreturn, fault: Invalid
instruction (UC_ERR_INSN_INVALID)`. R leg: `fail,
r0 differs`.

Mechanism (evidence chain in RESULTS-PH-I3.md): the
record's eight exits are `b.w` tail branches, so their
targets are absent from the harness's callee
declaration (`_callees_for` collects BL/BLX only:
[0x081CB3E8, 0x081CC254]); modelling 0x081CB510
changes nothing. Both legs therefore execute the real
callee chain 0x081CB510 → `bl 0x081CC344` →
data-dispatched `bx r3`. The runner overlays the
candidate blob on the resident image: fixed C = 280 B,
fixed R = 248 B against a 144 B span, so 0x081CC344
(offset 0x98) is the candidate's own unrelated bytes
on the candidate side but resident stock code on the
stock side — the C leg faults inside the chain, the R
leg returns a different r0. Corroborating diagnostics:
the wrong-arg case faults identically (dies inside
the chain, not at the callsite); sibling class-8 joint
cases skip because stock itself faults in its chain;
class-2 passes (insensitive chain). The one
authorised corrected-fix attempt (compact readable C)
still compiled to 220 B and still failed the case —
no candidate with ten external calls fits the span.

Adjudication: **(b) corpus/harness artefact.** The
transcription is triple-source faithful and
divergent-clean on all 235 comparable cases, but it
is NOT validated at the landing standard: the case is
unformable by the formed model as constituted. The
routes that could form it are named: a tail-target
callee declaration in the harness, or the OA
relocation route (gate the candidate at a cave, out
of the resident-image overlay geometry). No
shared-mechanism claim for 0x0823cce8 (different RAM
harness; its case is not in PC's artefacts). Nothing
landed; ph3-wt reset and verified clean at origin/main
193fe2378, standing twin hashes equal to origin/main
content. The standing twins remain convicted 233/233
as a gate fact; the conviction's one comparable-set
exception is now explained, not open.

## Standings under the maintainer's automatic-inclusion rule

- 0x0828f5bc: FIXED, gated IDENTICAL 237/237 on the
  production daemon, landed on main (193fe2378) —
  validated on the emulator; it is in the next custom
  build's population. (Its v7 packaged entry
  corruption is Item 2's build-side class, corrected
  in the successor build, not in v7.)
- 0x081cc2ac: NOT validated at the landing standard
  (joint-fail case adjudicated a harness artefact;
  the formed model cannot form it) — not landed, not
  in the next build's population. Pulled-population
  account unchanged from PC: this record stays the 1
  unblocked-with-convictions entry, with its
  conviction now explained case-by-case.
- Item 2 changes no source standings: 0x08263814 and
  0x082aeb40 keep their tree standings; their v7
  packaged entries are corrupted by the guard-gap
  class and are corrected only in the successor build
  under the build_segment.py guard fix + the
  audit_entries.py post-build proof (Class-1 = 0).

Ledger: no payload from PH. Item 1's landing is a
Rust-port source fix; no record's `c_conversion`
standing is restated by this task, and no other
record's gate was brought to clean in-run.

Skipped: no re-fix of 0x081cc2ac beyond the one
authorised attempt (failed on span geometry, as
adjudicated); no v7 rebuild (OZ is the vehicle).

Token-savers: rtk 52 calls, ctx 0 calls (workers
24 + 0 + 28; coordinator direct small reads only)
