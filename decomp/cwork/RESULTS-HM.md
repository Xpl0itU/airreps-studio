# RESULTS-HM — Task HM: HL's named chain fixes, landed and swept

S865 census: 7,218 in C of 11,228 active (64.3%) at the
start; **18 net-new promotions** in this payload →
**7,236 of 11,228 (64.4%)** projected after the parent
merge. 12 further PROMOTE entries are reconfirmations
of records already in C (their staged sources are
refreshed; four carry the corrected item-1 candidate
bodies). Payload: `adjudication-hm.json`, 395 entries
(30 PROMOTE incl. reconfirmed, 296 coverage-partial,
28 FAIL, 41 no-comparable). All adjudication ran on
the wired ae2run daemon; the daemon was rebuilt for
item 2 and re-admitted through the GV gate (both
variants: parity sample + 36-comparison fail probe,
0 mismatches; native md5 84481385bed71fe41a947919e8447c1a,
v2 md5 2cbb8079350491d4791cd7e04a02e1f8). No Python
adjudication anywhere; Python was used only for the
static calibration analysis and gate ground truth.

## Item 1 — generator flag-model fix (the programme's first candidate defect)

Root cause, one level deeper than HL's specimen
diagnosis: capstone's `update_flags` is **group-wide
for 32-bit T3 data-processing encodings regardless of
the S bit** — at 0x081ca7ca it prints mnemonic `adc`
(no 's') yet reports update_flags=True, while at
0x081ca7f2 it prints `sbcs.w`. HL's trace proves the
hardware leaves APSR unchanged at 0x081ca7ca. So
`gen_band.sets_flags()` trusting `update_flags` was
the defect; the mnemonic is the authority for 32-bit
forms. Sibling audit: `sbc` carried the identical
forced-flags render (same fix); `rsc` does not exist
in gen_band (renders Unsupported — no bug); the
mnemonic-first check covers every non-S ALU variant,
not just adc/sbc.

Fix (gen_band.py, committed cff5957f):
- `sets_flags()`: mnemonic table checked first
  (`.w` stripped); `update_flags` on a 32-bit ALU
  encoding is disbelieved; trusted only for 16-bit
  encodings otherwise.
- Non-S adc/sbc now render through the new
  `emit_addsub_noflags` (carry-in computed, no flag
  writes); S forms unchanged.

Specimen verification: the regenerated 0x081ca76c
candidate reproduces HL's hand correction at
0x081ca7ca **exactly**, plus the two sibling sites HL
noted and left alone (sbc.w at 0x081ca7dc, adc.w at
0x081ca8aa — both non-S, both now flag-clean).
Re-adjudication on the daemon: **FAIL →
coverage-partial, 35 comparable, 0 failures, 10/12
blocks** — HL's hand-corrected figures, produced
mechanically.

Pattern census (hm_census1.py; a record counts when
its current candidate source renders a non-S adc/sbc
block that writes flags, checked block-precisely
against the source's own header listing): **23
records / 48 sites of 9,773 candidate sources
checked** (17 asm, 6 C-semantic, 0 C-byte).

Sweep (all 23 regenerated with the fixed generator,
re-adjudicated): 4 of the 6 promoted records
reconfirm C-semantic against the corrected candidates
(0x082b9adc, 0x082d5858, 0x082e68e4, 0x08361478 —
their staged sources now carry the corrected
bodies). **Stop-rule examination:** the other two
promoted records (0x082e3028 → 11/14, 0x082e4720 →
10/13) drop to coverage-partial. Isolation proved
this is **not** the fix: with the buggy candidate
under the full HM chain the verdicts are identical,
and under the **pristine HEAD chain** (pre-HM
gen_band + ft_formed + ha_produce, original buggy
candidates) they are again identical (11/14, 10/13).
The drop is configuration drift since their
promotion era; no HM change moves them. Their
payload entries are coverage-partial stays — the
parent's promotion guard keeps them in C; note their
staged sources still carry the pre-fix candidate
bodies, the corrected candidates are in
`cwork/hm-gen/` if the parent chooses to re-stage.
0x081cad98 FAILs (HE's disclosed class — its GX pass
rested on beyond-span execution; stays asm, was
never green). 0x0831801e (GZ fragment stay) FAILs one
case (all-zero: r4 differs) under the fuller
declaration; stays asm. Three divergence stays
improve to coverage-partial via item 4's declaration
(0x081fff24, 0x082d7d80, 0x08357338).

## Item 2 — ('S',…) draw delivery

Mechanism: a joint case's stack-argument pokes are
addressed from the runner's entry SP, but the
compiled candidate reads its incoming stack slots
from its render `_frame`, whose FRAME_PAD point sits
D bytes below the entry SP (D = the compiled
prologue's frame depth). The draws landed D bytes
above the read slots and read as zero.

Fix: the pair job learns `cand_sp_shift` (daemon
`pair_opts` + `formed::run_pair` exit-SP
normalisation, mirroring the semantic job's existing
pattern); `ae2run_formed.run_case_rs` forwards it;
`ft_formed.S_FRAME_SHIFT` is the declared-per-record
registry (the verify_dz SP_SHIFT pattern), applied by
run_case only to cases carrying stack-window pokes;
the Python reference path mirrors it. D is measured
**statically** per candidate (hm_calibrate.py):
D = P − K − FRAME_PAD from the compiled blob's
prologue (P = push bytes + sub-sp immediates, K =
the _frame base offset from the zeroing loop's base
computation). Specimen check: 0x0824f230's blob
(push 20 + subw 0x804, K=0) gives D=1048, and its
[entry−0x20] slot at sp_final+0x3e0 then coincides
with the poke address exactly.

Census/sweep: the HB pool's 232 records with
('S',…) productions were calibrated (203 nonzero D)
and re-adjudicated with shifts loaded. Outcomes vs
HB: **0x08223954 FAIL → C-semantic (promoted)**;
0x0824cec0 FAIL → coverage-partial (item 3);
0x0824f230 FAIL → FAIL (item 3, below); 2 HB
C-semantic records reconfirmed; 227 coverage-partial
unchanged; no regressions.

## Item 3 — solver coupling + global-getter veneer modelling

Coupling (ha_produce): `track()` keeps a "shift"
provenance for immediate shifts of plain-arg/const
values and records store widths; the analyse sweep
snapshots the target-side r0–r3 provenance at each
escaping callsite (entry-register markers seeded at
the sweep's start); `_resolve_store` turns a callee
store of a (possibly shifted) plain argument whose
callsite register still holds a target entry
register into a **coupled** observation;
`_aggregate` forms a coupled production only when
every observation couples identically. In
ft_formed, the GI solver restricts a coupled
('S',…) location's candidates to the coupled value
(widths equal), and `_joint_case` refuses any draw
the final registers falsify (byte-wise backstop over
the width overlap). Census (hm_census3.py): **1 of
1,026 HB-pool records carries a coupled gate — the
specimen 0x0824cec0 itself** (('S',−18) →
coupled (r1, &, width 1), exactly HL's production).
Re-adjudication: 0x0824cec0 **FAIL → coverage-partial**
(30 comparable, 3/8 blocks; its remaining blocks are
the known truncated-span class, not the coupling).

Getter modelling (ft_formed._getter_model): a body
of the form `ldr rX,[pc,#k]; ldr{b,h} r0,[rX,#off];
bx lr` behind at most one veneer hop is modelled
from its body. Flash-backed → the return is
image-fixed (any other draw refuses the case);
RAM-backed → a drawn return is materialised as a
poke at the getter's global instead of a call-model
value, and an **undrawn** getter call in a joint
case is completed by pinning the global (the case's
own poked value, else 0) and modelling the return as
exactly what the getter reads there (both sides then
execute the same semantics). Census: 54 HB-pool
records draw modelled getters (34 distinct targets,
all RAM-backed; no flash-backed getters are drawn
anywhere in the pool). Sweep: **0x082174a8
coverage-partial → C-semantic (promoted)**; 52
coverage-partial unchanged; 1 FAIL unchanged;
no regressions.

0x0824f230 disposition: the item-2 delivery fix and
both item-3 layers are proven on its cases (the
0x0824f276 stackarg case and the drawn-getter case
now pass; construction of the previously failing
joint case shows call_model {0x81fdb00: [0]} with the
global pinned at 0x1423485e). The record still FAILs
on a **different, named class**: the 0x0824f258
steering case's exit r0 depends on the returns of
two ordinary declared callees (calls at 0x0824f2ba /
0x0824f2cc) that no path predicate mentions, so no
('r',…) location is ever formed for them — a
steering-model limit, outside items 2/3. It stays
asm with that fail_detail in the payload.

## Item 4 — fuller callees declaration

`_callees_for` now derives the declaration from
gen_band's block map (union of BL/BLX immediate
targets over reached blocks), unioned with resync
-scan targets **whose callsite lies inside a gen_band
block** (the guard against HL's resync inventing
targets in data regions); Func-construction failure
falls back to the unguarded scan. Census
(hm_census4.py, all 11,650 census rows at their
adjudicated spans): **159 declarations differ — 119
shrink** (scan-invented targets dropped), **40 grow**
(block-map targets the linear scan missed), 0 mixed.
35 of the 159 are dissolved rows (excluded from
re-adjudication; the parent's dissolution guard
covers them regardless). Of the remaining 124:
- 48 re-adjudicated from their existing priors:
  6 C-semantic reconfirmed, 1 net-new promotion
  (0x081e412c), 20 FAIL, 7 coverage-partial,
  14 no-comparable (all stays asm; FAIL here means a
  case diverges under the corrected declaration —
  the HE-caveat class, several are records whose
  earlier passes rested on invented/unreal callees);
- 10 promoted records are hand-written / std-chain
  era conversions whose proofs do not run on the
  formed chain — not re-adjudicated, named here, no
  payload entries, ledger state untouched
  (0x082115cc — hand-written, Task DO — is the
  inspected specimen of the class);
- 66 asm records had no candidate source in any
  payload: candidates were generated at their census
  spans (hm-gen4/) and adjudicated — **15 net-new
  promotions** (incl. the small leaf cluster
  0x081d7d66/6a/6e/72 — flagged for the parent's
  spot-check), 22 no-comparable, 7 coverage-partial,
  5 FAIL, 12 generation failures (no constructible
  candidate at the census span — named in the raw),
  3 no-comparable on the final run;
- 2 records not run: 0x08346a2a (span 96,936 — the
  scan had invented 251 targets) and 0x0835f984
  (span 10,586) — extent-artefact rows; adjudication
  at those spans is impractical and their prior
  verdicts were extent-era stays.

## Item 5 — 0x08223954 caller reachability

Discharged by item 2: with the draws delivered, the
record promotes at full coverage (37 comparable,
5/5 blocks). Its two remaining sites (0x08223b58,
0x08224794) are covered by the deciding cases under
the caller productions in its HA table; no lever was
built and no standing remainder remains for this
record.

## Regression spot-check

14 HB-pool records in **no** HM population,
re-adjudicated under the full HM chain: **14/14
reproduce their HB verdict and comparable count
exactly** (hm-reg-raw.json). The item-2 sweep's 227
unchanged coverage-partial records and the sweeps'
zero CP→FAIL regressions on previously comparable
records corroborate.

## §gates (Ship-It)

- (a) Headers vs raw: every PROMOTE entry's staged
  header figures (comparable, coverage) equal its
  raw record; payload figures vs raw on 87 entries
  (all promotions + ~14% of stays) — **PASS**
  (hm_gates.py).
- (b) Counts re-derived from the raw files
  independently of the assembler: payload 30 PROMOTE
  / 296 CP / 28 FAIL / 41 no-comparable == raw
  recount — **PASS**.
- (c) Staged sources syntax-checked as a set
  (arm-none-eabi-gcc -fsyntax-only, 30 files) —
  **PASS**.
- (d) Name scrub over the payload, this file, all
  staged sources, the HM tools and the daemon diff —
  **PASS** (0 matches).
- (e) Segment confinement build with sources staged
  (`build_segment.py --model 865 --baseline custom`):
  `"confinement_pass": true` — **PASS**.

## Named remainders

- 0x0824f230 stays asm: steering-case exit-state
  dependence on unmodelled ordinary callee returns
  (see item 3).
- 0x082e3028 / 0x082e4720: coverage-partial
  re-adjudications of promoted records; drift-proven
  (identical under the pristine HEAD chain), not an
  HM effect. Corrected candidates in cwork/hm-gen/.
- Item 4's 12 generation failures + 2 unrun
  extent-artefact rows keep their prior verdicts.
- The getter completion for undrawn calls activates
  through CURRENT_FN, declared by both adjudicate
  entry points (ft_formed.adjudicate,
  gi_formed.adjudicate_sized).
