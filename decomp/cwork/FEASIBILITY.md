# Phase 1 feasibility — can C byte-match the S865 CM4 image?

Task AE, 2026-12-13. Destined for `decomp/` (filed in `cwork/`
while Task AD consolidates the tree). Question: the promoted set
is 999 byte-identical functions, essentially all assembly leaves,
because the programme byte-matches with GNU `as` and GCC was known
not to reproduce ARM Compiler codegen. The end goal — a custom
firmware that compiles from source — needs C. This phase asks:
**is byte-matching C achievable, with which compiler, for which
function shapes?**

## Bottom line

- **armclang (Arm Compiler 6) could not be obtained licence-cleanly
  in this environment.** Arm's own install guide states the
  standalone download comes from the Product Download Hub
  "(requires login)", and the compiler is licence-managed. Per the
  task rule, that route was stopped — no account was created, no
  EULA accepted. Keil MDK and Arm Development Studio have the same
  account + licence gate; armcc 5 (DS-5 era) is EOL and not offered
  at all. **This is the blocker for the decisive experiment.**
- **A fresh multi-compiler experiment could not be executed at
  all**: during this session the VM's exec sandbox denied every
  content write (`EPERM` on `write()` — files can be created but
  not written, in `/tmp`, home, and workspace alike; `gcc` cannot
  even create its temp files). Verified independently by a second
  session. This also blocked downloading the one licence-clean
  LLVM candidate (below). File writes through the file tools work,
  which is how this report and the staged sample exist.
- **Salvaged evidence is real, if narrower than planned**: the
  tree already held compiled C-candidate artefacts from earlier
  sessions (`decomp/build/*.bin`). Byte-comparing them against the
  image gives a genuine GCC 13.2.1 result set: **13 distinct
  functions, 9 byte-identical at `-Os` — but the matches are
  shape-concentrated** (straight-line bodies ≤ 24 B, plus one
  register-pinned loop). Every non-trivial body failed on length
  and/or encoding. GCC byte-match is a per-function shape lottery,
  not a codegen-family match.
- The full experiment is **staged and ready to run**: a 30-function
  stratified sample (`cwork/sample/sample.json`; 18 new readable-C
  candidates authored from the original disassembly) and a
  multi-compiler probe tool (`cwork/tools/cprobe.py`: GCC 13.2.1,
  GCC 15.2.1, system clang, LLVM-ET-Arm clang × `-Os/-O2/-O1/-O0`,
  object + VMA-link modes, Unicorn semantic fallback). The moment
  exec writes work again, this is the first run.

## 1. Compiler fingerprint — refined, still family-level

The raw FOTA image carries **no compiler banner strings** (ARM
Compiler embeds none — neutral evidence) and no `.ARM.attributes`
(those live in the ELF, which we do not have). Idiom census over
the 999 promoted functions (93,754 instructions, capstone):

| Idiom | Count | Note |
|---|---|---|
| PC-relative literal loads | 5,863 | dominant constant materialisation |
| `movw` | 900 | present but minority vs pool loads |
| IT-family (`it/itt/itte/ittt/...`) | 778 | dense predication |
| `cbz`/`cbnz` | 2,029 | |
| `pop {..., pc}` returns | 236 | vs `ldr pc, [sp], #4` only 12 |
| `tbb`/`tbh` jump tables | 66 | |
| `bl` | 7,858 | |

Verdict: consistent with the established ARM Compiler family
fingerprint; **armcc 5 vs armclang 6 is not decidable from the raw
image alone**. The only reliable discriminator is compiling known
functions with AC6 and comparing — which is precisely the blocked
experiment. Any stronger claim from idioms alone would be
guesswork.

## 2. Acquisition attempts

| Route | Result |
|---|---|
| Arm Compiler for Embedded standalone (Product Download Hub) | **Blocked**: download "requires login" (Arm install guide, learn.arm.com/install-guides/armclang); compiler is licence-managed (UBL/FlexNet). Stopped per task rule — no account, no EULA. |
| Keil MDK / Arm Development Studio | Same account + licence gate. Not pursued past confirming the gate. |
| armcc 5 (legacy, DS-5) | EOL; no current official download route exists. |
| LLVM Embedded Toolchain for Arm 19.1.5 (ARM-software GitHub, open source, no account) | Identified as the licence-clean candidate: `LLVM-ET-Arm-19.1.5-Linux-x86_64.tar.xz` (187,015,664 B) + newlib overlay, sha256 assets published. **Download attempted via `gh` (plain HTTPS is proxy-blocked in this VM) — the write fault left 0-byte files.** Not installed. |
| System clang 23.1.8 | Present (`/usr/bin/clang`). An LLVM data point, but compilation is blocked by the same write fault. |
| GCC 13.2.1 / GCC 15.2.1 | Present (decomp-tools / mp-build). Blocked for *new* compiles by the write fault; prior artefacts usable (below). |

## 3. The GCC baseline — measured from on-disk artefacts

13 distinct functions have real GCC 13.2.1-compiled C candidates in
`decomp/build/` (compiled in earlier sessions, byte-compared
against the image in this session). Full per-opt data is in
`cwork/sample/sample.json` (Group A).

| Function | Size | Shape | GCC 13.2.1 result |
|---|---|---|---|
| scatter_copy (hand-written C, register-pinned) | 16 | word loop, private r1/r2/r3 convention | **-Os PASS** |
| scatter_copy (Ghidra-view C of same fn) | 16 | same | -Os FAIL (15/16 B differ) |
| ret_const_0 ×5 | 4 | return constant | **-Os PASS** |
| struct_init_fields | 18 | straight-line stores | **-Os PASS** |
| leaf_eors_and_movs_cbnz | 24 | straight-line logic | **-Os PASS** |
| field32_store_off0x10 | 6 | single store | **-Os PASS** |
| nvdm_cksum_section | 66 | loop + arithmetic | FAIL all opts (38–114 B vs 66 B); **semantic PASS 320/320** |
| leaf_ldr_ldrh_cbz_ldrh | 16 | load/branch leaf | FAIL all opts (-Os: 20 B, 14/16 overlap bytes differ — encoding-class) |
| word_copy_loop | 22 | loop | FAIL all opts; candidate C also **semantically wrong** (Task Q: original leaves `r0 = arg1 + 3`, hidden by the Ghidra signature — an authorship failure, not a compiler failure) |

Reading:

1. **9/13 byte-match at -Os**, but 8 of the 9 are ≤ 24 B
   straight-line bodies. This is the trivial tail of the
   distribution, not evidence GCC matches the toolchain family.
2. **Authorship matters as much as compiler**: the same function
   (scatter_copy) matches when hand-written with register pinning
   and fails from the decompiler-shaped C. Private register
   conventions are common in this image's helper layer.
3. **Failure classes are distinct**: length divergence
   (nvdm_cksum — GCC unrolls/schedules differently at every opt
   level), encoding-class divergence (leaf_ldr_ldrh_cbz_ldrh —
   right shape and length class, wrong encodings), and wrong-C
   (word_copy_loop). An LLVM-family compiler is expected to move
   the encoding-class failures specifically; that is the
   hypothesis the blocked experiment tests.
4. The one mid-size failure with a *correct* C body
   (nvdm_cksum_section) is already **C-semantic** by the
   programme's ground-truth harness (320/320) — the tier system
   has a real occupant, not just a definition.

## 4. What Phase 2 therefore looks like

Pipeline: `cwork/tools/cprobe.py` implements the loop — candidate
C → compile (4 compilers × 4 opt levels) → object-section or
VMA-linked extraction (the `ext_<addr>` binding route the
pipeline already proves) → byte-compare → mismatch classification
→ Unicorn semantic check for the C-semantic tier → per-function
tier record (C-byte / C-semantic / asm). The gate standard is
unchanged: a function changes form only on a passing proof;
failures stay asm and are logged with the class above.

Sample: `cwork/sample/sample.json` — 30 functions: the 13 Group A
functions with measured GCC results, plus 18 Group B candidates
authored for this phase from the original disassembly (RHO /
connection-manager / AWS high-interest set, the ULTRA-touched
stock forms, a TBH jump-table dispatcher, stack-descriptor
construction — the shapes the programme actually works with, not
just the easy tail). Group B is **staged, unverified** — it is the
probe's first input, not a conversion result.

Projection (explicitly an estimate from Group A + the size
distribution of the 999: 519 under 32 B, 170 at 32–127 B, 89 at
128–511 B, 221 ≥ 512 B; 481 leaf / 518 non-leaf):

- **GCC alone**: C-byte for the trivial subset — plausibly
  35–50 % of the 999 (most sub-32 B straight-line bodies),
  C-semantic for most of the remainder via the Unicorn harness,
  asm residue for jump-table dispatchers, register-convention
  helpers that resist pinning, and functions whose semantics are
  not yet correctly understood (word_copy_loop class).
- **If an LLVM-family compiler (LLVM-ET now, armclang if a licence
  ever exists) matches the family codegen**, the encoding-class
  failures flip to C-byte and the C-byte share rises sharply —
  that single experiment reprices the whole programme, which is
  why it stays at the top of the queue.
- Either way the tree becomes **C-first**: C-semantic is a
  legitimate end-state tier for functions whose bytes cannot be
  reproduced, provided the file says so and the proof is on
  record — that is the honest version of "a C source tree", as
  opposed to asm leaves wearing C filenames.

## 5. Blockers, stated plainly

1. **armclang**: account + licence wall (Arm's own documentation).
   Needs a human decision (an Arm account / licence) — not
   work-aroundable within the rules.
2. **Exec write fault (this session)**: all content writes from
   shell processes return EPERM. Blocks every compile and the
   LLVM-ET download. When it clears, run, in order:
   `gh release download release-19.1.5 -R
   ARM-software/LLVM-embedded-toolchain-for-Arm` (assets in §2),
   install to `decomp-tools/llvm-et-arm-19.1.5/`, then
   `python3 decomp/cwork/tools/cprobe.py --manifest
   decomp/cwork/sample/sample.json --semantic`.
3. Until then, **zero Phase-2 conversions are claimed**. The
   census is unchanged: 999 byte-identical asm functions,
   1 C-semantic (nvdm_cksum_section), 2 `.c` files in `src/`.

---

## Addendum (Task AE2, 2026-12-13): Phase 2 has run

The proof ladder ran over the full 30-function sample plus a
139-function bulk tranche of small promoted leaves. Measured
results, per-compiler rates, the LLVM-ET verdict (it did not
flip the encoding-class failures, with two narrow exceptions),
the revised projection (C-byte 45–60% of the 999), and the
cwork data-loss incident and recovery are recorded in
`decomp/cwork/RESULTS.md`. Census after AE2: of the 999,
150 C-byte + 12 C-semantic converted, 3 proven asm with
reasons, 834 not yet attempted.
