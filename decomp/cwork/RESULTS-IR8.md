# RESULTS — Task IR8 (Rust port batch 8)

## Headline

- **60 attempts, 60 keeps, 0 discards, 0 refusals.** Every port
  holds its C-semantic standing exactly under the fw-opt chain
  (variant verdict == standing, comparable counts equal,
  0 failures, blocks covered >= baseline, blocks total equal),
  verified per chunk from the merged tables on disk.
- **Cumulative: 448 of the 485 IJ–IJ4 C-semantic readability
  keeps are now ported to Rust (92.4%)** — 388 at IR7 close +
  60 IR8 keeps. The tree carries 448 port files under
  `decomp/src/rust/` (plus `shared/mod.rs`).
- Batch .text: C candidates 7,908 B -> Rust candidates
  8,182 B, delta **+274 B (+3.5%)** over the 60 records
  (figures re-derived from the twelve merged gate tables).
- Deliverables: 60 ports in `decomp/src/rust/`,
  `decomp/cwork/adjudication-ir8.json` (60 PROMOTE rows),
  gate artefacts in `decomp/cwork/ir8/` (draw, selections,
  part/merged tables, port-meta files, payload builder).
  The ledger was not touched.

## Pool and draw

IR7's closing census left 92 unattempted pool records. The
draw (`decomp/cwork/ir8/draw8.json`) is those 92 in IR7's
order: the 31 undrawn draw rows first (draw order), then the
61 undrawn pool rows (pool order). IR8 attempted positions
1–60 in that order, in twelve checkpoint chunks of 5
(b1a–b4c), each committed and pushed before the next chunk
was gated.

Standing exclusions, unchanged:

- **0x08209d9c** — re-checked once as briefed: its callee
  `build_and_send_record_3` still has no entry in
  `decomp/cleanup/name-registry.json` (grep count 0 on
  origin/main and in the gating checkout), so the exclusion
  stands and the record did not enter the draw
  (`decomp/cwork/ir8/baseline-exclusions.json`).
- **0x082f7ec0** — baseline coverage-partial on the shipped
  C itself; not attempted.
- **0x08223954** — IR7's discard (stack-geometry limit);
  not re-attempted, per the brief.

## Per-chunk results (C .text -> Rust .text, bytes)

| chunk | keeps | C | Rust | delta |
|---|---|---|---|---|
| b1a | 5 | 384 | 416 | +32 |
| b1b | 5 | 654 | 668 | +14 |
| b1c | 5 | 820 | 862 | +42 |
| b2a | 5 | 764 | 796 | +32 |
| b2b | 5 | 518 | 548 | +30 |
| b2c | 5 | 920 | 922 | +2 |
| b3a | 5 | 622 | 626 | +4 |
| b3b | 5 | 1,006 | 1,048 | +42 |
| b3c | 5 | 348 | 386 | +38 |
| b4a | 5 | 508 | 544 | +36 |
| b4b | 5 | 688 | 682 | −6 |
| b4c | 5 | 676 | 684 | +8 |
| **total** | **60** | **7,908** | **8,182** | **+274** |

Per record (address, symbol, C -> Rust):

- b1a: 0x0821a27a table_search_three_word_keys__0821a27a
  44 -> 52; 0x08257594 fn_08257594 84 -> 88; 0x0825319c
  update_cached_byte_and_key__0825319c 88 -> 102; 0x081ceac8
  table_bit_mask_apply 64 -> 74; 0x082d4994 fn_082d4994
  104 -> 100.
- b1b: 0x082a56b0 fn_082a56b0 72 -> 76; 0x082156e4
  fn_082156e4 292 -> 274; 0x082bd16c fn_082bd16c 100 -> 120;
  0x082124a4 find_record_by_mask__082124a4 56 -> 56;
  0x0823c6e2 fn_0823c6e2 134 -> 142.
- b1c: 0x08210f54 fn_08210f54 164 -> 170; 0x08265d38
  fn_08265d38 168 -> 190; 0x082abf16 fn_082abf16 60 -> 66;
  0x0836341c fn_0836341c 384 -> 394; 0x082deafc fn_082deafc
  44 -> 42.
- b2a: 0x082596a4 fn_082596a4 116 -> 94; 0x0820e358
  fn_0820e358 112 -> 134; 0x081f7074
  alloc_first_free_slot__081f7074 64 -> 58; 0x082925a4
  fn_082925a4 412 -> 450; 0x0821e0c0
  broadcast_byte_six_strided_fields__0821e0c0 60 -> 60.
- b2b: 0x081f41bc record_type_accept_check__081f41bc
  56 -> 58; 0x081e4da8 fn_081e4da8 60 -> 70; 0x081f05d4
  get_buffer_write_three_byte_header__081f05d4 78 -> 86;
  0x081f0b4c fn_081f0b4c 288 -> 298; 0x082abea4
  get_buffer_write_header__082abea4 36 -> 36.
- b2c: 0x0825f67c fn_0825f67c 176 -> 192; 0x08270490
  fn_08270490 84 -> 68; 0x0827abbc fn_0827abbc 108 -> 118;
  0x081dd528 fn_081dd528 384 -> 368; 0x0820c6c8 fn_0820c6c8
  168 -> 176.
- b3a: 0x081df6e0 range_check_or_report__081df6e0 40 -> 50;
  0x081d11ec fn_081d11ec 94 -> 114; 0x081d7508
  bitmask_gated_byte_stores 60 -> 46; 0x081dc1c0 fn_081dc1c0
  132 -> 124; 0x081dd85c fn_081dd85c 296 -> 292.
- b3b: 0x081dec34 fn_081dec34 88 -> 88; 0x081e31bc
  advance_wrapping_cursor 30 -> 32; 0x081e5678 fn_081e5678
  416 -> 416; 0x082030dc fn_082030dc 220 -> 250; 0x08204fc4
  fn_08204fc4 252 -> 262.
- b3c: 0x082091d8 fn_082091d8 60 -> 72; 0x0820fc80
  fn_0820fc80 76 -> 84; 0x082114b8
  table_lookup_by_key__082114b8 96 -> 94; 0x0821283c
  fn_0821283c 52 -> 58; 0x08212e28 fn_08212e28 64 -> 78.
- b4a: 0x08217338 scan_range_first_match__08217338 72 -> 74;
  0x08218f68 fn_08218f68 128 -> 152; 0x0821ab20 fn_0821ab20
  132 -> 126; 0x0821c3a8 fn_0821c3a8 104 -> 104; 0x08222f38
  fn_08222f38 72 -> 88.
- b4b: 0x082263f0 ensure_global_initialised__082263f0
  64 -> 80; 0x08226c14 build_descriptor_submit__08226c14
  100 -> 120; 0x08233944 fn_08233944 144 -> 160; 0x0823cb08
  fn_0823cb08 248 -> 182; 0x0823ff24 fn_0823ff24 132 -> 140.
- b4c: 0x08240b68 fn_08240b68 84 -> 84; 0x08240c60
  fn_08240c60 156 -> 168; 0x08245b18 fn_08245b18 160 -> 158;
  0x08246fb4 fn_08246fb4 104 -> 100; 0x08251c2c fn_08251c2c
  172 -> 174.

## Quality accounting

- Understanding (from the port headers, counted in the
  port-meta files): **15 full / 45 partial** of 60. Full =
  descriptive symbol (registry name or clean descriptive
  name) with the mechanism established; partial = mechanics
  traced, meaning not established, `fn_` name kept.
- Unsafe: **256 `unsafe {` blocks** across the 60 ports
  (mechanical count, recorded per record in the port-meta
  files). Every block is one FFI call, one shared-helper
  call site pattern, or one scoped compound raw operation
  (frame zeroing loop, plain argument stores); all memory
  access goes through the shared JD helpers or the scoped
  frame blocks. Two ports have zero unsafe blocks of their
  own (bitmask_gated_byte_stores, advance_wrapping_cursor —
  all access inside the shared helpers).
- Idiom standard v2 held throughout: no chain-REFUSED
  idiom anywhere (no `copy_from_slice`, slice `fill`,
  `sort_unstable`, dynamic slice indexing, `unwrap`,
  read zero-init array literals, `get_unchecked`).

## Shared module (JD discipline)

New shared homes taken during IR8, all in
`decomp/src/rust/shared/mod.rs`, bodies copied from the
existing private precedents where they existed:

- `read_frame_word` (first user fn_082596a4's chunk-mate
  fn_0820e358 family; b1b) and `read_frame_byte` (b1c) —
  the frame-offset volatile reads IR7 flagged as JD2
  candidates.
- `arm_lsl` / `arm_asr` (bodies copied exactly from
  fn_082edcaa's private copies) and `arm_lsr` (new, same
  shape), first shared user fn_081d11ec (b3a).
- `read_sbyte` (i32 form, from fn_08358b58) and
  `read_sbyte_wide` (u32 form, from fn_0822f010), first
  shared users fn_08212e28 (b3c) and fn_08222f38 (b4a).
- `read_frame_halfword`, first user fn_0821ab20 (b4a).
- `write_frame_byte_wide`, first users
  build_descriptor_submit__08226c14 (b4b) and fn_08240b68
  (b4c).

The helper additions landed with the b1b, b1c and b2c
checkpoint commits (the whole shared file state at each
commit; first gated uses are as listed above). JD2 notes:
fn_082edcaa still keeps its private arm_lsl/arm_asr,
fn_082433ca its private read_frame_byte, and
fn_0822f010 / fn_08358b58 their private read_sbyte forms —
migrating those four files to the shared homes is re-gate
work for JD2, not done here.

## Gates

- **Exact holds**: 60/60, per-chunk merged tables verified
  on disk in a fresh read before each checkpoint commit
  (verdict, comparable, failures, blocks covered/total all
  checked programmatically, not from console output).
- **Per-object symbol audit**: all 60 ports compiled with
  the chain's rustc flags and inspected with llvm-nm:
  exactly one defined global per object (the entry symbol),
  undefined surface = `ext_<addr>` bindings only, **zero
  refused-class symbols** (no `__aeabi_memcpy/memset/
  memclr`, no panic symbols, no `unwrap_failed`, no sort
  machinery, no unwind symbols). Six objects carry one
  local .bss symbol each — the mangled `FRAME` static of
  the static-frame ports, matching the C's function-local
  statics.
- **`make rust`**: clean over the whole port tree (448 port
  files), `RUSTC=$HOME/.cargo/bin/rustc make -C decomp
  rust` -> "rust: all ports compile", exit 0.
- **Name scrub**: 0 matches for the scrub pattern across
  `decomp/src/rust/`, `decomp/cwork/ir8/` and
  `decomp/cwork/adjudication-ir8.json`.
- **Confinement**: `build_segment.py --model 865
  --baseline custom` in the delivery worktree:
  `"confinement_pass": true`, 8,012 diff bytes, all inside
  the declared change set, 0 diff ranges outside it.
- **Payload**: `adjudication-ir8.json` built by
  `decomp/cwork/ir8/make_payload.py` from the twelve
  merged tables with its assertions live (duplicate keeps
  are an error; none occurred): 60 rows.

## Environment incidents (recorded, none affected a verdict)

- The b1a push was interrupted by a service restart
  mid-command; state was verified on disk, the chunk
  rebased and pushed — the IR7 §5 lesson held.
- fn_081dd528's first write was truncated with placeholder
  stub functions by a tooling fault; it was rewritten in
  full immediately, and only the complete, compile-checked
  version was ever synced or gated (its keep above is on
  the full port).
- The b3b gate run was interrupted by a runtime restart
  with no part table landed; the re-run started clean and
  completed 5/5.
- The b3c push was interrupted by a service restart;
  verification showed NOT landed, and it was re-pushed.
  The b4b push was rejected once as non-fast-forward
  (main had moved); rebased and re-pushed.
- Five gate runs (b2a, b2c, b3a, b3c, b4b) reported an
  OOM-killed wrapper after the merged table was already
  written; every merged table was verified on disk in a
  fresh read before use. b4a's first pair took ~28 minutes
  post-restart while two other tranches' ae2run instances
  shared the admission daemon; it completed 5/5 without
  intervention.

## Closing census — what remains of the 485

448 ported. 37 not ported, fully accounted:

- **32 unattempted pool records** — draw positions 61–92
  (0x08258c5c … 0x08365c28 in `draw8.json` order). These
  are IR9's draw, in the same order.
- **0x08209d9c** — baseline exclusion, callee still
  unnamed in the registry (re-checked this batch).
- **0x082f7ec0** — baseline exclusion, coverage-partial on
  the shipped C itself.
- **0x08223954** — IR7 discard, stack-geometry limit;
  stands named, not re-attemptable under the same harness
  geometry.
- **0x0835be7c, 0x08364062** — dropped at IR7 pool
  construction as `source-not-c` (see
  `decomp/cwork/ir7/pool-dropped.json`); outside the IR
  draw accounting entirely.

485 = 448 + 32 + 2 + 1 + 2. The pool was not widened.
