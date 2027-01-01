# ASM-AUDIT-P1K7 — static triple-source audit, OZ Phase 1-J7 Block-4 shard 7 (11 records)

Date: 2027-01-01. Auditor: OZ Phase 1-K7 worker (asm + blob leg). AUDIT ONLY — nothing fixed.

## Population

The 11 records gated in Phase 1-J7 (`decomp/cwork/oz/p1j7/ext-assignment-shard7.json`,
verdicts in RESULTS-OZ-P1J7.md: 8 gate-PASS, 3 gate-FAIL), audited at the
committed state of branch `oz-expansion` @ 19567c50e (the state P1-J7 gated).
The other 29 Block-4 remainders were ungated in P1-J7 and are NOT in this
population. Worktree note: no tracked deletions or modifications were present
at audit start (only untracked scratch, incl. sibling phases' work); nothing
needed restoring and nothing tracked was touched.

## Method

Replicates ASM-AUDIT-P1K.md … ASM-AUDIT-P1K5.md, including the compiled-blob
sibcall leg for both blobs:

- Stock image: `~/workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw`
  (stock S865 V310.1.865.10), flash base of raw 0 = `0x08122000`.
- Disassembly: Capstone 5.0.7 (`decomp-tools` venv), `CS_ARCH_ARM`,
  `CS_MODE_THUMB | CS_MODE_MCLASS`, linear sweep over exactly the census
  span (`census_span_B` from `oz-worklist-measured.csv`). All 11 spans
  swept to exactly their census size. Literal-pool targets resolved
  against the image and the pool word values read out.
- Sources checked against the ASM checklist (never against each other):
  C twin and Rust port as cited per record in the P1-J7 fn_diff artefacts
  (`p1j7/fndiff-*.json` `record.c_src` / `record.rs_src`). 10 records
  have both sources; 0x0828f1a8 has no C twin reachable by fn_diff (§4).
- Checklist per record: (a) every exit — return vs tail branch/call +
  target; (b) TBB/TBH dispatch tables — location, length, data-not-code;
  (c) register-indirect branches/calls + register provenance;
  (d) literal-pool loads + constants carried; (e) direct callee set.
- Blob leg: each C twin and each Rust port compiled through fn_diff's own
  compile path (`compile_candidates`, gcc13@-Os for C) and the compiled
  blob's exit form recorded — specifically whether a blob exits by a tail
  branch to a callee with SP restored early (the compiled-sibcall class,
  invisible at source level). Every candidate from the last-branch
  classifier and from the any-path sweep (`sibscan.py`: any
  `pop {…, lr}` / SP-restore + `b.w` to a stock callee, on any path) was
  hand-verified; local in-blob branches are not sibcalls and were excluded
  by hand (false positives so excluded: the C blobs of 0x08239dc0,
  0x081cc5f4 and 0x082afe70 — each classifier candidate is a branch to an
  in-blob address with no preceding SP-restore).
- Joint-fail leg: for the 2 P1-J7 FAILs with joint_ab > 0, the fn_diff
  corpora a+b were re-run through the P1-J7 relocation setup
  (`joint_detail.py`) to name every joint-fail case with its detail
  string. Both records' P1-J7 tallies reproduced exactly (77 and 39).
- Git leg: `git log` on this branch (`main..HEAD`) and full history for
  the FAIL records' sources, and `decomp/ledger.json` (§5).
- Extraction: `asm-audit-p1k7-scratch/audit_p1k2.py` (sweep + checklist,
  adapted from the P1-K5 script), `blob_p1k2.py` (C + Rust blob compile +
  exit form), `compare2.py` (numeric-normalised callee/pool comparison),
  `sibscan.py` (any-path sibcall sweep), `joint_detail.py`; per-record
  listings `dis_*.txt` / `blob_*.txt` / `rblob_*.txt`, machine checklist
  `checklist.json`, blob exits `blob.json`. Every FINDING below was
  hand-verified against the raw disassembly before being written down.
  Two extraction defects were caught and corrected by hand:
  (1) the sweep's conditional-tail classifier inherited from the K5
  script keyed on `"." in mnemonic`, which also matches `b.w` — the
  error ASM-AUDIT-P1K5.md's extraction note already flagged; in the K7
  copy the classifier treats `b` / `b.w` / `b.n` as unconditional, and
  §7's exit forms are the hand-verified ones. (2) The blob leg's
  last-branch classifier reported "no tail" for the Rust blob of
  0x081ec070 because that blob's sibcall sits mid-blob (the record==0
  path), not at the blob's end; the any-path sweep found it and it was
  hand-verified (§2).

Runner-model fact used throughout (RESULTS-OZ-P1H, proven from the
bytes): the runner abstracts a call exit (BL/BLX) identically for stock
and candidate (modelled return), while a NON-call exit (a tail branch)
is NOT abstracted — the target body executes from the stock image with
SP at the value the branching code left. Two defect shapes follow:
a candidate that DROPS a stock tail call never executes a body stock
executes; a candidate whose compiled form SIBCALLS a call stock makes
by BL executes the real callee with SP restored to the record's entry
value. Both shapes were invisible under the pre-repair runner, which
abstracted tail arrivals.

## Headline result

- Source level: 9 of 10 C twins and 9 of 11 Rust ports CLEAN. Callee
  sets and literal-pool constants match the asm in every record except
  the FINDING records of §2–§4 and the named sweep artefacts of §6
  note 2 (0x08339684's "missing pools" are its TBB table bytes decoded
  as code, not pool loads).
- Two source-level FINDING records: 0x0833e464, against BOTH sources —
  a stock tail exit dropped at the exit (checklist (a), §3) — and
  0x0828f1a8, against the Rust port only (no C twin exists for fn_diff;
  the same tail is dropped by the one C candidate that does exist, §4).
- Blob leg: 1 record carries a hand-verified compiled-sibcall exit that
  is a defect: 0x081ec070, in BOTH blobs, on the record==0 path only
  (§2). Its sources are CLEAN; the sibcall is the whole defect. This
  RECLASSIFIES P1-J7's "C defect (standing-regression shape)" for that
  record: it is the compiled-sibcall class of RESULTS-OZ-P1H /
  ASM-AUDIT-P1K5 §3, not a shared semantic defect in the C twin.
- PASS side in full: all 8 gate-PASS records are CLEAN at source level
  and carry no defect sibcall. The gate-invisible dropped-tail shape
  found on PASS sides in P1-K4 (0x082de898) and P1-K5 (0x0821fd24) does
  NOT recur in shard 7. The one dropped tail on a record whose gate leg
  passes is 0x0828f1a8's (§4) — and that record is gate-FAIL overall on
  the testability leg, so it is not a PASS-side finding.
- Dispatch tables: one. 0x08339684 carries the shard's only TBB
  (22 entries, §6 note 1); no TBH exists in any span. Register-indirect
  transfers: one call site, 0x081ec070's `blx r3` (@0x081ec0a6), CLEAN
  in both sources (§6 note 3). No register-indirect tail transfer
  exists in this shard. The shard's two direct tail transfers are
  0x0833e464 → 0x0833ec54 and 0x0828f1a8 → 0x0828380c, both dropped by
  the candidates (§3, §4).
- All 3 P1-J7 gate FAILs are addressed by the asm leg (§5): 1 is a
  compiled-sibcall defect in both blobs with source-CLEAN twins
  (0x081ec070, §2), 1 is a genuine shared source-level tail-drop
  defect (0x0833e464, §3), and 1 is a testability collapse on a record
  whose Rust port ALSO drops a stock tail exit (0x0828f1a8, §4) — the
  testability class stands, but the record is not defect-free, and the
  disposition recommendation of §4.3 follows from that. No FAIL in
  this shard is a formed-state artefact: both joint-fail records
  reproduce identically at their stock entries (P1-J7 diagnostics,
  confirmed by the joint re-run's tallies).

## §2 — 0x081ec070 — compiled-sibcall defect in BOTH blobs (source level CLEAN)

Span 58 B. Stock exits one way: `pop {r4, r5, r6, pc}` @0x081ec0a4.
There is no tail exit in stock. Structure, hand-verified:
`ext_081ebeb8(a0 & 0xFF, a1, a2, a3)` returns the record pointer in r4;
r2 is reset to a2 and r0 to a0 before the dispatch — if the record is
null, `bl 0x81ebc0c` @0x081ec088 with (a0, a1, a2, a3), then
`cbz r4` returns the callee's result at once; if word[record+0x18] is
nonzero, `blx r3` @0x081ec0a6 calls it with (a0, a1, a2, the handler
word itself); if it is zero, `bl 0x81ebc0c` with (a0, a1, a2, 0).
On the record-nonnull paths the counters then update with the result:
word[record+0x38] += 1, word[record+0x3c] += result, and
word[record+0x34] += 1 when result < a2 (unsigned).

**Source level CLEAN in both sources** — hand-verified in full,
including the indirect call's fourth argument (the handler word
itself), the null-record call's fourth argument (a3, where the
fp==0 call's is the zero word), and all three counter updates with
their offsets (0x34/0x38/0x3c) and the unsigned compare against a2.
Both sources carry both callees and the `blx` dispatch.

Both compiled blobs exit the record==0 path by sibling call, where
stock makes the call by BL and returns its result with no post-call
work:

- C blob: `mov r3, r8` (a3) / `mov r2, r5` / `mov r1, r7` /
  `mov r0, r6`, `pop.w {r4, r5, r6, r7, r8, lr}` @blob 0x081ec0ba,
  `b.w 0x81ebc0c` @blob 0x081ec0be. The record-nonnull paths of the
  same blob use BL + the counter block (the fp==0 call is
  `bl 0x81ebc0c` @blob 0x081ec0ac) — the sibcall is confined to the
  null path.
- Rust blob: same shape — the null path (@blob 0x081ec098 block)
  sets (a0, a1, a2, a3), `pop.w {r8, sb, fp}` /
  `pop.w {r4, r5, r6, r7, lr}` @blob 0x081ec0a0–a4,
  `b.w 0x81ebc0c` @blob 0x081ec0a8; the fp==0 path uses BL
  @blob 0x081ec0ae.

0x81ebc0c is a real body, not a veneer (`push.w {r4, r5, r6, r7, r8,
lr}`; `sub sp, #0x30`; a loop calling 0x830a0c0, body verified from
the bytes @0x081ebc0c–0x081ebc38). Under the runner the candidate's
tail branch executes that body with SP restored to the record's
entry value, where stock's BL is modelled. Gate signature fits
exactly: the joint re-run reproduces P1-J7's 77 joint cases —
64 `nonreturn (did not return)` for both legs (the real body running
from a torn-down frame on formed inputs) and 13 `r0 differs` for
both legs (cases where it does return, with different state);
fn_diff divergent is 0 throughout, because both blobs sibcall the
same call on the same path. The gate's single comparable case and
its named failure are the same shape in miniature: comparable
collapses to 1/30 because nearly every case's candidate side goes
nonreturn, and the one comparable case is P1-J7's named
`arg2=0x0: r0 differs`. Blocks 6/7: the lost block is on the null
path. This is the P1-H compiled-sibcall class, derived here
independently: the defect lives in the compiled forms the standing
recipes produce from CLEAN sources, in both compilers' output.

## §3 — FINDING (a): 0x0833e464 — stock tail exit dropped at the exit (C and Rust)

Span 44 B. Stock exits two ways. When byte[a0+0x46] != 0, a plain
return (`pop {r4, pc}` @0x0833e48e) of the 0x833e424 call's result —
both sources carry this path. When byte[a0+0x46] == 0: `mov r0, r4`
@0x0833e484 (r4 = a0), `pop.w {r4, lr}` @0x0833e486 and exit
`b.w 0x833ec54` @0x0833e48a — a tail call with r0 = a0 and r1/r2/r3
left by the preceding calls. 0x833ec54 is a real follow-on body: it
reads the object header words at a0−0xC / a0−0x10 and makes its own
0x83401c0 log calls (body verified @0x0833ec54–0x0833ec92). The
record's other call is reproduced exactly by both sources: on the
a0 == 0 path, `bl 0x83401c0` with (0x06016561, 0x06016527, 0x71D, a3)
— r0 = the pool word 0x06016527 + 0x3A — followed by
`bl 0x833e424` with (a0, and the render-modelled r1/r2); on the
a0 != 0 path, `bl 0x833e424` with the entry arguments. The single
pool constant (0x06016527) is carried by both sources.

**FINDING — C:** item (a). The twin ends
`(void)*(volatile uint8_t *)(uintptr_t)(a0 + 70u); return v;` — the
byte load is kept as a dead load and the tail call is rendered as a
plain return of the 0x833e424 result. No `ext_0833ec54` exists.
**FINDING — Rust:** item (a), same evidence; the port ends with the
shared `read_byte(a0 + 70)` dead load and returns `v`.
Blob leg: both compiled blobs exit BL + return — the compiled form
faithfully reproduces the source-level drop; no sibcall rides on
this record.
Gate signature fits exactly: all 39 joint cases fail `r0 differs`
for both legs (corpus a: 1 — P1-J7's named `all-zero` case, where
a0 = 0 makes byte[a0+0x46] a byte of zeroed formed memory, i.e.
exactly a tail-path case; corpus b: 38). Stock's return on those
cases is the tail callee's result; the candidates return the
0x833e424 result. Comparable holds at 27/36 at the gate and blocks
at 3/5 — the two lost blocks are the tail-path blocks — because
cases with byte[a0+0x46] != 0 in formed memory pass.

## §4 — 0x0828f1a8 — testability FAIL, and a dropped tail on the Rust port

Span 80 B. Stock's loop-exit is a tail call: when the head word at
[0x14241904+4] reads 0 at the loop head (@0x0828f1ba), stock sets
r1 = 0 (@0x0828f1be), `pop.w {r4, r5, r6, lr}` @0x0828f1c0,
`ldr r0, [pc]` (pool 0x14241904) @0x0828f1c4, `movs r2, #0x10`
@0x0828f1c6 and exits `b.w 0x828380c` @0x0828f1c8 — a tail call with
(r0 = 0x14241904, r1 = 0, r2 = 0x10). 0x828380c is a veneer
(`b.w 0x81fc7d0`, itself a veneer `b.w 0x82665c0`; both verified
from the bytes). Everything else in the record is a loop over the
head word: the opening log call `bl 0x81fc310` (r0 = 0x0830F7D5,
r1 = 0x06035299, r2 = 1, r3 = the head word), the unlink call
`bl 0x8281eba` (r0 = head, r1 = 0, r2/r3 render-modelled as 1 and
the entry head word), and the two report calls `bl 0x828298c`
(r0 = 6, r1 = the unlink result or the re-read head word,
r2 = 0x0832DEE7, r3 = 0x66C on the nonzero-result path / 0x66E on
the zero path, which also clears the head slot).

### §4.1 (i) Source-level verdict on the Rust port — FINDING (a), everything else exact

The port reproduces the opening log call argument for argument,
the loop, both report calls with their codes (0x66C / 0x66E), the
head-slot clear on the zero path, and all four pool constants
(0x14241904, 0x06035299, 0x0830F7D5, 0x0832DEE7). Its one defect:

**FINDING — Rust:** item (a). The loop exit is rendered
`return AVDTP_GLOBAL;` — it returns the tail call's first argument
as if it were the result. No `ext_0828380c` exists in the port;
the veneer chain to 0x82665c0 never runs. The compiled Rust blob
faithfully reproduces the drop (BL + return, no sibcall).
Why the relocated gate still passes (4/4, 0 failures, 6/6): on the
gate's four comparable cases the tail callee's execution leaves no
compared difference — the same gate-invisibility as P1-K4 §2.11 /
P1-K5 §2.8, here on a record whose baseline is only 4 comparable
to begin with. The gate PASS is therefore not evidence about the
exit path.

### §4.2 (ii) Is there really no C twin? — searched, with one named exception

fn_diff's verdict is accurate about its own resolution, and the
stronger claim in its reason string ("or in git history") is
accurate for every C twin of the kind fn_diff consumes:

- Tree: no `app_fn_0828f1a8.c` exists — not in the lz readability
  tree (`decomp/cwork/lz/csrc/`, where the other 10 records' twins
  live) and not under `decomp/src/app/`. The record's ledger
  `c_conversion.source` points at the Rust port itself
  (`src/rust/fn_0828f1a8.rs`, Task NC2-C restatement, 2026-12-29),
  so fn_diff's registry/ledger resolution returns `c_src: null`.
- Git history, every reachable branch: `git log --all --oneline --
  "*app_fn_0828f1a8*" "*fn_0828f1a8.c"` is empty (130 branches
  searched via `--all`); `git log --all -- "*0828f1a8*"` reaches
  only the Rust port, its artefacts and the files below.
- The lz cache: the NY P2BCD lz attempt for this record
  (`decomp/cwork/ny/p2bcd-lz-0828f1a8.json`) is itself an fn_diff
  UNTESTABLE result with the same reason — the lz route already
  looked and found no twin.
- The one exception, named precisely: a gen_band sim
  register-machine C candidate DOES exist in the tree and in
  history — `decomp/cwork/fv/cand/sim/fn_0828f1a8__0828f1a8.c`
  (tracked; integrated by Task MQ, commit 97e2ec9de) — and it is
  the very file the Rust port's header cites as its C source of
  record. It is not wired as the record's `c_src` anywhere. And it
  would not close the leg if it were: at its L0828f1be block the
  render restores the frame registers and ends `return r0;` with
  r0 = 0x14241904 — it drops the same tail call in the same way as
  the port (§4.1). An fn_diff run against it would compare two
  descendants of one render and could return IDENTICAL while both
  are wrong against stock at the exit. It is a sibling, not an
  independent twin.

### §4.3 (iii) Disposition recommendation — the missing leg, named

The missing leg is NOT "a C twin for fn_diff" in the abstract.
It is: **an asm-faithful C-side counterpart that carries
`ext_0828380c` as the loop exit** — which, given §4.1, first
requires the tail fix itself (the port, and its fv source of
record, both drop the exit). Precisely:

- Do NOT place this record on the current evidence. The relocated
  gate PASS cannot carry it (§4.1: its 4 comparable cases do not
  reach a compared difference on the one path this audit convicts);
  the asm leg convicts rather than clears the exit; and the
  standing LZ/OX accounting for this record is
  validated-WITH-RESIDUE — residue is exactly what the dropped
  tail is. Gate + asm leg + LZ evidence together still leave the
  exit path carried by no passing, independent check.
- Route it to the fix round with 0x0833e464 (§3, same class):
  fix the port to perform the tail call (and correct the fv
  render or supersede it with a readability twin that does), then
  fn_diff against that twin (expected IDENTICAL) plus a relocated
  gate re-run closes every leg. This audit does not upgrade the
  record's standing; P1-J7's FAIL/testability verdict stands, now
  with a named source-level cause attached.

## §5 — The 3 P1-J7 gate FAILs: asm-leg explanation

| Record | P1-J7 class | Asm-explained? | Mechanism |
|---|---|---|---|
| 0x081ec070 | C defect | YES — reclassified as compiled-form defect | Source level CLEAN in both (§2): stock has no tail exit; both compiled blobs sibcall the record==0 path's `bl 0x81ebc0c` (C blob @0x081ec0be, Rust blob @0x081ec0a8) where stock BLs and returns the result. The real 0x81ebc0c body executes with entry SP: 77 joint cases = 64 nonreturn + 13 `r0 differs`, both legs, 0 divergent; gate comparable 1/30, named case `arg2=0x0: r0 differs`, blocks 6/7 |
| 0x0833e464 | C defect | YES — confirmed, source-level | Genuine shared defect in BOTH sources (§3): the byte[a0+0x46]==0 exit tail call to 0x833ec54 (r0 = a0) is rendered as a dead byte load + return of the 0x833e424 result. All 39 joint cases fail `r0 differs`, both legs; gate named case `all-zero` is a tail-path case; blocks 3/5 |
| 0x0828f1a8 | testability | YES — class stands, and a defect is named | fn_diff UNTESTABLE at cave and stock entry alike: no fn_diff-reachable C twin exists (§4.2 — ledger source is the port itself; the only C candidate, the fv sim render, is unwired and drops the same tail). The relocated gate exact-hold passes (4/4, 0, 6/6) but its corpora do not convict the port's dropped loop-exit tail call to 0x828380c (§4.1), so the IDENTICAL leg remains unsatisfiable AND the exit path is convicted by the asm leg. Disposition: §4.3 |

## §6 — Notes (CLEAN, flagged as required)

### Note 1. 0x08339684 — full checklist verdict and the in-segment refusal's bearing on its cave placement

Span 266 B, gate-PASS at its relocated cave (45/45, 0 failures,
33/33 blocks, fn_diff IDENTICAL 108). Source level **CLEAN in both
sources**, hand-verified case by case: the entry dispatch is
`cmp r0, #0x15; bhi` to the second dispatch, else
`tbb [pc, r0]` @0x08339688 with its 22-byte table at 0x0833968c.
All 22 table targets (table base 0x0833968c + 2×byte) land exactly
on the 22 case bodies (@0x083396a2 … 0x0833976e), and every case
body — register base (0xA2020000 / 0xA2220000), offset
(0x230/0x234/0x238/0x23C/0x240/0x200/0x204/0x304), shift and mask —
matches the C switch and the Rust match arm for arm (offsets in
decimal in the sources: 560/564/568/572/576/512/516/772). The
second dispatch (index 0x16..0x1E) reads a byte at
`a0 + 0x142094A1 − 0x16` and returns 0 above the range — both
sources carry it verbatim. Exits are `bx lr` throughout (11 in the
sweep); there are no callees, no tails, no register-indirect
transfers. Blob leg: both compiled blobs exit BL + return; both
also carry their OWN `tbb [pc, r0]` for the compiled switch
(C blob @0x0833969c, Rust blob @0x083396a4 in the stock-address
compile).

Refusal-bearing verdict: the standing in-segment placement
refusal (LO/MS-D: contained entry 0x0833979c, TBB dispatch span)
does **NOT** bear on this record's extended-cave placement.
Derived for this record, not assumed:

1. The refusal is a geometry fact about the stock segment: the
   record's compiled footprint (370 B) placed at its stock entry
   runs to entry+370 and overwrites the contained entry
   0x0833979c, which sits at entry+280 — past the 266 B census
   span, inside the placement footprint. MS-D's mechanism adds
   that the span is consumed via RAM copy and its tail is
   reachable by computed dispatch, so truncation does not cure
   it. Every element of that mechanism is about bytes written
   INTO the segment at the stock address. The extended-cave
   placement writes nothing into the segment; no contained entry
   is overwritten; the mechanism has nothing to act on.
2. The record's semantics do not depend on its stock address.
   Its data references are absolute MMIO base constants
   (0xA2020000, 0xA2220000) and the absolute byte-table address
   0x142094A1, carried as constants in both sources and in the
   compiled blobs' own pools — they read the same registers from
   any placement.
3. The TBB specifically: a TBB table is PC-relative — the target
   is (address of the TBB instruction + 4) + 2×byte, i.e. relative
   to wherever the TBB itself sits. Stock's table travels with
   stock's instruction; likewise each compiled blob's own TBB is
   generated for the blob's own switch and is relative to the
   blob's own TBB instruction, so it dispatches correctly from
   the cave exactly as from the stock address. This is not merely
   argued: the relocated gate at cave 0x8378850 passed exact-hold
   (45/45, 33/33 blocks — all 22 switch cases and the second
   dispatch are inside those blocks) with fn_diff IDENTICAL over
   108 comparable cases. The P1-K3 / 0x081cbf6c precedent holds
   here on its own derivation: a geometry refusal does not bear
   on extended placement unless the record's semantics or form
   depend on its stock address, and for this record neither does.

### Note 2. 0x08339684's two compare-leg "missing pools" are sweep artefacts

`compare2.py` reports `miss_pool 0x1d17110b` and `0xfba02300` for
both sources. Neither is a pool load: 0x1d17110b is the first four
TBB table bytes (0x0B, 0x11, 0x17, 0x1D) at 0x0833968c, decoded as
a word by the sweep's `[pc, …]` annotation on the table's first
byte; 0xfba02300 is the word at 0x083397b8 read through a phantom
`ldr` decoded from table bytes at 0x08339698. The record's real
pool words are 0xA2020000 (×16 loads), 0xA2220000 (×4) and
0x142094A1 (×1) — all present in both sources. The linear sweep
necessarily decodes the 22 table bytes as instructions; the
phantom instructions in `dis_08339684.txt` between 0x0833968c and
0x083396a2 are that artefact, hand-corrected in §6 note 1.

### Note 3. Register-indirect call — 0x081ec070 (`blx r3`) — CLEAN both

Stock's `blx r3` @0x081ec0a6 calls the handler word loaded from
[record+0x18] with (a0, a1, a2, the handler word itself in r3).
Both sources render it as an indirect call through the loaded
word with exactly those arguments (§2). This is the shard's only
register-indirect transfer; there is no register-indirect tail
transfer in the shard. CLEAN in both sources.

## §7 — Git leg: the two baseline-regression records, per record

Question: did these records' sources, or their shared helpers /
callees, change on this branch since their ledger baselines were
recorded — and were the baselines measured under the pre-repair
tail-blind runner? Answer for both: **no source change, baselines
under the pre-repair runner**. What differs between the two is
where the defect lives (compiled form vs source), stated per
record below.

- Branch commits (`main..HEAD` on `oz-expansion`, merge-base =
  local main a0f239b24) touching either record's Rust port or
  `decomp/ledger.json`: **none**. The C twins of both records live
  in the untracked `decomp/cwork/lz/csrc/` tree (Task IJ
  readability rewrites of 2026-12-27 per their own headers,
  predating both baselines) and are not tracked on any branch.
- 0x081ec070: Rust port last change = Task IV4 commit 73b866361
  (2026-12-28) — the idiom-v2 rewrite whose own restatement IS
  the ledger baseline (Task IV4, fw-opt route, 30 comparable /
  0 failures / blocks 7/7). The source that produced the baseline
  is byte-identical to the source gated in P1-J7. The defect is
  not in the source at all (§2): it is in the compiled form, and
  a compiled sibcall is invisible under the pre-repair runner,
  which abstracted tail arrivals — so the baseline could hold
  exactly while the compiled blob sibcalled. Formed-state
  artefact: no (P1-J7's stock-entry diagnostic reproduces the
  gate result identically; the joint re-run's nonreturn cases are
  the candidate side executing the real callee, not a stock-side
  forming effect). Baseline staleness by source change: no.
- 0x0833e464: Rust port last change = Task IR7 commit f458c4b56
  (2026-12-28) — the port itself, whose promotion IS the ledger
  baseline (Task IR7, fw-opt route, 36 comparable / 0 failures /
  blocks 5/5). The dropped tail (§3) was present in both sources
  when the baseline was recorded; under the pre-repair runner the
  stock tail exit was abstracted, so the drop could not fail.
  Formed-state artefact: no (stock-entry diagnostic reproduces
  identically). Baseline staleness by source change: no.
- Callees / shared helpers: the gate and fn_diff legs execute the
  STOCK bytes for every callee; a callee's candidate source cannot
  affect these records' verdicts (the P1-K3 §7 argument, unchanged).

Verdict on the class, per record: **compiled-sibcall** for
0x081ec070 (§2); **shared source-level tail-drop defect** for
0x0833e464 (§3); **formed-state artefact for neither**;
**baseline staleness by source change for neither**. What changed
between the baseline runs and P1-J7 is the runner, not the sources.

## §8 — Per-record verdicts

Exit form is the stock exit; callees/pools are distinct counts
checked against both sources (all matched except as noted in
§2–§4 and §6 note 2). Blob exit is the compiled blob's exit form
(fn_diff compile path), C and Rust columns separately; "sibcall"
entries are the hand-verified exits of §2.

| # | Record | Span B | Exit form (stock) | Callees | Pools | C | Rust | Blob exit (C) | Blob exit (Rust) |
|---|--------|-------:|-------------------|--------:|------:|---|------|---------------|---------------|
| 1 | 0x082b2024 | 84 | pop {r3, r4, r5, r6, r7, pc} | 4 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 2 | 0x081ec070 | 58 | pop {r4, r5, r6, pc} | 2 | 0 | CLEAN | CLEAN | sibcall `b.w 0x81ebc0c` (record==0 path) | sibcall `b.w 0x81ebc0c` (record==0 path) |
| 3 | 0x08239dc0 | 70 | pop {r4, r5, r6, pc} | 1 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 4 | 0x0833e464 | 44 | pop {r4, pc}; tail b.w #0x833ec54 | 2 | 1 | FINDING | FINDING | BL + return | BL + return |
| 5 | 0x082864c4 | 54 | pop {r4, pc} | 0 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 6 | 0x0835ea44 | 60 | pop {r4, pc} | 0 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 7 | 0x08339684 | 266 | bx lr (×11 case exits) | 0 | 3 | CLEAN | CLEAN | BL + return (own TBB) | BL + return (own TBB) |
| 8 | 0x081cc5f4 | 100 | pop.w {r3, r4, r5, r6, r7, r8, sb, pc} | 2 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 9 | 0x082e6840 | 54 | pop {r4, pc} | 0 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 10 | 0x082afe70 | 86 | pop {r4, r5, r6, r7, pc} | 0 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 11 | 0x0828f1a8 | 80 | tail b.w #0x828380c | 3 | 4 | — (no twin, §4.2) | FINDING | — (no twin) | BL + return |

Counts: source verdicts — C: 9 CLEAN, 1 FINDING (0x0833e464),
1 no-twin (0x0828f1a8) of 11; Rust: 9 CLEAN, 2 FINDING
(0x0833e464, 0x0828f1a8) of 11. Blob leg: 1 record carries a
hand-verified sibcall exit that is a defect — 0x081ec070 in both
blobs, on the record==0 path only (§2). No other blob in the
shard sibcalls on any path the sweep could verify. One dispatch
table exists in the 11 spans (0x08339684's TBB, 22 entries, §6
note 1); one register-indirect call site exists (0x081ec070's
`blx r3`, CLEAN in both sources, §6 note 3); no register-indirect
tail transfer exists in the shard. Every direct callee set and
every literal-pool constant matched in both sources except as
noted in §3, §4 and §6 note 2. Gate-PASS side (8 records):
all CLEAN at source level, no defect sibcall — no PASS-side
finding in shard 7.

Token-savers: rtk 27 calls, ctx 0 calls
