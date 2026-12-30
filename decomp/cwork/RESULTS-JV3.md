# RESULTS-JV3 — Programme JV3: integrate all Rust ports into the custom image (.CUSTOM v6, S865)

Status: **IN PROGRESS** (draft state; updated at every checkpoint).
Publication: **HELD for Task NX clearance** (maintainer gate change,
2026-12-30 06:31). Nothing in this file is a published package until
§7 records the publish commit.

## 0. NX PICKUP BLOCK (candidate state for the deep-validation programme)

- v6 candidate package: **BUILDING** from the build-#1 placed set
  (log `decomp/cwork/jv3/package-build-1.log`). Sha256 + size land
  here the moment the candidate exists.
- Final placed-set list: `decomp/cwork/jv3/placed-set-1.json`
  (**190 records**; the segment build's report is
  `decomp/cwork/jv3/on-report-1.json`, segment sha256 `ae8b9ecc…`).
- Residue census: **476 refused of 666** — 292 contained-entry guard,
  168 guard-A/B displacement, 16 object audit (§3.2). Every refused
  record is named with its mechanism in the build report's
  `rust_ports.refused` list.
- Open blocker for the parent: the NR fix is NOT in this candidate
  (§5, measured build-path blocker).

## 1. Pool reconciliation (settled, re-derived from the ledger)

The brief's pool arithmetic (566 + 100 − 1 = 665) does not survive
contact with the ledger; the re-derived pool is **666 distinct ports**:

- The ledger (11,650 rows) carries **665 rows** whose
  `c_conversion.source` names a `.rs` file.
- NU's snapshot 5 measured **566** rows = 565 ledger `.rs` standings +
  **0x081e672c**, whose port file (`decomp/src/rust/fn_081e672c.rs`,
  NB-S2 keep, gate 9 comparable / 0 failures / coverage 23/23) exists
  and whose blob is byte-identical to the snapshot-5 row, but whose
  ledger row still named its C source — an NB-S2 bookkeeping gap.
  JV3 payload `adjudication-jv3-pool.json` corrects that one row's
  `c_conversion.source` (record-diff = exactly that row, `c_conversion`
  only); builder candidates 665 → **666**.
- NV's discard (0x081ca180) was never a port: its ledger row is a C
  row and it is not in snapshot 5. It is not subtracted from anything.

Pool classes (per landing programme, from each port's landing record):
original IJ-era pool, NC audio set (86), NV overnight keeps (100),
NE handover keeps, NB-S2/S3 keeps. The per-class placed split is
computed from the final placed set in §3.

## 2. Generation tree

Worktree `jv3-wt`, branch `jv3`, based on origin/main `ad6b6806a`
(NV close). JV3 commits, in order:

- `4b1988b82` + `715ff43bd` — the NR role-adoption fix, cherry-picked
  from branch `nr-fix` (C sources only; see §5 for its build-path
  blocker).
- `57d426011` — NB-S3's deferred 0x08210a60 keep restored (source from
  `c6d7dcea1`; NK had reverted it on main to repair the v5 witness).
- `f3d62e7b2` — pool reconciliation payload applied; MP wiring:
  `build_segment.py` sets `MP_RUST=1` itself when `--rust-ports` is
  passed and MP_RUST is unset, so a pinned generation tree reproduces
  the Rust-MagicPairing segment under `--check` with no ambient env.
  Control proven the same run: the same tree without `--rust-ports`
  reproduces the standing C-module segment sha `3996c307…` exactly.
- `49f8f349c` — twin strip (see §3.1).

## 3. Phase 1 — placement campaign

Method unchanged from MS/MT/JV2: the segment build's own guard stack
(object audit → guard A → contained-entry guard with MS-A TRUNCATE
recovery → audited-span guard B → containment), per-record recipes
from the ledger's `probe_semantic_build`, exact-hold + LZ IDENTICAL
standing behind every port from its landing gate.

### 3.1 The twin problem and the strip

Build #1 failed at the final link: exactly two records
(0x08295d64, 0x081cd3d0), each with a multiple-definition error and a
succeeding-entry span overlap. Root cause, computed over the whole
pool: a Rust entry replaces the promoted byte-PASS entry at its
address, but when that entry's C form lives in a **shared cluster
compilation unit** (one `.S` file defining many functions), the unit
stays in the link for its unported siblings and defines the symbol a
second time. **All 27 byte-PASS Rust candidates are such twins**
(cluster_081c8000.S ×11, cluster_08288000.S ×8, cluster_08210000.S ×2,
cluster_08290000.S ×2, lc_082d.S ×2, cluster_08278000.S ×1).

Fix (JV3 generation tree only): the merge loop records each replaced
entry's (file, section); at the compile stage those sections are
stripped from the compiled cluster objects
(`objcopy --remove-section` + `--strip-symbol`). Byte-safe by
construction: a byte-PASS form is byte-identical to stock, so if a
later guard refuses the Rust entry, the span falls to residue with
identical bytes. The alternative (refusing 27 proven ports) was
rejected; source surgery on the shared clusters was rejected (it
would risk the standing OFF segment).

### 3.2 Build #1 result (pre-sweep)

Segment sha256 `ae8b9ecc…`; confinement PASS (204 declared regions,
23,429 diff bytes, **0 outside the change set**).

- Placed: **190 of 666** (JV2's 150 minus 0x08210a60, plus 41 new).
- Refused: 476 — contained-entry guard 292, guard-A/B displacement
  168, object audit (extra allocated sections) 16.
- Truncated placements: 24. Short sections: 55 (recorded, per JU).
- Twin-strip records placed: 9 of 27 (the rest fall to the ordinary
  guard classes above).
- **Regression: 0x08210a60** (JV2-placed, NB-S3 keep) is refused —
  the keep's audited span at its recorded recipe now displaces
  promoted entry 0x08210ae8. It is in the z/s sweep below; if no
  recipe admits it, the record is refused by name and JV3 reports
  149 of JV2's 150 carried over, with the keep as the named cause.

### 3.3 The z/s sweep (MT-A method)

`decomp/cwork/jv3/jv3_sweep.py` (MT-A's sweep adapted): every
guard-refused record compiled at opt-level s and z with the exact
build recipe and audited as the build audits; clearance = the
refusal's named mechanism no longer triggers at that size (contained
victim outside the span / displaced entry outside the span / extra
sections gone). Clearers are re-gated at the new recipe (exact-hold,
comparable ≥ baseline, 0 failures, full coverage, LZ IDENTICAL)
before their ledger `probe_semantic_build` is updated by payload;
the build is then re-run and its guard stack is the verdict.
Per-compile timeout 300 s and incremental output after the first run
starved under box contention (one 3 KB file held a rustc for over an
hour at ~3% CPU share while Task NX's worktrees compile in parallel).

Sweep outcome: **starved, not completed.** The first run processed
~300 of 476 records in memory (results lost when the run was killed
— the original script held them in memory; JV3's adaptation writes
incrementally, but by then the box load had reached 13+ on 1.5 cores
under Task NX's parallel compiles and individual rustc invocations
ran for over an hour at ~2–3% CPU share, one leaving a zombie child).
The sweep was stopped and build #1's placed set stands as the
candidate set: the sweep is a placement maximiser, not a gate, and
every record it might have admitted remains refused **by name** with
its build-#1 mechanism in the census. Re-running the sweep on a quiet
box is the named route to a larger placed set in a future generation;
it does not block NX (NX validates the placed set as built).

Placed split by landing programme (proof-text classification over
the ledger; the two small lines' keeps mostly cite their own task
names and fold into the original-pool row): original pool (JV2's
480, incl. the NE handover and NB-line keeps) **151 placed of 480**;
NC audio **23 of 82** identified (86 landed, 4 proofs cite no NC
marker); NV overnight **15 of 100**. JV2 carry-over: 149 of JV2's
150 placed records are placed again; the one loss is 0x08210a60
(§3.2).

## 4. MagicPairing module

Integrated via `MP_RUST=1` (NT's build switch; JV3 wiring makes it
follow `--rust-ports`, §2). The module in the ON segment is the Rust
build (6,620 B, opt-level z, machine-outliner off — NT's recorded
config); the C-module control build reproduces `3996c307…`, proving
the switch is the only module variable. In-package harness proof is a
Phase 3 leg (§6).

## 5. The NR fix — build-path blocker (measured, not assumed)

The brief carries the NR role-adoption fix as v6's one deliberate
divergence, integrated "via the C build path". **That path does not
exist for these two units, and the fix is therefore NOT in the v6
candidate.** Evidence:

- Both units (0x081fa540, span 136 B; 0x081fab14, span 756 B) are
  promoted entries whose build inputs are the shared cluster assembly
  file `decomp/src/app/cluster_081f8000.S` (modules.json). The segment
  build never reads their `.c` files. Empirical control: the JV3 tree
  WITH the NR C sources cherry-picked reproduces the standing OFF
  segment `3996c307…` byte-for-byte — the fix changes no built byte.
- The fixed C sources compiled standalone at the segment recipe
  measure **220 B** (refresh, span 136 B) and **1,200 B** (handler,
  span 756 B) at both -Os and -Oz (gcc 13.2.1, pipeline CPU_FLAGS):
  overshoots of 84 B and 444 B. The C-semantic forms are not
  size-faithful; that is why no C-semantic conversion is placed in
  any package (only byte-PASS forms and Rust ports are).
- The remaining route — realising the fix in the cluster `.S`
  byte-form source, with NR's scenario differential re-run against
  the shipped bytes — is a new mechanism outside the JV3 brief and
  outside NR's staging (NR staged the C source and left integration
  to JV3 without specifying it). JV3 does not invent it under time
  pressure: the fix stays staged as source (JV3 branch commits
  `4b1988b82`, `715ff43bd`), the v6 divergence list is **empty**, and
  this blocker is the first open item for the parent (§8).

## 6. Phase 3 — acceptance suite

Runs on the candidate package; legs land here as they complete.

- **Confinement (segment level)**: PASS — build #1 report: 23,429
  diff bytes vs stock, 0 outside the 204 declared change-set regions.
- **Placed-set benchmarks (MZ basis)**: 174 of the 190 placed records
  carry snapshot-5 counting rows with sources byte-identical to the
  measurement basis (git-verified against `cff0ea1a6`): C 15,114,508
  insns (0.07267 s est) → Rust 5,429,934 insns (0.02611 s est),
  **−0.04656 s (−64.07%)**, corpus ratio 0.3593, median 1.0541 — the
  aggregate win is concentrated in the sim-render class, the same
  caveat as snapshot 5 (the typical ordinary port is ~5% slower;
  seconds are lower-bound estimates at 208 MHz, CPI 1.0; hardware
  wall-clock unmeasured). The 16 uncovered records (15 NV-line keeps
  with no snapshot-basis row + 0x082de19c, edited after the snapshot)
  are listed in `decomp/cwork/jv3/bench-placed-1.json`; a fresh
  counting leg for them is owed and named here rather than silently
  substituted.
- **Boot trace: FAIL — a newly placed record faults the boot.** The
  package build's boot audit: custom 4,736,827 instructions, stop
  reason `fault`, PC 0x0, vs stock 24,002,595 / budget / 0x4000920.
  The MagicPairing harness leg passed before it (the build reached
  the boot require). The MS-pattern boot rig
  (`decomp/cwork/jv3/jv3_boot.py`: segment → fota repack → emulator)
  reproduces the fault digit-exact and adds the diagnosis: first
  fault at cycle 6,938,000 — "Read from unmapped address
  0x1c20b608" at PC 0x081e4f22 — then flow reaches 0x0. JV2's proven
  149 (150 minus 0x08210a60) boot clean, so the culprit is in the
  41-record newly placed delta (39 with spans; the 2 spanless
  alternates change no bytes and cannot be it). **Bisection running**
  (revert-half boots on the rig); a convicted record is refused by
  name with a standing placement refusal, the segment rebuilds, and
  the boot re-runs — the JV2/MS discipline. The candidate package is
  NOT built until the placed set boots.
- Presence, in-package harness (passed inside the failed build),
  smoke flash, full bindiff: follow the boot fix.

## 7. Phase 4 — publication

HELD for Task NX clearance (gate change 2026-12-30 06:31). The v5
witness stays green at every push; v6 publishes only when NX has
cleared (i) every record in the final placed set and (ii) the
candidate package.

## 8. Open items for the parent

1. **NR fix build path** (§5): decide the `.S`-realisation tranche or
   accept v6 without the fix. The maintainer approved the fix "for
   the next build" (2026-12-29 21:51); v6 as built does not carry it.
2. Flash readiness (NJ residuals, restated for v6): the candidate is
   emulator-verified only, never hardware-tested; rollback is the
   stock .10 package (`47e72be0…`) via the same flasher; post-commit
   boot-failure fallback remains undocumented. The flash stays the
   maintainer's separate call.
