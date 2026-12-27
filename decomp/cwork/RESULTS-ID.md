# RESULTS-ID — trace-prof: hot-path ranking on both cores (HZ ranked plan item 4)

Tool: `decomp/tools/trace-prof/` (Rust, std-only, portable by
construction like fw-opt/size-ledger — no host stamp of its
own; its admission is the reconciliation gate below). Two
modes, `dsp` and `cm4`. Ranking tables:
`decomp/cwork/trace-prof-dsp-ranking.json`,
`decomp/cwork/trace-prof-cm4-ranking.json`. Raw traces:
`decomp/cwork/trace-prof-dsp-prof.json` (xtensa-rs prof mode),
`decomp/cwork/trace-prof-cm4-hist.json` (cm4-boot-hist.ts).

## §1 Trace sources and their limits

**DSP — xtensa-rs `prof` mode (new, additive).** The pinned
audio-loop drive recipe (drive.ts of record, via IA's Rust
port) with a per-PC [instructions, cycles] histogram taken
in `step_one` at the exact point the core increments its
instruction counter, windowed per drive by `drive()` /
`boot_outcome()`, plus a per-window call slice (call-log
records in the window, by target, [total, non-stubbed]).
The `drives` mode output after the change is byte-identical
to IA's TS admission pin — the prof machinery is inert when
off. Windows cover the six named drives; the inter-drive
recipe glue on the stream path (PISPLIT copy + three
constructed calls between library_load and stream_init) is
deliberately unwindowed and appears in no ranking.
Attribution: a PC belongs to the greatest known entry ≤ PC,
entries = the union of both paths' call-log targets (291)
+ the five drive entry points. Limits: a body reached only
by fallthrough from a neighbour attributes to that
neighbour; RAM-resident library code (0x042xxxxx /
0x046xxxxx windows) and XIP code share one entry space, as
they share one call graph. Everything here is
ASSUMPTION-TRACK data (the drives run with the default
assumption set, as pinned) — relative benchmarking only,
never audit evidence.

**CM4 — the honest SoC boot, via a new pcHist facility.**
`emulator/cm4.ts` gains `pcHist` (Task ID, additive,
debug-tooling class like the Task BI trace ring): stepInner
counts every executed instruction by PC at the same point
`instructions` increments, so the map sums to the core's
instruction counter by construction; null = off, and the
emulator suites pass 86/86 with the facility present
(cm4 + audioLoop + bootregion test files). The generator
`decomp/tools/trace-prof/cm4-boot-hist.ts` runs the genuine
SoC configuration of `emulator/d1Closure.test.ts` (evidence
NVDM areas, built boot region, reconstructed security
registers, 0x1A3 = 0x00) in 250k-cycle chunks. **Boot-path
boundary**: chunks run to a fixed 260; the boot path is the
prefix up to and including the last chunk that discovers a
previously-unseen PC (chunk 180; 21,122,284 instructions),
followed by a 79-chunk, ~7.3M-instruction zero-discovery
suffix (the periodic service loop only revisits code).
A shorter suffix, any fault event, or a halt aborts the
generator with no output. Attribution: census ledger ranges
[address, address+size). **The structural limit, stated
plainly: the ledger covers the flash image only. 59.5% of
the boot path executes in sysram** (the loaded framework:
send funnel, waits, service loop) **and a further 0.55% via
the RAM alias window — that code is not census code, so it
is reported as region buckets, never attributed to ledger
rows.** There is no pre-existing pinned CM4 hot ranking to
reproduce; the CM4 gate is therefore reconciliation +
independent recount (§2), and the CM4 ranking claim is
limited to this generated trace.

## §2 Gates — all PASS, fail-closed

DSP (in trace-prof, before any output is written):
1. Every drive outcome in the prof run equals the pinned
   baseline count: boot 541,424; ancInit 4,020; streamInit
   278,932; peqHandler 577; ancGainHandler 784;
   processEntry 232. ✔
2. Every window's histogram sum equals its drive's count,
   and the path-A and path-B boot histograms (same recipe,
   two fresh cores) are identical maps. ✔
3. Per window, for **every** call target: histogram count
   at the entry PC ≥ the window's non-stubbed call count
   (two independent counters in the same run — the
   interpreter's step counter vs the call log). ✔
   Most-called examples: boot 0x427c074 — 7,305 non-stubbed
   in-window calls vs 7,308 entry instructions (surplus 3 =
   fallthrough entries); stream_init 0x469a644 — 766 vs 766.
Negative test: a prof file with boot.instructions bumped
by 1 aborts with `gate: drive boot count 541425 != pinned
baseline 541424`, exit 1, and no output file is written. ✔

CM4 (generator + trace-prof):
1. Pass-2 deterministic replay (fresh SoC, identical chunk
   sequence) lands on exactly 21,122,284 instructions. ✔
2. Break counts (machine breakpoint facility, independent
   of pcHist) equal the histogram at the three hottest
   ledger entries: 0x81cc1ca 1,695,980; 0x81e64c0 1,753;
   0x81ca190 165,855. ✔ (trace-prof re-checks these from
   the emitted file and refuses a file without them.)
3. Histogram sum == recorded boot-path total 21,122,284. ✔

## §3 DSP rankings (assumption track, pinned drives)

Boot (541,424 insns; unattributed 44):

| entry | insns | share | cycles | calls (path A) | hottest PCs |
|---|---|---|---|---|---|
| 0x4691ed4 | 171,092 | 31.6% | 239,524 | 12 | 0x4691ed7/ed9/edb ×34,216 |
| 0x4691ee4 | 168,222 | 31.1% | 210,276 | 6 | 0x4691ee7/ee9/eeb ×42,054 |
| 0x806e510 | 85,256 | 15.7% | 127,862 | 53 | 0x806e51c/51f ×42,562 |
| 0x427b568 | 36,307 | 6.7% | 43,572 | 4 | 0x427b575/577/57a ×7,259 |
| 0x427c074 | 29,223 | 5.4% | 51,141 | 7,309 | entry ×7,308 |

The boot is dominated by two adjacent entries into the
RAM-resident copy library (0x4691ed4 / 0x4691ee4 — the
PISPLIT/library copy loops, ~5 insns × ~34–42k iterations)
and the XIP wait loop at 0x806e51c (2 insns × 42,562).

stream_init (278,932 insns): the same wait loop 0x806e510
takes **55.3%** (154,212 insns; the 0x806e51c/51f pair ×
77,100), then 0x4699d10 10.4%, 0x469a450 7.5%,
0x46959c8 5.5%, 0x4699f9c 4.8%. anc_init (4,020):
0x806e510 60.5%. Handlers are small and flat: peq_handler
(577) top 0x803f394 18.0%; anc_gain_handler (784) top
0x803f394 19.9%; process_entry stops at the A5 wall at
232 insns (0x468f398 74.6% of the partial path) — a
partial-path ranking, labelled as such by its total.

## §4 CM4 boot-path ranking (21,122,284 insns)

Region split: **sysram 12,568,412 (59.5%)**, ledger flash
functions 8,368,000 (39.62%), RAM alias window 116,677
(0.55%), flash outside ledger 69,195 (0.33%).

Top ledger rows (share of the whole boot path):

| entry | insns | share | stock B | build B | Δ B |
|---|---|---|---|---|---|
| 0x81cc1ca | 5,099,764 | 24.14% | 10 | 10 | 0 |
| 0x81e64c0 | 1,080,680 | 5.12% | 66 | — null — | — |
| 0x81ca190 | 829,275 | 3.93% | 12 | 12 | 0 |
| 0x81e672c | 457,602 | 2.17% | (asm stay, no size row) | | |
| 0x81ca180 | 233,047 | 1.10% | 16 | 16 | 0 |
| 0x81d0bfc | 66,342 | 0.31% | (asm stay) | | |
| 0x81e6378 | 60,148 | 0.28% | 80 | 180 | +100 |
| 0x81cb774 | 53,208 | 0.25% | (asm stay) | | |
| 0x81cb794 | 43,680 | 0.21% | (asm stay) | | |
| 0x82665ee | 42,004 | 0.20% | 126 | 204 | +78 |

0x81cc1ca is a 3-instruction poll loop (its three PCs at
1,695,980 executions each, + two at 5,912) — the flash-side
busy-wait, entered 1.7M times. 0x81e64c0 is
nvdmCksumSection (the emulator bench harness's own named
function): checksumming the NVDM areas; its size-ledger
row is one of IC's named not-produced rows (descriptive
symbol), so no build bytes exist — the join reports null,
never a substitute. 0x81ca190 / 0x81ca180 are scatterZero /
scatterCopy (165,855 loop iterations). **The hot flash set
is size-exact (Δ 0) almost everywhere it matters.**

## §5 The joined hot×grown table — phase 4's candidate order

Converted rows ranked by insns × Δbytes (Δ > 0 only),
from `trace-prof-cm4-ranking.json` (`hot_x_grown`):

| # | entry | insns | share | Δ B | insns×Δ |
|---|---|---|---|---|---|
| 1 | 0x81e6378 | 60,148 | 0.28% | +100 | 6,014,800 |
| 2 | 0x81e6658 | 37,330 | 0.18% | +88 | 3,285,040 |
| 3 | 0x82665ee | 42,004 | 0.20% | +78 | 3,276,312 |
| 4 | 0x81cee50 | 26,624 | 0.13% | +42 | 1,118,208 |
| 5 | 0x830a0c0 | 23,465 | 0.11% | +24 | 563,160 |
| 6 | 0x81cf478 | 21,872 | 0.10% | +24 | 524,928 |
| 7 | 0x8308e80 | 20,520 | 0.10% | +24 | 492,480 |
| 8 | 0x81e9310 | 21,872 | 0.10% | +20 | 437,440 |
| 9 | 0x8309fb0 | 16,490 | 0.08% | +24 | 395,760 |
| 10 | 0x830a390 | 16,490 | 0.08% | +24 | 395,760 |

(The full top-25 by instructions and the full hot×grown
top-25 are in the ranking JSON.) The honest read: on the
boot path, **hot and grown barely overlap** — the three
hottest converted rows are byte-exact, the biggest growers
(IC §4) are cold on this path, and the joined leaders sit
at ≤0.28% share each. The boot path's real hot spot is the
sysram framework (59.5%) plus the 0x81cc1ca poll — stock
code our conversions do not touch. fw-opt iterations
should therefore expect their boot-path wins from the
§5 order, in order, and not from the size table's
headline growers.

## §6 Gates checklist (Ship-It pattern)

- (a) Figures from raw outputs: every number above is
  re-derived from the two ranking JSONs and the two raw
  trace files; the §2 gate figures are the tools' own
  printed checks from the delivered runs.
- (b) Counts re-derived: DSP window sums == drive counts
  for all 11 windows (6 drives × paths, boot twice);
  CM4 histogram sum == 21,122,284 == pass-2 replay total.
- (c) Sources build as a set: xtensa-rs and trace-prof
  `cargo build --release` clean (warnings only, API-parity
  methods); cm4-boot-hist.ts bundles with esbuild;
  xtensa-rs `drives` output byte-identical to IA's TS
  admission pin after both prof changes.
- (d) Name scrub: 0 matches for the maintainer's personal
  name across all new files.
- (e) No TS behaviour change: pcHist is additive and
  off by default; emulator cm4 + audioLoop + bootregion
  suites pass 86/86 with it present; no TS file other
  than cm4.ts was touched, and xtensa.ts is untouched.

## §7 Scope limits (named, not hidden)

- DSP rankings are assumption-track data over the pinned
  drives only; process_entry is a 232-insn partial path
  to the A5 wall, and no audio period exists to profile
  (HZ Q1/Q2 — unchanged).
- DSP attribution is nearest-preceding-entry over call-
  log targets; a fallthrough-only body folds into its
  predecessor. Block-level detail is per-PC (top 10 PCs
  per function in the JSON), not CFG blocks — neither
  core's trace source carries block boundaries.
- CM4 ranking covers the boot path of one configuration
  (the honest evidence config) up to service-loop onset;
  it says nothing about connection-lifecycle or audio-path
  hot sets, and 59.5% of even this path is sysram code
  outside the census, reported by region only.
- The CM4 cycles column is not emitted: the pcHist
  facility counts instructions (the CM4 timing model is
  documented separately in docs/timing-model.md); DSP
  rows carry cycles from the Xtensa core's cycle model.
