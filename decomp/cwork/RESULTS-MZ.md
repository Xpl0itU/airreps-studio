# RESULTS-MZ — C-vs-Rust speed benchmark in seconds

Task MZ (analysis) + Task MZ2 (artefact completion),
2026-12-29. The maintainer's requested form (2026-12-29
12:25): "how fast is rust compared to the c firmware,
detailed seconds/time comparison in total and per task
(where rust has been ported ofc)".

Artefacts: `decomp/cwork/mz-benchmarks.csv` (all 480 ports,
one row per record: address, C instructions, Rust
instructions, ratio, C time, Rust time, config, basis) and
the generator `decomp/cwork/tools/mz_build_csv.py`. §5
records the completion and the re-derivation check.

## §1 Time basis (from evidence)

- **The per-record route measures instructions, not
  cycles.** RESULTS-MJ §1/§7: the ae2run counting daemon
  (sha256 `70316643…`, the binary MJ and JV2 both pinned)
  reports executed in-span instructions under Unicorn over
  each record's formed case corpus, and "instruction
  counts are **not hardware cycles** — no Cortex-M4
  pipeline, flash wait-state, or bus timing is modelled
  anywhere in this measurement." LZ's fn_diff route
  adjudicates through the same daemon and surfaces no
  cycle field. **Per-record cycle counts are not
  obtainable from the existing measurement route.** A
  per-record cycle corpus would require a new harness on
  the TS emulator's timing model (which today produces
  cycles only for whole-image boot traces and a
  named-function bench suite — `docs/firmware-dev-loop.md`
  §3: CRC-8 859 cycles, NVDM checksum 865, scatter_copy
  584, AES-SIV 10,858 at the modelled clocks), not a
  re-run of anything that exists. None was invented.
- **Clock: 208 MHz, stated, with DVFS unknown.**
  `docs/firmware-dev-loop.md` §3: "absolute microseconds
  are reported at a stated clock (CM4 208 MHz default)
  because DVFS operating points are still UNKNOWN."
  `docs/emulator-completeness-audit.md` §6.2: "PUBLIC-DOC
  maxima 208/416 MHz… the emulator reports cycles and
  converts per benchmark at a stated clock." So 208 MHz
  is the project's own documented CM4 conversion clock;
  the firmware's actual programmed DVFS point is
  unproven — every second below inherits that caveat.
- **CPI assumption (labelled): CPI = 1.0**, i.e. 1
  instruction = 1 cycle = 4.8077 ns at 208 MHz.
  Justification: it is the Cortex-M4 documented minimum
  for the simple ALU/move ops that dominate these leaf
  functions (loads/stores/branches cost more), so **every
  derived second is a lower-bound ESTIMATE** — and **CPI
  cancels in every RS/C ratio**, so all ratios and
  percentage differences are exact in instruction space
  regardless of the CPI chosen.
- **The boot CPI trap, explicitly rejected:** the boot
  legs print ~50,000,002 cycles / 24,002,595 instructions
  ≈ 2.083, but the cycle figure is the **budget the run
  was stopped at**, not measured consumption, and the
  trace is dominated by delay-spin polling. Using 2.083
  as a function CPI would be wrong; it was not used.
- **Hardware wall-clock is UNMEASURED** — nothing has
  been flashed and no flash is authorised; no on-device
  timing exists. Host wall times appear only in JV2 as
  build cost (segment build 11 s OFF vs 210 s ON, fresh
  on a contended box — a pipeline cost of the Rust
  build, **not** firmware speed) and are quarantined
  there.

## §2 Corpus totals in seconds

ESTIMATE basis throughout: instructions × 1.0 CPI ÷
208 MHz. Instruction totals are the artefacts' own
printed figures, re-verified in §5.

**All 480 ports (MJ snapshot 3, as-of `62d8b53c9`,
480/480 measured, 0 errors):**

| | instructions | time (est.) |
|---|---|---|
| C total | 56,531,618 | **0.27179 s** (271.79 ms) |
| Rust total | 42,232,113 | **0.20304 s** (203.04 ms) |
| Difference | −14,299,505 | **−0.06875 s (−68.75 ms, −25.3%)** |
| Corpus ratio RS/C | **0.7471** | median record 1.0629 |

**Placed-149 subset (JV2, at placed configs — the set
actually in v5):**

| | instructions | time (est.) |
|---|---|---|
| C total | 6,902,102 | **0.03318 s** (33.18 ms) |
| Rust total | 5,386,130 | **0.02589 s** (25.89 ms) |
| Difference | −1,515,972 | **−0.00729 s (−7.29 ms, −22.0%)** |
| Corpus ratio RS/C | **0.7804** | median 1.0673 |

**Frame-zero family (exact sums, derived from the CSV
in §5):** MJ's family rule (`mj_analyse.py`: ratio in
[0.66, 0.76]) applied to MJ's rows gives exactly MJ's
printed aggregates — **73 records, C 31,239,325 insns
(150.19 ms est., 55.26% of the corpus's C instructions),
RS 20,922,779 (100.59 ms est.), ratio 0.6698** — the
same family ratio to four decimals in all three
snapshots. The sums are identical on the merged CSV
basis: no family member is among the 34 JV2-fresh
re-measurements, and no member's merged ratio exits the
band. The family alone explains why the corpus ratio
(0.7471) beats the median record (1.0629): the typical
small port costs ~6% more instructions; the win is
concentrated in the frame-zeroing family. No
gen_band/audio family subtotal exists in the artefacts —
none was invented (0x0834615c, the gen_band record,
appears in §3 as an outlier).

**The one true end-to-end task — full boot trace (JV2
§4/Annex A, emulator CLI re-runs; manifest-verified
§5):** stock 24,002,595 insns / C-only OFF 24,002,595
(identical in full) / Rust-bearing ON 24,002,669 insns
(**+74**, the explained placed-set boot-path delta), all
stopped by the same 50,000,002-cycle budget = a
**0.24038 s modelled window at 208 MHz, identical for
stock and v5**; the manifest's own delta field prints
`bootTraceDelta: {instructions: 74, cycles: 1}` — the
Rust build's total cycle delta over the whole boot is
**+1 cycle = 4.8 ns**, same end PC (0x4000920), sole
fault stock's own. (Converting boot instructions at
CPI 1.0 would give 0.11540 s and contradict the cycle
model's window — the gap is exactly the idle/delay-spin
time instruction counting cannot see; another reason
the two bases are never mixed.)

**Worked per-record examples** (formula: insns ×
4.8077 ns; the full 480-row table is the CSV):
- 0x0823abf4 (largest placed C record): C 1,954,654
  insns = **9.397 ms** → RS 1,675,983 = **8.058 ms**,
  ratio 0.8574.
- 0x0834615c (gen_band, in the 480, not placed): C
  215,782 insns over 35 cases = **1.0374 ms** → RS 585
  = **2.81 µs**, ratio 0.0027 (see §3 — defect repair,
  not an optimisation).
- 0x081d1738: C 38 insns = **182.7 ns** → RS 114 =
  **548.1 ns**, ratio 3.0.

## §3 Outliers (ratio ≥ 2 or ≤ 0.5)

Named records with their established cause classes:

- **0x081d1738, 0x081d7d6e — 3.0000** (MJ §1/§3, MO):
  class C, inherent — the C side is a single `bx lr`;
  the entire ratio is the target spec's frame-pointer
  prologue. No fix exists at the recipe level (ME
  rejected the flag lever as inert).
- **0x0828ca60, 0x08294d14 — 2.5000** (MJ §6, F1):
  class C trivial-leaf frame-pointer tax, third
  snapshot running, unchanged.
- **0x082131d4 — 2.5056 at its placed config** (JV2
  Annex B, jv2-fresh, 113 cases). Basis note: the
  snapshot series carries 2.3094 (MJ rows) and MO's
  post-repair 1.1320; JV2 re-measured it fresh at the
  placed config on a re-formed corpus and it prints
  2.5056 there. The figures are not on the same basis;
  the placed-config figure is the one that describes
  v5.
- **0x08210a60 — 2.0226 at -Os (MJ §6, class D) →
  1.8516 at its placed -Oz config** (JV2 Annex B): the
  MT recipe re-gate measurably improved it; it is no
  longer in the ≥2 set on the merged basis.
- **0x0834615c — 0.0027** (MJ §3, LX): the C baseline
  transcribes a literal 2048-byte frame that LX proved
  a frame-model defect; the fixed port executes 585
  insns where the faithful transcription executed
  144,064. A defect repair measured against a defective
  baseline — **not** an optimisation claim.
- **0x08364062 — 0.1561** (JV2 §5/Annex B, jv2-fresh):
  the placed set's minimum; no cause class is recorded
  for it in ME/MO/MJ, and none is invented here. On the
  MJ basis it measured 1.1586; it enters the ≤0.5 set
  only on the merged (placed-config) basis.

**Complete enumeration from the CSV (merged basis,
§5):** ratio ≥ 2 — **6 records**: 0x081d1738 (3.0000),
0x081d7d6e (3.0000), 0x082131d4 (2.5056), 0x0828ca60
(2.5000), 0x08294d14 (2.5000), 0x0820f2dc (2.2161;
C 2,665 / RS 5,906, mj-snapshot-3 basis; no cause
class recorded for it in MJ/ME/MO). Ratio ≤ 0.5 —
**2 records**: 0x0834615c (0.0027), 0x08364062
(0.1561). **Total: 8 outliers.**

On the MJ basis the enumeration is 10: ≥2 adds
0x081f4838 (2.3487 → 1.1499 placed), 0x08210a60
(2.0226 → 1.8516 placed) and 0x082ee9f8 (2.0147 →
1.4523 placed) — all three fall below 2.0 at their
placed configs — and ≤0.5 holds only 0x0834615c.

## §4 What this does and does not establish

Rust, across the full port population's proof corpora,
executes **25.3% fewer instructions** than the C ports
(22.0% fewer on the placed subset that shipped), worth
an estimated **−68.75 ms of modelled core time per full
corpus pass at 208 MHz / CPI 1.0** (−7.29 ms on the
placed subset), while the **median individual record
is ~6–7% slower** — both halves are the answer, and
the boot task shows no measurable time cost (+1 cycle
in 50,000,002). On the merged CSV basis (§5) the
corpus figures are ratio **0.7468** and median
**1.0555**; the MJ-basis figures above are the
snapshot series' own. All seconds are emulator-derived
estimates at a stated clock and a stated CPI floor;
hardware timing is unmeasured and unclaimed.


## §5 Completion (Task MZ2, 2026-12-29)

MZ completed §§1–4 as analysis but was blocked by an
execution-risk check before it could write any artefact.
The maintainer's plain go-ahead (2026-12-29 12:38,
"Yes, go ahead and run it") authorised the artefact
steps, executed here in the mz-wt worktree at
origin/main `dd6585d1f`:

- **CSV generated:** `decomp/cwork/mz-benchmarks.csv`,
  480 rows, by `decomp/cwork/tools/mz_build_csv.py`.
  Merge rule: the 149 JV2 placed records carry their
  JV2 counts and placed configs (JV2 basis wins — 113
  mj-reused + 36 jv2-fresh, basis named per row); the
  other 331 records carry the MJ snapshot-3 basis. MJ's
  file holds 483 lines: 480 `done` rows plus 3 `error`
  rows (0x081ceac8, 0x081d7508, 0x081e31bc — the §4
  registry-shape class, each later re-measured `done`;
  the generator keeps the `done` row per address,
  mirroring `mj_analyse.py`'s latest-wins loading).
- **Provenance of §§1–4:** they follow MZ's delivered
  report. Every figure was re-verified in this run
  against RESULTS-MJ (§1/§3/§6/§7), RESULTS-JV2 (§4/§5,
  Annex B), `mj/mj-rows.jsonl`, `jv2/jv2-rows.jsonl`
  and the committed package manifest
  (`public/firmware/custom/manifest.json`:
  `bootTraceDelta {instructions: 74, cycles: 1}`,
  bootTrace 24,002,669 insns / 50,000,002 cycles /
  pc 0x4000920, bootTraceStock 24,002,595 insns). MZ's
  frame-zero family figures were approximations
  derived from MJ's printed share; §2 replaces them
  with the exact CSV sums, which reproduce MJ's
  printed family aggregates to the instruction.
- **Re-derivation check** (generator output, verbatim):

```
CSV rows written: 480 -> /home/hatch/workspace/airreps/mz-wt/decomp/cwork/mz-benchmarks.csv
MJ-basis sums from mj-rows.jsonl: C=56531618 RS=42232113
MJ printed totals:                C=56531618 RS=42232113
CSV merged sums (all 480): C=56531618 RS=42215513
C delta vs MJ printed: 0
RS delta vs MJ printed: -16600
Rows whose counts differ MJ vs JV2: 34
  0x081cf78c: MJ rs=812 -> JV2 rs=754
  0x081d7228: MJ rs=217 -> JV2 rs=210
  0x081e61a8: MJ rs=764 -> JV2 rs=756
  0x081ed070: MJ rs=2155 -> JV2 rs=1236
  0x081f2210: MJ rs=1435 -> JV2 rs=1433
  0x081f2e9c: MJ rs=5685 -> JV2 rs=3316
  0x081f4838: MJ rs=4890 -> JV2 rs=2394
  0x0820fc80: MJ rs=249 -> JV2 rs=225
  0x08210a60: MJ rs=5273 -> JV2 rs=4827
  0x082131d4: MJ rs=3919 -> JV2 rs=4252
  0x082383c8: MJ rs=373 -> JV2 rs=375
  0x0823cce8: MJ rs=2176 -> JV2 rs=1840
  0x08248088: MJ rs=3285 -> JV2 rs=2976
  0x082596a4: MJ rs=1524 -> JV2 rs=1344
  0x08270490: MJ rs=1303 -> JV2 rs=1068
  0x082a32d0: MJ rs=874 -> JV2 rs=902
  0x082b109c: MJ rs=1507 -> JV2 rs=1276
  0x082b17f0: MJ rs=631 -> JV2 rs=561
  0x082b5eee: MJ rs=1818 -> JV2 rs=2108
  0x082b8a94: MJ rs=1096 -> JV2 rs=943
  0x082bef30: MJ rs=1885 -> JV2 rs=1924
  0x082c2154: MJ rs=3470 -> JV2 rs=3260
  0x082cacec: MJ rs=1207 -> JV2 rs=1124
  0x082d17e0: MJ rs=4541 -> JV2 rs=4127
  0x082d591c: MJ rs=831 -> JV2 rs=800
  0x082dec90: MJ rs=435 -> JV2 rs=406
  0x082ee9f8: MJ rs=824 -> JV2 rs=594
  0x0833fa28: MJ rs=658 -> JV2 rs=588
  0x083484c0: MJ rs=1100 -> JV2 rs=1083
  0x0835b94c: MJ rs=724 -> JV2 rs=673
  0x0835ead4: MJ rs=1930 -> JV2 rs=1592
  0x08364062: MJ rs=9093 -> JV2 rs=1225
  0x083652c8: MJ rs=595 -> JV2 rs=560
  0x08365c28: MJ rs=4487 -> JV2 rs=4414
JV2-over-MJ delta over the placed 149: C +0, RS -16600
Placed-149 subset sums: C=6902102 RS=5386130
JV2 printed totals:     C=6902102 RS=5386130
Frame-zero family (MJ basis): n=73 C=31239325 RS=20922779 ratio=0.6698 share=0.5526
MJ printed family: n=73 C=31239325 RS=20922779
Same 73 on merged CSV basis: C=31239325 RS=20922779 ratio=0.6698
Family members whose merged ratio exits the band: []
Outliers merged basis: ratio>=2: 6, ratio<=0.5: 2
  HI 0x081d1738 ratio=3.0000 C=38 RS=114 [jv2-placed (mj-reused)]
  HI 0x081d7d6e ratio=3.0000 C=103 RS=309 [mj-snapshot-3]
  HI 0x082131d4 ratio=2.5056 C=1697 RS=4252 [jv2-placed (jv2-fresh)]
  HI 0x0828ca60 ratio=2.5000 C=110 RS=275 [jv2-placed (mj-reused)]
  HI 0x08294d14 ratio=2.5000 C=158 RS=395 [jv2-placed (mj-reused)]
  HI 0x0820f2dc ratio=2.2161 C=2665 RS=5906 [mj-snapshot-3]
  LO 0x0834615c ratio=0.0027 C=215782 RS=585 [mj-snapshot-3]
  LO 0x08364062 ratio=0.1561 C=7848 RS=1225 [jv2-placed (jv2-fresh)]
Outliers MJ basis: ratio>=2: 9, ratio<=0.5: 1
  >=2 only on MJ basis: ['0x081f4838', '0x08210a60', '0x082ee9f8']
  >=2 only on merged basis: []
  <=0.5 only on MJ basis: []
  <=0.5 only on merged basis: ['0x08364062']
Median ratio: merged all-480=1.0555 (MJ printed 1.0629; MJ-basis recomputed=1.0629), placed-149=1.0673 (JV2 printed 1.0673)
Corpus ratio merged: 0.7468 (MJ printed 0.7471); placed-149: 0.7804 (JV2 printed 0.7804)
RESULT: all hard checks passed
```

Reading of the check:

- MJ's source rows reproduce MJ's printed totals
  **exactly** (56,531,618 / 42,232,113), and the CSV's
  placed-149 subset reproduces JV2's printed totals
  **exactly** (6,902,102 / 5,386,130).
- The CSV's all-480 C sum matches MJ's printed total
  exactly (delta 0). The CSV's all-480 RS sum
  (42,215,513) differs from MJ's printed 42,232,113 by
  **−16,600**, which is exactly the JV2-over-MJ
  re-measurement delta over the placed 149 (C delta
  +0), enumerated row by row above (34 rows — the
  jv2-fresh records whose RS counts moved at their
  placed configs; the remaining 2 fresh records
  reproduced their MJ counts). This is the documented
  merge rule (JV2 basis wins for placed records), not
  an error: nothing was adjusted to force a match,
  and both bases' totals are stated in §2/§4.
- Merged-basis corpus figures (ESTIMATE basis as §1):
  RS total 42,215,513 insns = **0.20296 s**
  (202.96 ms); saving vs C **−0.06883 s (−68.83 ms,
  −25.32%)**; corpus ratio **0.7468**; median
  **1.0555**.
- Frame-zero family sums and the complete outlier
  enumeration were computed from the CSV in this run
  and are recorded in §2/§3.
