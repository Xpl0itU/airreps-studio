# RESULTS-MS5 — Programme MS Phase 1 follow-on (Task MS-E): daemon admission unblocked, SHRINK tranche

Date: 2026-12-29. Tree: mse-wt (own worktree on the workspace
disk, base origin/main d82b26a0f). Approval: the maintainer's
plain go-ahead 2026-12-29 07:57 ("Yes, go ahead and run it")
on top of the standing authorization in ~/AGENTS.md.
Directive: v5 working 100%, blockers fixed not excluded.

## 1. Step 1 — admission unblocked (diagnosis verified in this tree)

MS-A's blocker (RESULTS-MS1 §3): the in-worktree daemon
(native build via tools/ae2run/build.sh, md5
f62b722dba3ab5d5d9d03ad54ac30843, hostsig stamped) was
rejected by gv_admit with "parity sample too small (2)".

Root cause, established from the code and the trees:
gv_admit's mini-parity sample is built by
tools/gl/parity.py `build_sample` from the ledger crossed
with the adjudication payloads gi/ge/fz/fx/gc/fq/fr,
keeping only records whose `probe_source` file exists in
the tree. Almost all of those probe sources live under
`decomp/cwork/fp-band1/` (and some under
`decomp/cwork/fv/`) — **untracked harness data that a
fresh worktree does not have**. In ms-wt the directories
were absent: of the payload entries with a source, 0 of
411 (gi), 0 of 702 (ge), 0 of 1352 (gc), 0 of 565 (fq),
0 of 657 (fr) existed, and only 20 (fx, fv-rooted)
existed at all; the per-class sample collapsed to 2
records, below the gate's minimum of 4. In msc-wt the
same directories had been copied in per the IR9
precedent, the sample was full, and the same-md5 daemon
admitted and gated (RESULTS-MS3 §gates). The per-tree
admission cache (decomp/tools/ae2run/admitted.json,
keyed by binary md5 + host signature) was likewise
absent in ms-wt and present in msc-wt/msb-wt. The binary
was never the difference; the corpus was. (MS-B hit the
same wall from the other side and fixed it the same
way: copy fp-band1 in, after which its daemon admitted.)

Route established in mse-wt, by the proven pattern:

- Copied `decomp/cwork/fp-band1/` and `decomp/cwork/fv/`
  from msc-wt into mse-wt (untracked artefacts, not
  committed — same status as in msc-wt).
- Built the daemon in-worktree via
  decomp/tools/ae2run/build.sh: native md5
  `f62b722dba3ab5d5d9d03ad54ac30843` — bit-identical to
  the MS-A/MS-C binary; v2 md5
  `51ad2e046334ba7131a94dbae42a9a86` — bit-identical to
  the v2 MS-B admitted. Host stamp written by the build
  (hostsig 999f08362a63de18).
- gv_admit run by hand on the native binary:
  **ADMITTED** — parity 8/8 records ok (0x0828e88e,
  0x082ba8f8, 0x081cb500, 0x081cba16, 0x081cb512,
  0x081cbca4, 0x081cb26c, 0x081cb2d4), fail probe 36
  comparisons, 0 mismatches.
- The chain then wrote its own admission cache entry
  (admitted.json: md5 f62b722d…, hostsig
  999f08362a63de18, variant native) on first use.
- Cross-validation before any gating (MF precedent):
  the standing port of 0x083439e0 through
  fw_opt_driver_rs.py reproduced the recorded figures
  digit-exact — **C-semantic, 18 comparable, 0 failures,
  blocks 6/6, candidate .text 144 B** (RESULTS-LX §3.4 /
  RESULTS-MS1 §3). Gate time after admission ≈ 4–16 s
  per record (the 141 s first run was the admission
  itself running inside the chain).

Hard bans held: AE2RUN_HOST_OFF was never set to
adjudicate (gv_admit sets it internally for its own
ground-truth mode, as designed); no Python adjudication
was substituted; the iv4-wt binary was never pinned or
run.

## 2. Step 2 — SHRINK tranche (84 records, ascending overshoot)

Method: a local measurement harness
(cwork/ms5/measure.py) replicating the chain recipe
(rustc opt-level=s, thumbv7em-none-eabi, cortex-m4,
codegen-units=1) reproduced the classification's audited
span S **exactly for all 84 records** before any edit.
Variants were measured locally first; only a variant at
or under its gap G was taken to the chain gate. Per
record the standing port was gated fresh the same way
(cwork/ms5/ms5_gate.py, the ms2_gate pattern), then the
variant: exact hold required (comparable ≥ baseline,
0 failures, full block coverage, tier ≥ baseline).

Result: **1 of 84 shrunk, gated and placed.** The other
83 resist at the recipe floor, each named in §3 with its
achieved size (where a variant was attempted) and the
mechanism. The dominant mechanisms, at disassembly
level, are the recipe classes MO §3.6 already convicted
for its examined record: the r7 frame prologue, movw/movt
constant pairs where the C leg uses a literal pool,
odd-count callee-save sets taking an 8 B alignment save
(fp/r8 spill), callee-clobbered call-argument setups
that must be rebuilt per call, and volatile re-reads
the C itself performs (kept per the IR6 precedent).
LLVM re-derives the rest from the semantics: bound
constants are rematerialised per arm, bases are re-CSE'd
or re-based to a single pointer, and return-init stores
are re-sunk — 11 of the attempted restatements measured
byte-identical to the standing port.

### The one recovery: 0x81f4838 (overshoot 22 B)

init_record_ffff_fields: the standing port filled three
halfwords through a `[6, 8, 10]` array loop, which
lowers to a stack array plus an indexed loop
(ldr.w [r1, r5, lsl #2] form). Restated as three
explicit volatile halfword writes — same writes, same
order, same value (the ME §2.2 unroll precedent).

| | comparable | failures | blocks | cand .text |
|---|---|---|---|---|
| standing port (fresh) | 104 | 0 | 3/3 | 98 B |
| variant (fresh) | 104 | 0 | 3/3 | **68 B** |

Verdict C-semantic both legs; tier held. Gap G = 76 B;
68 ≤ 76, so the landed contained-entry guard — criteria
untouched — admits the record. ON build verification
(build_segment.py --model 865 --baseline custom
--rust-ports, this tree): **0x081f4838 placed** (not
contained-refused); placed 195 → **196**, contained
refusals 206 → **205**, truncated placements still 15,
confinement PASS, ON segment sha256
a7eb5990e14e40594ff5b04b3eaf2f96f7e5a8a2ca39d5cea9f6f9a4691d341e.
OFF build: standing segment sha256
3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148
reproduced, confinement PASS. Source landed at
src/rust/init_record_ffff_fields__081f4838.rs; payload
row in decomp/cwork/adjudication-ms5.json (the
coordinator integrates; the ledger was not edited).

### Near misses (variant measured, still over G)

| addr | S → variant | G | short by |
|---|---|---|---|
| 0x821283c | 58 → 54 (sign tests as bit tests) | 52 | 2 B |
| 0x82de130 | 66 → 64 (dest reused, u8 mask) | 60 | 4 B |
| 0x82114b8 | 94 → 88 (walking-cursor loop) | 84 | 4 B |
| 0x81fcb3c | 76 → 66 (walking-cursor loop) | 56 | 10 B |

### Divergence list (behaviour-changing fixes)
Empty. One port source was modified (0x81f4838, a pure
unroll: identical volatile writes in identical order).
No behaviour-changing fix was found or installed; the
widened-remit review of every touched port found no
demonstrated bug. (Noted and left alone: the byte read
in 0x82c2154's state-2 arm whose value is overwritten
before use is the C's own shape, transcribed as the
standing port has it; removing a volatile read is not a
shrink technique.)

## 3. All 84 SHRINK records

S = audited span (B), G = gap to first victim (B),
over = S − G, from decomp/cwork/ms/classification.json.

| addr | S | G | over | outcome |
|---|---|---|---|---|
| 0x81d7228 | 46 | 44 | 2 | attempted: literal return form, no change; wide cmp/bfc/orr are encoding-inherent |
| 0x81d7d6e | 6 | 4 | 2 | resists: 6 B is the recipe floor (r7 frame on an empty body); no source form is smaller |
| 0x81e61a8 | 74 | 72 | 2 | resists: sibling of 0x81e6128 shape; mov.w #-1 arg and add.w return-offset are encoding-inherent |
| 0x81f2210 | 78 | 76 | 2 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x82596a4 | 94 | 92 | 2 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x82a32d0 | 86 | 84 | 2 | attempted: dead & 0xFF removed, no change (already eliminated); rest is wide arithmetic |
| 0x82b17f0 | 50 | 48 | 2 | attempted: u8-domain mask/select, no change (compiler keeps and.w) |
| 0x82cacec | 94 | 92 | 2 | resists: diag constant delta 0x1C78 is not a Thumb-2 modified immediate; rest is movw/movt pairs + wide adds |
| 0x82d591c | 70 | 68 | 2 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x833fa28 | 58 | 56 | 2 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x8358b58 | 64 | 62 | 2 | attempted: u8-domain OR + extra live copy, no change; 8 B is the fp alignment save for 5 pushed regs |
| 0x835ead4 | 74 | 72 | 2 | attempted: selector via trailing_zeros, larger (80); match form stands |
| 0x81d7460 | 60 | 56 | 4 | attempted: two-call loop, larger (78); repeated (0,0,1) arg setups are callee-clobber-inherent |
| 0x820fc80 | 84 | 80 | 4 | attempted: independent address literals, no change (compiler re-CSEs the base) |
| 0x821a27a | 52 | 48 | 4 | attempted: walking cursor + merged test, no change (52) |
| 0x8257594 | 88 | 84 | 4 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x829bda2 | 68 | 64 | 4 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x82b109c | 104 | 100 | 4 | attempted: return-init hoisted + diag constant delta, no change (delta not a Thumb-2 modified immediate; init re-sunk) |
| 0x82b4a98 | 60 | 56 | 4 | attempted: single-tail if/else, no change (compiler keeps both epilogues) |
| 0x82ba988 | 88 | 84 | 4 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x821283c | 58 | 52 | 6 | attempted: sign tests restated as bit tests 58 -> 54; remaining 2 B is mov.w #0xA00 arg materialisation |
| 0x8248088 | 86 | 80 | 6 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x82de130 | 66 | 60 | 6 | attempted: dest reused + u8-domain mask 66 -> 64; remaining 4 B is two movw/movt fixed-address pairs |
| 0x81cf78c | 92 | 84 | 8 | resists: pointer at +176 reloaded before each store, as the C performs it (port header); wide stores at sparse offsets |
| 0x820ecd4 | 64 | 56 | 8 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x81d4768 | 110 | 100 | 10 | attempted: limit constant bound once, no change (compiler rematerialises) |
| 0x81e6128 | 78 | 68 | 10 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x8210a60 | 98 | 88 | 10 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x82114b8 | 94 | 84 | 10 | attempted: walking-cursor loop 94 -> 88; remaining 4 B is the r8 save of a3 across the scan |
| 0x8212e28 | 78 | 68 | 10 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x8240064 | 66 | 56 | 10 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x82b7c4c | 52 | 42 | 10 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x82cc010 | 50 | 40 | 10 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x82d4a34 | 98 | 88 | 10 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x836382c | 186 | 176 | 10 | attempted: register helpers re-anchored to aligned bases, no change (LLVM re-bases to one pointer); pulses are C MMIO discipline |
| 0x820ebcc | 68 | 56 | 12 | attempted: base bound once at top, no change (compiler rematerialises per arm) |
| 0x821fd24 | 92 | 80 | 12 | attempted: end-pointer loop, no change (compiler keeps index form) |
| 0x823cce8 | 168 | 156 | 12 | attempted: log constants hoisted, no change (compiler rematerialises per arm) |
| 0x8298d18 | 64 | 52 | 12 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x82e5e74 | 136 | 124 | 12 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x81efe60 | 110 | 96 | 14 | attempted: copy loop unrolled + stamp bound, larger (114); the indexed loop stands |
| 0x829b89c | 60 | 46 | 14 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x82a0c48 | 64 | 50 | 14 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x82d17e0 | 150 | 136 | 14 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x820e3c4 | 120 | 104 | 16 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x821480c | 80 | 64 | 16 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x8230c26 | 70 | 54 | 16 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x82d1e44 | 152 | 136 | 16 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x81dab64 | 90 | 72 | 18 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x81ddc9c | 68 | 50 | 18 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x81f470c | 94 | 76 | 18 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x8255fd8 | 106 | 88 | 18 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x8281f64 | 70 | 52 | 18 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x829cfa8 | 82 | 64 | 18 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x82a2608 | 82 | 64 | 18 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x82d52e8 | 78 | 60 | 18 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x833e464 | 66 | 48 | 18 | resists: MO s3.6 already classed this record recipe-inherent (frame + fp spill + literal pairs) |
| 0x83484c0 | 134 | 116 | 18 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x834b6d0 | 62 | 44 | 18 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x8364e20 | 74 | 56 | 18 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x81ec024 | 64 | 44 | 20 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x81ecfe8 | 62 | 42 | 20 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x81fcb3c | 76 | 56 | 20 | attempted: walking-cursor loop 76 -> 66; remaining 10 B is the r12 (ip) best-pointer discipline |
| 0x825644c | 80 | 60 | 20 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x8258c5c | 80 | 60 | 20 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x8294340 | 68 | 48 | 20 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x82c2154 | 224 | 204 | 20 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x82cf578 | 88 | 68 | 20 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x82fcedc | 96 | 76 | 20 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x8346e0c | 124 | 104 | 20 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x8359d14 | 68 | 48 | 20 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x81f4838 | 98 | 76 | 22 | SHRUNK + GATED + PLACED: [6,8,10] fill loop unrolled (98 -> 68) |
| 0x8217338 | 74 | 52 | 22 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x82a6a94 | 98 | 76 | 22 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x82de568 | 150 | 128 | 22 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x8363000 | 258 | 236 | 22 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x82045e0 | 140 | 116 | 24 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x82091d8 | 72 | 48 | 24 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x821d744 | 84 | 60 | 24 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x822ba44 | 120 | 96 | 24 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x82a56b0 | 76 | 52 | 24 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x82a5ab0 | 92 | 68 | 24 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x82e6840 | 78 | 54 | 24 | resists: disasm-reviewed; no source-level waste beyond recipe classes (r7 frame, movw/movt constant pairs vs C literal pool, odd-count register-save alignment, callee-clobbered call-arg setups, C-kept volatile re-reads) |
| 0x834615c | 84 | 60 | 24 | resists: LX-fixed minimal port (RESULTS-LX s4); 84 B against a 60 B gap is a frame-model floor, not source waste |

## 4. Contained-refusal restatement

- Phase start (RESULTS-MS1, guard + TRUNCATE landed):
  195 placed, 206 contained-entry refusals, 15 truncated
  placements.
- MS-E end, against the guard as landed at this task's
  base: **196 placed, 205 contained-entry refusals, 15
  truncated placements.** One record (0x81f4838) moved
  from refused to placed by source shrink alone; guard
  criteria untouched.
- Coordinator note (MS-F landed on origin/main while
  this task ran): MS-F generalised the guard's victim
  set to all census entries of any form, restating the
  build to 116 placed / 286 contained refusals / 17
  truncated before this change. Re-verified after
  landing on that tip: **117 placed, 285 contained
  refusals, 17 truncated, confinement PASS, segment
  sha256
  6e4fe6df89045db7ea56091ff354dfe6f9fafb07479798becb44a4d89739cc3c**
  — 0x081f4838 is still placed under the stricter
  any-form victim set (its 68 B fits the generalised
  gap as well).
- The remaining 83 SHRINK records are not excluded by
  choice: each was restated or disassembly-audited
  against its gap and resists at the recipe floor
  (§2/§3). They stay refused until a gated recipe change
  or a new source technique appears; the chain config
  is fixed (opt-level=z is not a route: OPT_MAP has no
  z and a z placement would not be the gated artefact).

## Gates

- Admission: gv_admit on the in-worktree native build
  (md5 f62b722dba3ab5d5d9d03ad54ac30843, hostsig
  999f08362a63de18): parity 8/8 ok, fail probe 36
  comparisons / 0 mismatches — ADMITTED; chain admission
  cache written (variant native). Diagnosis §1:
  MS-A's rejection was the missing untracked fp-band1/
  parity corpus in the fresh worktree, not the binary.
- Cross-validation: 0x083439e0 standing port through
  the chain = C-semantic, 18 comparable, 0 failures,
  blocks 6/6, cand 144 B — digit-exact against
  RESULTS-LX/RESULTS-MS1 recorded figures
  (cwork/ms5/gates/0x083439e0-xcheck.json).
- Shrink gate: 0x81f4838 standing 104/0, 3/3, 98 B vs
  variant 104/0, 3/3, 68 B, both C-semantic — exact
  hold under the relaxed keep rule; gap 76 B met
  (cwork/ms5/gates/0x81f4838-base.json / -v1.json).
- ON build: placed 196 (0x081f4838 among them),
  contained refusals 205, truncated 15, confinement
  PASS, sha256
  a7eb5990e14e40594ff5b04b3eaf2f96f7e5a8a2ca39d5cea9f6f9a4691d341e
  (cwork/ms5/on-build.log); re-verified on origin/main
  after MS-F landed: 117 placed, 285 contained
  refusals, 17 truncated, 0x081f4838 placed,
  confinement PASS, sha256
  6e4fe6df89045db7ea56091ff354dfe6f9fafb07479798becb44a4d89739cc3c.
  OFF build: standing sha256
  3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148
  reproduced, confinement PASS.
- Local measurement fidelity: cwork/ms5/measure.py
  reproduced classification S for 84/84 standing ports.
- Name scrub: 0 (pattern from ~/workspace/.scrub-name
  over this file and adjudication-ms5.json).
- Bans held: AE2RUN_HOST_OFF never set by hand; no
  Python adjudication; iv4-wt binary never pinned;
  chain-REFUSED idioms unused; no new dependencies;
  nothing force-pushed; ledger.json and census files
  not edited (adjudication-ms5.json delivered for the
  coordinator to integrate).
