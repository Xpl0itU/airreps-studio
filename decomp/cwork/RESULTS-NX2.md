# RESULTS-NX2 — re-validation of Task OC's fixed set (R1)

Charter: `decomp/cwork/oc/RESULTS-OC.md` §5 (branch `oc-fix`, tip
`c15d761d5`). AUDIT/TEST ONLY — nothing was fixed. A convicted record
goes back to the fix line with its minimized reproduction (§4).
Boundaries held: nothing flashed; v5 byte-frozen; no build publishes
on this report alone — this clearance is the input to the parent's
rebuild decision. Per-record account:
`decomp/cwork/nx2/nx2-master-account.csv` (60 rows). Shard reports:
`decomp/cwork/nx2/shards/RESULTS-NX2-{A,B,C,D}.md`. Daemon
cross-validation: `decomp/cwork/nx2/CROSS-VALIDATION.md`.

## Headline

| Population | Result |
|---|---|
| R1 — OC's 60 claimed FIXED | **44 VALIDATED / 15 VALIDATED-WITH-NAMED-RESIDUE / 1 NOT VALIDATED** |
| Contested row 0x081e31bc | OC's daemon first-touch claim **CONFIRMED** exactly; validated-with-residue under a stated warm-up protocol |
| Contested row 0x082eb4f2 | **VALIDATED-WITH-NAMED-RESIDUE** — both tail paths observed by passing legs (directed leg constructed) |
| New conviction | **0x082d4e24** — a defect OC and the gate both missed; NOT VALIDATED, §4 |

Excluded from this population and **not cleared by implication**:
the BLOCKER 0x082d4b00 (parked on `c5dfa9c30`, fail-closed), OC's
16 PULLED records (stock/asm standing), and OC's Phase-2 static
queue (2,029 + 122 — unconfirmed candidates, not defects, not
validated here).

## §1 The gate itself — cross-validated before any record counted

OC's Phase-0 runner fix (out-of-span arrivals classified by the
previous instruction; tail arrivals execute the target body from the
stock image) is the instrument every leg below ran on. Before
trusting it, the coordinator rebuilt the daemon in-worktree
(oc-wt, `build.sh --v2`, fresh build 2026-12-30T20:25Z): md5
`32ef6f1f67b95a773cbee8759916a6a1`, byte-identical to OC's pin.
Each shard independently re-verified the same md5 in its batch
worktree and re-ran the sanity control: `fn_diff 0x0834615c`,
corpus a → **IDENTICAL [a:35]**, 0 divergent, 0 joint_fail — exact
in all five worktrees.

Conviction legs (coordinator-run, pre-fix sources in oc-wt): the
four NX exemplars' UNFIXED twins all fail under the repaired runner
— 0x081dbf6c DIVERGENT (a: 1 divergent of 113), 0x082bb9d0
DIVERGENT (a: 10/37, b: 1/80), 0x0829d42c DIVERGENT (a: 45/45,
b: 62/62), 0x082827a8 IDENTICAL headline but joint_fail 65/65 on
a and 76/100 on b (both candidates failing vs stock in agreement —
the tail defect's signature). Axis labels and comparable counts
differ from OC's Phase-0 artefacts on several rows (corpora
regeneration drift OC itself documented; 14 of 0x082827a8's corpus-a
cases reclassify to skips). The conviction direction never changes:
no unfixed exemplar passes, the control is exact, the daemon is
the pinned bytes. The repaired gate sees the class it was blind to.

## §2 Method (identical legs, every record)

1. **Line-level review** — fixed C twin + Rust port vs fresh
   Capstone disassembly of the stock record; every exit tail
   followed (target, argument registers, return-value use checked
   against the stock exit block's actual register state; literal
   pools read from image bytes, tbb tables decoded byte-by-byte).
2. **Differential re-gate** — `fn_diff_test.py --corpora a,b`
   under the pinned daemon, re-run by the shards, never copied
   from OC's ledgers. VALIDATED requires IDENTICAL, C leg 0
   failures, RS leg 0 failures, joint_fail 0.
3. **Adversarial fuzz** — NX F1's mutation driver (populations
   patched to the R1 lists only), 200 mutated cases per record
   aimed at exit paths and the formerly-dropped callees' effects;
   divergences count only after determinism re-run + minimisation.

Totals across R1: re-gates **60/60 IDENTICAL, divergent 0,
joint_fail 0** — and on every record the shards' comparable
tallies reproduce OC's quoted tallies exactly (the single
exception in kind, not numbers: 0x082cacec's corpus-b run errored
once under box overload and reproduced OC exactly on solo re-run).
Fuzz: **12,000 mutated cases, 11,102 comparable, 0 divergences,
0 joint_fail, 0 flaky-as-divergent** (0x081e31bc's fuzz flaky=2 is
the §3 warm-up artefact, divergences 0).

## §3 The two contested rows — settled

**0x081e31bc (Batch A) — claim CONFIRMED, exactly as OC stated.**
5/5 fresh-process cold runs reproduce the artefact precisely: the
C leg reports 21 pass + 7 skip, the *same 7 cases* every time
(all-zero, all-one, count2, count4, count8, field-index, string),
same fault classes (UC_ERR_INSN_INVALID / UC_ERR_EXCEPTION on the
first tail-executions through the 0x0830a170 veneer into the ROM
region); the RS leg passes 28/28 in every cold run and is never
affected. 3/3 twice-in-process runs: cold divergent 7 → warm
divergent 0, joint_fail 0 throughout. Warmed gate (one discarded
warm-up adjudication, then measure, same process): IDENTICAL,
a 28/0/0, b 3/0/0 — OC's numbers. **Ruling: the cold-run DIVERGENT
is a daemon first-touch artefact, not candidate behaviour. The
record is VALIDATED-WITH-NAMED-RESIDUE; its validation protocol is
part of the verdict — one discarded warm-up adjudication per fresh
daemon process before measuring this record.** Residue beyond the
artefact: corpus-b comparable is 3 (both legs skip identically on
the remaining formed states).

**0x082eb4f2 (Batch D) — VALIDATED-WITH-NAMED-RESIDUE; the
directed leg OC asked for exists and observes the record.** OC
counted it FIXED on corpus b alone (corpus-a comparable 0,
pre-existing). NX2-D's fault probe confirms the premise and its
candidate-independence: on all 6 corpus-a profiles the STOCK leg
itself skips ("did not return — instruction cap or wild branch")
— the tail-executed callee 0x082EB490 cannot execute under
corpus-a formed states, for stock or any candidate. The directed
leg (corpus-a seeds with the single state repair "field x = 1",
24 cases) plus fresh disassembly settle path coverage: the record
splits at `cbz r1` (0x082EB4FA) into Path A (a1≠0) and Path B
(a1==0), both converging on the single tail `b.w 0x082eb490`.
Path A is observed by corpus b (its 24 comparable cases are
exactly the a1≠0 cases; 0 divergent). Path B is observed by the
directed leg (a1=0: 12 comparable, stock/C/RS all pass; the a1≠0
directed cases skip identically in all three legs, stock
included). **Both tail paths are observed by at least one passing
leg. Residue: corpus-a formed states are unobservable for this
record — a stock-side formed-state fault, candidate-independent,
fault-probe-proven.**

## §4 The conviction — 0x082d4e24 (Batch C) is NOT VALIDATED

A defect OC's fix did not address and the repaired gate cannot
see; found by the line-level review leg. Full write-up:
`nx2-shards/c/review/finding-082d4e24.md` (shard artefacts);
summary here.

Stock dispatches via `tbb [pc, r0]`; the table bytes at 0x082D4E2E
(`0a 0c 11 02`) were misread — by Capstone's linear sweep **and by
OC's report** — as executed code (`lsrs r2, r1, #0x10`). Decoded
targets: a0=1 → 0x82D4E42, a0=2 → 0x82D4E46, a0=3 → 0x82D4E50,
a0=4 → 0x82D4E32. The real a0=4 block computes: code 4 iff
a1 ∈ {1,2} (else 6), and **r2 is never written** — the tail to
0x8309900 passes the entry a2. Both twins instead compute code 4
iff a1 < 3 (wrong at a1=0) and pass r2 = a1>>16.

**Minimized reproduction (byte-level):** a0=4, a1=0 → stock tail
arguments (6, 6, a2, a3) vs twins (4, 4, 0, a3) to 0x8309900; the
tail r2 divergence is general in a1, not only at a1=0. The a0=1/2/3
paths were verified equivalent.

Why no other leg saw it: the tail target is a RAM thunk — directed
a0=4 runs fault the stock leg and both legs skip identically
(shard C's `directed-082d4e24-nx2c.log`) — and neither the formed
corpora nor the fuzz population ever combines a0=4 with a1=0.
The defect sits in the twins' pre-existing body; OC's tail-call
restoration for this record is present and correct in form, but
the FIXED claim does not hold. **0x082d4e24 returns to the fix
line with this reproduction. It must not be placed.**

## §5 Batch results

**Batch A (oc-p1a, 15) — 8 VALIDATED / 7 RESIDUE / 0 NOT.**
Re-gates all IDENTICAL, every tally byte-identical to OC's.
Review highlights: both tbb tables decoded from bytes —
0x081d1738's table confirms OC's correction of the NX dossier
(a0=10 returns a0); 0x081f8a20's dispatch order matches the twins
arm-for-arm. Residues: 0x081d1738 (12 corpus-a tail-arm skips,
identical both legs), 0x081e31bc (§3), 0x081e4da8 (24 corpus-a
handler crash-path skips, identical both legs), 0x081e61a8 (same
class), 0x0820fc80 (low comparable from descriptor-pointer
sparsity; skips identical), 0x081f2e9c + 0x082131d4 (review note:
the stock tail-arg registers are formally post-`bl` residue; the
twins pass pre-call values — equivalence rests on callee register
preservation, exercised on all gate+fuzz cases with 0 divergences;
the one place in this batch where bytes alone do not prove it for
unobserved inputs).

**Batch B (oc-p1b, 15) — 12 VALIDATED / 3 RESIDUE / 0 NOT.**
Re-gates all IDENTICAL, tallies = OC exactly. Specials verified
from the compiled candidates, not prose: 0x08240a0c and 0x08254a7c
emit a plain `bl` to the RAM veneer (no sibcall) in both C and RS;
0x08267e78's 6-arg form lands w8/w12 at exactly [sp]/[sp+4];
0x0822f010's fixed RS emits `cbz r1; ldr r0,[r1]; b` with no IT
block, and NX's six F2 minimised cases re-run through the F2
driver's own machinery: **C pass / R pass on all six**. 0x0825e8fc
— whose fixed path the formed corpora genuinely do not isolate —
is VALIDATED via a discriminating directed case (sel==2 forced by
pokes: fixed C pass, fixed RS pass; a pre-fix-behaviour mutant
`return sel;` FAILS the same case, proving the case discriminates).
Residues (byte-level argument deviations where the receiving
callee provably never reads the register and no executing leg
observes a difference): 0x0826369c (tail r3: stock carries the
re-read flag byte, twin the pre-call leftover 0x14; callee
0x08263658 writes r3 before any use), 0x0828b0ec (both tails' r3:
stock carries the byte re-read at a0+0x58, twins carry a0; both
callees write r3 first), 0x0828be94 (the fixed tail is exact; the
residue is a mid-body call's r3 — twin passes entry a3, stock's
last record-placed value is a0, byte-exact value indeterminate
after the intervening call).

**Batch C (oc-p1c, 18) — 16 VALIDATED / 1 RESIDUE / 1 NOT (§4).**
Re-gates all 18 IDENTICAL, every tally = OC exactly, zero
deviations. Specials: the five submit-records' tail to 0x082D11A0
verified per record (r0/r1 exact; the callee overwrites r3 at
entry and writes r2 before any read, so r2/r3 are fidelity-only);
0x082bd16c's 4th argument is the masked value **m**, not a3, on
both arms in both twins — OC's correction of the R2 dossier
confirmed from bytes; 0x082ac034's 24 corpus-a skips are identical
in status *and fault text* per leg. 0x082c0948: OC's 8 directed
cases re-verified 8/8 pass both legs, and the FIXED record's fuzz
shows joint_fail 0 — the joint-fails NX recorded on this record
were a pre-fix property. Residue: 0x082cacec — the 5th stack arg
is placed in the correct call-time slot by both twins (callee
0x082D31C8 reads it at [sp,#0x20] after its 32 B push, verified
from disassembly), but the downstream store is not gate-observable
under call abstraction.

**Batch D (oc-p1d, 12) — 8 VALIDATED / 4 RESIDUE / 0 NOT.**
Re-gates all IDENTICAL, tallies = OC exactly (first D worker's
landed artefacts, read back by the coordinator; the D2
continuation re-verified daemon pin + control itself and re-ran
the fuzz leg from scratch: 2,400 cases, 2,019 comparable,
0 divergences, 0 joint_fail — the joint-fails NX saw on
0x082f3108/0x083652c8 were pre-fix properties). Specials:
0x082f3108's GAINS+0x50 write pair (SMLAW-accumulate /
SMULW-store) verified; 0x0833f324's BASEPRI clear verified in
stock and present in both compiled candidates (`msr basepri` at
C offset 146, RS offset 152); 0x0833fa28's 5th float arg
(hard-float ABI) verified; 0x083652c8's guards restored to stock
sense verified from the guard blocks. Residues — the
gate-unobservable leftover-arg class: 0x082eb4f2 (§3),
0x08357fac (r2: record's last placement 1 vs stock's log-callee
leftover), 0x0833fa28 (post-call r1–r3: 1, 1, 0x14206DA0 vs stock
0x0833F950 leftovers), 0x08308ad0 (r3 at the copy call: stock
realloc-callee leftover vs the twins' carried tgt). By contrast
0x082eb60e's and 0x08361df4's r3 were proven EXACT (callee-chain
push/pop; the record's own push/pop) and carry no residue.

## §6 Coverage honesty

fn_diff exposes no per-block coverage counts; no per-address
uncovered-block list exists for any record here — the shards quote
cases/comparable/skips per corpus instead of fabricating block
numbers. The demonstrably-unobserved territory is named where it
occurs: handler crash-path formed states (Batch A residues),
RAM-resident tail targets (0x082d4e24's conviction was found by
review precisely because the gate is blind there), and
gate-unobservable register leftovers at abstracted calls (§5
residues). Corpus (c) was not part of the R1 legs (the charter
specified corpora a+b). All evidence is emulator/harness; nothing
here is hardware evidence.

## §7 Provenance note (Batch D raw artefacts)

The first NX2-D worker was killed by a runtime restart drain
after landing its legs. Its scratch tree (`~/workspace/airreps/
nx2-shards/d/`) drew a runtime execution-risk flag when the
coordinator listed it. Handling, on the record: that tree was
accessed by the coordinator as **read-only text only** (no
execution, no git operations, no file copied from it into this
repo); the NX2-D2 continuation was briefed to not use it at all
and re-derived everything it needed (daemon pin, control, fuzz,
the 0x082eb4f2 path mapping) from the oc-p1d tree. Batch D's gate
tallies and review findings entered this report as coordinator
read-back, cited to that path; D's raw artefacts remain at the
shard path, **not** copied into `decomp/cwork/nx2/`. Integrating
those raw files would need the maintainer's explicit go-ahead.
Every other shard's artefacts are integrated normally.

## §8 Closing statement — what a rebuild may place

A rebuild may place **exactly these 59 records** — no others from
R1, and nothing by implication:

- **VALIDATED (44):** 0x081cf064, 0x081d7508, 0x081dbf6c,
  0x081e4fa0, 0x081f41bc, 0x081f4838, 0x081f8a20, 0x08222f38,
  0x0822f010, 0x08240a0c, 0x08245604, 0x08254a7c, 0x082551bc,
  0x0825b18a, 0x0825e02c, 0x0825e8fc, 0x0826378c, 0x08267e78,
  0x082821ec, 0x0828662c, 0x0828d7dc, 0x0828f5a4, 0x0829d42c,
  0x082ac034, 0x082b08f8, 0x082b09b8, 0x082b54c4, 0x082b8f64,
  0x082b99c8, 0x082bb9d0, 0x082bd16c, 0x082c0948, 0x082cab84,
  0x082d4914, 0x082d4994, 0x082de19c, 0x082eb60e, 0x082ec204,
  0x082f3108, 0x0833f324, 0x0835be7c, 0x08361df4, 0x0836248c,
  0x083652c8.
- **VALIDATED-WITH-NAMED-RESIDUE (15):** 0x081d1738, 0x081e31bc
  (warm-up protocol, §3), 0x081e4da8, 0x081e61a8, 0x081f2e9c,
  0x0820fc80, 0x082131d4, 0x0826369c, 0x0828b0ec, 0x0828be94,
  0x082cacec, 0x082eb4f2, 0x08308ad0, 0x0833fa28, 0x08357fac.

**Not placeable:** 0x082d4e24 (convicted, §4 — back to the fix
line with its reproduction); 0x082d4b00 (BLOCKER, parked,
fail-closed); the 16 PULLED records (stock/asm standing); the
Phase-2 queue (2,029 + 122, unconfirmed). OC's remaining JV3
consequence stands as OC stated it: any rebuild draws only on
this cleared set, excludes every pulled record and 0x081d9e5c from
placement, and re-runs the package legs — the rebuild itself is
the parent's sequencing, after this report.
