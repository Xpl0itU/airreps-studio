# RESULTS-MS1 — Programme MS Phase 1 (Task MS-A): contained-entry guard landed, TRUNCATE recovery, boot leg

Date: 2026-12-29. Tree: ms-wt (branch ms-programme, base origin/main
1593f8904); all MS-A commits landed on origin/main via the
scratch-worktree loop (guard cd6f0334f, prerequisite rename
2307f6b28, classification checkpoint 7380b56e3, TRUNCATE recovery
f7b472252). Approval: the maintainer's plain go-ahead 2026-12-29
07:57 ("Yes, go ahead and run it") on top of the standing
authorization in ~/AGENTS.md. Directive: v5 working 100% with all
functions ported — blockers fixed, not excluded.

## 1. Step 1 — guard landed, verified on this tree

- Cherry-picked LW d07d34b5 unchanged (build_segment.py +
  test_lw.py + RESULTS-LW.md).
- test_lw.py: **21/21 ALL PASS** on this tree.
- OFF build (--model 865 --baseline custom): segment sha256
  `3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148`
  — the standing hash, reproduced; confinement PASS.
- ON build (--rust-ports): confinement PASS, segment sha256
  `fdcb6a647b068e681b0d02b090709fda91af5bf50fc8ea27f3f743efe812e43f`.
  Population re-derived from the build's own report.json (it has
  moved since LW's 388): **480 candidates = 180 placed + 300
  refused = 221 contained-entry guard + 62 guard-A displacement +
  17 audit (allocated sections)**.
- Prerequisite fix found on the way: the ON build initially
  failed at link (`src_rust_advance_wrapping_cursor_rs.o uses VFP
  register arguments`). Cause: the build's float probe
  (regex `\bf32\b`) mistook a *local variable* named `f32` in
  advance_wrapping_cursor.rs for an f32 type and compiled that
  one port for eabihf. Fix: local renamed `field32`
  (codegen-identical, section 32 B as recorded IR8), commit
  2307f6b28. 0x083439e0 is placement-clean on this tree (LX's
  144 B restatement stands; it places). 0x0834615c (84 B, gap
  60 B to 0x08346198) is in the contained set below.

## 2. Step 2 — classification (checkpoint committed before implementation)

Method: per record, audited span S from its compiled object;
victims = converted (C-form, non-Rust) census entries strictly
inside S; G = first victim − entry; overshoot = S − G. Static
dependence analysis of the compiled object via objdump -d/-r
(cross-checked against LW's decoder machinery; the decoder-only
first pass misread two records — 0x81fc234, 0x8339684 — that the
objdump pass settles): every branch target, every PC-relative
literal-load target, every self-referential literal word, every
relocation site, plus fallthrough into G (the instruction ending
exactly at G is not an unconditional transfer). Full per-record
data: `decomp/cwork/ms/classification.json`.

Result over the 221 contained-refused records:

| class | count | definition as verified |
|---|---|---|
| TRUNCATE | 15 | tail past G provably dead: G is an instruction boundary, no fallthrough into G, no head branch target in [G,S), no head literal-load target ≥ G, no head literal word into (G,S), no relocation ≥ G |
| SHRINK | 84 | not truncate-clean; overshoot ≤ 24 B |
| UNIT | 0 | no record met the definition (victim inside the container's census span with the tail as the victim's reimplementation): victims sit at/beyond the container's census end in 218 of 221 — the tail is the port's own code overflowing the next stock function, not a merged reimplementation |
| RESIDUE | 122 | not truncate-clean; overshoot > 24 B; mechanism per record in classification.json (fallthrough into G and/or head branches into own tail, overshoot named) |

## 3. Step 3 — recovery implemented

### TRUNCATE (landed, complete)
`build_segment.py` --rust-ports path gains `truncate_proof`
(fail-closed; the exact proof of §2, recorded per record in
report `rust_ports.truncated_placements`). A contained-refused
entry with a passing proof has its object section truncated to
G bytes (objcopy --update-section, alignment re-normalised,
size re-verified == G) and its audited_span set to G; **the
guard's criteria do not change** — applied as-is it then admits
the record (no victim strictly inside the truncated span).
Guard-B and confinement flow from the true section size as for
any short section (RESULTS-JU §3 arrangement).

Measured on the recovered build: **15/15 TRUNCATE records
placed** (set identical to the classification), placed
180 → **195**, contained refusals 221 → **206**, ON segment
sha256 `f67dfcf3ff3d919fb94b41bc99a5eea2f185f806e9bca19cca799971f8577a29`,
confinement PASS; OFF standing sha reproduced again after the
change; test_lw.py still 21/21.

### SHRINK (attempted; blocked at the re-gate, nothing installed)
- Lever measured, not installed: recompiling every SHRINK and
  RESIDUE port at rustc opt-level=z fits **21 of 84** SHRINK
  records to ≤ G and **0 of 122** RESIDUE records (per-record
  figures in the table notes). opt=z is **not installable**:
  the chain's OPT_MAP (fw_opt_driver_rs.py and build_segment.py)
  has no z — the standing recipe gcc13@-Os maps to opt s, and
  JU's rule is that opt-level is fixed by the record's chain
  config. A z-compiled placement would not be the gated
  artefact.
- Source restatement + re-gate (the LX/JU route) is blocked in
  this worktree by the daemon admission gate: the ae2run daemon
  was built in-worktree via tools/ae2run/build.sh (native,
  md5 f62b722dba3ab5d5d9d03ad54ac30843, hostsig stamped), but the
  chain's gv_admit **rejected** the rebuilt v2 candidate with
  "parity sample too small (2)" and no record was adjudicated
  (cross-validation gate on 0x083439e0, standing 18 comparable /
  0 failures / blocks 6/6 / 144 B, could not complete). Per the
  fail-closed rule the admission gate was not bypassed
  (AE2RUN_HOST_OFF was not used for adjudication) and no
  Python adjudication was substituted. **No SHRINK port was
  touched.** The 84 SHRINK records remain refused, named in
  the table with overshoots (40 of them ≤ 12 B — the first
  tranche once the daemon admits).

### UNIT
0 records (verified, §2). Nothing to implement.

### RESIDUE
122 records remain refused, each named in the table with S, G,
overshoot and its mechanism in classification.json: the port's
own compiled code lives past G (fallthrough and/or internal
branches), overshoot 26–362 B, opt-z does not fit any of them.
Recovery for these is per-record source restatement under a
working gate (same blocker as SHRINK), or a set-level decision
the maintainer has not taken. Not waived, not excluded silently.

### Divergence list (behaviour-changing fixes)
Empty. No port source was modified by MS-A except the
codegen-identical local rename of §1. No behaviour-changing
fix was found or installed.

## 4. Step 4 — boot leg (FAILED, divergence convicted to the pre-existing set, not waived)

Packages assembled through LO's harness pattern (JV packaging
path, audits skipped, internal evidence only) from the built
ON segments; emulator CLI boot, 50,000,001-cycle budget.

| | stock | recovered set (195 placed, incl. 15 truncated) | control: pre-MS set (180 placed, guard only) |
|---|---|---|---|
| segment sha256 | — (OFF 3996c307…) | f67dfcf3… | fdcb6a64… |
| package sha256 | — | f12e42bf54ee043f… | d12b0be97a449cd1… |
| stop reason | budget | budget | budget |
| cycles | 50,000,001 | 50,000,002 | 50,000,001 |
| instructions | 24,002,595 | 26,360,186 | 24,271,651 |
| end PC | 0x4000920 | 0x81cbc7e | 0x4000978 |
| fault events | exactly one: cycle 6,938,006, BusFault read of 0x1c20b608 at PC 0x081e50d2 | first at **cycle 4,132,248**: unaligned write 0xfffffff1 at PC 0x08267e62 (fatal-handler signature, LO §4.2); then undefined instruction at PC 0, cycle 4,780,999 | first at **cycle 4,132,248**: unaligned write 0xfffffff1 at PC 0x08267e62; no further fault events |

Verdict: **the boot leg does not pass** — for either set. The
control proves the divergence is **not** caused by MS-A's
truncated placements: the guard-only 180 set produces the
identical first fault at the identical cycle. The culprit sits
inside the pre-existing 180 placed set (the population has
moved since LO's 226-of-233 admissible set was proven; the
current 180 have never been boot-proven as a set).

Attribution gathered (batched trajectory, lx_break.ts):
the fatal handler 0x08267e20 is entered once, at cycle
4,127,461, from LR 0x081e6395 — inside stock function
0x081e6378, which is itself **not placed** (guard-A refusal:
would displace 0x81e63e0). No placed entry and none of the 15
truncated entries/victims is entered via flash before the
fatal call (breakpoints on all 195 placed entries, all
counts 0 to cycle 4.2M) — the corrupting placed code either
executes from a RAM copy (LX §1 channel) or its bytes are
consumed as data. Convicting it is an LO-style bisection over
the 180 (subset segment builds ≈ 8 min each) — **not done in
this phase; the divergence is reported, not waived, and the
recovered set must not be treated as boot-proven.**

## 5. Classification table (all 221 contained-refused records)

S = audited span (B), G = gap to first victim (B), over = S−G.

| addr | S | G | over | victims | class | outcome |
|---|---|---|---|---|---|---|
| 0x81ce5f4 | 116 | 76 | 40 | 0x81ce640 | RESIDUE | refused (RESIDUE) opt-z 116 (no fit) |
| 0x81ceac8 | 74 | 48 | 26 | 0x81ceaf8 | RESIDUE | refused (RESIDUE) opt-z 64 (no fit) |
| 0x81cf78c | 92 | 84 | 8 | 0x81cf7e0 | SHRINK | refused (SHRINK) opt-z 84 (fits) |
| 0x81d1138 | 102 | 68 | 34 | 0x81d117c | RESIDUE | refused (RESIDUE) opt-z 92 (no fit) |
| 0x81d11ec | 114 | 54 | 60 | 0x81d1222, 0x81d124a | RESIDUE | refused (RESIDUE) opt-z 106 (no fit) |
| 0x81d26bc | 634 | 516 | 118 | 0x81d28c0 | RESIDUE | refused (RESIDUE) opt-z 568 (no fit) |
| 0x81d4440 | 212 | 148 | 64 | 0x81d44d4 | RESIDUE | refused (RESIDUE) opt-z 180 (no fit) |
| 0x81d4768 | 110 | 100 | 10 | 0x81d47cc | SHRINK | refused (SHRINK) opt-z 108 (no fit) |
| 0x81d5808 | 122 | 96 | 26 | 0x81d5868 | RESIDUE | refused (RESIDUE) opt-z 120 (no fit) |
| 0x81d5cf0 | 184 | 132 | 52 | 0x81d5d74 | RESIDUE | refused (RESIDUE) opt-z 184 (no fit) |
| 0x81d6d98 | 256 | 204 | 52 | 0x81d6e64, 0x81d6e80 | RESIDUE | refused (RESIDUE) opt-z 252 (no fit) |
| 0x81d7228 | 46 | 44 | 2 | 0x81d7254 | SHRINK | refused (SHRINK) opt-z 44 (fits) |
| 0x81d7460 | 60 | 56 | 4 | 0x81d7498 | SHRINK | refused (SHRINK) opt-z 48 (fits) |
| 0x81d7d6e | 6 | 4 | 2 | 0x81d7d72 | SHRINK | refused (SHRINK) opt-z 6 (no fit) |
| 0x81dab64 | 90 | 72 | 18 | 0x81dabac | SHRINK | refused (SHRINK) opt-z 88 (no fit) |
| 0x81dbf6c | 142 | 112 | 30 | 0x81dbfdc, 0x81dbff0 | TRUNCATE | PLACED (truncated at G) |
| 0x81dc5ec | 120 | 80 | 40 | 0x81dc63c | RESIDUE | refused (RESIDUE) opt-z 112 (no fit) |
| 0x81dd528 | 368 | 220 | 148 | 0x81dd604 | RESIDUE | refused (RESIDUE) opt-z 352 (no fit) |
| 0x81dd85c | 292 | 172 | 120 | 0x81dd908, 0x81dd92c, 0x81dd958 | RESIDUE | refused (RESIDUE) opt-z 252 (no fit) |
| 0x81ddc9c | 68 | 50 | 18 | 0x81ddcce | SHRINK | refused (SHRINK) opt-z 68 (no fit) |
| 0x81de474 | 354 | 320 | 34 | 0x81de5b4 | RESIDUE | refused (RESIDUE) opt-z 348 (no fit) |
| 0x81e4fc8 | 276 | 216 | 60 | 0x81e50a0, 0x81e50ac | RESIDUE | refused (RESIDUE) opt-z 240 (no fit) |
| 0x81e5678 | 416 | 352 | 64 | 0x81e57d8, 0x81e57f8 | RESIDUE | refused (RESIDUE) opt-z 400 (no fit) |
| 0x81e6128 | 78 | 68 | 10 | 0x81e616c | SHRINK | refused (SHRINK) opt-z 72 (no fit) |
| 0x81e61a8 | 74 | 72 | 2 | 0x81e61f0 | SHRINK | refused (SHRINK) opt-z 68 (fits) |
| 0x81ec024 | 64 | 44 | 20 | 0x81ec050 | SHRINK | refused (SHRINK) opt-z 52 (no fit) |
| 0x81ec070 | 96 | 60 | 36 | 0x81ec0ac | RESIDUE | refused (RESIDUE) opt-z 94 (no fit) |
| 0x81ecfe8 | 62 | 42 | 20 | 0x81ed012 | SHRINK | refused (SHRINK) opt-z 46 (no fit) |
| 0x81ed7f0 | 172 | 100 | 72 | 0x81ed854 | RESIDUE | refused (RESIDUE) opt-z 164 (no fit) |
| 0x81efe60 | 110 | 96 | 14 | 0x81efec0, 0x81efecc | SHRINK | refused (SHRINK) opt-z 104 (no fit) |
| 0x81f2210 | 78 | 76 | 2 | 0x81f225c | SHRINK | refused (SHRINK) opt-z 76 (fits) |
| 0x81f3aa4 | 388 | 272 | 116 | 0x81f3bb4 | RESIDUE | refused (RESIDUE) opt-z 344 (no fit) |
| 0x81f4618 | 76 | 46 | 30 | 0x81f4646 | RESIDUE | refused (RESIDUE) opt-z 76 (no fit) |
| 0x81f470c | 94 | 76 | 18 | 0x81f4758 | SHRINK | refused (SHRINK) opt-z 92 (no fit) |
| 0x81f4838 | 98 | 76 | 22 | 0x81f4884 | SHRINK | refused (SHRINK) opt-z 92 (no fit) |
| 0x81f7560 | 78 | 50 | 28 | 0x81f7592 | RESIDUE | refused (RESIDUE) opt-z 84 (no fit) |
| 0x81f9894 | 110 | 72 | 38 | 0x81f98dc | RESIDUE | refused (RESIDUE) opt-z 112 (no fit) |
| 0x81fb48a | 452 | 338 | 114 | 0x81fb5dc | RESIDUE | refused (RESIDUE) opt-z 428 (no fit) |
| 0x81fc234 | 86 | 60 | 26 | 0x81fc270 | TRUNCATE | PLACED (truncated at G) |
| 0x81fcb3c | 76 | 56 | 20 | 0x81fcb74, 0x81fcb78 | SHRINK | refused (SHRINK) opt-z 72 (no fit) |
| 0x81fd3f4 | 82 | 56 | 26 | 0x81fd42c | RESIDUE | refused (RESIDUE) opt-z 72 (no fit) |
| 0x81fdbc8 | 274 | 144 | 130 | 0x81fdc58 | RESIDUE | refused (RESIDUE) opt-z 260 (no fit) |
| 0x81ff6d4 | 158 | 108 | 50 | 0x81ff740 | RESIDUE | refused (RESIDUE) opt-z 148 (no fit) |
| 0x8202eb8 | 98 | 72 | 26 | 0x8202f00 | RESIDUE | refused (RESIDUE) opt-z 92 (no fit) |
| 0x82045e0 | 140 | 116 | 24 | 0x8204654 | SHRINK | refused (SHRINK) opt-z 136 (no fit) |
| 0x8204fc4 | 262 | 196 | 66 | 0x8205088, 0x82050a8 | RESIDUE | refused (RESIDUE) opt-z 236 (no fit) |
| 0x82075e8 | 132 | 84 | 48 | 0x820763c | RESIDUE | refused (RESIDUE) opt-z 116 (no fit) |
| 0x82091d8 | 72 | 48 | 24 | 0x8209208 | SHRINK | refused (SHRINK) opt-z 68 (no fit) |
| 0x8209fbc | 312 | 212 | 100 | 0x820a090 | RESIDUE | refused (RESIDUE) opt-z 280 (no fit) |
| 0x820c358 | 182 | 128 | 54 | 0x820c3d8 | RESIDUE | refused (RESIDUE) opt-z 192 (no fit) |
| 0x820c6c8 | 176 | 116 | 60 | 0x820c73c, 0x820c770 | RESIDUE | refused (RESIDUE) opt-z 168 (no fit) |
| 0x820e3c4 | 120 | 104 | 16 | 0x820e42c | SHRINK | refused (SHRINK) opt-z 112 (no fit) |
| 0x820ebcc | 68 | 56 | 12 | 0x820ec04 | SHRINK | refused (SHRINK) opt-z 60 (no fit) |
| 0x820ecd4 | 64 | 56 | 8 | 0x820ed0c | SHRINK | refused (SHRINK) opt-z 60 (no fit) |
| 0x820f2dc | 154 | 108 | 46 | 0x820f348 | RESIDUE | refused (RESIDUE) opt-z 140 (no fit) |
| 0x820fc80 | 84 | 80 | 4 | 0x820fcd0 | SHRINK | refused (SHRINK) opt-z 80 (fits) |
| 0x8210a60 | 98 | 88 | 10 | 0x8210ab8 | SHRINK | refused (SHRINK) opt-z 88 (fits) |
| 0x82114b8 | 94 | 84 | 10 | 0x821150c | SHRINK | refused (SHRINK) opt-z 88 (no fit) |
| 0x821283c | 58 | 52 | 6 | 0x8212870 | SHRINK | refused (SHRINK) opt-z 56 (no fit) |
| 0x82128a4 | 230 | 116 | 114 | 0x8212918 | RESIDUE | refused (RESIDUE) opt-z 224 (no fit) |
| 0x8212e28 | 78 | 68 | 10 | 0x8212e6c | SHRINK | refused (SHRINK) opt-z 72 (no fit) |
| 0x821480c | 80 | 64 | 16 | 0x821484c | SHRINK | refused (SHRINK) opt-z 68 (no fit) |
| 0x8217338 | 74 | 52 | 22 | 0x821736c | SHRINK | refused (SHRINK) opt-z 68 (no fit) |
| 0x8218d80 | 138 | 112 | 26 | 0x8218df0 | RESIDUE | refused (RESIDUE) opt-z 132 (no fit) |
| 0x8218f68 | 152 | 80 | 72 | 0x8218fb8 | RESIDUE | refused (RESIDUE) opt-z 144 (no fit) |
| 0x821a27a | 52 | 48 | 4 | 0x821a2aa | SHRINK | refused (SHRINK) opt-z 52 (no fit) |
| 0x821d744 | 84 | 60 | 24 | 0x821d780 | SHRINK | refused (SHRINK) opt-z 80 (no fit) |
| 0x821e90c | 166 | 100 | 66 | 0x821e970, 0x821e998, 0x821e99c, 0x821e9b0 | RESIDUE | refused (RESIDUE) opt-z 152 (no fit) |
| 0x821fd24 | 92 | 80 | 12 | 0x821fd74 | SHRINK | refused (SHRINK) opt-z 88 (no fit) |
| 0x82201ac | 270 | 180 | 90 | 0x8220260 | RESIDUE | refused (RESIDUE) opt-z 228 (no fit) |
| 0x82263f0 | 80 | 48 | 32 | 0x8226420 | RESIDUE | refused (RESIDUE) opt-z 76 (no fit) |
| 0x8228ea0 | 156 | 128 | 28 | 0x8228f20, 0x8228f34 | RESIDUE | refused (RESIDUE) opt-z 160 (no fit) |
| 0x822ba44 | 120 | 96 | 24 | 0x822baa4, 0x822baa8 | SHRINK | refused (SHRINK) opt-z 116 (no fit) |
| 0x822d1fc | 858 | 496 | 362 | 0x822d3ec | RESIDUE | refused (RESIDUE) opt-z 764 (no fit) |
| 0x822f010 | 194 | 124 | 70 | 0x822f08c | RESIDUE | refused (RESIDUE) opt-z 180 (no fit) |
| 0x8230c26 | 70 | 54 | 16 | 0x8230c5c, 0x8230c5e | SHRINK | refused (SHRINK) opt-z 66 (no fit) |
| 0x8233944 | 160 | 128 | 32 | 0x82339c4 | RESIDUE | refused (RESIDUE) opt-z 156 (no fit) |
| 0x8236162 | 128 | 94 | 34 | 0x82361c0 | RESIDUE | refused (RESIDUE) opt-z 128 (no fit) |
| 0x8236a6c | 184 | 124 | 60 | 0x8236ae8 | RESIDUE | refused (RESIDUE) opt-z 172 (no fit) |
| 0x823ba54 | 152 | 92 | 60 | 0x823bab0, 0x823bac8, 0x823bad0 | RESIDUE | refused (RESIDUE) opt-z 144 (no fit) |
| 0x823c6e2 | 142 | 66 | 76 | 0x823c724, 0x823c74c | RESIDUE | refused (RESIDUE) opt-z 140 (no fit) |
| 0x823cce8 | 168 | 156 | 12 | 0x823cd84 | SHRINK | refused (SHRINK) opt-z 152 (fits) |
| 0x823ee18 | 126 | 84 | 42 | 0x823ee6c, 0x823ee88 | RESIDUE | refused (RESIDUE) opt-z 128 (no fit) |
| 0x823ff24 | 140 | 60 | 80 | 0x823ff60 | RESIDUE | refused (RESIDUE) opt-z 138 (no fit) |
| 0x8240064 | 66 | 56 | 10 | 0x824009c | SHRINK | refused (SHRINK) opt-z 64 (no fit) |
| 0x8243124 | 74 | 46 | 28 | 0x8243152 | RESIDUE | refused (RESIDUE) opt-z 76 (no fit) |
| 0x82431ae | 74 | 46 | 28 | 0x82431dc | RESIDUE | refused (RESIDUE) opt-z 76 (no fit) |
| 0x82433ca | 180 | 108 | 72 | 0x8243436, 0x824345c | RESIDUE | refused (RESIDUE) opt-z 178 (no fit) |
| 0x82434b8 | 98 | 46 | 52 | 0x82434e6 | RESIDUE | refused (RESIDUE) opt-z 98 (no fit) |
| 0x8245044 | 96 | 62 | 34 | 0x8245082 | RESIDUE | refused (RESIDUE) opt-z 90 (no fit) |
| 0x82454dc | 180 | 112 | 68 | 0x824554c | RESIDUE | refused (RESIDUE) opt-z 160 (no fit) |
| 0x8245b18 | 158 | 124 | 34 | 0x8245b94 | RESIDUE | refused (RESIDUE) opt-z 156 (no fit) |
| 0x8246fb4 | 100 | 64 | 36 | 0x8246ff4 | RESIDUE | refused (RESIDUE) opt-z 96 (no fit) |
| 0x8248088 | 86 | 80 | 6 | 0x82480d8 | SHRINK | refused (SHRINK) opt-z 80 (fits) |
| 0x8249c34 | 142 | 112 | 30 | 0x8249ca4 | RESIDUE | refused (RESIDUE) opt-z 148 (no fit) |
| 0x824b828 | 80 | 52 | 28 | 0x824b85c | RESIDUE | refused (RESIDUE) opt-z 76 (no fit) |
| 0x8251c2c | 174 | 116 | 58 | 0x8251ca0, 0x8251ccc | RESIDUE | refused (RESIDUE) opt-z 172 (no fit) |
| 0x825319c | 102 | 72 | 30 | 0x82531e4 | RESIDUE | refused (RESIDUE) opt-z 96 (no fit) |
| 0x8255668 | 238 | 148 | 90 | 0x82556fc | RESIDUE | refused (RESIDUE) opt-z 232 (no fit) |
| 0x8255fd8 | 106 | 88 | 18 | 0x8256030 | SHRINK | refused (SHRINK) opt-z 100 (no fit) |
| 0x825644c | 80 | 60 | 20 | 0x8256488 | SHRINK | refused (SHRINK) opt-z 76 (no fit) |
| 0x8256e44 | 70 | 44 | 26 | 0x8256e70 | TRUNCATE | PLACED (truncated at G) |
| 0x8257594 | 88 | 84 | 4 | 0x82575e8 | SHRINK | refused (SHRINK) opt-z 88 (no fit) |
| 0x8257b20 | 280 | 204 | 76 | 0x8257bec | RESIDUE | refused (RESIDUE) opt-z 268 (no fit) |
| 0x8258c5c | 80 | 60 | 20 | 0x8258c98 | SHRINK | refused (SHRINK) opt-z 68 (no fit) |
| 0x82596a4 | 94 | 92 | 2 | 0x8259700 | SHRINK | refused (SHRINK) opt-z 88 (fits) |
| 0x825a4d0 | 90 | 56 | 34 | 0x825a508 | RESIDUE | refused (RESIDUE) opt-z 84 (no fit) |
| 0x825c210 | 366 | 280 | 86 | 0x825c328, 0x825c336, 0x825c368 | RESIDUE | refused (RESIDUE) opt-z 352 (no fit) |
| 0x825f67c | 192 | 128 | 64 | 0x825f6fc, 0x825f71a, 0x825f724 | RESIDUE | refused (RESIDUE) opt-z 180 (no fit) |
| 0x825fa00 | 154 | 104 | 50 | 0x825fa68, 0x825fa8c | RESIDUE | refused (RESIDUE) opt-z 148 (no fit) |
| 0x8262d04 | 244 | 152 | 92 | 0x8262d9c | RESIDUE | refused (RESIDUE) opt-z 188 (no fit) |
| 0x8263814 | 264 | 216 | 48 | 0x82638ec, 0x8263900 | RESIDUE | refused (RESIDUE) opt-z 244 (no fit) |
| 0x8264bd4 | 94 | 64 | 30 | 0x8264c14 | RESIDUE | refused (RESIDUE) opt-z 90 (no fit) |
| 0x8265674 | 98 | 68 | 30 | 0x82656b8 | RESIDUE | refused (RESIDUE) opt-z 96 (no fit) |
| 0x8266534 | 180 | 140 | 40 | 0x82665c0 | RESIDUE | refused (RESIDUE) opt-z 152 (no fit) |
| 0x826eba0 | 212 | 128 | 84 | 0x826ec20 | RESIDUE | refused (RESIDUE) opt-z 208 (no fit) |
| 0x826f5b0 | 88 | 40 | 48 | 0x826f5d8, 0x826f5fc | RESIDUE | refused (RESIDUE) opt-z 80 (no fit) |
| 0x82704d0 | 118 | 64 | 54 | 0x8270510 | RESIDUE | refused (RESIDUE) opt-z 112 (no fit) |
| 0x8274d3c | 250 | 192 | 58 | 0x8274dfc | RESIDUE | refused (RESIDUE) opt-z 244 (no fit) |
| 0x82777dc | 146 | 88 | 58 | 0x8277834 | RESIDUE | refused (RESIDUE) opt-z 140 (no fit) |
| 0x8279960 | 286 | 216 | 70 | 0x8279a38 | RESIDUE | refused (RESIDUE) opt-z 268 (no fit) |
| 0x827abbc | 118 | 76 | 42 | 0x827ac08 | RESIDUE | refused (RESIDUE) opt-z 116 (no fit) |
| 0x827b290 | 104 | 60 | 44 | 0x827b2cc | RESIDUE | refused (RESIDUE) opt-z 104 (no fit) |
| 0x8281f64 | 70 | 52 | 18 | 0x8281f98, 0x8281fa0 | SHRINK | refused (SHRINK) opt-z 68 (no fit) |
| 0x8283940 | 188 | 148 | 40 | 0x82839d4 | RESIDUE | refused (RESIDUE) opt-z 156 (no fit) |
| 0x82840a4 | 124 | 72 | 52 | 0x82840ec | RESIDUE | refused (RESIDUE) opt-z 124 (no fit) |
| 0x82864c4 | 68 | 56 | 12 | 0x82864fc | TRUNCATE | PLACED (truncated at G) |
| 0x82883bc | 102 | 60 | 42 | 0x82883f8 | RESIDUE | refused (RESIDUE) opt-z 100 (no fit) |
| 0x828b230 | 140 | 84 | 56 | 0x828b284 | RESIDUE | refused (RESIDUE) opt-z 136 (no fit) |
| 0x828f704 | 126 | 88 | 38 | 0x828f75c | RESIDUE | refused (RESIDUE) opt-z 116 (no fit) |
| 0x8294340 | 68 | 48 | 20 | 0x8294370 | SHRINK | refused (SHRINK) opt-z 64 (no fit) |
| 0x8294a64 | 272 | 180 | 92 | 0x8294b18, 0x8294b30 | RESIDUE | refused (RESIDUE) opt-z 232 (no fit) |
| 0x8294d14 | 14 | 4 | 10 | 0x8294d18 | TRUNCATE | PLACED (truncated at G) |
| 0x8297efc | 116 | 64 | 52 | 0x8297f3c | RESIDUE | refused (RESIDUE) opt-z 104 (no fit) |
| 0x8298d18 | 64 | 52 | 12 | 0x8298d4c | SHRINK | refused (SHRINK) opt-z 60 (no fit) |
| 0x829b89c | 60 | 46 | 14 | 0x829b8ca | SHRINK | refused (SHRINK) opt-z 60 (no fit) |
| 0x829bda2 | 68 | 64 | 4 | 0x829bde2 | SHRINK | refused (SHRINK) opt-z 70 (no fit) |
| 0x829cc48 | 124 | 80 | 44 | 0x829cc98 | RESIDUE | refused (RESIDUE) opt-z 112 (no fit) |
| 0x829cfa8 | 82 | 64 | 18 | 0x829cfe8 | SHRINK | refused (SHRINK) opt-z 80 (no fit) |
| 0x829d42c | 122 | 116 | 6 | 0x829d4a0 | TRUNCATE | PLACED (truncated at G) |
| 0x829fe1c | 112 | 76 | 36 | 0x829fe68 | RESIDUE | refused (RESIDUE) opt-z 96 (no fit) |
| 0x82a026c | 140 | 96 | 44 | 0x82a02cc | RESIDUE | refused (RESIDUE) opt-z 140 (no fit) |
| 0x82a0c48 | 64 | 50 | 14 | 0x82a0c7a | SHRINK | refused (SHRINK) opt-z 54 (no fit) |
| 0x82a0d20 | 204 | 156 | 48 | 0x82a0dbc, 0x82a0de4 | RESIDUE | refused (RESIDUE) opt-z 184 (no fit) |
| 0x82a0fe0 | 114 | 80 | 34 | 0x82a1030 | RESIDUE | refused (RESIDUE) opt-z 114 (no fit) |
| 0x82a2608 | 82 | 64 | 18 | 0x82a2648 | SHRINK | refused (SHRINK) opt-z 80 (no fit) |
| 0x82a32d0 | 86 | 84 | 2 | 0x82a3324 | SHRINK | refused (SHRINK) opt-z 84 (fits) |
| 0x82a56b0 | 76 | 52 | 24 | 0x82a56e4 | SHRINK | refused (SHRINK) opt-z 76 (no fit) |
| 0x82a5ab0 | 92 | 68 | 24 | 0x82a5af4 | SHRINK | refused (SHRINK) opt-z 92 (no fit) |
| 0x82a5d48 | 134 | 100 | 34 | 0x82a5dac | RESIDUE | refused (RESIDUE) opt-z 136 (no fit) |
| 0x82a60ea | 72 | 46 | 26 | 0x82a6118 | RESIDUE | refused (RESIDUE) opt-z 72 (no fit) |
| 0x82a6a00 | 86 | 56 | 30 | 0x82a6a38 | RESIDUE | refused (RESIDUE) opt-z 84 (no fit) |
| 0x82a6a94 | 98 | 76 | 22 | 0x82a6ae0 | SHRINK | refused (SHRINK) opt-z 96 (no fit) |
| 0x82a6ea4 | 90 | 56 | 34 | 0x82a6edc | RESIDUE | refused (RESIDUE) opt-z 88 (no fit) |
| 0x82abf16 | 66 | 54 | 12 | 0x82abf4c | TRUNCATE | PLACED (truncated at G) |
| 0x82afc58 | 182 | 152 | 30 | 0x82afcf0 | RESIDUE | refused (RESIDUE) opt-z 172 (no fit) |
| 0x82b0c40 | 226 | 144 | 82 | 0x82b0cd0 | RESIDUE | refused (RESIDUE) opt-z 196 (no fit) |
| 0x82b109c | 104 | 100 | 4 | 0x82b1100 | SHRINK | refused (SHRINK) opt-z 96 (fits) |
| 0x82b17f0 | 50 | 48 | 2 | 0x82b1820 | SHRINK | refused (SHRINK) opt-z 48 (fits) |
| 0x82b2024 | 122 | 88 | 34 | 0x82b207c | RESIDUE | refused (RESIDUE) opt-z 120 (no fit) |
| 0x82b4a98 | 60 | 56 | 4 | 0x82b4ad0 | SHRINK | refused (SHRINK) opt-z 60 (no fit) |
| 0x82b7c4c | 52 | 42 | 10 | 0x82b7c76 | SHRINK | refused (SHRINK) opt-z 56 (no fit) |
| 0x82b8adc | 304 | 228 | 76 | 0x82b8bc0 | RESIDUE | refused (RESIDUE) opt-z 272 (no fit) |
| 0x82b99c8 | 198 | 192 | 6 | 0x82b9a88 | TRUNCATE | PLACED (truncated at G) |
| 0x82ba988 | 88 | 84 | 4 | 0x82ba9dc | SHRINK | refused (SHRINK) opt-z 88 (no fit) |
| 0x82c0948 | 208 | 188 | 20 | 0x82c0a04 | TRUNCATE | PLACED (truncated at G) |
| 0x82c2154 | 224 | 204 | 20 | 0x82c2220 | SHRINK | refused (SHRINK) opt-z 204 (fits) |
| 0x82c3820 | 106 | 64 | 42 | 0x82c3860 | RESIDUE | refused (RESIDUE) opt-z 108 (no fit) |
| 0x82cacec | 94 | 92 | 2 | 0x82cad48 | SHRINK | refused (SHRINK) opt-z 88 (fits) |
| 0x82cc010 | 50 | 40 | 10 | 0x82cc038 | SHRINK | refused (SHRINK) opt-z 46 (no fit) |
| 0x82ce82c | 288 | 220 | 68 | 0x82ce908 | RESIDUE | refused (RESIDUE) opt-z 280 (no fit) |
| 0x82cf578 | 88 | 68 | 20 | 0x82cf5bc | SHRINK | refused (SHRINK) opt-z 88 (no fit) |
| 0x82d09dc | 170 | 116 | 54 | 0x82d0a50 | RESIDUE | refused (RESIDUE) opt-z 176 (no fit) |
| 0x82d0d90 | 198 | 152 | 46 | 0x82d0e28, 0x82d0e36 | RESIDUE | refused (RESIDUE) opt-z 180 (no fit) |
| 0x82d17e0 | 150 | 136 | 14 | 0x82d1868, 0x82d1874 | SHRINK | refused (SHRINK) opt-z 132 (fits) |
| 0x82d1e44 | 152 | 136 | 16 | 0x82d1ecc | SHRINK | refused (SHRINK) opt-z 148 (no fit) |
| 0x82d2250 | 150 | 88 | 62 | 0x82d22a8 | RESIDUE | refused (RESIDUE) opt-z 132 (no fit) |
| 0x82d4a34 | 98 | 88 | 10 | 0x82d4a8c | SHRINK | refused (SHRINK) opt-z 90 (no fit) |
| 0x82d52e8 | 78 | 60 | 18 | 0x82d5324 | SHRINK | refused (SHRINK) opt-z 64 (no fit) |
| 0x82d591c | 70 | 68 | 2 | 0x82d5960 | SHRINK | refused (SHRINK) opt-z 68 (fits) |
| 0x82d5f30 | 142 | 96 | 46 | 0x82d5f90 | RESIDUE | refused (RESIDUE) opt-z 140 (no fit) |
| 0x82ddb98 | 62 | 44 | 18 | 0x82ddbc4 | TRUNCATE | PLACED (truncated at G) |
| 0x82de130 | 66 | 60 | 6 | 0x82de16c | SHRINK | refused (SHRINK) opt-z 64 (no fit) |
| 0x82de568 | 150 | 128 | 22 | 0x82de5e8 | SHRINK | refused (SHRINK) opt-z 144 (no fit) |
| 0x82de898 | 426 | 332 | 94 | 0x82de9e4 | RESIDUE | refused (RESIDUE) opt-z 404 (no fit) |
| 0x82e5cb0 | 354 | 280 | 74 | 0x82e5dc8 | RESIDUE | refused (RESIDUE) opt-z 344 (no fit) |
| 0x82e5e74 | 136 | 124 | 12 | 0x82e5ef0 | SHRINK | refused (SHRINK) opt-z 128 (no fit) |
| 0x82e6840 | 78 | 54 | 24 | 0x82e6876 | SHRINK | refused (SHRINK) opt-z 72 (no fit) |
| 0x82f7d78 | 112 | 60 | 52 | 0x82f7db4 | RESIDUE | refused (RESIDUE) opt-z 112 (no fit) |
| 0x82f7fec | 220 | 160 | 60 | 0x82f808c, 0x82f80b8 | RESIDUE | refused (RESIDUE) opt-z 216 (no fit) |
| 0x82fcedc | 96 | 76 | 20 | 0x82fcf28 | SHRINK | refused (SHRINK) opt-z 96 (no fit) |
| 0x8339684 | 370 | 280 | 90 | 0x833979c | TRUNCATE | PLACED (truncated at G) |
| 0x833a06c | 248 | 176 | 72 | 0x833a11c | RESIDUE | refused (RESIDUE) opt-z 244 (no fit) |
| 0x833cfc4 | 120 | 92 | 28 | 0x833d020 | RESIDUE | refused (RESIDUE) opt-z 110 (no fit) |
| 0x833d9ee | 64 | 46 | 18 | 0x833da1c | TRUNCATE | PLACED (truncated at G) |
| 0x833e464 | 66 | 48 | 18 | 0x833e494 | SHRINK | refused (SHRINK) opt-z 64 (no fit) |
| 0x833fa28 | 58 | 56 | 2 | 0x833fa60 | SHRINK | refused (SHRINK) opt-z 52 (fits) |
| 0x834615c | 84 | 60 | 24 | 0x8346198 | SHRINK | refused (SHRINK) opt-z 82 (no fit) |
| 0x8346874 | 214 | 136 | 78 | 0x83468fc | RESIDUE | refused (RESIDUE) opt-z 196 (no fit) |
| 0x8346e0c | 124 | 104 | 20 | 0x8346e74 | SHRINK | refused (SHRINK) opt-z 124 (no fit) |
| 0x83484c0 | 134 | 116 | 18 | 0x8348534, 0x8348542 | SHRINK | refused (SHRINK) opt-z 116 (fits) |
| 0x834ae68 | 98 | 60 | 38 | 0x834aea4 | RESIDUE | refused (RESIDUE) opt-z 96 (no fit) |
| 0x834b6d0 | 62 | 44 | 18 | 0x834b6fc | SHRINK | refused (SHRINK) opt-z 62 (no fit) |
| 0x83536a4 | 378 | 312 | 66 | 0x83537dc | RESIDUE | refused (RESIDUE) opt-z 352 (no fit) |
| 0x8355214 | 166 | 124 | 42 | 0x8355290 | RESIDUE | refused (RESIDUE) opt-z 148 (no fit) |
| 0x83555cc | 154 | 116 | 38 | 0x8355640 | TRUNCATE | PLACED (truncated at G) |
| 0x8358b58 | 64 | 62 | 2 | 0x8358b96 | SHRINK | refused (SHRINK) opt-z 64 (no fit) |
| 0x8359d14 | 68 | 48 | 20 | 0x8359d44 | SHRINK | refused (SHRINK) opt-z 64 (no fit) |
| 0x835c4fc | 92 | 56 | 36 | 0x835c534 | RESIDUE | refused (RESIDUE) opt-z 84 (no fit) |
| 0x835e2b0 | 114 | 56 | 58 | 0x835e2e8 | RESIDUE | refused (RESIDUE) opt-z 96 (no fit) |
| 0x835e978 | 74 | 64 | 10 | 0x835e9b8 | TRUNCATE | PLACED (truncated at G) |
| 0x835ea44 | 100 | 64 | 36 | 0x835ea84, 0x835ea9c | RESIDUE | refused (RESIDUE) opt-z 80 (no fit) |
| 0x835ead4 | 74 | 72 | 2 | 0x835eb1c | SHRINK | refused (SHRINK) opt-z 68 (fits) |
| 0x8361334 | 196 | 160 | 36 | 0x83613d4 | RESIDUE | refused (RESIDUE) opt-z 184 (no fit) |
| 0x8361ab4 | 190 | 156 | 34 | 0x8361b50 | RESIDUE | refused (RESIDUE) opt-z 192 (no fit) |
| 0x836258c | 92 | 60 | 32 | 0x83625c8 | RESIDUE | refused (RESIDUE) opt-z 88 (no fit) |
| 0x8362708 | 132 | 72 | 60 | 0x8362750 | RESIDUE | refused (RESIDUE) opt-z 128 (no fit) |
| 0x8363000 | 258 | 236 | 22 | 0x83630ec | SHRINK | refused (SHRINK) opt-z 256 (no fit) |
| 0x836341c | 394 | 388 | 6 | 0x83635a0 | TRUNCATE | PLACED (truncated at G) |
| 0x836382c | 186 | 176 | 10 | 0x83638dc | SHRINK | refused (SHRINK) opt-z 168 (fits) |
| 0x8364e20 | 74 | 56 | 18 | 0x8364e58 | SHRINK | refused (SHRINK) opt-z 78 (no fit) |

## §gates

- (a) All counts re-derived from raw artefacts in this run:
  population/refusals from the ON build's report.json;
  classification from classification.json (programmatic);
  boot figures from boot.json files (ms-scratch/bootleg,
  bootleg-ctrl) and LO's stock-boot.json.
- (b) test_lw.py 21/21 before and after the recovery change;
  OFF standing segment sha reproduced before and after.
- (c) Truncated-placement set from the recovered build's
  report.json equals the classification's TRUNCATE set exactly.
- (d) Name scrub: this file and classification.json grepped
  against the pattern in ~/workspace/.scrub-name: 0 hits.
- (e) Ledger untouched by MS-A; no adjudication payload is
  delivered (no ledger rows need placement facts appended —
  the truncated placements are build-report facts, and the
  boot leg failed, so no placement standing is asserted).
  Nothing published, nothing flashed.

## 6. Where Phase 1 stops

Done: guard landed on origin/main; classification of all 221
published + checkpointed; TRUNCATE recovery implemented,
landed, 15/15 recovered; boot leg run on the recovered set
and on the pre-MS control.
Open, named: (i) 206 contained refusals remain (84 SHRINK +
122 RESIDUE) — recovery needs per-record restatement under a
working adjudication gate; first unblock the ae2run admission
(parity sample too small in this tree) or gate from a tree
whose daemon admits, then take SHRINK in overshoot order.
(ii) The boot divergence at cycle 4,132,248 must be bisected
over the pre-existing 180 placed set (LO precedent) before
any v5 package claim; it is independent of the truncated 15.
