# RESULTS-NC3B — Programme NC Stage 3, part 2: bug hunt over the AUDIO set

Date: 2026-12-29. Branch `nc3b`, worktree `~/workspace/airreps/nc3b-wt`,
base origin/main 583424877 (Stage 2 integration 862936664 is an
ancestor; verified). Approval: the maintainer's plain go-ahead
2026-12-29 14:03 ("Yes, go ahead and run it") for git, builds and the
test/adjudication chain in the fork's worktrees for Programme NC
Stages 1-3, on top of the standing authorization in ~/AGENTS.md
(2026-12-28). Emulator/static evidence only; nothing flashed, no
packages built. Evidence files: `decomp/cwork/nc3b/` (disassembly
dumps of the stock S865 .10 image via capstone conventions in
`tools/analyze_s865.py`: raw offset 0 == flash 0x08122000, CM4 app
segment raw 0xA8000 == flash 0x081CA000; disassembled with
arm-none-eabi-objdump over extracted stock bytes).

**Fixes landed: 0. Divergence list: EMPTY (see §4). No standing
changes, so no adjudication-nc3b.json payload.**

## §1 Lead 1 — 0x082f85f8 r4 asymmetry: harness/call-model gap. PROVEN

The one joint FAIL of record (NC1B §6) is
`joint@082f860e:ptr(arg0)+0=0x0: r4 differs`: on the steered
arg0 > 0x12 case the original exits preserving the joint seed's entry
r4; the sim-backend candidate exits r4 = 0.

Stock disassembly (nc3b/disasm-082f85f8.txt, candidate header in
`cwork/fp-band1/sim/fn_082f85f8__082f85f8.c` agrees instruction for
instruction):

- Entry: `stmdb sp!, {r4-r11, lr}` (0x082f85f8); `cmp r0, #0x12;
  bhi 0x082f8648`; the bhi target is the epilogue
  `add sp, #0x24; ldmia sp!, {r4-r11, pc}`. On that path the body
  never writes r4 — and never reads it either. Exit r4 == entry r4
  is AAPCS callee-saved preservation, not a data read. PROVEN.
- On every in-range path r4 is written before any read: all 19
  `tbb` cases (arg0 0..0x12) set r4 ∈ {1, 3, 4} (the per-config
  frame count; companion values: frame size [sp+0x18] ∈
  {0x14, 0x54, 0x190, 0x194, 0x1e0, 0x200} and table base r5 ∈
  0xe200..0xe8fc) before reaching the loop at 0x082f8632, whose
  bound check `cmp r6, r4` (0x082f8644) is the first r4 read.
  PROVEN — there is no path on which stock reads an r4 it did not
  set itself, so there is no stock uninitialised-read bug and no
  dead read.
- Caller census: a whole-image BL scan finds **five** call sites,
  not the ledger's heuristic caller_count 1: 0x082f885c, 0x082fadA4,
  0x082fadBE, 0x082fadE4, 0x082faEEE. No pointer reference to
  0x082f85f8 exists anywhere in the app segment (plain or
  thumb+1), so the BL set is the complete caller set within the
  image. PROVEN (image scan; `analyze_s865.py` conventions).
- Every real call site passes arg0 in range: 17 (0x082f885c, movs
  r0,#17), 14, 12 or 13 (ite eq/ne at 0x082fadB8), 12/13 again,
  8 (0x082faEE4). **No real caller ever takes the bhi exit.**
  PROVEN per site (disasm dumps; callsite 0x082f885c dump in
  nc3b/disasm-callsite-082f885c.txt).
- Callers rely on preservation: at 0x082f885c the caller uses its
  own r4 after the call returns (`strb r4, [r3]` at 0x082f887C;
  `mov r2, r4 / mov r1, r4` at 0x082f888C and later) — exactly the
  AAPCS contract the stock prologue/epilogue honours. PROVEN.

Candidate side: the generated candidate's signature is
`fn_082f85f8(a0..a3)`; callee-saved registers are locals
zero-initialised (`uint32_t r4 = 0;`), the entry block stores that
0 into the modelled frame slot (_frame+988), and the bhi exit
restores r4 from that slot — 0, where stock restores the entry
value. The asymmetry is entirely in the candidate/call model: it
has no input channel for entry callee-saved state. PROVEN from the
candidate source cited above.

Verdict: **harness/call-model gap, proven; not a stock bug, not a
dead read.** No source change landed (the candidate is generated;
the fix belongs to the chain: seed entry r4-r11 into the candidate
frame slots, or stop comparing callee-saved exit registers on
paths where the function never writes them). Named successor for
the coordinator; the record stays asm FAIL-restated as in NC1B.

## §2 Lead 2 — 0x082d5550: the ledger source is the wrong record's source. PROVEN

0x082d5550 is a real, distinct, complete function in stock — not a
fragment of 0x082d5528. Disassembly of both extents (stock bytes,
nc3b/disasm-082d5528-082d5550.txt):

| | 0x082d5528 | 0x082d5550 |
|---|---|---|
| prologue | push {r3, lr} | push {r3, lr} |
| log-name literal | 0x08330EBA | 0x08330F1A |
| string at literal | "$$[A2DP] default_bt_a2dp_sink_vendor_frame_size_parser, left empty" | "$$[A2DP] default_bt_a2dp_sink_vendor_audio_payload_parser, left empty" |
| report callee | bl 0x08267dd4, line r2 = 0xA6 | b.w 0x08267dd4 (tail call after pop), line r2 = 0xB6 |
| return | movs r0, #0; pop {r3, pc} | the report callee's return value (tail call; no r0 reset) |
| vtable pointer ref (thumb+1) | 0x08366344 | 0x083660F4 |

Both call the same callees (0x081fd344, 0x08267dd4) and share the
source file LC_ArqCtl.c literal 0x08330EFD and assert literal
0x0832E881 — sibling default (empty) A2DP vendor parsers,
frame_size vs audio_payload, in separate ops-table slots. The
census metadata for the two rows is identical (size 26, same
calls, pointer_target) because the shapes are identical; the
bodies are not.

The ledger source of record for 0x082d5550,
`src/bt/lc/default_bt_a2dp_sink_vendor_frame_size_parser__082d5528_alt.c`,
is byte-for-byte the 0x082d5528 body apart from its header (diff:
header lines only). It models the wrong string (0x08330EBA), the
wrong line (0xA6) and the wrong return (constant 0 instead of the
report callee's result). That fully explains the NC2-C fresh
baseline: **FAIL, 0 comparable / 103 failures** — every formed case
diverges at the first callee's r1 argument alone. 0x082d5528 with
the same-shaped correct source gates clean (103 comparable,
0 failures, 1/1; NC2-C keep). PROVEN.

The _alt header's Task DQ proof ("prologue-scan unit adjudicated
whole at span 66, covering fragment(s) 0x082d5550") does not cover
this record as an entry point: the unit run enters at 0x082d5528
and returns at its `pop {r3, pc}` (0x082d5540); 0x082d5550's entry
is never executed by it. The fragment framing was wrong.

Correct source: derive a standalone candidate from 0x082d5550's own
disassembly — same skeleton as the 5528 source with literal
0x08330F1A, line 0xB6, and the tail-call return propagated — and
gate it as its own record. **Not done here** (per the brief: do not
silently rewrite it). The coordinator's call: this needs a ledger
restatement for 0x082d5550 (source repoint + fresh gate) in a
later tranche; its current C-semantic standing rests on the flawed
DQ unit proof and should be treated as unproven until re-gated.
The Rust port of 0x082d5528 is unaffected (it ports the correct
5528 source and holds its own gate).

## §3 Lead 3 — sweep of the ported audio set

Population swept: the 81 NC2 keeps (29 NC2-A + 27 NC2-B + 25
NC2-C; port-meta under `cwork/nc/`), C source of record + Rust
port for each. (The brief says 85 ported audio records; 81 is the
count the Stage 2 payloads on this base support.)

Method: (a) scripted shape scan over all 81 ports (variable loop
bounds without min/clamp, variable shifts, accumulators, while
loops) — only two while-loop records, both bounded/checked below;
(b) guard-parity comparison per pair: ext-callee sets and branch
counts in C vs Rust; (c) manual read of the largest and the
flagged files (0x082115cc, 0x0828e428, 0x083639ac, 0x08288a30,
0x082111b0).

Findings: **none escalated.** Every keep already carries an
exact-hold gate (comparable equal, 0 failures, blocks equal) and,
except one record below, an LZ IDENTICAL verdict on corpora a+b —
a dropped guard of the 0x0820e544 shape would have to survive both,
and no pair showed a guard present in C and absent in the port on
manual check. The 12 automated flags resolve as: 8 records'
if-count deltas are the gen_band C flag-model (`if` per flag
computation) vs the readability port's structured control flow —
gate-proven identical, cleared; the FV trio's delta is the same
class; 0x0828f1a8's C source lives outside the tree (below).

Suspicions (labelled, no demonstrating case — not findings):

- S1 0x0828f1a8: LZ UNTESTABLE in NC2-C ("no C counterpart in the
  tree or in git history"; its C source of record is the FV
  candidate under `cwork/fv/cand/sim/`). Its port rests on the
  exact-hold gate alone. Suspicion: none specific; evidence is
  thinner than its 80 siblings'.
- S2 0x082111b0: the C source of record declares 15 ext_ symbols;
  the port binds 2 (ext_08211158, ext_08309260). Gate (103
  comparable, 0 failures, 1/1) and LZ IDENTICAL (233) prove the
  port's behaviour; the extra C declarations look like dead
  render artefacts. Suspicion is about C-source hygiene only.
- S3 0x082115cc (hf_event_dispatch): the port's delimiter scan
  (`loop { d = byte(v + cidx) - 0x20; if d > 0x1D break; if mask
  bit clear break; cidx = cidx.wrapping_add(1) }`, cidx: u8) has
  no iteration cap; a 256-byte run of in-class bytes at v wraps
  cidx and rescans forever. The C source has the same shape, so
  this is at most a shared stock quirk — no input shown to occur,
  no case built. Suspicion only.
- S4 Gain/cap shapes: no ported audio record performs gain
  arithmetic exceeding any documented cap that this sweep could
  cite — the set's arithmetic is frame sizes, table offsets and
  log/report calls. Checked by the shape scan; nothing flagged.
  (Not a proof about the still-asm audio records, which are
  outside this sweep's population.)

## §4 Divergence list

**EMPTY.** No demonstrated-bug case against stock behaviour was
found: Lead 1 is a harness gap (stock is AAPCS-correct), Lead 2 is
our own ledger source pointing at the wrong record (fixing it
would match stock, not diverge from it), and the sweep escalated
nothing. No behaviour-changing fix is proposed, and no
behaviour-preserving fix was landed: fixes landed = 0, standings
changed = 0, no adjudication payload.

## §5 Verification

- Base check: 862936664 is an ancestor of branch head 583424877.
- Stock-byte evidence re-derived this run from the unpacked .10
  image (offsets per `tools/analyze_s865.py`); dumps saved under
  `decomp/cwork/nc3b/`.
- Name scrub: the maintainer's name (pattern read from the scrub
  file, never printed) occurs 0 times in this file and the nc3b/
  evidence files — checked before commit.
- Ledger untouched. Nothing pushed.
