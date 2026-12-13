# Task AE2 — C-conversion proof run: results

Date: 2026-12-13. Tool: `decomp/cwork/tools/ae2_probe.py` (the
proof ladder over `decomp/cwork/tools/cprobe.py`). Records:
`decomp/cwork/results-ae2.json` (30-function sample),
`decomp/cwork/results-bulk.json` (139-function bulk tranche).
armclang was not used, per the maintainer's decision; the compiler
set is GCC 13.2.1, GCC 15.2.1, system clang and LLVM Embedded
Toolchain for Arm 19.1.5 (installed under
`~/workspace/airreps/decomp-tools/llvm-et-arm-19.1.5/`; both
release tarballs verified against their published SHA-256 before
extraction: main `34ee877a…`, newlib overlay `f900d878…`).

## Headline numbers

169 functions attempted; every one resolved to a tier:

| tier | sample (30) | bulk (139) | total |
|---|---|---|---|
| C-byte | 11 | 139 | **150** |
| C-semantic | 16 | 0 | **16** |
| asm (with recorded reason) | 3 | 0 | **3** |

Census of the 999 byte-identical-promoted functions after this
run: **150 C-byte + 12 C-semantic = 162 converted (16.2%)**,
3 proven to stay asm for now, 834 not yet attempted. (Four more
C-semantic conversions sit outside the 999 census: the NVDM
checksum, whose ledger tier is semantically-verified-only, and
the three ULTRA stock forms — apple_mode_gate, popup_is_enabled,
volume_swipe_prompts — which were promoted through the
ultra-native VMA path, not the pipeline census.)

## Per-compiler byte-match rates

Functions with at least one byte-identical build, out of the 169
attempted (every recorded pass includes an `-Os` pass; the opt
level was never the deciding factor in this corpus):

| compiler | byte-identical | rate |
|---|---|---|
| GCC 13.2.1 | 149 | 88.2% |
| GCC 15.2.1 | 148 | 87.6% |
| system clang | 141 | 83.4% |
| LLVM-ET 19.1.5 clang | 141 | 83.4% |
| union (any compiler) | 150 | 88.8% |

The attempted set is dominated by simple shapes (the bulk
generator only authors patterns it can translate exactly), so
these rates describe the easy tranche, not the whole census —
see the projection below.

## The LLVM-ET question

FEASIBILITY.md hypothesised that an LLVM-family compiler might
flip the encoding-class failures (right length, wrong encodings)
that GCC produces on this ARM-Compiler-built image. Measured
verdict: **mostly no, with two real exceptions.**

- The sample's encoding-class case, `read_pair` (0x0826B9D4),
  byte-fails under all four compilers at every opt level. It
  converted as C-semantic via the VMA differential runner
  (32/32 cases, stack bytes also identical). LLVM-ET did not
  flip it.
- LLVM-ET was the *sole* byte provider for exactly 1 of 169
  functions (func_08238184, a bulk leaf), and it provided the
  usable semantic-proof build for `volume_swipe_prompts`, where
  GCC's VMA link failed on an unbindable `memset` symbol and
  LLVM-ET's codegen needed no libcall.
- Otherwise the two LLVM builds track each other exactly
  (141 = 141) and sit ~4–5 points below the GCC builds on this
  corpus. No compiler dominates; running the union is what
  maximises C-byte yield, and the gain over GCC 13 alone is
  small (+1 function) precisely because the attempted shapes
  are simple.

## Model revisions made during the run (recorded in ae2_probe.py)

1. The VMA semantic runner no longer gates on frame-private
   stack bytes. They are dead at return under AAPCS, and under
   callee abstraction the only channel they could affect (a
   callee reading stack arguments) is already abstracted away;
   gating on them measured frame layout, not behaviour (8 sample
   functions failed on stack bytes alone). The PASS detail still
   reports whether stack bytes matched. Functions that read back
   callee-filled stack buffers still fail genuinely when the
   divergence reaches gated memory.
2. A zero-filled RAM/scratch case family (every 4th case) was
   added so teardown / empty-structure paths of list- and
   queue-walking functions produce comparable cases:
   `bt_hci_rho_rollback_rx_queue` and
   `bt_hci_connection_destroy` pass on those 8 cases; their
   drain/walk paths under populated structures remain
   unexercised and are not claimed.
3. A Ghidra-types prelude (`tools/ghidra_types.h`, typedefs
   only) is passed via `-include` so reference-view candidates
   compile as-is (they use `uint`, `byte`, `undefined4`, ...).

## The three asm outcomes (sample)

- `word_copy_loop` (0x082A35E4): semantic FAIL — the candidate C
  is genuinely wrong (Task Q established the decompiler view
  hides the real return value). An authorship failure, not a
  compiler failure; stays asm until re-authored from the
  disassembly.
- `leaf_cbz_ldrh_asr_and` (0x08291A60): semantic FAIL under the
  register-exact leaf model — the original clobbers r1 with the
  unmasked shift result, the C candidate preserves it. r1 is
  caller-saved, so a call-site-aware model could accept it; the
  strict model does not, and the candidate was not gamed to
  match. Stays asm with the reason recorded.
- `hf_event_dispatch` (0x082115CC): the ladder returned
  C-semantic and the verdict was **not accepted** (adjudication
  recorded in results-ae2.json). The candidate renders only the
  default path and one case; the TBH case bodies for 27 of 28
  event indices lie outside the function's span, and the seeded
  inputs effectively only reach the default path — a pass
  without coverage is not a proof. Stays asm until the full
  span including case bodies is modelled and exercised.

Two candidate bugs were caught by the ladder and fixed during
the run, both in Task AE candidates: `rhos_retry_check` returned
the wrong value on its gate path (orig 0x03FFFFF1, candidate
returned a helper result; also a wrong timer pointer and log
ids) and `bt_gap_le_get_local_key_by_handle` returned the
logger's result where the original returns the reloaded enable
byte (0). Both now pass as C-semantic. This is the ladder doing
its job: AE's candidates had never had a valid run before.

## Bulk tranche accounting

`tools/gen_bulk.py` considered the 394 promoted leaves ≤ 24 B
not already in the sample: it authored candidates for 139
(patterns: return-constant incl. literal-pool loads, identity,
single field load/store, one ALU op, load→ALU and ALU→store
chains, cbz/cbnz guard around a single op) and skipped 255
(patterns outside its set). All 139 authored candidates proved
C-byte. The generator's selectivity is the filter — 139/139 is
a statement about the authored subset, not about all small
leaves.

## Revised projection for the full 999

AE projected 35–50% C-byte under GCC alone. Measured on the
tranches attempted here, and accounting for their selection
bias, the revised projection with the four-compiler union and
the tiered ladder is:

- **C-byte: 45–60% of the 999.** The small-leaf pool is nearly
  exhausted at ~89% yield; the 32–127 B leaf band (170
  functions) and the simpler non-leaves will yield less.
- **C-semantic: most of the remainder.** The VMA runner proves
  non-leaves whose behaviour is register/RAM-observable under
  callee abstraction; it already carries all 16 sample
  non-trivial conversions.
- **asm residue: ~10–20%** — jump-table dispatchers (until
  their full spans are modelled), register-convention helpers,
  functions whose semantics run through callee-filled buffers
  the seeded model cannot fill faithfully, and wrong-C
  candidates needing re-authorship from disassembly.

Rate per tranche will fall as shapes harden: expect roughly
50–70% C-byte on the 32–127 B leaf band (needs generator
extensions: two-op chains, wider guards), and mostly
C-semantic for non-leaves by size band.

## Files staged

- 16 Group B sample conversions → `decomp/src/unassigned/`
  (13) and `decomp/src/ultra/865/stock/` (3 ULTRA stock forms),
  each with its proof recorded in the file header.
- 11 Group A conversions already live in the tree
  (`src/startup/`, `src/nvdm/`, `src/reference/decompiled/`);
  the ledger now points at them as proven C forms.
- 139 bulk conversions → `decomp/src/unassigned/` (124),
  `decomp/src/bt/lc/` (9), `decomp/src/bt/dm2l/` (6), per
  modules.json attribution, with proof headers.
- `decomp/ledger.json`: a `c_conversion` record (form, source,
  proof, tool, date) on all 169 attempted rows; the asm rows
  carry the failure/adjudication reason. Ledger tier counts are
  unchanged (the asm-form census is untouched).
- `decomp/cwork/sample/sample.json`: Group A source paths
  repointed at the reference-view files (the `build/c-cleanup/`
  copies no longer exist; the cleanup was applied in place) and
  every entry's status updated to its AE2 tier.

## Incident: cwork data loss and recovery

During AE2's first long probe run, a concurrent snapshot sync
deleted the untracked `decomp/cwork/` tree mid-run (sample
candidates, tools, FEASIBILITY.md); there was no git copy.
Recovery: the tools, manifest, FEASIBILITY.md and 3 candidate
files were restored verbatim from the agent's own context; the
remaining 15 Group B candidates were re-authored from
pool-resolved disassembly (noted in each file header). The
re-authored set produced two of the run's genuine catches
(rhos_retry_check's errors were inherited from the original AE
candidate's misreading, confirmed against the disassembly).
Group A's `build/c-cleanup/` copies were lost the same way and
were recovered by repointing at the in-place-cleaned reference
views, which are the same candidates. Anything under
`decomp/cwork/` is still untracked; the parent may want it
committed so a sync cannot repeat this.

---

## Tranche 2 addendum (Task AR, 2026-12-13)

The 32–127 B band (162 targets after AE2's 8 prior records) was run
through the extended generator (`cwork/tools/gen_band.py`, CFG +
SIM/NAT backends) and the full ladder: **107 C-semantic, 0 C-byte,
55 asm**, all adjudicated under the same coverage discipline as AE2
(45 of the 55 are semantic passes refused on basic-block coverage).
Programme totals now: 150 C-byte, 123 C-semantic, 58 asm, 668
unattempted of the 999. Full record: `cwork/RESULTS-TRANCHE2.md`;
machine records in `cwork/results-band2.json` and
`cwork/adjudication-band2.json`.
