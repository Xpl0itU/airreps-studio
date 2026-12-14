# DSP0 Full Instruction Census — AB157x (S865 primary)

Route E step 1, specced in `docs/firmware-dev-loop.md` §3.7. This
census replaces the §3.1 pilot's listing-based sample with a seeded,
full-coverage decode of the DSP0 main image and all 11 embedded ELF
DSOs, audited byte by byte. All work is the maintainer's local
analysis; no firmware was modified or executed on hardware.

**Decoders.** Ghidra 11.4.2 (Xtensa:LE:32:default) is the reference
decoder. Capstone 6.0.0 (`CS_ARCH_XTENSA`, new in the 6.x line —
obtained and used, §6) is the independent second decoder. A third,
deliberately minimal pass ("density completion") patches the one
place both decoders are blind (§5). Neither Ghidra's Sleigh model
nor Capstone's LLVM-derived backend contains *any* HiFi AE
instruction definitions (verified: zero `ae_` strings in
`xtensa_le.sla`; Capstone's Xtensa is the LLVM base-ISA port) — so
the AE question is settled by coverage and encoding-space arguments,
not by trusting a decoder's silence (§4).

---

## 1. Headline verdicts

1. **Zero AE instructions.** Across 100,919 reference-decoded
   instructions (Ghidra) — 127,923 in the merged union — there is
   not one `AE_*` (HiFi audio-extension) instruction, in the main
   image or in any DSO, including the audio modules (INS/compander,
   echo cancellation, EQ, PEQ). The DSP firmware's arithmetic is
   base Xtensa + MAC16 + single-precision FP. §4 gives the bounded
   unknowns this verdict rests on.
2. **The §3.8 fallback trigger is NOT met.** The trigger fires at
   ">150 distinct AE mnemonics with no hot subset". The census
   finds **0 distinct AE mnemonics**. Renode (Route C) promotion is
   not indicated; Route E (custom used-subset interpreter)
   proceeds, and its planned "AE tranches" phase is empty. The
   real completeness gap is elsewhere: an unmodelled slice of the
   *code-density* space (§5).
3. **Coverage.** Every byte of every code region is classified
   (instruction / data / capstone-only candidate / undecided, with
   undecided runs content-tagged). The undecided residue that could
   plausibly be code is bounded at ≈3.6 % of corpus bytes
   (18.7 KB of 521.5 KB), spot-checked as mostly data in shifted
   alignment and mid-function base-ISA fragments (§3).
4. **The pilot's "~14k instructions expected in DSO #0" assumption
   was wrong.** DSO `.text` sections carry large embedded data
   tables; DSO #0's 35,193-byte `.text` holds ≈5.5k instructions,
   not 14k. The pilot's "coverage gap" was mostly data, not missed
   code — with one real exception (§5).
5. **S705's DSP0 is the same build as S865's.** The two 688,128-byte
   segments differ in exactly **7 bytes**, all inside the build
   timestamp string in the segment tail (`2026/10/12 15:38:37` vs
   `2026/06/15 15:00:24`, GMT +08:00). One census serves both
   models. S605's DSP0 is a genuinely different build (345,916 of
   370,700 main-region bytes differ).

---

## 2. Method

**Seeds** (`scripts/prep_seeds.py` → `tables/seeds/`). Main image:
the decomp track's 2,756-function list, the 11 ANC-path functions, a
raw ENTRY(a1) byte-pattern scan (2,085 candidates), and a static
pointer scan — every aligned word in the segment whose value, under
each proven runtime-view delta (+0x08014000, +0x08010000,
+0x841F0000), lands in the code region (3,905 address-taken
targets: vtables, callback tables, registration structs). DSOs: ELF
entry points, prior Ghidra function lists, `.ctors`/`.dtors`
contents, RELA addends (163–244 per DSO), a pointer scan of every
PROGBITS section, and an ENTRY-pattern scan of `.text`.

**Decode.** Ghidra: seeded disassembly of every seed not yet
decoded, functions created at ENTRY seeds, then fixpoint-following
of flow references into undecoded region bytes
(`scripts/CensusFull.java`). Capstone: independent recursive-descent
walk per function seed (fallthrough + branch/call targets, callees
registered not absorbed) plus a linear-sweep fill mirroring
Ghidra's body disassembly (`scripts/capstone_census.py`). Merge
(`scripts/merge_census.py`): Ghidra wins on conflict; Capstone-only
instructions that overlap nothing Ghidra claims are kept as a
separate *candidate* class; literal-pool bytes are claimed from
L32R targets recomputed from the encodings; every remaining byte is
an audited undecided run (`scripts/audit_census.py`).

**Regions.** Main image: file offsets [0, 0x5A80C) of the DSP0
segment (the header/vector area [0, 0x120) is reported inside that
span; the decomp census region proper is [0x120, 0x5A80C)). DSOs:
each ELF's `.text` (Ghidra space = 0x10000 + vaddr). The pilot's
87,599-instruction listing is reconciled: it counted a whole-program
listing of the raw segment import (97,767 instructions in the
current project state, including ≈12.6k decoded over the embedded
ELF area); the region-scoped reference count is 85,183.

---

## 3. Coverage

Reference = Ghidra. "Accounted" = instruction (Ghidra) + data
(literal-pool claims + Ghidra-defined data) + Capstone-only
candidate code. "Possible code" is a deliberately generous upper
bound: undecided runs that contain an ENTRY pattern or that a
density-completion sweep can consume >80 % of — spot checks (§4)
show even this overstates.

| Image | Region B | Ghidra insns | Merged insns | Insn B % | Accounted % | Undecided B | …likely data | …possible code |
|---|---|---|---|---|---|---|---|---|
| main_s865 | 370,700 | 85,183 | 102,713 | 59.98 | 81.53 | 68,462 | 54,337 | ≤14,125 |
| dso00 | 35,193 | 4,467 | 5,455 | 33.50 | 41.16 | 20,707 | 20,668 | 39 |
| dso01 | 15,017 | 2,979 | 3,831 | 50.51 | 66.24 | 5,070 | 4,768 | 302 |
| dso02 | 5,273 | 324 | 591 | 16.39 | 29.81 | 3,701 | 3,605 | 96 |
| dso03 | 3,437 | 612 | 763 | 47.16 | 59.94 | 1,377 | 695 | 682 |
| dso04 | 5,817 | 427 | 722 | 19.27 | 32.18 | 3,945 | 3,857 | 88 |
| dso05 | 8,633 | 1,257 | 1,504 | 38.09 | 47.78 | 4,508 | 4,464 | 44 |
| dso06 | 26,809 | 1,683 | 2,247 | 16.64 | 22.98 | 20,649 | 19,713 | 936 |
| dso07 | 37,377 | 4,077 | 7,598 | 28.48 | 55.61 | 16,592 | 14,909 | 1,683 |
| dso08 | 4,441 | 511 | 834 | 29.45 | 48.98 | 2,266 | 1,615 | 651 |
| dso09 | 7,481 | 1,195 | 1,326 | 41.76 | 46.40 | 4,010 | 3,925 | 85 |
| dso10 | 1,361 | 204 | 339 | 38.87 | 68.33 | 431 | 431 | 0 |
| **DSO total** | **150,839** | **15,736** | **25,210** | | | **91,248** | **86,642** | **4,606** |

Per-run detail (every undecided run, with content tags) is in
`tables/coverage_<image>.tsv`; per-image histograms in
`tables/histogram_<image>.tsv` (merged) and
`tables/histogram_ghidra_<image>.tsv` (reference-only).

Reading the low DSO "accounted" numbers correctly: the undecided
DSO bytes are overwhelmingly *embedded data inside `.text`* — the
audit finds no ENTRY patterns and no sweep-decodable structure in
them (e.g. DSO06's largest run: 3,301 bytes, entropy 7.2, zero
ENTRY patterns in 3.3 KB — compiled windowed-ABI code cannot look
like that; it is table data, consistent with an echo-canceller's
coefficient/program tables living in the text segment). Of all DSO
`.text` bytes, at most 3.1 % could still be undecoded code.

---

## 4. The AE inventory — and exactly what "zero" rests on

`tables/ae_inventory.json` has the per-image detail. Summary:

- **`ae_*` mnemonics: 0**, in every decoder output, every image.
  There is no AE population, so there is no hot subset to identify;
  the ANC/audio paths execute none (§7).
- **Bounded unknown 1 — the unmodelled density class (`dens?`):**
  2,395 merged instructions on the S865 set (1,429 main + 966 DSO)
  whose encodings sit in the 16-bit code-density major space
  (op0 ∈ 8..D) but match no density instruction either decoder
  knows. Their *length* (2 bytes) is architectural — instruction
  length is decided by the first byte's op0 — and §5 proves by
  case study that they occur in-flow in real code. They **cannot
  be AE**: every HiFi AE format is a 24-bit RRR/RRI encoding; the
  density major space is exclusively the base-ISA Code Density
  option. This class is a base-ISA completeness gap in the free
  decoders (and now a named Route E work item), not hidden AE.
- **Bounded unknown 2 — `cust0`/`cust1`/`FLIX`:** Ghidra's
  placeholders for TIE/custom space: 10 + 5 + 17 occurrences in the
  main image (addresses in `raw/ghidra/main_s865.insns.tsv`), 63 in
  the whole corpus. These 3-byte slots are the only decoded
  positions where a config-specific encoding could hide behind a
  generic name; they are enumerated, few, and none sits in the ANC
  control path or the DSO audio hot paths.
- **Bounded unknown 3 — undecided possible-code residue:**
  ≤14,125 B (main) + ≤4,606 B (DSOs). Spot checks: the largest
  main-image candidate (0x568C1, 679 B) decodes as a coherent
  base-ISA fragment (a mid-function island whose ENTRY head lies in
  decoded territory — no AE); another (0x1555C) is data that only
  "decodes" in a shifted alignment. No undecided run anywhere
  contains an ENTRY-headed function that both decoders missed
  *and* that pattern-scans can see.
- **Task AV addendum (post-census identifications):** two RRR-space
  families that sat in the decoders' undecoded population are now
  characterised. (a) The family at op1=0xB/op2=0xE with
  bits[15:12]=1 (words 0xEB1ss t0; 11 in-flow sites in the S865
  main image by flow-disciplined recount) is **identified and
  implemented** as the vendor TIE return-address rotation insert
  (`movra`: `a_t := (a_t & 0x3FFFFFFF) | ((a_s & 3) << 30)`) —
  it leaves the unknown population; proof in
  `docs/xtensa-execution.md`. (b) The MAC16-space family
  (op2=6, op1∈{0,2}, plus sibling op2=4/op1=0; ~47 in-flow
  (op2=6, op1=0) sites in the S865 main image by the same
  recount) is **characterised but not settled**: unallocated in
  the complete stock MAC16 map (Ghidra Sleigh + LLVM TableGen +
  ISA tables), an LDINC-role streaming-pointer op in MAC
  kernels, M-register target/increment unpinned. It stays
  faulting in the core. Neither family is AE (both are 24-bit
  RRR forms in base/MAC16 space, and the AE verdict above is
  unaffected).
- **Task BG addendum (density-group r=8/r=9 narrowed, not
  settled):** a flow-disciplined recount (recursive-descent
  walk; S865 seeded from the Ghidra function list, S605 from
  entry-pattern and pointer scans) finds 109 r=8 / 72 r=9
  in-flow sites in the S865 main image and 138 r=8 / 100 r=9
  in the S605 main image. Cross-site constraint analysis
  proves both sub-opcodes are **unary halfword-domain
  register operations, `a_t := f(a_s)`**: destination is a_t
  (dead-write refutation at the file 0x32834 wrapper family
  and the file 0xF0D0/0xF1C0 classifier tails), neither
  reads a_t's old value (unwritten-window-scratch site at
  file 0x29CE4), and neither is a load/store through either
  field (file 0xF07C read-modify-write site; Task AC's
  exclusions extended corpus-wide). The exact `f` is not
  settled: the surviving candidates are the halfword
  extension pair {sign-extend-16, zero-extend-16} (tilts:
  r=8 → sign, r=9 → zero) and the saturation pair
  {clamp-to-int16, clamp-to-uint16}; no site discriminates
  wrap-vs-saturate or the assignment decisively, and a
  scratch-implementation boot differential under both
  assignments produced identical trajectories (boot
  advances 399,892 → 466,853 instructions past the r=8
  wall at XIP 0x0804A7D2, stopping at RAM 0x046829E8),
  so the boot does not discriminate either. Both stay
  `dens?` and keep faulting; the settling observation is
  named in `docs/xtensa-execution.md` (Task BG entry
  under the TIE density group).
- **Task CC addendum (FP RRR row — maddn.s/divn.s):** a
  row census over the classified streams (this census's
  coverage tables; `tools/maddn_census.ts`). S865 class-1
  (Ghidra) stream re-decodes exactly (85,183 instructions,
  0 inexact runs) and its FP row holds only round.s 89,
  add.s 21, sub.s 4, ufloat.s 2, mul.s 2, mov.s 1,
  madd.s 1 — no maddn/divn and no step-family seed
  (div0/recip0/sqrt0/rsqrt0/nexp01/mksadj/mkdadj/
  addexp) anywhere; the same seeds are absent from the
  S605 stream and from all eleven DSO histograms.
  maddn.s sites admitted under extent verification
  (decode from the Ghidra extent start reaches a return,
  no `ill`, bytes only in classes 1|3): S865 exactly two
  — 0x0805D946 (word 0x6A7540, the configuration getter;
  Ghidra's extent even under-runs its true body by
  5 bytes because Ghidra cannot decode the word) and
  0x0803E364 (word 0x6A5A30). S605 (class-3 stream,
  70,718 instructions): three — 0x0805FCD6 (the getter,
  byte-identical body, same word), 0x0803FE34 (word
  0x6A5A30, the analogous function), 0x08022B14 (word
  0x6AF740). At every site the operands are live-in and
  the result is never read — all dead. divn.s has no
  admitted site in either image: its S865 class-3
  decodes (68) are dominated by repeated constant words
  (0x7A5C00 ×44, 0x7AB000 ×14) and a raw any-alignment
  scan finds 535 pattern words (0x7A5C00 ×207) — a
  data-table background, not code. Verdict in
  `docs/xtensa-execution.md` (Task CC): maddn.s
  narrowed to named formula candidates, not settled,
  stays unimplemented.
- **`ill` is a non-signal:** 843 merged `ill` decodes, of which
  ≥833 are the byte pattern `000000` — zero padding swept by
  Capstone (Ghidra decodes a few dozen genuine ILL slots, mostly
  in the vector/padding area). ILL is not a used instruction in
  this firmware's compiled code.

**Verdict, precisely:** the firmware *as classified byte-by-byte
— with the bytes that could plausibly be undecoded code bounded
at 3.6 % of the corpus, enumerated run-by-run and spot-checked —
contains no HiFi AE instructions. If AE code exists
at all, it can only hide inside the enumerated possible-code
residue or behind the 63 cust/FLIX slots — both listed byte-for-byte
in the tables, both small enough to resolve by hand if a future
hardware trace ever points at them.

---

## 5. Case study: the density blind spot (DSO00 @ 0x3A6D)

Both decoders halt at DSO00 vaddr 0x3A6D, mid-function, on bytes
`ED 29 2D` after a clean 0x42-byte prologue both agree on. Hand
analysis against the ISA density map (fileformats.org's Xtensa
tables, objdump-confirmed there): op0 = 0xD puts the encoding in
the 16-bit density space, but the field pattern matches none of
the architected density instructions (MOV.N / RET.N / RETW.N /
BREAK.N / NOP.N / ILL.N). Treating it as an opaque 2-byte
instruction restores a coherent 53-instruction stream (sane
stores, branches, calls) where the strict decoders stranded the
whole function body — and the same completion pass raises DSO00
from 2,888 to 4,799 decoded instructions, DSO07 from 3,269 to
7,254. Two further identifications fell out of the same work:
`3D F0` is NOP.N (hand-decoded; Ghidra knows it, Capstone does
not), and Capstone's `ill` on `000000` is zero padding. The
`dens?` population's field patterns are diffuse (no single
dominant pattern), consistent with a small config-specific
density extension plus sweep noise at the margins; identifying
each pattern against a Cadence-config objdump remains open
work — it is *not* on Route E's critical path, because the
interpreter can implement the class as soon as the patterns are
named, and the census tables enumerate every occurrence.

---

## 6. Cross-decoder validation

Capstone 6.0.0 was installed (`pip install --pre "capstone>=6.0.0a1"`
→ 6.0.0; `CS_ARCH_XTENSA` present) and run as a full second census,
not a sample. Agreement at common instruction starts:

| Basis | Images | Length agreement | Mnemonic agreement |
|---|---|---|---|
| Capstone strict vs Ghidra | main | 100.0 % (55,340 common) | 99.88 % |
| Capstone strict vs Ghidra | DSOs | 99.6–100 % | 98.4–99.8 % |
| Capstone + density completion vs Ghidra | main | 100.0 % (78,667 common) | 97.72 % |
| Capstone + density completion vs Ghidra | DSOs | 99.7–100 % | 93.3–98.0 % |

Length agreement ≈100 % means the two independent decoders
(Ghidra's Sleigh model; LLVM-derived Capstone) place instruction
boundaries identically wherever both decode — the census's
instruction map is not one decoder's artefact. Residual mnemonic
disagreements are naming variants (e.g. Capstone `lsip` vs Ghidra
`lsiu` for an FP load) and the §5 blind spot. Hand-decode spot
checks against the published ISA tables verified the branch/call
target conventions both decoders use, the NOP.N identification,
and the density length rule (§5).

---

## 7. The ANC / audio paths specifically

- The 11 known ANC-path functions (`tables/anc_functions.tsv`) are
  small control functions, 7–149 instructions each, **pure base
  ISA** (loads, moves, indirect calls, branches) with a single
  `mul16s` in each of the four coefficient-setter stubs
  (0x2B0D8/0x2B0FC/0x2B120/0x2B148). No AE, no FP, no `dens?`.
  The stream-framework init at 0x53368 (the function that reaches
  the runtime vtable at DSP RAM 0x045451F0) is likewise 50
  base-ISA instructions.
- The per-frame filter callback behind that vtable is registered
  at runtime from a structure built in DSP RAM (anc-audio-interface
  .md §1.2) — it is *not statically enumerable*, and this census
  does not pretend otherwise. What the census does bound is its
  hiding place: it must live in the decoded code (whose histograms
  are AE-free) or in the §4 possible-code residue (≤3.6 % of
  bytes, enumerated). The registration-trap step already specced
  in the audio-interface doc remains the way to name it exactly.
- The audio DSOs (05 INS/compander, 06 echo cancellation, 07 EQ,
  10 PEQ) decode to base ISA + MAC16 + FP only. Their hot kernels
  are built from `loop`-guarded MAC16/FP sequences — the Vectra-era
  `mul.ad.lh`/`umul.aa.ll` trace from the pilot is the closest
  thing to exotic arithmetic in the corpus (single occurrences).

---

## 8. XCHAL-style config fingerprint (from decoded evidence)

Full table with per-option instruction evidence:
`tables/config_fingerprint.json`. Headline (main image; DSOs
corroborate):

| Option | Used | Evidence sketch |
|---|---|---|
| WINDOWED (ENTRY/RETW/ROTW) | **yes** | entry 2,061, retw.n 2,610 (Ghidra main-image counts) |
| Code DENSITY | **yes** | .n forms are the corpus's largest class |
| Zero-overhead LOOPS | **yes** | loop/loopnez/loopgtz, 1,026 corpus |
| MUL32 / MUL32_HIGH | **yes / yes** | mull; muluh + mulsh both present |
| DIV32 | **yes** | quou/quos/remu/rems all present |
| MUL16 / MAC16 | **yes / yes** | mul16s/mul16u; mul./mula./ldinc family (sparse) |
| S32C1I atomics | **yes** | s32c1i present |
| FP coprocessor (CP0, single) | **yes** | 39 FP mnemonics; add.s/divn.s/round.s… |
| FP DIV / SQRT / RSQRT singles | **no** | no div.s/sqrt.s/rsqrt.s; division via divn.s steps (70 in main) |
| BOOLEAN registers | **yes** | andb/orb/movt/movf/bt/bf + any4/all8 |
| MINMAX / SEXT / CLAMPS / NSA / ABS | **yes** | all present |
| MMU/TLB ops | **yes** | witlb/wdtlb/ritlb in reset code |
| EXTERN_REGS (RER/WER) | **yes** | rer/wer present |
| Cache ops | **yes** | ipfl/dpfw/dhw/ihi family present |
| DEBUG (BREAK) | **yes** | break present |
| Coprocessors beyond CP0 | **none evidenced** | no CP1+ ld/st, no AE register ops |
| **HiFi AE extension** | **no** | §4 |
| NUM_AREGS | 32 or 64 | not decidable from an instruction census |

This is a *custom Airoha configuration* in the HiFi-Mini class by
marketing name, but the instruction evidence describes it
precisely: a windowed, density, loops, full multiply/divide,
MAC16, FP-without-divide-singles Xtensa with **no AE unit in use**.

---

## 9. Route E tranche plan (sized by this census)

Corpus = S865 set (main + 11 DSOs), merged histograms
(`tables/tranches.tsv`; groups overlap where a mnemonic serves
two roles — implementation is per-mnemonic, counted once):

| Order | Tranche | Corpus insns | Distinct mnemonics | Notes |
|---|---|---|---|---|
| 1 | Windowed ABI + control flow (entry, retw/ret, calls, branches, jumps) | 25,566 + 2,745 entry | 41 | the interpreter skeleton; unblocks the ANC control path end-to-end |
| 2 | Loads/stores + L32R | 44,339 | 15 | l32r alone is the corpus's #1 mnemonic (15,598 in main) |
| 3 | Density completion (.n forms + `dens?` identification) | 50,882 | 12 + dens? patterns | the hot path: density forms dominate executed code; `dens?` patterns enumerated for naming |
| 4 | Integer ALU / shifts / moves | 18,785 | 42 | |
| 5 | Zero-overhead loops | 598 | 3 | small, high leverage in DSP kernels |
| 6 | Multiply/divide + MAC16 | 1,313 | 33 | includes s32c1i atomics |
| 7 | FP coprocessor | 644 | 39 | includes divn.s sequence semantics |
| 8 | System (SR/RSR/WSR, sync, TLB/cache as modelled ops, exceptions) | 3,486 | 34 | many are rare; `memw`/`ill`(padding) dominate the count |
| 9 | Boolean registers | 237 | 12 | FP-compare side effects included |
| 10 | FLIX/cust residue | 83 | 7 | fail loudly (emulator fault) if ever executed — fail-faithful, per the fault model |

**Fallback decision (for the parent):** the §3.8 trigger
(>150 distinct AE mnemonics, no hot subset) is not met — the AE
count is 0. Route E proceeds as the primary DSP route; Route C
(Renode) stays a documented fallback only if a future discovery
(e.g. the registration-trap step naming a filter path inside the
§4 residue that turns out to be AE-dense) reopens the question.

---

## 10. Reproducibility & files

Toolchain: Ghidra 11.4.2 headless (JDK 21), Capstone 6.0.0 in a
scratch venv (`pip install --pre "capstone>=6.0.0a1"`), Python 3.
Scripts in `scripts/` (`prep_seeds.py`, `capstone_census.py`,
`CensusFull.java`, `merge_census.py`, `audit_census.py`,
`final_analysis.py`, `run_ghidra_main.sh`, `run_ghidra_dsos.sh`).
Ghidra working projects (copies — the decomp track's originals are
untouched): `ghidra_proj_main/`, `ghidra_proj_dso/`. Raw decoder
dumps: `raw/ghidra/`, `raw/capstone/` (strict), `raw/capstone_x/`
(density completion). Tables: `tables/` — per-image histograms
(merged + Ghidra-only), coverage runs, `coverage_summary.json`,
`crossdecode.json`, `death_sites.tsv` (fallthrough decode-death
sites, the §5 class's raw material), `ae_inventory.json`,
`config_fingerprint.json`, `anc_functions.tsv`, `tranches.tsv`,
`model_deltas.json`, `audit.json`, `seeds/`.

**Limitations, stated once:** (1) "Zero AE" is a
coverage-and-encoding-space result (§4), not a decoder feature —
both free decoders are AE-blind by construction. (2) The merged
histogram inherits Capstone naming variants where Ghidra is
silent; the Ghidra-only histograms are the canonical mnemonic
basis. (3) S705/S605 were decoded with Capstone only (S705 needs
no separate census — §1.5; S605's merged-quality numbers would
need a Ghidra pass if that model ever becomes a target).
(4) `dens?` semantics are unidentified; only their length and
in-flow reality are proven.
