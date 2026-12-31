# RESULTS-P1B — confidence legs for NZ's three Blood kernels (fn_diff, _section_size, harness pure parts)

Worker OD-P1b. Scope: synthetic/tooling inputs only; harness on synthetic buffers, never firmware. Checker never tuned (one bug fixed in MY soak/scale normalizer formatting — separators — not in any comparison against a port; re-run after fix).

## Blood 0.0.28 verification + NZ re-verification (version churn: NONE)

- v0.0.28 confirmed on anomalyco/blood's own GitHub release page (releases/tag/v0.0.28, published 2026-12-30). Archive `blood-0.0.28-linux-x86_64.tar.gz` sha256 `6722f48ec0407017595c0539682077132385607710f1657e3766884a6483365b` — matches the release SHA256SUMS.txt (dl/). Installed at `~/workspace/tools/blood-0.0.28` (sibling shard OD-P1a had already extracted it; the installed `blood` binary sha256 `988ce52183d0709b86602a9cc49d8a83282b25a636c196c384806868568cba10` is identical to the binary from my own verified tar). `blood --version`: `blood 0.0.28 (#de7e0ab5, store vintage #b6a0044a)`. 0.0.27 at ~/workspace/tools/blood untouched.
- All four NZ Blood sources (w1 fndiff/section/harness + census) recompile clean under 0.0.28 (`blood load` + `blood build --release`, build28/), and the resulting binaries are **byte-identical (sha256) to NZ's 0.0.27 bench-bin builds**. NZ differential sets re-run against the 0.0.28 builds via w1/check.py: PASS fndiff (64), census (219), section (77), harness (8 diffs + 5 extractions). No breakage to quote.

## Per-kernel verdicts

### fn_diff (case_outcome + tally)
- SCALE PASS: 2,025,000 pairs (10× NZ's 202,500), Blood vs Python vs Rust all equal (canonical sha 228053d664f8ba13). Timed single reps under load: Python 22.92 s, Rust 14.48 s, Blood 5.30 s.
- EDGE PASS 8/8: empty, single, all-same (×1000), all-divergent, all-joint-fail, unknown statuses (incl. "PASS"/" pass"/""), unicode (päss, ✅/❌, NUL), 100k-char statuses.
- SOAK PASS: Blood 20/20 reps on the 2,025,000-pair corpus, 0 crashes, 1 distinct output. Peak RSS Blood max 543,712 KB (median 543,440). Rust: peak RSS max 1,405,096 KB (median 1,403,544) — 2.6× Blood — and 7/20 Rust reps were SIGKILLed (wrapper rc 247 = −9) under box memory pressure; all 13 completed Rust reps byte-identical, no drift. Blood never killed.

### _section_size
- SCALE PASS: 83,400,000 B objdump text (10× NZ), hit and full-scan miss, all three equal (hit size 3018782; scan 0).
- EDGE: 11/14 PASS. Three divergences, minimal repros:
  1. **Tab-separated fields (Blood-only)**: text `"\t0\t.text\t00000007\ta\n"`, section `.text` → Python 7, Rust 7, **Blood 0**. Blood's split is space-only; Python `split()` is whitespace-generic. Real objdump output is space-aligned, so NZ's 77 cases never hit it.
  2. **Non-hex size field (Blood-only)**: `"  0 .text  ZZZZ  08122000\n"` → Python raises ValueError (rc 1), Rust panics (rc 101, NZ crash-parity), **Blood returns 0 rc 0** — silently treats an unparseable size as absent instead of failing.
  3. **Size > i64 (both native ports)**: `"  0 .text  ffffffffffffffff  08122000\n"` → Python returns 18446744073709551615; Rust panics PosOverflow (rc 101); Blood traps `integer_overflow in section.parse_hex at main.blood:16` (rc 101). Fixed-width limit, not Blood-specific.
  PASS incl.: empty, truncated (2-field) lines, max u32 size, uppercase hex, duplicate-first-wins, unicode section name, CRLF, CR-only, no trailing newline, binary-ish garbage.
- SOAK PASS (full-scan corpus): Blood 20/20, 0 crashes, 1 distinct output, peak RSS max 224,480 KB. Rust 20/20, peak RSS max 83,492 KB (Rust lower here: it streams stdin; Blood parses the 84.7 MB JSON batch whole).

### harness pure parts (extract_original + diff_report)
- SCALE PASS: 40 MiB + 40 MiB synthetic buffers (10× NZ's 4+4 MiB), all three equal (sha 02c487b21372a626). Timed: Python 23.34 s, Rust 35.16 s, Blood 34.44 s (one rep each under load; NZ-size bench below has the reliable comparison).
- EDGE: 15/16 PASS. One divergence, shared with Rust:
  - **Extraction with flash below FLASH_OF_RAW0** (flash = 0x08122000−16, length 32, 16 KiB image): Python returns **0 bytes** (negative-offset slice `image[-16:16]` is empty); **Rust and Blood both return the 16 bytes at offset 0** (clamped). NZ's W1 extraction cases never went below base. Blood matches the Rust port, not Python.
  PASS incl.: empty/empty, empty/nonempty, single-byte same/diff, diff at last byte, 1 MiB all-same, 1 MiB all-different, prefix+length-diff, zero-length extraction, end-clamp, beyond-image, flash=0, length 10^9, empty image.
- SOAK PASS: Blood 20/20, 0 crashes, 1 distinct output, peak RSS max 524,904 KB (median 524,592). Rust 20/20, 0 crashes, peak RSS max 739,336 KB (median 738,952). (An earlier soak attempt's driver was OOM-killed at Blood rep 16 after 16/16 clean reps; the re-run streamed output to disk and completed 20/20 — driver bug, not a port crash.)

## STABILITY — NZ bench3 suite re-run end-to-end on Blood 0.0.28

Method identical to NZ: bench3.py copied to stab/ (bench-bin blood-* symlinked to the 0.0.28 builds; rust-* and pyref = NZ's), interleaved rotating order, 7 reps, medians, startup separated, output equality asserted on every timed run (bench3 completed = no mismatch). Census row is NZ's **reduced contract, run as-is for stability comparison only**. Route 1 medians, seconds (NZ → OD):

| workload | phase | Python NZ→OD | Rust NZ→OD | Blood NZ→OD | direction reproduced? |
|---|---|---|---|---|---|
| fn_diff | startup | 0.5913→0.3943 | 0.0150→0.0065 | 0.0297→0.0038 | Blood << Python ✓; Blood/Rust order flipped (both ≤7 ms, noise) |
| fn_diff | steady | 7.5077→5.1000 | 3.4924→2.2980 | 0.7797→0.8069 | **Yes** — Blood fastest |
| census (reduced) | startup | 0.5844→0.4052 | 0.0115→0.0078 | 0.0054→0.0107 | Blood << Python ✓; Blood/Rust order flipped (≤11 ms) |
| census (reduced) | steady | 1.3105→1.2225 | 1.0724→0.5998 | 0.0318→0.0698 | **Yes** — Blood fastest (reduced contract only) |
| sectionsize-hit | startup | 0.3075→0.4061 | 0.0183→0.0045 | 0.0048→0.0094 | Blood << Python ✓; Blood/Rust flipped (≤9 ms) |
| sectionsize-hit | steady | 1.1047→0.8725 | 0.4139→0.1925 | 0.3697→0.2173 | **No** — NZ: Blood fastest by 1.1× (near-tie). OD route 1: Rust 0.1925 < Blood 0.2173; route 2: Rust 105 ms < Blood 408 ms < Python 888 ms. Rust fastest on this occasion; both native ports well ahead of Python. |
| sectionsize-scan | startup | 0.5188→0.5793 | 0.0149→0.0079 | 0.0147→0.0227 | Blood << Python ✓; Blood/Rust flipped (≤23 ms) |
| sectionsize-scan | steady | 1.2769→1.1811 | 8.2066†→0.4085 | 0.8949→1.1992 | **Yes** — Rust fastest (†NZ route-1 Rust median was stall-inflated; NZ route 2 Rust 0.395 s. OD agrees with NZ route 2: Rust 0.4085 route 1 / 502 ms route 2; Blood mid-pack ≈ Python) |
| harness-diff | startup | 0.4134→0.2935 | 0.3011†→0.0139 | 0.0096→0.0104 | **Yes** — Blood fastest/tied (NZ †Rust median stall-inflated; min 0.0063) |
| harness-diff | steady | 6.8912→5.0805 | 7.3283†→6.5776 | 2.4101→1.8922 | **Yes** — Blood fastest |

Route 2 (bash date +%s%N, 5 reps, medians of ms; recheck28.sh + hit-steady/harness-py extras) for every ≥10× route-1 cell and the flipped cell:
- census startup: py 445 / blood 117 (one 98,023 ms first-rep stall outlier in Blood's runs — cold page-in after a service restart; median unaffected) → direction holds, magnitude far below NZ route 2's 4×-vs-36 ms scale on both sides.
- census steady (reduced): py 2375 / rust 520 / blood 73 → Blood 32× py, 7× rust. NZ route 2 was 58×/30×: direction holds, magnitude not (Rust faster this occasion).
- fn_diff startup: py 607 / blood 86 ✓. fn_diff steady: py 4336 / blood 618 → 7.0× (NZ 6.5×) ✓.
- section-hit startup: py 308 / blood 75 ✓. section-scan startup: py 291 / blood 81 ✓.
- section-scan steady: py 1273 / rust 502 / blood 1071 → Rust fastest ✓ (NZ: 698/395/1022).
- harness startup: py 580 / blood 77 ✓. harness steady: py 5229 / rust 5967 / blood 1781 → Blood 2.9× py, 3.3× rust ✓ (NZ: 2.9×/3.3×).
- section-hit steady (the flipped cell): py 888 / rust 105 / blood 408 → Rust fastest; NZ's 1.1× Blood-over-Rust claim does not reproduce.

Box conditions: load ~5–30 across the runs (sibling shards active), one service restart mid-soak (soak re-run clean). Absolute seconds are contention-inflated; medians + route-2 cross-checks are the comparisons.

## Bottom line per kernel

- fn_diff: scale/edge/soak/stability all PASS. Confident.
- _section_size: scale/soak PASS; stability: steady-scan direction reproduced, steady-hit direction NOT reproduced (Rust fastest, near-tie in NZ flipped). Edge has two Blood-only divergences (tab fields → 0; non-hex size → silent 0) plus a shared native fixed-width limit (>i64 size traps). Confident for real space-aligned objdump text with valid hex sizes — which is the actual input class — with the two silent-zero cases named.
- harness: scale/soak/stability PASS. One edge divergence (below-base flash extraction clamps to offset 0, returning 16 B where Python returns 0 B), shared with the Rust port.
