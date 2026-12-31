# RESULTS-NX2-C — Independent re-validation of OC Batch C (18 FIXED records)

Continuation of NX2-C (first worker ended without a report; landed
artefacts verified and reused, everything missing re-run here).
Audit/test only — nothing fixed. Worktree
`~/workspace/airreps/oc-p1c-wt`, branch `oc-p1c`, fixes commit
`016c32f38`. 0x082d4b00 (parked BLOCKER) excluded, not gated.

## Method / pin / control

- Daemon: `oc-p1c-wt/decomp/tools/ae2run/target-v2/release/ae2run`,
  md5 re-verified this run: `32ef6f1f67b95a773cbee8759916a6a1`
  (matches the pin; no rebuild needed).
- Sanity control (landed, re-checked): `0x0834615c IDENTICAL
  [a:35]`, C 0 fail / RS 0 fail / joint_fail 0
  (`gate/control.log`, `gate/control-0834615c.json`).
- Gate: `fn_diff_test.py <addr> --corpora a,b` per record,
  `AE2RUN_BIN` = pinned daemon, decomp-tools venv python.
  VALIDATED requires verdict IDENTICAL, divergent 0,
  joint_fail 0 on both corpora.
- Review: fresh Capstone disassembly of stock vs fixed C twin
  vs Rust port for all 18 (`review/twins.txt`, generated this
  run by `review/disasm_twins.py` from `compile_candidates`),
  every exit tail followed (target, argument registers, return
  use vs stock exit-block register state); callees dumped from
  the stock image (`review/callees2.txt`,
  `review/callee-082d31c8.txt`).
- Fuzz: NX F1 driver patched only in `populations()` (+ `nx2c`
  pop label) to the 18 addresses, budget 200/record, run from
  the oc-p1c-wt tree, `AE2RUN_BIN` pinned, `AE2RUN_HOST_OFF=1`.
  Divergences count only after the driver's determinism re-run
  + minimisation.

## Gate results (all 18 re-gated this run)

Every record: verdict **IDENTICAL**, divergent 0, joint_fail 0,
C 0 failures, RS 0 failures. Tallies are **identical to OC's
quoted numbers on all 18 records — no deviations**.

| Record | a: cases/comp/div/jf | b: cases/comp/div/jf | Comparable total |
|---|---|---|---|
| 0x0828d7dc | 103/103/0/0 | 130/129/0/0 | 232 |
| 0x0828f5a4 | 28/28/0/0 | 62/62/0/0 | 90 |
| 0x0829d42c | 45/45/0/0 | 62/62/0/0 | 107 |
| 0x082ac034 | 28/4/0/0 | 62/50/0/0 | 54 |
| 0x082b08f8 | 28/28/0/0 | 62/61/0/0 | 89 |
| 0x082b09b8 | 28/28/0/0 | 62/61/0/0 | 89 |
| 0x082b54c4 | 28/28/0/0 | 62/61/0/0 | 89 |
| 0x082b8f64 | 21/21/0/0 | 62/61/0/0 | 82 |
| 0x082b99c8 | 36/36/0/0 | 74/73/0/0 | 109 |
| 0x082bb9d0 | 37/37/0/0 | 80/80/0/0 | 117 |
| 0x082bd16c | 38/36/0/0 | 68/68/0/0 | 104 |
| 0x082c0948 | 21/21/0/0 | 74/73/0/0 | 94 |
| 0x082cab84 | 29/29/0/0 | 63/62/0/0 | 91 |
| 0x082cacec | 79/79/0/0 | 136/135/0/0 | 214 |
| 0x082d4914 | 22/22/0/0 | 63/62/0/0 | 84 |
| 0x082d4994 | 22/22/0/0 | 63/62/0/0 | 84 |
| 0x082d4e24 | 39/32/0/0 | 62/57/0/0 | 89 |
| 0x082de19c | 38/38/0/0 | 62/61/0/0 | 99 |

Raw: `gate/gate-<addr>.json` / `.log` per record.
Notes: (1) 0x082b09b8's log carries a trailing post-verdict
`rustc failed` diagnostic line; its JSON is complete for both
corpora with the tallies above. (2) 0x082cacec's first run this
session errored corpus b on a rustc failure under box overload
(load ~19, service restart); preserved as
`gate/gate-0x082cacec-run1.json`; the solo re-run reproduced
OC's b tally exactly (136/135/0/0). Environmental, not a record
defect.

## Directed cases — 0x082c0948 (landed, spot-verified)

Driver `directed/directed_082c0948.py` spot-verified: it builds
the 8 cases from the record's own boundary structure, pokes the
two signed-test base bytes (BASE+3, BASE+5), sets the two input
scalar fields (0,56) and (0,58) via `scalar_overrides`, and
pre-sets both output bytes to 0xFF at 0x30001100/0x30001101 so
a clear is observable. Log `directed/directed-082c0948-nx2c.log`:
all 8 cases (t1/t2 × both-neg / both-pos / opp-np / opp-pn)
comparable, C pass, RS pass, joint_fail false — **divergent 0**.
Review confirms the sense from bytes: stock clears iff
base ≥ 0 OR input ≥ 0 (`bpl` to the clear block on base,
`bmi` past it on input); C twin has the identical branch
structure, RS twin the predicated equivalent (`ldrbpl`/
`strbpl` clear, `ldrbmi` input load).

## Line-level review (per record, from `review/twins.txt`)

Tails checked = distinct exit tail branches verified against
stock (target + live argument registers). Callee facts used:
0x082D11A0 overwrites r3 first (`subs r3, r1, #1`) and writes
r2 before any read on every path (`review/callees.txt`), so
submit-call r2/r3 are register-state fidelity only; 0x082ABC2C
reads only r0; 0x082BBA60 reads r0/r1 (r2/r3 derived from r0
data); 0x082BB986 / 0x082BB96C read only r0 (r3 zeroed at
entry, then `b.w 0x82BB900(1, obj)`); 0x0828298C reads r0/r1
(r2 reloaded at entry, r3 overwritten before use);
0x0828F420 reads r0/r1/r2 (r3 zeroed at entry).

- 0x0828d7dc — tail `b.w 0x828298C` after pop, both twins:
  r0=7, r1=a0, r2=0x0832DDF0 (RS immediate; C/stock literal),
  r3=0x5F. C twin's exit block is byte-identical to stock.
  Zero path returns via pop {…,pc}. PASS.
- 0x0828f5a4 — tail `b.w 0x828F420` after the four field
  stores: r0=obj, r1=1, r2=0, r3=entry a3 untouched in both
  twins (neither writes r3). PASS.
- 0x0829d42c — success tail `b.w 0x082D11A0` with (p, 0, 0, 0)
  in both twins (C: r1=r2=r3=0 set after pop; RS: explicit
  zeros); null path returns 0. PASS.
- 0x082ac034 — tail `b.w 0x82BBA60` with r0=block (a1),
  r1=entry a2, r2=6, r3=end in both twins = stock register
  state. PASS (skip identity below).
- Five submit records → 0x082D11A0, verified per record:
  - 0x082b08f8: stock (buf, r1=r5=2, r2=4, r3=0x54). RS exact
    (2, 4, 0x54); C (r1=r6=2, r2=4, r3 = post-memcpy leftover —
    dead in callee). PASS.
  - 0x082b09b8: stock (buf, 2, —, —). C (2, 0x10); RS
    (2, 0x10, r3=h). PASS.
  - 0x082b54c4: stock (buf, 2, r2=last copied halfword,
    r3=dst). C carries hw in r2, dst in r3; RS r2 = last
    loop halfword, r3 = dst. PASS.
  - 0x082b8f64: stock (a2, 2, r2=halfword [a0+188], r3=end).
    C and RS both load [r5,#0xBC] into r2 at the tail,
    r1=2. PASS.
  - 0x082b99c8: stock (record, 2, r2=0xA divisor,
    r3=sdiv quotient). C mirrors (movs r2,#0xA; sdiv r3);
    RS r2=0xA, r3=quotient. PASS.
- 0x082bb9d0 — two tails: path A `b.w 0x82BB986`, path B
  `b.w 0x82BB96C`, both after `bl 0x82D0E64` (clears the
  gating byte) with r0=obj in stock and both twins; targets
  read only r0. Twin r1/r2/r3 differ from stock's post-call
  state in dead registers only. PASS.
- 0x082bd16c — three tails. Success `b.w 0x82ABC2C`:
  r0=buf, r1=0x14242F14 (RS immediate; C literal), r2=6,
  r3=~0x7E in both twins = stock. Alloc-fail
  `b.w 0x81FD344` (0, 0x0605AFCD, 0, r3): stock r3 = the
  masked gate value m (=0x10 on this arm). Gate-fail
  `b.w 0x81FD344` (0, 0x0605AF6D, 0, r3=m): stock r3 = m on
  the bne arm, 0x10 = m on the cbnz arm. **Both twins pass
  m as the 4th argument, not a3** — C sets r3=r5 (m) before
  the branch and on the alloc arm; RS keeps r3=m from its
  entry `and`, 0x10 explicit on the alloc arm. R2 dossier's
  "a3" is wrong; OC's correction confirmed from bytes. PASS.
- 0x082c0948 — no tail call; branch-sense fix verified from
  bytes (see directed section). PASS.
- 0x082cab84 — tail `b.w 0x082D11A0` (buf, 1, e1, e2):
  C r2=r5 (e1); RS r2=r5, r3=r6 (e1, e2). PASS.
- 0x082cacec — 5th stack argument: callee 0x082D31C8 pushes
  32 bytes ({r3,r4,r5,r6,r7,r8,sb,lr}) and reads the 5th
  argument at `ldrb.w r1, [sp, #0x20]` (0x082D323E), storing
  it into the built object at [r4, #0x19]. Stock state-1
  path stores r4=1 at [sp] before the call. Both twins place
  the value in the same call-time slot: C `str r3, [sp]`
  (r3 = state = 1), RS `str r5, [sp]` (r5 = 1). The forwarded
  byte's downstream store is not gate-observable under call
  abstraction (named residue, carried). PASS with residue.
- 0x082d4914 — tail `b.w 0x082D11A0` (a1, 6, 0x17, inner):
  stock r2=0x17 (last write 0x082D4944), r3 = double-pointer
  halfword. C: r2=0x17, r3=same halfword; RS: r1=6,
  r2=0x17, r3=same halfword. PASS.
- 0x082d4994 — tail `b.w 0x082D11A0` (a1, 6, 3, inner):
  stock r2=3 set before the call-abstracted `bl 0x81FD344`,
  so 3 is the tail value in both legs' model; C passes
  r2=3 explicitly, RS r2=3, r3=inner halfword. PASS.
- 0x082d4e24 — **FAIL. See conviction below.**
- 0x082de19c — internal call `bl 0x8308BD0`: stock args
  (byte[blk2+0], byte[blk1+3], byte[blk1+4], byte[hdr+1]).
  C at the call: r1 = [r2,#0x93] = byte[+3], r2 =
  [r2,#0x94] = byte[+4] (r2 base = blk1−0x90); RS: r1 =
  [r2,#0xB] = byte[+3], r2 = [r2,#0xC] = byte[+4]
  (base = blk1−8). The pre-fix +4/+4 mis-track is gone in
  both twins. PASS.

## Special: 0x082ac034 corpus-a skip identity (own run)

`gate/corpus_a_082ac034.py` re-ran corpus (a) per leg this
run (`gate/corpus-a-082ac034-nx2c.log` / `.json`): C
{skip 24, pass 4}, R {skip 24, pass 4}; all 24 skips are
(skip, skip) pairs with **identical status and identical
fault text per leg** — a stock tail-chain property
(0x82BBA60 → 0x82ABC2C → RAM thunks fault under the formed
entry state), candidate-independent. Matches OC's artefact.

## Fuzz

Budget 200/record, pop `nx2c`, driver as described in Method
(`fuzz/results.csv`, logs `fuzz/fuzz.log` + `fuzz/fuzz2.log` +
`fuzz/fuzz3.log` — the run was resumed twice after service
restarts; the driver skips records already in the CSV, so
every record ran exactly once at budget 200). Totals:
3,600 cases, 3,382 comparable, **0 divergences, 0 joint
fails, 0 flaky on every record**. Per record
(cases/comparable/div/joint): 0x0828d7dc 200/198/0/0;
0x0828f5a4 200/200/0/0; 0x0829d42c 200/200/0/0; 0x082ac034
200/59/0/0 (rest both-leg skips — the tail-chain fault
above); the five submit records 200/197–198/0/0; 0x082bb9d0
200/200/0/0; 0x082bd16c 200/200/0/0; 0x082c0948 200/196/0/0;
0x082cab84 200/198/0/0; 0x082cacec 200/198/0/0; 0x082d4914
200/198/0/0; 0x082d4994 200/196/0/0; 0x082d4e24 200/196/0/0;
0x082de19c 200/198/0/0.

Named observation: NX's F1 fuzzing saw joint fails on the
**pre-fix** 0x082c0948; the **fixed** record shows joint_fail
0 in 200 fuzz cases (196 comparable) and 0 in the gate —
the joint-fail signature is gone. For 0x082d4e24 the fuzz
profile (one-at-a-time mutation from a formed base whose a1
is a pointer) never combines a0=4 with a1=0, so fuzz cannot
reach the convicted path — the conviction rests on the
byte-level review, not on fuzz silence.

## Conviction — 0x082d4e24 NOT VALIDATED

Full write-up: `review/finding-082d4e24.md`. Summary: stock
dispatches on a0 via `tbb [pc, r0]`; the table bytes at
0x082D4E2E (`0a 0c 11 02`) were misread — by Capstone linear
sweep and by OC — as executed code (`lsrs r2, r1, #0x10`).
Decoded targets: a0=1 → 0x82D4E42, a0=2 → 0x82D4E46,
a0=3 → 0x82D4E50, a0=4 → 0x82D4E32. The real a0=4 block
(bytes at 0x82D4E32) is `subs r1,#1; cmp r1,#1; movls r1,#4;
movhi r1,#6; mov r0,r1; b.w 0x8309900`: code 4 iff
a1 ∈ {1,2} (code 6 at a1=0), and r2 is never written —
the tail passes entry a2. Both fixed twins instead compute
code 4 iff a1 < 3 (wrong at a1=0) and pass r2 = a1>>16.
Minimized reproduction (static, byte-level): a0=4, a1=0 →
stock tail args (6, 6, a2, a3) vs twins (4, 4, 0, a3) to
0x8309900; and for general a1, tail r2 = a1>>16 (twins) vs
entry a2 (stock). The gate cannot see either: the tail
target is a RAM thunk — directed runs at a0=4 fault the
stock leg (both legs skip; `directed/directed-082d4e24-nx2c.log`)
and gate cases never combine a0=4 with a1=0. The a0=1/2/3
paths are equivalent in both twins. This defect is in the
twins' pre-existing body (the tail-call restoration itself
is present and correct in form); OC's fix claim for this
record does not hold.

## Verdicts

| Record | Verdict |
|---|---|
| 0x0828d7dc | VALIDATED |
| 0x0828f5a4 | VALIDATED |
| 0x0829d42c | VALIDATED |
| 0x082ac034 | VALIDATED (corpus-a skips named, per-leg identical) |
| 0x082b08f8 | VALIDATED |
| 0x082b09b8 | VALIDATED |
| 0x082b54c4 | VALIDATED |
| 0x082b8f64 | VALIDATED |
| 0x082b99c8 | VALIDATED |
| 0x082bb9d0 | VALIDATED |
| 0x082bd16c | VALIDATED |
| 0x082c0948 | VALIDATED |
| 0x082cab84 | VALIDATED |
| 0x082cacec | VALIDATED-WITH-NAMED-RESIDUE (5th stack arg's downstream store not gate-observable under call abstraction; forwarded value verified from disassembly in both twins + callee) |
| 0x082d4914 | VALIDATED |
| 0x082d4994 | VALIDATED |
| 0x082d4e24 | **NOT VALIDATED** (conviction above) |
| 0x082de19c | VALIDATED |

Skipped / not done: 0x082d4b00 excluded per brief (parked
BLOCKER, not gated, not reviewed). No fixes made — audit
only. Fuzz joint-fail observations per record are in
`account-c.csv` / `fuzz/results.csv`.
