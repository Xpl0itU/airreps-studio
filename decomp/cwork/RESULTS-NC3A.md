# RESULTS-NC3A — Programme NC Stage 3 (part 1): benchmarks of the ported AUDIO set, in seconds

Date: 2026-12-29. Base: origin/main 43bac2b90 (worktree
nc3a-wt, fast-forwarded from 583424877). Approval: the
maintainer's plain go-ahead 2026-12-29 20:49 ("Yes, go
ahead and run it") for NC3-A execution in nc3a-wt and the
fork's worktrees, on top of the standing authorization
(~/AGENTS.md) and the NC go-aheads of 2026-12-29 13:25
and 14:03. Emulator-only; nothing flashed, no package
built, no placement work, no ledger standings changed.

Artefacts: `decomp/cwork/nc3a-benchmarks.csv` (85 rows),
generator `decomp/cwork/tools/nc3a_build_csv.py`, counting
runner `decomp/cwork/tools/nc3a_run.py`, raw rows
`decomp/cwork/nc3a/nc3a-rows.jsonl` (81 fresh rows with
per-case counts).

## §1 Population — re-derived, 85 ported audio records

Derivation (executed this run, not copied from any
report): census AUDIO set = the 135 records with
verdict AUDIO in `decomp/cwork/nc/nc-audio-census.json`;
a record is **ported** iff its current ledger row
(`decomp/ledger.json`, origin/main 43bac2b90) names a
Rust source (`c_conversion.source` starts `src/rust/`)
and that file exists in the tree. Result: **85**.

Reconciliation against the two handed numbers:

- **81** = the NC2 Stage 2 keeps: port-meta union
  `port-meta-nc2a.json` (29) + `port-meta-nc2b.json` (27)
  + `port-meta-nc2c.json` (25) = 81, all inside the 85,
  none missing.
- **85 − 81 = 4 pre-existing ports**, already among the
  MZ 480 before NC began, all CONTROL class:
  0x08228ea0 (Task IV5), 0x082f7d78 (Task IV2),
  0x082fcbe4 (Task IR6), 0x0836382c (Task IV6) — ledger
  `c_conversion.by` values, verified per record.
- 85 of the 108 in-C audio records (135 AUDIO − 27 still
  asm) matches the NC2 integration statement; the
  remaining 50 audio records are unported: 27 asm +
  22 C-semantic + 1 C-byte.

Ported by class: CONTROL 67, DSP-IPC 10, MIC-IN 4,
CODEC 4, OUTPUT 0, ANC-MIC 0 (see §4).

## §2 Method and daemon validation

MZ basis exactly (RESULTS-MZ §1): per record, C-leg and
Rust-leg executed in-span instruction counts over the
gate case corpora via iu_driver.py with IU_COUNT=1 on a
pinned ae2run counting daemon; ratio over the case-key
intersection of the two legs (mj_run.analyse machinery,
reused unmodified). Seconds = instructions / 208 MHz at
CPI 1.0, labelled **ESTIMATES (lower-bound)**; ratios are
exact in instruction space. Config for every fresh row:
gcc13@-Os chain recipe (the NC2 selections' own build
field). The 4 pre-existing ports reuse their
mz-benchmarks.csv rows verbatim (basis stated per row in
the CSV: all 4 carry basis mj-snapshot-3 in that file).

Daemon: built in-worktree, `tools/ae2run/build.sh --v2`
(x86-64-v2 stamp, per the MW finding — never the iv4-wt
pinned binary). Stamp evidence:

```
{"variant": "v2", "required_flags": ["pni", "ssse3",
"sse4_1", "sse4_2", "popcnt"], "md5":
"51ad2e046334ba7131a94dbae42a9a86", "hostsig":
"ce3fd0536697590d", "built_at": "2026-12-29T20:03:15+0000"}
CMakeCache evidence: CMAKE_C_COMPILER = build-flags/cc-v2
```

Cross-validation BEFORE any NC3-A row was trusted —
0x081d1738 re-measured end-to-end on this daemon through
the identical machinery, digit-exact against its
mj-rows.jsonl row:

```
nc3a --xval: c_insns 38, rs_insns 114, ratio 3.0,
             cases_intersection 38, validation []
MJ row:      c 38, rs 114, ratio 3.0, cases 38
```

All 81 fresh rows completed with status `done`
(0 errors, 0 validation-failed): per-case statuses and
orig counts agree across legs on every record (the
analyse cross-leg checks), so every count pair is a
like-for-like corpus intersection.

## §3 Totals (ESTIMATES at 208 MHz, CPI 1.0)

| | instructions | time (est.) |
|---|---|---|
| C total | 33,221,849 | **0.15972 s** (159.72 ms) |
| Rust total | 978,794 | **0.00471 s** (4.71 ms) |
| Difference | −32,243,055 | **−0.15501 s (−155.01 ms, −97.05%)** |
| Corpus ratio RS/C | **0.0295** | median record **0.0035** |

Sum-check (generator output, verbatim; the CSV was
re-read and re-summed after writing):

```
population: 85 ported audio; rows built: 85 (MZ-row 4, fresh 81)
sum-check: built C=33221849 RS=978794; CSV re-read C=33221849 RS=978794
class subtotals sum-check: C 33221849 == total 33221849: True;
                           RS 978794 == total 978794: True
RESULT: all hard checks passed
```

**What drives the total — read this before quoting the
ratio.** 75 of the 81 fresh C sources are gen_band
sim-backend renders carrying the literal frame model:
a 2048-byte `_frame` zeroed byte-by-byte through a
volatile loop on every call (~6,150–6,180 counted
instructions per case, near-constant across records and
cases — e.g. 0x081cffcc: c=6,162/case). The NC2 Rust
ports are semantic rewrites with no frame render, so
they execute the function's own logic only. This is the
MZ frame-zero family effect at full strength, not a
per-function optimisation claim: on the MZ basis the C
leg *is* the C source of record, frame included, and
MZ's own corpus carries the same class (73 records,
ratio 0.6698 there — smaller because those C sources
zero smaller frames). Split of the fresh 81:

| subset | n | C insns | RS insns | ratio |
|---|---|---|---|---|
| sim-frame C sources | 75 | 32,057,812 | 150,442 | 0.0047 |
| hand-written C sources | 6 | 32,236 | 34,711 | 1.0768 |

The 6 hand-written records (0x082111b0, 0x082115cc,
0x0828bc5c, 0x0828bc80, 0x0828be94, 0x0828d7dc) show the
familiar port tax (~+7.7% corpus, median in §5's middle
band). The 4 MZ-row records add C 1,131,801 / RS 793,641
(two are themselves frame-zero family at 0.669).

## §4 Per-class subtotals (ESTIMATES)

| Class | n | C insns | C s est. | RS insns | RS s est. | ratio | median |
|---|---|---|---|---|---|---|---|
| CONTROL | 67 | 25,390,251 | 0.122068514 | 957,819 | 0.004604899 | 0.0377 | 0.0037 |
| DSP-IPC | 10 | 3,021,461 | 0.014526255 | 6,821 | 0.000032793 | 0.0023 | 0.0021 |
| MIC-IN | 4 | 2,228,315 | 0.010713053 | 9,208 | 0.000044269 | 0.0041 | 0.0038 |
| CODEC | 4 | 2,581,822 | 0.012412606 | 4,946 | 0.000023779 | 0.0019 | 0.0012 |
| OUTPUT | 0 | — | — | — | — | — | — |
| ANC-MIC | 0 | — | — | — | — | — | — |
| **Total** | **85** | **33,221,849** | **0.159720428** | **978,794** | **0.004705740** | **0.0295** | **0.0035** |

- **OUTPUT is empty by construction:** the census holds
  3 OUTPUT records (0x082512ac C-semantic, 0x082f85f8
  asm, 0x082f87ec C-semantic); none has a Rust port —
  0x082f87ec was attempted in NC2-C and did not keep
  (see RESULTS-NC2C / NC3B §1).
- **ANC-MIC is empty by construction:** the census's
  single ANC-MIC record is **0x082fbfb0**. It was asm at
  census and is **still asm** on current origin/main —
  ledger form `asm`, restated by Task NC1-A ("STAY asm:
  coverage-partial … 35 comparable cases, zero failures,
  coverage 32/37"). It has no C source and no Rust port,
  so there is nothing to measure; the subtotal is empty,
  not omitted.

## §5 Outliers — the optimisation pass's input

**Ratio ≥ 1.5: none (0 records).** The maximum ratio in
the set is 1.3982 (0x0828dbe8).

**Ratio ≤ 0.5: 71 records** (all sim-frame class of §3
except the two MZ frame-zero rows, which sit in the
middle band). Complete list, ascending ratio:

| address | class | C insns | RS insns | ratio |
|---|---|---|---|---|
| 0x08309870 | DSP-IPC | 215425 | 105 | 0.0005 |
| 0x0828b2fc | CONTROL | 486245 | 395 | 0.0008 |
| 0x0828d720 | CONTROL | 486245 | 395 | 0.0008 |
| 0x0822a578 | CONTROL | 215495 | 210 | 0.0010 |
| 0x08265370 | CODEC | 215530 | 210 | 0.0010 |
| 0x0826537c | CODEC | 215460 | 210 | 0.0010 |
| 0x0828e358 | CONTROL | 215460 | 210 | 0.0010 |
| 0x0828f16c | CONTROL | 215530 | 210 | 0.0010 |
| 0x082d5528 | CODEC | 1268033 | 1751 | 0.0014 |
| 0x081d014c | DSP-IPC | 215530 | 315 | 0.0015 |
| 0x081d053c | DSP-IPC | 215611 | 329 | 0.0015 |
| 0x0825d514 | CONTROL | 634274 | 927 | 0.0015 |
| 0x0828f5a4 | CONTROL | 172536 | 252 | 0.0015 |
| 0x081cffcc | DSP-IPC | 634686 | 1030 | 0.0016 |
| 0x081e4fa0 | DSP-IPC | 641056 | 1040 | 0.0016 |
| 0x08228f20 | CONTROL | 215635 | 350 | 0.0016 |
| 0x08225fa0 | CONTROL | 752058 | 1282 | 0.0017 |
| 0x0828e2a0 | CONTROL | 505380 | 838 | 0.0017 |
| 0x08228f34 | CONTROL | 277197 | 489 | 0.0018 |
| 0x0828f154 | CONTROL | 215670 | 385 | 0.0018 |
| 0x08237ea0 | MIC-IN | 971430 | 1881 | 0.0019 |
| 0x0828f208 | CONTROL | 579725 | 1079 | 0.0019 |
| 0x0825dc38 | CONTROL | 215671 | 422 | 0.0020 |
| 0x0828d860 | CONTROL | 215885 | 462 | 0.0021 |
| 0x0828e4c8 | CONTROL | 641061 | 1463 | 0.0023 |
| 0x0825e02c | CONTROL | 635510 | 1545 | 0.0024 |
| 0x0828b0ec | CONTROL | 487271 | 1184 | 0.0024 |
| 0x0828e328 | CONTROL | 635098 | 1545 | 0.0024 |
| 0x08237e78 | MIC-IN | 129581 | 323 | 0.0025 |
| 0x081d0134 | DSP-IPC | 215950 | 560 | 0.0026 |
| 0x0828d694 | CONTROL | 215880 | 560 | 0.0026 |
| 0x0828f2d0 | CONTROL | 493844 | 1283 | 0.0026 |
| 0x0828b590 | CONTROL | 512048 | 1372 | 0.0027 |
| 0x0828f584 | CONTROL | 172704 | 476 | 0.0028 |
| 0x0828f63c | CONTROL | 172732 | 476 | 0.0028 |
| 0x0828f65c | CONTROL | 172732 | 476 | 0.0028 |
| 0x0828e2e8 | CONTROL | 636017 | 1852 | 0.0029 |
| 0x081d895c | CONTROL | 698000 | 2163 | 0.0031 |
| 0x08239030 | CODEC | 882799 | 2775 | 0.0031 |
| 0x08288a30 | CONTROL | 1072915 | 3442 | 0.0032 |
| 0x08288f1c | CONTROL | 401369 | 1367 | 0.0034 |
| 0x082d1942 | CONTROL | 179282 | 618 | 0.0034 |
| 0x081d0004 | DSP-IPC | 222254 | 774 | 0.0035 |
| 0x081d003c | DSP-IPC | 222219 | 774 | 0.0035 |
| 0x0828e460 | CONTROL | 672902 | 2329 | 0.0035 |
| 0x0828f1a8 | CONTROL | 24692 | 90 | 0.0036 |
| 0x0828e364 | CONTROL | 635919 | 2368 | 0.0037 |
| 0x0828e3a0 | CONTROL | 635919 | 2368 | 0.0037 |
| 0x0828f258 | CONTROL | 487509 | 1817 | 0.0037 |
| 0x081d00fc | DSP-IPC | 222325 | 844 | 0.0038 |
| 0x0828f5bc | CONTROL | 587269 | 2263 | 0.0039 |
| 0x08226340 | CONTROL | 636437 | 2781 | 0.0044 |
| 0x08288ee0 | CONTROL | 346136 | 1568 | 0.0045 |
| 0x0828dc48 | CONTROL | 580837 | 2644 | 0.0046 |
| 0x0828f28c | CONTROL | 643032 | 3015 | 0.0047 |
| 0x0828d6b4 | CONTROL | 537081 | 2563 | 0.0048 |
| 0x082350c4 | DSP-IPC | 216405 | 1050 | 0.0049 |
| 0x0820e544 | MIC-IN | 488378 | 2449 | 0.0050 |
| 0x08288e00 | CONTROL | 495015 | 2537 | 0.0051 |
| 0x082adf1c | CONTROL | 698349 | 3631 | 0.0052 |
| 0x0828e3dc | CONTROL | 488693 | 3004 | 0.0061 |
| 0x0828d8c8 | CONTROL | 489495 | 3088 | 0.0063 |
| 0x08236fe4 | CONTROL | 725840 | 4998 | 0.0069 |
| 0x082221b4 | MIC-IN | 638926 | 4555 | 0.0071 |
| 0x082fbd28 | CONTROL | 179985 | 1279 | 0.0071 |
| 0x082f7db4 | CONTROL | 223092 | 2015 | 0.0090 |
| 0x083638dc | CONTROL | 173936 | 1764 | 0.0101 |
| 0x0828e4fc | CONTROL | 497816 | 5352 | 0.0108 |
| 0x08236f38 | CONTROL | 768104 | 9681 | 0.0126 |
| 0x083639ac | CONTROL | 521576 | 10464 | 0.0201 |
| 0x0828e428 | CONTROL | 636128 | 16377 | 0.0257 |

**Top-5 by absolute RS−C instruction delta** (all
negative — the largest C-side excesses; all sim-frame):

| address | class | C insns | RS insns | delta | ratio |
|---|---|---|---|---|---|
| 0x082d5528 | CODEC | 1,268,033 | 1,751 | −1,266,282 | 0.0014 |
| 0x08288a30 | CONTROL | 1,072,915 | 3,442 | −1,069,473 | 0.0032 |
| 0x08237ea0 | MIC-IN | 971,430 | 1,881 | −969,549 | 0.0019 |
| 0x08239030 | CODEC | 882,799 | 2,775 | −880,024 | 0.0031 |
| 0x08236f38 | CONTROL | 768,104 | 9,681 | −758,423 | 0.0126 |

For completeness, the largest *positive* deltas (Rust
slower in absolute terms — all small): 0x0828d724
+926 (ratio 1.3602), 0x0828dbe8 +753 (1.3982),
0x0828be3c +722 (1.2336), 0x082115cc +590 (1.0239),
0x082111b0 +515 (1.3571). The full middle band
(0.5 < ratio < 1.5) is 14 records: the 5 above-named
positive-delta records, 0x0828d7dc (1.2730),
0x0828bc5c (1.2727), 0x0828be94 (1.2509), 0x0828bc80
(1.1667), 0x0828dad4 (1.1047), 0x0836382c (1.0000,
MZ-row), 0x082fcbe4 (0.8348, MZ-row), 0x082f7d78
(0.6693, MZ-row), 0x08228ea0 (0.6690, MZ-row) — counts
per record in the CSV.

Optimisation-pass reading: the ≥1.5 set is empty, so
there is no large-ratio Rust regression to hunt in the
audio set; the only Rust-slower records are the 10
middle-band records with ratio in (1.0, 1.5), all with
absolute deltas ≤ +926 instructions. The ≤0.5 list is
a C-baseline artefact class (sim frame render), already
explained in §3 — treating those 71 as Rust wins to
replicate elsewhere would be a category error.

## §6 Caveats

- All seconds are emulator-derived ESTIMATES at the
  stated 208 MHz / CPI 1.0 floor (MZ §1); hardware
  timing is unmeasured and unclaimed. Ratios are exact
  in instruction space.
- Counts are over each record's gate case corpus (the
  corpora the NC2 gates formed), summed over the
  C/RS case-key intersection — the MZ/LB/IU convention,
  unchanged.
- 0x0828b2fc and 0x0828d720 print identical counts
  (C 486,245 / RS 395): distinct census records whose
  C sources and ports are the same body shape; counted
  separately because the ledger and census count them
  separately (the NC0 slice rule).
- Nothing unmeasured: 85 of 85 ported audio records
  have a row; the 50 unported audio records are out of
  population by definition (§1), with ANC-MIC and
  OUTPUT named explicitly in §4.
