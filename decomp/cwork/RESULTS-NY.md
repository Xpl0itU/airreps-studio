# RESULTS-NY — Recipe optimization + full rebenchmark (snapshot 6)

Task NY (maintainer's order, 2026-12-30 11:11, plus extensions 11:13 / 11:17 /
11:34 / 12:13). Basis: MZ counting — executed instructions on the standing
gate corpora, 208 MHz CM4 clock, CPI 1.0. **Seconds are lower-bound
estimates; hardware wall-clock is UNMEASURED** (nothing has been flashed).
Per-record data: `decomp/cwork/nb-benchmarks-snapshot6.csv` (666 rows).
Artefacts: `decomp/cwork/ny/` (panel rows/bytes, Phase-2 rows, verify CSVs,
selections, state file). Tools: `decomp/cwork/tools/ny_run.py`,
`ny_bytes.py`, `ny_merge.py`.

## 0. Read this first — what the headline numbers actually are

The after recipes produce large counted gains, and the mandatory
verification leg (below, §6) checked them three ways. Verdict: the counts
are **real and CONFIRMED (216/216 checked legs), zero convicted, zero
wrong** — but **98.8 % of the Rust delta and 99.8 % of the C delta come
from one mechanism: the harness frame-zero preamble getting cheaper under
the new recipes, not from the port code itself.** On records with no
frame-zero preamble (the ordinary code), the true recipe effect is
**C −2.92 %** and **Rust −14.49 %**. Both statements are in the table;
neither is hidden.

## 1. Recipe policy as found

**Rust — per-record best gated recipe of two:**
- **json** (custom target JSON, `"frame-pointer": "may-omit"`, built-in
  thumbv7em spec otherwise unchanged; core/compiler_builtins rebuilt via
  `-Z build-std` + `-Z json-target-spec` under `RUSTC_BOOTSTRAP=1` on the
  pinned rustc 1.100.1): sheds the frame-pointer complex the built-in spec
  forces (`"frame-pointer": "always"`). Chosen on 405 of 666 records.
- **o3** (`-C opt-level=3` replacing the standing per-record opt field):
  chosen on 258 records; its big wins are loop unrolls (see §6).
- Standing recipe kept where neither beat it gated. **Rejected:** opt-z
  (worse on net, +17.59 % on the panel counted set, and 3 DZ
  outlined-function tripwire errors), LTO fat (byte-changes 6/40 panel
  records, counted +0.92 % — no gain), opt-2 (≈ o3, never better where it
  mattered). `-C force-frame-pointers=no` and
  `-C llvm-args=-frame-pointer=none` are **byte-identical inert** against
  the built-in spec (proven on the panel) — the JSON route is the only
  frame-pointer remedy. The movw/movt constant-synthesis cost is **not**
  removed by any flag or by the JSON route (measured unchanged); it stands
  as a named residue.
- **Fragility (recorded):** the JSON route leans on three unstable
  surfaces (RUSTC_BOOTSTRAP on stable, `-Z build-std`,
  `-Z json-target-spec`); core rlib hashes change with toolchain/config;
  a toolchain bump fails as metadata/E0461 errors. It is a policy for a
  future build tranche to adopt deliberately, not a silent default.

**C — per-record best gated recipe of two:** **-O2** (chosen 596) /
**-O3** (chosen 30), replacing the standing per-record opt (panel slice:
all gcc13@-Os). `-fomit-frame-pointer` is a complete no-op (0/40 byte
changes — GCC -Os already omits it here). Standalone `-flto` objects are
digit-identical to plain -O2 in total and per record on the panel — no
separate LTO policy. No semantics-changing flags were used anywhere
(-ffast-math family excluded by the brief).

**Strip verdict (as ordered, measured honestly):** strip of debug/symbol
info changes **neither executed instructions nor `.text` bytes** on the
measured records (panel probe: target record's object 840 B before and
after `strip=symbols`; code bytes identical in every byte-filter leg,
since the standing recipe already builds `-C debuginfo=0` / no `-g`).
Strip is a no-op for this pipeline — reported as measured, no gain
claimed. Object/segment size effect: none beyond what debuginfo=0
already gives.

## 2. Phase 1 panel (40 records, both languages, fully counted)

Rust (counted, common intersections): o3 −28.42 % (24 rec), o2 −28.44 %
(23), oz +17.59 % (34), lto +0.92 % (5), json −0.33 % (38, but improves
35/38 records individually — its panel subset is dominated by two huge
records whose counts barely move; per-record it is the most consistent
recipe). C: -O2 −20.67 %, -O3 −20.87 %, -O2+LTO identical to -O2,
-fomit-frame-pointer no-op. The panel under-samples the frame-zero class
(6 of 31 comparable panel records) — pool-wide effects are larger for
exactly that reason (§6 reconciliation, compositional, stated by the
verification worker).

## 3. Phase 2 pool-wide (666 records) — gate discipline

Every record: byte filter under both candidate recipes per language;
byte-identical ⇒ after = before (recipe-noop, no counting needed);
changed ⇒ fresh before + after counting on the common case intersection
(ny_run), full gate (comparable ≥ baseline and ≥ before, failures = 0,
blocks ≥ baseline and ≥ before, tier ≥ baseline) **and** LZ fn_diff
IDENTICAL for the chosen build. Chosen after = lowest-insns gated
recipe. Daemon: in-worktree x86-64-v2 builds, md5
`c5e6a0ff64a81e9cc23ff500632632c8`, hostsig `ce3fd0536697590d` (the
post-rust-src build; delta vs the older 51ad2e04… build is .rodata
panic-path strings only — proven cosmetic); controls reproduced
digit-exact before counting on every shard (0x081d1738 → orig 185, C 38,
RS 114; 0x0828d724 → orig 3087, C 2571, RS 3497). Integration
cross-check: Phase-2 before figures match the landed snapshot-5/NV packs
with **zero mismatches** in ny_merge's comparison over the fields both
sources carry (one exception class in §6).

Outcomes: C — noop 39, counted-keep 627, recipe-rejected 0 (one record,
0x081dece0, had C-o3 gate-fail and fell back to gated o2). Rust —
counted-keep 663, recipe-rejected 2 (below), noop 0 (json changes bytes
on every record). LZ: 310 + all-Phase-2 per-language runs IDENTICAL
except the two divergences below and one untestable.

**Recipe-rejected (after = before stands):**
- 0x0822f010 RS: LZ DIVERGENT under both o3 and json → rejected (also
  oc-source-changed, §5).
- 0x082c0948 RS: LZ DIVERGENT under both recipes → rejected (also
  oc-source-changed, §5).
- 0x081dece0 RS-json: driver `_link_extract` RuntimeError → fell back to
  gated o3 (counted). C-o3 gate-failed there → fell back to gated o2.
- oz panel tripwires (not in the winning set): 0x081ca518, 0x08204fc4,
  0x082115cc call orphan OUTLINED_FUNCTION clones under opt-z.
- 0x0828f1a8: LZ-untestable both languages ("no C counterpart in the
  tree or in git history"); its after numbers stand on the adjudication
  gate alone, stated per the brief.

**Special record 0x081e672c:** byte-check only (its gate proof is
harvested-entry-state; the formed chain yields 0 comparable cases). All
four candidate recipes change its bytes → after cells marked
`unmeasured-recipe-changed`, Original unmeasured. Never filled from
trend.

## 4. The five-column table (MZ basis, seconds, lower-bound estimates)

Comparable pool = **588 records**: the 666 minus the 77 OC-affected
records (§5) minus 0x081e672c (unmeasured by design). Deltas are
before→after per language, plain direction: negative = after is faster.

| Set | Original | C-before | C-after | Rust-before | Rust-after | C Δ | Rust Δ |
|---|---|---|---|---|---|---|---|
| Pool comparable (588) | 0.02067 | 0.55323 | 0.29295 | 0.27543 | 0.08059 | −47.05 % (faster) | −70.74 % (faster) |
| Placed-149, comparable subset (85) | 0.01300 | 0.02674 | 0.01852 | 0.02042 | 0.01049 | −30.74 % | −48.61 % |
| Placed-149, all (pre-OC sources) (149) | 0.01338 | 0.03318 | 0.02192 | 0.02591 | 0.01193 | −33.94 % | −53.96 % |
| Audio set, comparable subset (73) | 0.00052 | 0.14593 | 0.07631 | 0.00086 | 0.00066 | −47.71 % | −22.86 % |
| Frame-zero family (267) | 0.00269 | 0.53597 | 0.27619 | 0.25959 | 0.06705 | −48.47 % | −74.17 % |
| Ordinary remainder, no frame-zero preamble (321) | 0.01797 | 0.01726 | 0.01676 | 0.01583 | 0.01354 | −2.92 % | −14.49 % |
| Snapshot-5 ≥1.5× outliers, comparable subset (14) | 0.00010 | 0.00008 | 0.00007 | 0.00013 | 0.00010 | −4.69 % | −19.65 % |
| Sim-render class (85) | 0.00051 | 0.17320 | 0.08992 | 0.00071 | 0.00059 | −48.08 % | −17.08 % |
| Pool excl. sim-render class (503) | 0.02016 | 0.38003 | 0.20303 | 0.27471 | 0.08000 | −46.58 % | −70.88 % |

Per-record instruction counts, recipes and verdicts:
`nb-benchmarks-snapshot6.csv`. Before-side pool (snapshot 5 + NV, 666):
C 120,764,492 / RS 58,940,514 insns per NY-VERIFY's accounting; Phase-2
fresh-intersection recounts give C 120,651,834 / RS 58,858,889 — the
small difference is case-intersection composition, not error (§6).

## 5. OC overlap (coordination, RESULTS-OC.md §7)

Task OC changed the C/Rust sources of 60 records, pulled 16 more back
to stock/asm standing, and left 1 (0x082d4b00) pending a decision —
**all 77 are in the NY pool** (list: `decomp/cwork/ny/oc-overlap.json`).
Decision taken here, as OC's notice offered: **excluded from every
before/after claim in snapshot 6.** Their CSV rows keep their before
figures (measured on pre-fix sources) with after cells marked
`excluded-oc-source-change` and `oc_status` set; set totals are computed
over the 588 comparable records. Re-baselining their before legs from
the oc-fix batch branches was NOT done — those sources are not
integrated and are NX-2/R1's validation population; NY does not
pre-empt it. Recipes themselves are untouched by OC. Note 64 of the
v5 placed-149 are in the OC-77 — the placed row above is the honest
85-record comparable subset, with the all-149 pre-OC-source row shown
alongside for continuity.

## 6. Verification leg (maintainer's too-good-to-be-true check)

Full reports: `RESULTS-NY-VERIFY.md` (before) and
`RESULTS-NY-VERIFY-AFTER.md` (after), CSVs `verify-before.csv` /
`verify-after.csv`.

**Before leg:** population 101 rows (all ratio ≥2.0, top-15 |Δ|, all
ratio ≤0.5 split 93 sim-render + 3 others full-checked, 10-record
stratified sim sample, 70 mechanical). Verdicts: **CONFIRMED 4,
ARTEFACT 97, WRONG 0, CONVICTED 0.** Triple-check: 31/31 fully-checked
records recount digit-exact on a second daemon route. ARTEFACT classes:
- **sim-render-frame (93 records):** the C candidate byte-zeroes a local
  2048 B `_frame` (~6,155–6,200 insns/case) before its transcribed body;
  stock does 5–101 insns of real work and never zeroes a frame; the Rust
  ports carry no render. The class carries 39,718,715 of the pool's C
  insns (32.9 %) and 64.0 % of the entire before-side pool delta. Pool
  ratio excl. class: **0.7253**, not 0.4881. The audio set's ~0.03 ratio
  is this class at maximum concentration; the frame-zero family is the
  same class. (0x0834615c's before RS figure already counts the
  LX-corrected port — no new conviction.)
- **trivial-entry (4):** 1–2-insn constant/identity bodies; the 2.5–3.0×
  ratios are Rust entry overhead on bodies with no measurable work.

**After leg:** population = all 203 comparable extreme legs (after ratio
≤0.5 or ≥2.0 per language; none ≥2.0 exists) ∪ top-15 |Δ| per language ∪
both ≥25 % sets = 216 checked legs. Verdicts: **CONFIRMED 216, ARTEFACT
0, WRONG 0, CONVICTED 0.** Method: fresh Capstone disassembly of stock +
both recipe builds per fully-checked record (74/74 disassembly jobs),
work accounting reconciled with the Phase-2 rows (headline totals
reproduce digit-exact), triple-check recounts 15/15 legs digit-exact
across 5 records incl. both controls and the #1 C and #1 RS
contributors. Findings:
- (a) RS −70.74 %: the **frame-zero preamble** is the mechanism. The
  FZ-both class (179 records) is 98.8 % of the RS delta (−74.34 %
  internally). Standing Rust compiles the `write_volatile` frame loop
  per-byte (~4–5 insns/store); -O3 unrolls it ×64 (64 `strb.w` under one
  back-branch; section 72→318 B) with **all stores preserved** — same
  work, cheaper loop. Recipe split: o3-chosen 249 records −72.24 %,
  json-chosen 339 records −3.13 %.
- (b) C −47.05 %: FZ classes (266 records) are 99.8 % of the delta
  (FZ-both 68.0 %, FZ-C-only 31.8 %); the no-FZ residual is −2.92 %.
  -O2 rotates the volatile byte loop to a post-increment store
  (6→3 insns/store); -O3 partially unrolls ×8–10.
- (c) Sim-render × after recipes: the class (85 comparable) is a strict
  subset of FZ. **No word-store conversion and no dead-store elimination
  in any of 37 C disassembly jobs** — the stores are `volatile`, which
  forbids both; stores preserved 1:1. Class shares of the after deltas:
  C 32.0 %, RS 0.1 %. Pool excl. class: C −46.58 %, RS −70.88 % — the
  headlines stand with the class separated (table §4).
- Zero store eliminations in 74 disassembly jobs; every after build
  passed the gate and LZ (exceptions in §3).

**Named gaps (not papered over):** the after-leg triple-check recount is
at sample depth (5 records / 15 legs), not the full 37-record full-check
set. 20 records carry a BEFORE-side rs_before mismatch vs the
snapshot-5/NV packs (max 2,664 insns, none extreme or top-15) — flagged
for the before audit; no after verdict is affected. Panel totals are
not digit-reproducible from Phase-2 rows; the panel↔pool reconciliation
is compositional (frame-zero sampling), as stated.

## 7. Flag lists — whose bytes change under the winning policies

Saved in full: `decomp/cwork/ny/jv3-flags.json`.
- **JV3 candidate placed set (189 records, built-but-unpublished):**
  Rust bytes change on **189/189**; C bytes change on **180/189**.
- **Shipped v5 placed set (150 = 149 spans + contained alternate
  0x08294ecc):** Rust bytes change on **150/150**; C bytes change on
  **143/150** (the C change set incl. MagicPairing's module is inside
  this population).
Any future build adopting the §1 policy changes these records' bytes —
that is the parent's republish decision with the maintainer. JV3
publishes from NK's recorded generation trees and v5 is byte-frozen;
nothing here touches either.

## 8. NX-impact statement

A recipe change under §1 affects only **instruction-count and byte-level**
conclusions: benchmark figures, byte-presence/span checks, package
hashes, and any NX statement whose evidence is a compiled artefact's
bytes or counts. It cannot affect NX's **source-semantics** conclusions:
record-level source reviews, the tail-call conviction class and its
evidence, coverage accounts stated over sources/corpora, and the
MagicPairing/handover source findings stand exactly as audited, because
NY changed no source. (The two LZ divergences in §3 were found on
records OC already had in its fixed population; they are recipe-build
divergences on pre-fix sources, reported here for the parent, not new
source findings.)

## 9. Safety confirmations (maintainer's 2026-12-30 11:17 reinforcement)

1. **Gate discipline held, per leg:** every counted after number traces
   to a build that passed the full adjudication gate AND LZ fn_diff
   IDENTICAL (sole stated exception: 0x0828f1a8, gate-only, named).
   Any gate-leg failure ⇒ recipe-rejected, before number stands (§3
   list). No "close enough" was applied anywhere.
2. **Nothing landed into build paths:** NY's outputs are this report,
   snapshot 6, the `ny/` artefacts and the three new tools. The
   driver/cprobe env-hook patches lived only on NY worktree branches
   and are **NOT** in this landing; JV3's and the published packages'
   build inputs are untouched. The §1 policy is documented as exact
   flag sets for a future build tranche.
3. **Every number traced or marked:** unmeasured cells are marked
   (0x081e672c; Original cells derive from the counting rows'
   orig_insns). No cell was filled from a panel trend.
4. **Nothing flashable, nothing flashed.** No package was built by NY.

## 10. Shard disposition (watchdog record)

Phase 1: NY-JSON done; NY-PANEL-RS done (branch ny-panel-rs);
NY-PANEL-C done (ny-panel-c); NY-VERIFY before done (ny-verify).
Phase 2: Shard A (1–167) done (ny-p2a, 62f5d726f). Shard B original
(168–334) errored in a VM restart drain; Shards C (335–500) and D
(501–666) were stopped by execution-risk notices on their fresh
worktrees. **Successor P2BCD (ny-p2b, 130b0d600) covered 168–666 from
B's on-disk state** — no range was redone, no record is missing: the
final table accounts for all 666 (588 comparable + 77 OC-excluded +
0x081e672c unmeasured-by-design). NY-VERIFY-AFTER: first worker ended
without a report; continuation finished from its va-scratch state
(ny-verify-after, 863d5fd4e). Checkpoint history: NY-STATE.json.
