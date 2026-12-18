# RESULTS-EX — S865 coverage-partial continuation (Task EX, 2026-12-18)

Headline: **4 promotions** — 0x0821da10 (52/52), 0x081e1200 (29/29),
0x0829c030 (40/40), 0x08252600 (158/158, unit outside the 999).
One harness translation class convicted and fixed in
`verify_ej._cq_cases` (two fidelity defects), swept over all 37
CQ-wired records: zero failures everywhere, no regressions, the one
promoted record in the population (0x082016fc) re-verified at 85/85.
0x082eea78's four residual blocks are **proven structurally dead**,
not a steering gap. S865 in-C: **759 → 762 of 999** (286 C-byte +
476 C-semantic; asm 240 → 237; unattempted 0). Class best-known
uncovered sum **3,587 → 3,576**.

## 1. The CQ translation conviction (harness class)

`verify_ej._cq_cases` translates band-era cp_recovery specs into DZ
directed cases. Two fidelity defects, both mechanism-checked
against `steer_recovery.Plan.resolve` / `run_steered` semantics:

**(a) Plan tail truncation.** `Plan.resolve(target, occ)` returns
the by_key value when the occurrence is keyed, else the by_target
value, else the plan default. The translation built the call_model
sequence only up to the highest KEYED occurrence, and the directed
runner repeats the sequence's last element for later occurrences —
so unkeyed later occurrences repeated the last keyed value instead
of falling back to by_target. Fix: append the by_target fill (else
the plan default) as the repeating tail. Corpus audit: no spec keys
a target without a by_target/default fill, so the tail is always
defined. 13 of the 37 cq-cases records' sequences change.

**(b) Case-seed renumbering.** The band-era runner seeds RAM
windows and demand pages with the base-case index `bi` (and
`scratch_for` keys scratch content to `bi`); the translation
renumbered cases 30000+i, silently changing the seeded
environment. Specs whose gates read through solver-set
small-integer fields land on demand pages whose content is
seed-dependent (0x0821da10 specs 5/7/8: `[obj+0xc] = 1`
dereferenced at +0x13). Fix: the translated case's seed is `bi`.

With both fixes, the translation reproduces the band-era per-spec
hit sets **exactly** on 0x0821da10 (all 10 specs probed against
`run_steered`). Sweep: all 37 CQ-wired records re-run on the fixed
chain (full chain each, `adjudication-ex.json`): zero failures
everywhere, no coverage regression against any record's previous
fresh figure; improvements at 0x0821da10 (+5), 0x0820cdbc (+15),
0x082327bc (+13), 0x082aaf50 (+1). The remaining 33 records'
figures are unchanged (their paths do not read the corrected
sequences' tails or seed-dependent demand pages).

## 2. Queue targets

### 0x0821da10 — PROMOTED (47/52 → 52/52)

The brief's seed-field attack landed, with one correction to EW's
record: the CQ plan returns allocator handle **0x3000c5b0**, not
0x3000cd50 — the latter was EW's own hand-case invention, and EW's
two cases cloning spec 0 formed a chain on an address no call
returns (inert; they compared clean and reached nothing). The real
shortfall was defect (a): spec 3's allocator occurrence 1 returned
the keyed 0 instead of 0x3000c5b0, so the run took the r5 == 0 arm
at 0x0821dde0 and the gated cluster at 0x0821dd24 was unreachable.
After the fixes the chain stood at 51/52 (the band-era figure); the
last blocks (0x0821ddc6, 0x0821de5a — bit 1 of the halfword at
`[[H+0x18]+0x10]`, H the allocator seed object, zero in the seed
image, so the gates were decided by a demand page through a NULL
field) fell to a HAND case forming `[0x3000c5b0+0x18] := 0x3000d000`
with halfword `[0x3000d010] = 2`, and defect (b) then let specs
5/7/8 reach 0x0821dce4. Bespoke 9 compared, zero failures; 4
originals exceed the directed cap on looping paths and contribute
coverage only (the band-era cov_run treatment).

### 0x081e1200 — PROMOTED (23/29 → 29/29)

Peripheral-init. The poll is a literal-addressed MMIO register:
write 1 to 0xA2240044, poll until it reads 0x101. The brief's
env-model attack is the right class and is what landed, with the
gate formed by seed-picking (the DR precedent) because pokes
cannot reach unmapped MMIO (`dn_run` writes pokes before the
demand hook installs): HAND cases in `verify_ej.py` — seed 0's
seeded page 0xA2110000 has bit 5 set at +0x808 (word 0x043197b2),
seed 1's clear; the SYSRAM byte at 0x04024634 is poked per arm
(it also gates the 0x081e16aa tail); the poll is closed by the
counter-advance env model declared per case
(`{"addr": 0xA2240044, "step": 0x100}` — the function writes 1,
the first poll read returns exactly 0x101; the DZ 0x0834328e
completion-model class). The second poll (0x081e169a) writes 0 to
the same register first, so it self-exits.

### 0x082eea78 — stays 37/41, ceiling PROVEN DEAD

The brief's premise is wrong on this record: the clear counts do
not derive from `[r4+0x2c]` / `[r4+0x40]` field chains (those are
the arena pointers returned by ext_082ee990). The only count input
is the entry selector `r6 ∈ {1, 2}` (halfword `[r0+2] == 2`),
giving counts 544·r6 and 144·r6 words — both ≡ 0 (mod 8), both
Duff residues always 7. The four uncovered blocks are the arms
that selection can never take: 0x082eeb8c and 0x082eebd8
(count == 1 short-circuits), 0x082eed8a (residue-cascade final
exit; the cascade count is 144·r6−1 ≥ 143, never 0 at that arm),
0x082eedea (cascade drain; the drain count starts at 544·r6−2 ≥
542, never −1 inside the cascade). No entry state, seeded field,
or environment model reaches them. This record's ceiling is
closed by proof, not by steering: the convertible population
effectively excludes these 4 blocks.

### 0x08252600 — PROMOTED (58/158 → 158/158)

Unit outside the 999 (EW: unit evidence for fragment 0x0825262c).
Three findings: (1) the record was in **no EJ registration
list**, so its bespoke chain ran the DZ builder unwrapped — HAND
cases registered for it never joined until EX_RECORDS wrapped it;
(2) the bodies are gated on the message field matrix
(msg+0 key nibble, msg+2, msg+6 ×2 dispatch tables, msg+8/+9,
msg+0xa..0xf) plus callee returns — formed in five rounds of
targeted corpora (dispatch × matrix cells; TBH sweep, table base
0x0825283a, × ext_08221b84 mask values; word-table sweep, base
0x08252b5c; per-body callee cells; both tables decoded from the
image — table-2 index 24 is the 0x08252e40 body, and 0x08252ec8
is the hw == 0x2C17 singleton target, not a table entry);
(3) **non-ledger callees whose returns feed compared state must
be modelled per case**: unmodelled, the original side's
arrival-tracked stub treatment and the candidate side's diverge
(seed 45113: ext_08258d3c's byte stored at the found object
differed, 0xCC vs 0xA4); modelled, both sides take the model
symmetrically. Bespoke 870 compared, zero failures.

### 0x0829c030 — PROMOTED (35/40 → 40/40, queue continuation)

Byte-gate chain on the fixed-address slot objects
(r5 = 0x14242404 + 0x54·slot, r7 = 0x142422A4). Formed on a clone
of CQ spec 0; the gates are formed at their sources — the body
copies `[r7+0xa0] → [r5+0xd1]` and `[r7+0xa1] → [r5+0xd2]` before
reading them, so direct pokes at r5 are overwritten (first attempt
compared clean and covered none of the five; the probe showed the
c328 join being taken instead of the c144 arm).

### 0x082ec3b8 — stays 15/19

Fresh EX figure identical to EW (zero failures). The
CQ-translation fixes do not touch it (unaffected spec set). The
four residual arms are loop-body variants gated on caller-frame
state combinations the FP corpus does not form; ceiling as in EW.

## 3. Sweep table (CQ population, previous fresh → EX fresh)

All 37 records: zero failures. Changed figures only:
0x0821da10 47/52 → 52/52 (promoted); 0x081e1200 23/29 → 29/29
(promoted, HAND); 0x0829c030 35/40 → 40/40 (promoted, HAND);
0x0820cdbc 108/232 → 123/232; 0x082327bc 125/145 → 138/145;
0x082aaf50 11/53 → 12/53; 0x082016fc 85/85 → 85/85 (promotion
re-verified). The other 30 records are figure-identical to their
previous fresh runs (full per-record entries in
adjudication-ex.json).

## 4. Class accounting and updated remainder ordering

Class best-known uncovered sum: **3,587 → 3,576** (deltas:
0x0821da10 −1, 0x081e1200 −3, 0x0829c030 −5, 0x082327bc −1,
0x082aaf50 −1). Note: the EV/EW ordering carries 0x082ec3b8 at
uncovered 5 against its own 15/19 figure (i.e. 4) — a pre-existing
arithmetic inconsistency; EX claims no delta for it (EW already
delivered 15/19), and correcting it would make the sum 3,575.

Remainder by best-known uncovered, ascending (promoted records
removed): 0x082eea78 4 (PROVEN DEAD — closed), 0x082ec3b8 4,
0x08230d84 6, 0x082327bc 7, 0x081ffbf0 8, 0x08306904 9,
0x082b613c 9, 0x082f59d4 10, 0x082c648c 11, 0x082f5fc4 14,
0x08364ea8 14, 0x0820a9b4 19, 0x082f1c7c 19, 0x082f6574 19,
0x0827b32c 22, 0x0826d180 24, 0x0829034c 25, 0x0829109c 27,
0x0825d5ec 29, 0x08200390 33 (best-known; fresh 35), 0x08248a44
35 (case-39 ceiling, not steering), 0x082aaf50 41, 0x08249fe4 41,
0x0823f31c 42, 0x082341a4 43, 0x0824e6bc 43, 0x081dffe0 43,
0x08231a50 44, 0x081dfb1c 45, 0x082e0348 47, 0x0829f684 48,
0x08263ec4 49, 0x08215a38 49, 0x08270ac8 55, 0x082065c0 56,
0x0826c95c 59, 0x0826d85c 60, 0x08289610 72, 0x0823e4c0 77,
0x08273e94 80, 0x081e8c34 85, 0x082446ee 95, 0x0824ff04 95,
0x08272e54 132, 0x08276204 153, 0x082fdc7c 350 — plus the tail
records the EV/EW ordering carries beyond this list, unchanged.
Outside the 999: 0x08252600 promoted (out-of-census C-semantic
records 4 → 5); 0x0820cdbc at 123/232 is the largest remaining
out-of-census unit.

## 5. What still stands between here and the S865 port closing

- 237 asm records of the 999 remain (from 240). Of their
  best-known uncovered sum (3,576), 4 blocks (0x082eea78) are now
  proven dead code — the port's effective conversion ceiling is
  995/999 records'-worth of blocks unless the dead arms are
  reproduced as unreachable C, which is a maintainer decision,
  not a steering problem.
- The rest of the tail is the coverage-partial hand-steering
  grind (next: 0x082ec3b8 4, 0x08230d84 6, 0x082327bc 7,
  0x081ffbf0 8, …) plus the justified stays EW catalogued
  (caller-frame fragments ×10, 3 non-returning fatal paths, the
  FP-protocol signature 0x08305330, 1 async poll loop, the
  throughput stay 0x0827a380, and the 38 data-table fragment rows
  whose population EW closed). Each remaining record needs its
  own formed corpus or its own dead/stay proof; EX's two
  translation fixes and the non-ledger-callee modelling rule are
  the reusable machinery.
- When the tail closes per record, the per-model cleanup phase
  for S865 starts (fn_XXXX renaming, real Makefile and project
  structure, the (S) stem-swipe field-label rename), per the
  2026-12-16 per-model gate.
