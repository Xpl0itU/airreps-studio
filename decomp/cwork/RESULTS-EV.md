# RESULTS-EV — S865 coverage-partial continuation (Task EV, 2026-12-18)

Queue: (1) the cheap closures Task ES named — the marginal CQ
dumps and the 0x082e10a4 hand case; (2) the next slice of the
downgraded class by TRUE uncovered count, CQ corpora wired in
plus hand-steering; (3) the 57 unattempted — NOT reached (the
coverage slice consumed the run; stated plainly, not padded).

All figures are full-chain `verify_ej.py` runs from this
tranche (std + generic 148+96 + bespoke), zero failures
everywhere except where a section below says otherwise.
Payload: `adjudication-ev.json` (34 entries). The ledger is
untouched; the parent merges.

## 0. Headline

- **2 promotions to C-semantic:** 0x082e10a4 (15/15) and
  0x082e14f8 (35/35), both by hand-built corpora. On merge:
  **S865 = 753 in C / 189 asm / 57 unattempted** of 999.
- **Class best-known uncovered sum: 3,622 → 3,590 (−32).**
  Movement: 0x082e10a4 −3, 0x082e14f8 −3, 0x082c648c −3,
  0x0826d180 −7, 0x081dffe0 −6, 0x081dfb1c −6, 0x0826c95c −4.
- Queue 1a: 11 of the ~12 predicted marginal CQ blocks
  materialised; all six gains land exactly on their band-era
  CQ figures. The seventh record (0x082aaf50) reproduces its
  baseline only — the +1 block is the callee-treatment
  shortfall class (cf. RESULTS-EQ §2, 0x0820cdbc).
- Queue 2: 20 of 21 CQ dumps obtained and wired; five records
  BEAT their band-era CQ figures under the current chain
  (+3/+7/+6/+6/+4), eight land exactly on them, six fall
  short by the callee-treatment class (−1…−12). No candidate
  defect was convicted anywhere in EV.

## 1. Incidents and convictions

1. **Runtime restart mid-batch.** The first CQ dump batch
   was interrupted by a runtime restart after 15 of 21
   dumps; the 15 on disk verified as valid JSON, the missing
   6 were re-run. Checkpoint-per-record discipline: zero
   work lost.
2. **0x082ec3b8 — no CQ dump obtainable.** Work-tree
   `cp_recovery` dies in candidate build: the band-era
   candidate branches into orphan section `.text.sh_asr`
   at 0x082ec89c (DZ tripwire). A band-era candidate SOURCE
   defect, not a candidate divergence. The record was
   adjudicated on the standard chain (std PASS, 14/19); its
   marginal CQ block (+1) stays unrecovered — named ceiling.
3. **0x082f59d4 — std-phase aborts under box load.** Two
   attempts alongside the sibling tranche aborted (candidate
   UC_ERR_MAP fault after 28 completions; one segfault).
   The adjudicating run on a quiet box: std PASS, 60/70,
   all phases zero failures. Environmental; no candidate
   defect indicated. (EQ's sweep likewise had std PASS.)
4. **0x08270ac8 — frame relativization (Task DY class).**
   CQ case 3 returned an sp-derived pointer in r0 (orig
   0x20007fc0 vs cand 0x20007b98, the constant 0x428 frame
   delta). Declared in `vdz.RELATIVIZE`; bespoke then 3/3
   zero failures, 35/90 = the CQ figure exactly. A compare
   model, not a defect.
5. **0x082016fc hand attempt.** An all-nonzero
   ext_0820c214 return sequence (the band-era gating names
   that callee at six sites) compared clean but reached
   none of the 3 residual blocks: the gates are a
   multi-callee choreography (ext_08221b84 / ext_0821e998 /
   ext_08309260 values feed the branches and the loop
   bound). Case removed; ceiling named in the payload.

## 2. Queue 1 — ES's named cheap closures

| record | before | after | note |
|---|---|---|---|
| 0x082446ee | 10/107 | 12/107 | exactly CQ (2 specs) |
| 0x08263ec4 | 12/64 | 15/64 | exactly CQ (2 specs) |
| 0x0829f684 | 11/61 | 13/61 | exactly CQ (3 specs) |
| 0x08273e94 | 11/93 | 13/93 | exactly CQ (1 spec) |
| 0x08215a38 | 14/64 | 15/64 | exactly CQ (1 spec) |
| 0x0824e6bc | 14/58 | 15/58 | exactly CQ (1 spec) |
| 0x082aaf50 | 11/53 | 11/53 | +1 block does not materialise (§0) |
| 0x082e10a4 | 12/15 | **15/15 PROMOTED** | hand corpus, §3 |

All 7 CQ dumps carry stack-window pokes → all 7 records
join FP_RECORDS (Task ES §1.3 class), dumps in
`cwork/cq-cases/`.

0x082e10a4 hand corpus (verify_ej HAND): ext_08309720
return sequences [0,1] / [1,0]; prefix callees modelled to
scratch objects; entry gate byte [r4+0x2c8] (0x04026ef8)
poked 0 — nonzero in seeded sysram, exits at 0x082e14b6
before any residual block; case A additionally pokes the
struct halfword [0x04026fc4]=0x40 for the stride-0x134
sign arm. Full chain: std PASS, 148+96 generic, bespoke
2/2, zero failures. Source staged at
`src/unassigned/func_082e10a4__082e10a4.c`.

## 3. Queue 2 — next slice by true uncovered count

26 records registered (EV_RECORDS); 20 CQ dumps wired
(all FP-declared), 1 dump impossible (§1.2), 5 records had
no band-era data and took fresh baselines only.

| record | fresh (EV chain) | band-era CQ | bespoke | disposition |
|---|---|---|---|---|
| 0x082e14f8 | **35/35** | — | 1 hand | **PROMOTED** (below) |
| 0x082016fc | 82/85 | 83/85 | 31/31 | shortfall −1; §1.5 ceiling |
| 0x0821da10 | 47/52 | 51/52 | 10/10 | shortfall −4 |
| 0x081e1200 | 23/29 | 26/29 | 2/2 | shortfall −3 |
| 0x082eea78 | 37/41 | — | 0 | fresh baseline reproduced |
| 0x082ec3b8 | 14/19 | — | 0 | §1.2 ceiling |
| 0x0829c030 | 35/40 | 35/40 | 2/2 | exact |
| 0x08230d84 | 75/81 | 75/81 | 28/28 | exact |
| 0x082327bc | 125/145 | 137/145 | 38/38 | shortfall −12 (largest) |
| 0x082b613c | 78/87 | — | 0 | fresh baseline reproduced |
| 0x082f59d4 | 60/70 | 60/70 | 1/1 | exact; §1.3 |
| 0x082f5fc4 | 17/31 | — | 0 | fresh baseline (no CQ ever) |
| 0x08364ea8 | 18/32 | — | 0 | fresh baseline |
| 0x082c648c | 55/66 | 52/66 | 8/8 | **beats CQ +3** |
| 0x082f6574 | 58/77 | 58/77 | 1/1 | exact |
| 0x0827b32c | 39/61 | 41/63 | 10/10 | totals differ (61 vs 63); uncovered 22 both |
| 0x082f1c7c | 30/49 | 30/49 | 3/3 | exact |
| 0x0829109c | 22/49 | 22/49 | 4/4 | exact |
| 0x0826d180 | 71/95 | 64/95 | 10/10 | **beats CQ +7** |
| 0x08200390 | 39/74 | 41/74 | 1/1 | shortfall −2 |
| 0x08231a50 | 44/88 | 44/88 | 5/5 | exact |
| 0x081dffe0 | 48/91 | 42/91 | 6/6 | **beats CQ +6** |
| 0x081dfb1c | 46/91 | 40/91 | 6/6 | **beats CQ +6** |
| 0x08270ac8 | 35/90 | 35/90 | 3/3 | exact; §1.4 relativization |
| 0x0826c95c | 62/121 | 58/121 | 5/5 | **beats CQ +4** |
| 0x0824ff04 | 26/124 | 29/124 | 5/5 | shortfall −3 (corrected extent) |

0x082e14f8 promotion: the 3 residual blocks fell to one
hand case (verify_ej HAND): ext_083099b0 modelled to a
live object ([ret+0xc]/[ret+0x10] struct pointers); entry
object header offset 0x40 with [r4+1]=0, [r4+5]=1,
[r4+8]=1, [r4+0xa]=3 — the 3 passes both the cmp #3 arm
at 0x082e15a0 and the subs #2 window at 0x082e1694, and
[r4+8]&7==1 opens the 0x082e16b0 arm. Full chain std
PASS, bespoke 1/1, zero failures. Source staged at
`src/unassigned/func_082e14f8__082e14f8.c`.

Shortfalls vs band-era CQ figures do NOT raise best-known
(the band figures stand, achieved under band-era callee
treatment); both columns are reported, as in EQ/ES. The
shortfall class remains the open harness question of the
programme — the current chain's callee treatment loses a
few deep blocks the band-era runner reached, and gains
others the band runner missed (§3 beats). Net across the
21 CQ-wired records the current chain is ahead.

## 4. Class arithmetic and updated ordering

Best-known uncovered sum for the coverage-partial class:
**3,622 (ES) → 3,590 (EV)**, −32, itemised in §0. The two
promotions leave the class.

EV-touched records by best-known uncovered, ascending
(the untouched remainder keeps the RESULTS-ES §3 order):
0 (0x082e10a4, 0x082e14f8 — promoted out), 1 (0x0821da10),
2 (0x082016fc), 3 (0x081e1200), 4 (0x082eea78), 5
(0x082ec3b8, 0x0829c030), 6 (0x08230d84), 8 (0x082327bc),
9 (0x082b613c), 10 (0x082f59d4), 11 (0x082c648c), 14
(0x082f5fc4, 0x08364ea8), 19 (0x082f1c7c, 0x082f6574), 22
(0x0827b32c), 24 (0x0826d180), 27 (0x0829109c), 33
(0x08200390), 42 (0x082aaf50), 43 (0x0824e6bc, 0x081dffe0),
44 (0x08231a50), 45 (0x081dfb1c), 48 (0x0829f684), 49
(0x08263ec4, 0x08215a38), 55 (0x08270ac8), 59 (0x0826c95c),
80 (0x08273e94), 95 (0x082446ee, 0x0824ff04).

Cheapest next closures for a following tranche, by
best-known uncovered: 0x0821da10 (1 — but its current-chain
figure is 5; closing it means beating the callee-treatment
shortfall, not new steering), 0x082016fc (2; §1.5
choreography), 0x081e1200 (3), 0x082eea78 (4;
seeded-memory gates, unknown provenance), 0x082ec3b8 (5;
blocked on the §1.2 candidate-source defect — fixing the
band-era candidate's orphan-section branch is the unlock),
0x0829c030 (5), 0x08230d84 (6).

## 5. Not done

- Queue 3 (57 unattempted): not reached.
- Residual hand-steering beyond §1.5 and the two promoted
  records: not attempted for the rest of the slice; the
  CQ-wired figures above are the tranche's evidence.
- No ledger changes, no new runner: `verify_ej.py` gained
  only the EV builder registrations, 27 FP declarations,
  one RELATIVIZE declaration and two HAND corpora (one
  since removed, §1.5) — reuse in place, per the brief.
