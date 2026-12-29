# RESULTS-NC3-5550 — Programme NC Stage 3: repair of record 0x082d5550

Date: 2026-12-29. Branch `nc3d`, worktree
`~/workspace/airreps/nc3d-wt`, base origin/main 43bac2b90.
Approval: the maintainer's plain go-ahead 2026-12-29 20:49
("Yes, go ahead and run it") for execution steps in the fork's
worktrees for Programme NC Stage 3, on top of the standing
authorization in ~/AGENTS.md (2026-12-28) and the earlier NC
go-aheads (2026-12-29 13:25, 14:03). Emulator-only; nothing
flashed, no package built, no placement attempted.

**Outcome: candidate PROMOTES. C restatement + Rust port both
landed. Divergence list: EMPTY** (the repair matches stock; it
diverges from nothing).

## §1 The defect (NC3-B §2, re-verified here)

0x082d5550 is a distinct, complete stock function,
default_bt_a2dp_sink_vendor_audio_payload_parser. Its ledger
source of record was
`src/bt/lc/default_bt_a2dp_sink_vendor_frame_size_parser__082d5528_alt.c`,
byte-identical in body to sibling 0x082d5528's source: wrong
log-name literal, wrong report line, wrong return. Its
C-semantic standing rested on a Task DQ unit proof that never
executed 0x082d5550 as an entry — unproven.

## §2 Derivation (from the record's own disassembly)

Evidence: `decomp/cwork/nc3b/disasm-082d5528-082d5550.txt`
(sha256
9763b7c72cec7e311d9761c8b572880fe9f4cf0499d91e82304c49f9ab63ab1c;
JR-style provenance binding: this hash, the record address and
extent, and the candidate source sha256
b87e26859a4436744a957b19079c939d18772d0f8271db6068c54bfdb7d3c523
are recorded here and in the candidate header / gate selection
`cwork/nc3d/sel.json`).

Disassembly-to-source mapping, each element verified against
the dump this run:

| element | 0x082d5528 (sibling) | 0x082d5550 (this record) | stock evidence |
|---|---|---|---|
| log-name literal | 0x08330EBA | **0x08330F1A** | pool word at 0x082d556c = bytes `0f1a 0833` |
| string | "...frame_size_parser, left empty" | "...audio_payload_parser, left empty" | NC3-B §2 string read |
| report line (r2) | 0xA6 | **0xB6** | `22b6 movs r2, #182` at 0x082d5564 |
| report call | `bl 0x08267dd4`, then r0 = 0 | **tail call**: `ldmia.w sp!, {r3, lr}` then `b.w 0x08267dd4` at 0x082d5566; the callee's return value is returned | no r0 reset after the pop |
| first callee | bl 0x081fd344 (r0=1, r1=log-name, r2=0) | identical | 0x082d5552–0x082d5558 |
| shared literals | LC_ArqCtl.c 0x08330EFD, assert 0x0832E881 | identical | pool words at 0x082d5570 / 0x082d5574 |

Candidate: `src/bt/lc/default_bt_a2dp_sink_vendor_audio_payload_parser__082d5550.c`
— the sibling source's skeleton with exactly the three
differing elements above (literal, line, tail-call return
propagated: the `r0 = ext_08267dd4(...)` result is returned,
the constant-0 reset is absent). Entry symbol carries the
`__082d5550` suffix (the chain's IJ5 descriptive-name
derivation; the name registry's stale entry for this record
named the sibling's symbol, which is also why the wrong
source adjudicated as this record's entry in the first
place). The record is a log-only parser stub: two log/report
callees, no parsing, no gain arithmetic — ANC/PEQ/DSP caps
not touched.

## §3 Gate (daemon adjudication only)

Daemon: built in-worktree via `tools/ae2run/build.sh --v2`
(x86-64-v2 stamp; NOT -march=native, NOT the iv4-wt pinned
binary). Stamp: variant v2, md5
51ad2e046334ba7131a94dbae42a9a86, hostsig ce3fd0536697590d,
required flags [pni, ssse3, sse4_1, sse4_2, popcnt]. All runs
with `AE2RUN_BIN=<worktree>/decomp/tools/ae2run/target-v2/release/ae2run`,
`AE2RUN_HOST_OFF=1`.

Cross-validation before gating (digit-exact):
`fn_diff_test.py 0x0834615c` → `0x0834615c IDENTICAL [a:35]`.

Baseline (honest): the NC2-C fresh run of the WRONG source —
FAIL, 0 comparable / 103 failures. **Reproduced this run** on
the worktree daemon (fw_opt_driver.py, gcc13@-Os):

```
{"address": "0x082d5550", "verdict": "FAIL", "formed_verdict": "FAIL", "byte_identical": false, "comparable": 0, "failures": 103, "fail_detail": "case all-zero: r0 differs", "blocks_total": 1, "blocks_covered": 0, "cand_text_bytes": 76, "orig_bytes": 26}
```

Candidate C gate (same driver, same recipe):

```
{"address": "0x082d5550", "verdict": "C-semantic", "formed_verdict": "C-semantic", "byte_identical": false, "comparable": 103, "failures": 0, "fail_detail": null, "blocks_total": 1, "blocks_covered": 1, "cand_text_bytes": 76, "orig_bytes": 26}
```

Relaxed keep rule against the stated baseline: comparable
103 ≥ 0, failures 0, full block coverage 1/1, tier C-semantic
= the recorded tier. **PROMOTES** (a restatement at the same
C-semantic tier, not a demotion).

## §4 Integration (C step)

Payload `decomp/cwork/adjudication-nc3-5550-c.json` (one row),
applied by `decomp/cwork/nc3d/merge_nc3_5550.py` under the
standing guards (byte-exact round-trip, dissolved-row guard,
record-diff assertion). Printed:

```
old c_conversion: by=Task DQ (C-conversion tranche 5) form=C-semantic source=src/bt/lc/default_bt_a2dp_sink_vendor_frame_size_parser__082d5528_alt.c
record-diff: exactly ['0x082d5550'], c_conversion only
```

Name registry: the LZ tester resolves a record's C source
from `decomp/cleanup/name-registry.json`, whose 0x082d5550
entry still pointed at the _alt source. A full regeneration
was tried and reverted (it drifted 124 unrelated entries —
stale-registry drift outside this tranche). Instead the
registry was hand-updated for this record only, mirroring the
generator's own output shape: entry source/symbol/clean_name
→ the new candidate, the frame_size ambiguous-name entry
removed (the two records no longer share a symbol), and
by_clean_name now indexes frame_size → 0x082d5528 and
audio_payload → 0x082d5550. Registry diff: 16 lines;
`name_registry.entry_for` / `addr_for_clean` re-read and
consistent (the loader's self-consistency checks pass).

## §5 Rust port

`src/rust/default_bt_a2dp_sink_vendor_audio_payload_parser__082d5550.rs`
— idiom standard v2, sibling 0x082d5528 port's shape: each FFI
call in its own unsafe block (2 unsafe blocks), control flow
in safe code, core-only, no new dependencies, no chain-REFUSED
idioms. Difference from the sibling port: the report callee's
result is returned instead of constant 0 (the tail call).

Exact-hold gate (ir_run.py, baseline = the new C candidate):

```
0x082d5550 base C-semantic 103/0 1/1 76B -> rs C-semantic 103/0 1/1 48B (-28) keep
done: 1 keeps of 1 rows; table at decomp/cwork/nc3d/table.json
```

LZ differential tester (fn_diff_test.py, corpora a+b;
c untestable — no harvest file supplied, as throughout NC2):

- Before the C repoint (ledger/registry still on the _alt
  source): `DIVERGENT [a:103 b:130]` — all 233 divergent cases
  are c_status=fail "r0 differs" / r_status=pass: the tester
  convicted the OLD C source, and the Rust leg passed every
  case against stock. Report:
  `cwork/nc3d/lz-082d5550.json`.
- After the C repoint + registry fix:
  `0x082d5550 IDENTICAL [a:103 b:130 c:untestable: no harvest file supplied]`
  — 233 comparable, 0 divergent. Report:
  `cwork/nc3d/lz-082d5550-final.json`.

Final payload `decomp/cwork/adjudication-nc3-5550.json` (one
row) applied with the same merge discipline: record-diff
exactly ['0x082d5550'], c_conversion only; ledger source now
`src/rust/default_bt_a2dp_sink_vendor_audio_payload_parser__082d5550.rs`,
form unchanged (C-semantic restatement). Port-meta:
`cwork/nc3d/port-meta-nc3-5550.json` (understanding full,
unsafe_blocks 2).

## §6 Whole-tree verification

- `make rust` over the integrated tree:
  **"rust: all ports compile"** (exit 0).
- Census files pristine: `git status` shows no census file
  modified; tracked changes are exactly ledger.json (one
  row), cleanup/name-registry.json (scoped, §4), the new C
  source, the new Rust port, the two payloads, this RESULTS
  file and the `cwork/nc3d/` evidence.
- Confinement: `build_segment.py --model 865 --baseline custom`
  → `"confinement_pass": true`, 8,012 diff bytes inside the
  change set, 0 outside; built segment sha256
  3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148
  (the standing figures, unchanged — this record is not in
  the placed set).
- Headline unchanged (restatement): 7,338 in C of 11,228;
  port pool 561 → 562.
- Name scrub: the maintainer's name (pattern read from the
  scrub file, never printed) occurs 0 times in this file, the
  payloads, the new sources and the ledger diff — checked
  before commit.

## §7 Residue / notes

- 0x082d5550 is NOT a placed record (not among the 150 placed
  in .CUSTOM v5), so this source change does not affect the
  committed package or its CI witness (the NJ lesson does not
  apply; no republish decision triggered).
- The old _alt source file stays in the tree: it remains
  0x082d5528's unit-proof artefact of record for Task DQ's
  history; nothing points at it for 0x082d5550 any more
  (ledger + registry both repointed).
- Corpus (c) remains untestable for this record (no harvest
  file), the same named gap as every NC2 keep.
