# RESULTS-HP — boot-region tranche 6: the carry-chain divergences + the parser family

Track state at start (after HO): 154 functions, 9 C-byte + 103
C-semantic = 112 in C, 42 asm. Scope: HO's 4 candidate/generator
divergence records (item 1) + the parser 0x08006ba8 and the 2
parser-entangled rows (item 2). Everything else stays as HO left
it (enumerated at the end).

## Item 1 — the carry-chain divergences (4 records)

HO's named suspects were the adc/sbc/rrx carry chains and the
new umlal emission. Verdict on the suspects, in order:

**The HM-class defect is NOT in the boot path.** The boot
candidate path uses the same shared generator
(`decomp/cwork/tools/gen_band.py`, SIM backend) and HM's
`sets_flags()` mnemonic-first fix (commit cff5957f) is an
ancestor of HO's checkpoint — HO's candidates were already
generated with the fixed generator. The adc/sbc/rrx renders of
both r0-divergent candidates audit clean by eye against the
original disassembly (flag write/consumption per instruction,
IT-block arms included).

**A real generator defect WAS in the umlal emission (HO's
second suspect — convicted).** In gen_band.py the
umlal/smlal/umaal render built the 64-bit accumulator as
`((uint64_t)rhi << 32) | (uint64_t)rlo` and emitted
`_p = {acc} + {prod}` unparenthesised, so the C parsed as
`(rhi << 32) | (rlo + prod)`: the low word's carry into the
high word is lost (OR instead of ADD). 0x080061d0's body has
three umlal sites (0x0800621a/22/2a). Fixed by parenthesising
the accumulator at the single emission site. This emission is
shared with the main track: any main-track candidate whose
body uses umlal/smlal/umaal was generated with the same defect
— a main-track sweep of such records is owed (flagged to the
parent; the main census ledger is out of this tranche's scope).

**The r0 divergences were a stub-runner defect, not candidate
defects.** `bootregion_probe._run_stubbed` abstracted a callee
only when its address lay OUTSIDE the side's own span. The
compiled candidate for 0x08006424 is 802 bytes, so the callee
0x08006592's address falls INSIDE the candidate's span
[0x08006424, 0x08006746) — at a spot where the compiler happened
to place the candidate's own L08006492 block. The candidate's
`bl` therefore executed its own mid-body block instead of the
call abstraction the original side got, skipping the post-call
statements. Proof: re-linking the identical candidate source at
0x0800d000 with the callee kept absolute (so the call is
abstracted) makes the candidate return the original's exact
r0=0xFE59ABBE on HO's first diverging case (the earlier
"relocation" attempts that seemed to refute this had only moved
6424-linked bytes, PC-relative BL included — void). Fix in the
probe: a declared callee arrived at through a call (call-exit
test on LR) is abstracted before the span test; plain branches
and fall-throughs into the same address still execute in-span;
runs with an in-span callee take the full code hook. The bx-lr
overlay is deliberately not extended to in-span callees (the
bytes there are the side's own code).

Per record:

- **0x080061d0 — PROMOTED C-semantic, standard gate.** With
  both fixes, plus a directed family for its underflow/overflow
  shift arms (double bit-pattern pairs in
  `DIRECTED_CASES[0x080061D0]`, incl. deep-underflow exponent
  windows for the 0x8006304/0x8006334 bands): PASS, 207 cases,
  full block coverage 15/15.
- **0x08006424 — PROMOTED C-semantic, assembled proof (the
  HO 0x080060dc pattern).** The standard identity family still
  diverges on exactly 2 of 104 cases (cases 14 and 82). Both
  are mechanically attributed to one cause: the entry value of
  r5. The original reads r5 immediately after the stubbed call
  (`sub.w r4, r4, r5` at 0x08006444); the stub preserves the
  case's random entry r5, the candidate's entry model fixes
  its callee-saved locals at 0. Traced end-to-end on case 14:
  entry r5=0x38e48e70 → r4=0xC71B7190 after the subtraction →
  the exponent test at 0x08006542 takes the `bhi` restart to
  0x080062ae → r0=0; the candidate (r5=0) takes the rounding
  exit → r0=0x11AA3A17. Re-running each diverging case with
  entry r5 zeroed restores agreement; the full r5-zeroed
  family agrees 104/104; the directed family (103 cases,
  r4–r12 zero by construction) agrees; the steered family
  (224 runs, r5 zeroed) agrees; block coverage 20/20 over the
  union of runs. The dependence is unreachable in real
  execution: the callee 0x08006592 never returns to the call
  site (its exits are enumerated under 0x08006592 below), so
  the post-call block exists only inside the abstraction.
- **0x080063ac — stays asm, re-classed.** Frame-consuming tail
  entry of the 61d0 unit: no prologue of its own; its exits
  are the caller's shared `pop {r4, r5, r6, pc}` sites or the
  shared tail's `bx lr` at 0x080063aa. The task's question —
  residue as reachable state vs candidate gap — is answered:
  it is reachable state the standalone compare cannot model,
  because the entry is not an AAPCS function. Census over the
  full seeded family: r0 agrees on every compared case; the
  compared-state divergences are exactly the r5/r6 residues on
  the bx-lr exit; and in 56 of 104 seeded cases the
  standalone-entered original does not return at all (it pops
  a caller frame that does not exist). Its blocks are covered
  differentially inside the 61d0 unit proof.
- **0x08006592 — stays asm, re-classed.** Same class, tail
  entry of the 6424 unit. Its first instruction clobbers r5
  (`and.w r5, ip, r3, lsr #20`); it never returns to
  0x08006440 — exits: `beq 0x0800641a`, `b 0x0800641a`,
  `b 0x080063c8`, `b 0x0800636c`, `b 0x08006404` (shared tails
  and pop exits only).

## Item 2 — the parser family (3 records)

- **0x080068b0 — PROMOTED C-semantic, standard gate.** The
  64-bit division wrapper (zero-divisor arms return the −1
  pair through the shared exit at 0x08006ba4; the main arm
  builds the remainder slot and calls 0x080068e0, abstracted):
  PASS, 104 cases, full block coverage 5/5. HO's INCONCLUSIVE
  (candidate did not return) does not reproduce with the
  descent capped at the census extent end 0x08006ba8 — HO's
  generation had run the descent into the parser body.
- **0x080068e0 — stays asm: agreement-proven,
  coverage-incomplete.** The 64-bit unsigned division routine
  reads its fifth argument (the remainder pointer) from
  [entry_sp]. Its standalone FAIL was a stack-argument
  entry-model artefact: under the plain seeded stack the
  original reads the harness pattern word at [entry_sp]
  (0x03020100) while the compiled candidate reads the
  corresponding slot of its _frame model — different pattern
  words, so the remainder write landed at different addresses
  and every case failed on memory (r0 agreed on all 104).
  `ENTRY_POKES` (new in bootregion_probe.py) seeds both slots
  with one scratch pointer (0x30000400) on every run of the
  entry — identity, steering, directed; the candidate slot
  address (entry_sp − 0x428) is derived from the recorded
  gcc13 -Os build's prologue (push 0x24 + sub 0x804, arg
  loaded from [sp, #1024]) and the gate fails loudly as a
  memory divergence if a future build moves it. Under that
  model the identity family agrees 104/104 and a directed
  operand cross (100 pairs) agrees. Coverage reached 63/72:
  randomized hit-search campaigns over the original (25,000+
  biased cases — near-multiple dividends, edge divisors,
  mutations of found pairs) found pairs for the
  first-correction arms (0x800693c, 0x8006968, 0x8006aee,
  0x8006af6, 0x8006b88, 0x8006b94, 0x8006b9c) and one second
  correction (0x8006b26) — all landed in
  `DIRECTED_CASES[0x080068E0]` and re-verified differentially
  through the standard gate machinery. The 9 uncovered blocks
  are named in the ledger: the stage-A correction chain
  (0x8006a68/72/78 + its digit−1 exit 0x8006b8c), the stage-B
  and stage-C subtract-2 arms (0x8006aa0, 0x8006afa), an
  alternate-entry tail at 0x8006b62 not reachable from this
  entry, and the
  `udf #0xff` trap arm 0x8006988 (uncoverable by construction:
  any reaching case faults on the original and is skipped).
  No divergence on any compared case under the entry model.
  Open route: an analytic Knuth-D rare-case construction for
  the second corrections, or a caller model for the alternate
  entry. The ENTRY_POKES mechanism and the directed families
  stay in the probe as the recorded route's tooling.
- **0x08006ba8 — stays asm, baseline corrected, remainder
  classed per cluster.** The routine is a boot service
  dispatcher (peripheral init, a registry walk, a byte-stream
  decoder), not a text parser. Corrections to CN's record:
  with the sysram state pages zeroed by entry pokes
  (0x04015000 and 0x04016000 pages, plus the one-time-init
  flag byte at 0x0401664C), **all 104 seeded cases complete
  and agree** — unpoked, only 20 of 104 complete (the rest
  hang in state-dependent polls, e.g. the mailbox poll at
  0x0800737e). Block coverage 91/401 on the seeded families;
  the 0x08006eba peripheral-config block joins under
  b84c→0 steering (92/401); an a40c output-byte sweep (the
  decoder callee's planted output byte, values 0–39, 0x80,
  0xFE, 0xFF) adds only isolated blocks. The remaining ~309
  blocks are behind the dispatch loop's carried state: the
  registry walk at 0x08007362–0x080073a0 scans 0x30-byte
  {key, subkey, fnptr} entries and calls through the planted
  pointer (`blx r6` at 0x08007390); the handler clusters
  ([0x800761c, 35], [0x8007830, 63], [0x8007bcc, 11],
  [0x8007cbc, 10], [0x8007d72, 15], [0x8007eac, 21],
  [0x800801e, 113], plus the session path at [0x8006fd0, 7]
  and [0x80070de, 11]) are reachable only over multiple
  dispatch iterations with session state carried in the
  sysram structs at 0x04015000/0x040160F8. Those input shapes
  are formable in principle — plant registry entries with
  real in-extent handler addresses via pokes, then steer
  successive dispatch rounds — but need a per-entry
  derivation of the registry layout and the session-state
  evolution; that is a tranche of its own and is recorded as
  the parser's open route. CN's named tooling gap also
  stands: abs_writes steering (absolute-address callee fill,
  4 blocks in CN's accounting) is still unbuilt. No
  divergence was observed on any compared case in any
  campaign.

## Tooling changes (all in the boot track's shared tools)

1. `decomp/cwork/tools/gen_band.py` — umlal/smlal/umaal
   accumulator parenthesised (carry loss fixed; see item 1).
   Shared with the main track; main-track sweep owed.
2. `decomp/tools/bootregion_probe.py` —
   a. in-span callee abstraction in `_run_stubbed` (call-exit
      test before the span test; full hook when a callee is
      in-span);
   b. `ENTRY_POKES`: per-entry pokes applied to every run of
      an entry (0x080068E0's stack-argument model);
   c. directed families: `DIRECTED_CASES[0x080061D0]` +
      `[0x08006424]` (double patterns incl. deep-underflow
      windows), `DIRECTED_CASES[0x080068E0]` (operand cross +
      search-found pairs).
   Regression gate: the HN pair (0x08003110, 0x0800a360)
   re-probes PASS; spot re-probes of prior promotions
   (0x08005e64, 0x080048c0, 0x080065f4) PASS; 0x080060dc
   reproduces HO's recorded INCONCLUSIVE 6/12 verbatim (its
   union-coverage promotion stands as recorded). No prior
   verdict flips.

## §gates

- (a) Promotion evidence re-derived from raw runs: 61d0 and
  68b0 PASS strings are the probe's own; 6424's assembled
  proof was re-run case-by-case from the raw case list
  (divergence census + per-case attribution + three agreeing
  families + coverage union, files in decomp/cwork/boot-hp/);
  68e0's search-found pairs were re-verified differentially
  through the standard gate before landing.
- (b) Counts re-derived: track totals below are recomputed
  from the ledger after the merge.
- (c) Staged sources syntax-checked as a set: every promoted
  source is the exact candidate the probe compiled and ran
  (gcc13 -Os), with only the header comment replaced.
- (d) Name-scrub: no personal name anywhere in the tranche's
  files (grep-verified).
- (e) `bootregion_build.py --verify` PASS after integration;
  emulator bootregion tests 3/3.

## Track totals after HP

154 functions: 9 C-byte + 106 C-semantic = 115 in C, 39 asm.
(HP: +3 C-semantic — 0x080061d0, 0x08006424, 0x080068b0;
3 rows re-classed in place — 0x080063ac, 0x08006592,
0x080068e0; 1 row's baseline corrected — 0x08006ba8.)

## Out of scope, as left

The MMIO poll 0x0800bb28 and GPT poll 0x0800c008 models, the
sysram jump-table dispatch 0x080045e0, the 5 data extents,
the 3 magic-gated split pieces (0x0800b16c family), the 2
startup rows, the 4 non-completion rows, the 3 harness-limit
stays, the blocked preset 0x08008a28, and the 2
unpromotable-in-pure-C rows (0x08008a2a, 0x08003048) — all
unchanged. The parser's open route and the abs_writes tooling
gap are recorded under item 2.
