# RESULTS-HN — boot-region conversion band (Task HN, 2026-12-27)

## Baseline re-derived (before any conversion)

From the track's own records (`decomp/ledger-bootregion.json`,
`docs/boot-region-dossier.md` §9.2–9.4): **150 functions,
9 C-byte + 44 C-semantic = 53 in C, 97 asm-bytes.**
`bootregion_build.py --verify` at baseline: **PASS** (build
output byte-identical to the corrected re-capture and to the
reconstruction, 0x14000 bytes). Tooling intact; no rot found.
One environment note: capstone/unicorn live in
`~/.local/lib/python3.12/site-packages`, which is not on
`sys.path` in this shell — the probe was run with
`PYTHONPATH` set; no tool files changed for this.

## Band rule

Standalone callable units (no fragments, no extent splits,
no MMIO/poll models) whose recorded blocker is either a
candidate defect with a known fix or a runner capability
added after their last probe — all 15 were last probed in
tranche 1 (Task BY) under the old strict full-register
compare. The band:

- 2 CE-downgraded functions whose refutations name the exact
  candidate defect (0x08003230, 0x0800326e);
- 10 tranche-1 stays whose only divergence was scratch
  register / stack residue (the CE/CN runner gates on
  AAPCS-observable state, so the class is re-probed);
- 2 tranche-1 INCONCLUSIVE (0x080031fc indirect call,
  0x0800a30a table walk) that CN-era steering/directed cases
  can now reach;
- 1 offset-memcpy (0x0800a360) whose true semantics the
  disassembly settles.

Candidates are hand-written literal transcriptions of the
band-file disassembly (`decomp/cwork/boot-hn/`), probed
through the call-stubbing runner (manifest leaf:false) at
the track's own standard: byte tier via the compiler ladder
first, C-semantic on differential agreement + full block
coverage. Directed cases were added to
`bootregion_probe.py` where seeded families cannot reach
the deciding state.

## Tooling fix (in the gate, recorded)

`_tbb_targets` over-read its table: entries are read while
the read position is below the lowest target seen, which for
0x08003230 reads the code after the 8-entry table (the >8
path at 0x3250 sits below the first case target) as table
entries and invents a target at the literal pool (0x3268) —
an unexecutable block in the coverage denominator that made
the function unpassable. The parse is now capped by the
index bound from the nearest preceding compare against the
table's index register (`_tbb_bound`). Regression check:
0x0800495a's CFG is unchanged (17 blocks, complete, matching
its Task CN record).

## Outcomes — 15 of 15 promoted, all C-semantic

| Function | Cases | Coverage | Note |
|---|---|---|---|
| 0x08003110 | 104 | 1/1 | device-block byte setup via 0x04015000 struct |
| 0x080031fc | 27 (+77 skipped) | 1/1 | callback invoke; directed case plants the stubbed target at context +4 |
| 0x08003230 | 104 | 11/11 | **CE refutation discharged**: TBB index is arg−1; cases 7/8 corrected (7→0, 8→+0x18) |
| 0x0800326e | 114 | 13/13 | **CE refutation discharged**: base==0 arm mirrors the original (UDIV-by-zero: single digit if val≤9 incl. the buffer store, nothing if val>9) |
| 0x08003fc4 | 8 (+103 skipped) | 6/6 | table search; directed planted tables (seeded walks rarely complete) |
| 0x08003ff4 | 104 | 10/10 | name lookup over the 0x04005F78 records |
| 0x080084f0 | 104 | 4/4 | fixed 16-byte word copy |
| 0x08008b28 | 55 | 3/3 | byte copy, pre-incremented destination |
| 0x08008b48 | 104 | 8/8 | strncmp |
| 0x0800a30a | 7 directed | 4/4 | table flatten; directed terminating entries |
| 0x0800a360 | 104 | full | offset memcpy into 0xA0070800 — exact-path transcription (see below) |
| 0x0800a4b4 | 104 + directed | 7/7 | cumulative interval search; −1 block covered by planted zero-first tables |
| 0x0800a60c | 109 | 5/5 | identity check on 0xA2050000; directed constant states |
| 0x0800a75c | 112 | 17/17 | clock-gate bit clear on 0xA2020000; directed arg combos |
| 0x0800b634 | 104 | 3/3 | flag set on 0xA0070000 |

No byte-tier passes (0/15 across the ladder — consistent
with the tranche-2/3 finding that this band's shapes do not
byte-match under the available compilers).

0x0800a360 took three candidate forms: plain memcpy
(diverges — the original over-copies), a per-chunk residue
model (diverges), then the measured semantics: word and
halfword paths copy ceil(len/4)*4 bytes for len>0; the byte
path flushes full words from a persistent stack buffer whose
initial content is the entry src pointer and whose tail
bytes carry over between chunks (proven by controlled runs
at len 1/2/3/5/6/9 before transcribing). The final candidate
agrees on all 104 seeded cases.

0x080031fc's census extent (52 B) contains a second routine
from 0x08003214; the candidate covers the entry routine
only and the CFG closure of the extent is the single entry
block, so the proof is entry-anchored — the extent split
question is recorded here rather than decided in this
tranche (the A4FA precedent would split it; nothing in this
proof depends on the second routine's bytes).

## Gates after integration

- `bootregion_build.py --verify`: **PASS** — byte-identical
  to the corrected re-capture and the reconstruction with
  the 15 C-semantic sources in place (.byte bodies remain
  the build input, as for every C-semantic tier entry).
- Emulator bootregion tests: **3/3 pass**.
- No-dependency grep: the capture is named only by
  `bootregion_build.py` (the sanctioned `--verify`
  comparison), `bootregion_parse.py` and
  `bootregion_retire.py` — unchanged from before this task.
- Name scrub: no personal names in any produced file.

## Running total

**9 C-byte + 59 C-semantic of 150; 82 remain asm-bytes.**
The 82: 58 census fragments + 7 entry-flag consumers (move
only as whole parent extents), 4 soft-float shared-body
entries, 2 extent splits with recorded sound specs
(0x080065f4, 0x0800b16c), 2 data-embedded extents
(0x08008d3c, 0x08008e62), 1 entry-stub+table extent
(0x08008c80), 0x08006ba8 (parser, 326/401 blocks),
0x0800bb28 (MMIO poll — needs a volatile/poll-clear model),
0x0800c008 (GPT counter poll, 0 comparable), 0x080045e0
(sysram jump-table dispatch), 0x0800b5e8 (device busy-wait,
no peripheral model), 0x08008a2a (callee-cleanup SP,
inherently unpromotable in pure C), 0x08003048 (indirect
trampoline, not expressible in C).
