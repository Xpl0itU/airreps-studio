# RESULTS-JV3 — Programme JV3: integrate all Rust ports into the custom image (.CUSTOM v6, S865)

Status: **CLOSED — candidate BUILT-BUT-UNPUBLISHED; Task NX gate
verdict NO-GO (2026-12-30, `decomp/cwork/RESULTS-NX.md` on main,
63dda2cd1).** The candidate as built must NOT publish: 76 of its
189 placed records are NX-convicted (§7). The clearance path is
Task OC (fix programme), then a rebuilt candidate re-gated by NX.
Publication was held for Task NX clearance throughout (maintainer
gate change, 2026-12-30 06:31; safety reinforcement 11:17 — any
NX-convicted record comes out, no exceptions).

## 0. NX PICKUP BLOCK (candidate state for the deep-validation programme)

- v6 candidate package: **BUILT** —
  `public/firmware/custom/V310.1.865.10_custom_fota.bin`,
  **sha256 997abfc2ef8a792dc7ffc05ba1405180ba33fcf10aa907e884648eec287b1b76**,
  **1,619,712 bytes**, tag `V310.1.865.10.CUSTOM.v6`, manifest
  auditStatus **verified** (builder log
  `decomp/cwork/jv3/package-build-2.log`). Attempt 1 failed the
  builder's boot audit and produced the boot conviction in §3.4.
  The package sits on branch `jv3` only — NOT on main, NOT
  published (Phase 4 holds for NX, §7).
- Final placed-set list: `decomp/cwork/jv3/placed-set-2.json`
  (**189 records**; segment build report
  `decomp/cwork/jv3/on-report-2.json`, segment sha256 `34fc1de2…`).
- Residue census: **477 refused of 666** — 292 contained-entry guard,
  168 guard-A/B displacement, 16 object audit, 1 standing placement
  refusal (the boot convict, §3.4). Every refused record is named
  with its mechanism in the build report's `rust_ports.refused` list.
- Open blocker for the parent: the NR fix is NOT in this candidate
  (§5, measured build-path blocker). **NX confirmed this finding**
  and coordinates its integration route via Tasks OC/OA.
- **NX GATE VERDICT: NO-GO.** Record level: **76 of the 189 placed
  records convicted** (64 of JV2's 150 carried over, 12 of JV3's 40
  newly placed) — demonstrated divergences from stock, dominant
  class = exit tail calls rendered as plain returns in the C twins,
  inherited faithfully by the ports (F1: 75,374 comparable fuzz
  cases, 0 RS-vs-C divergences; the divergence is C+Rust vs stock).
  Package legs PASS (S2: 20/20 boots on the pinned v6 profile,
  install-over stock→v6 and v5→v6 PASS, in-situ diff clean,
  0x08210a60 revert verified). 0x081cbf6c stays excluded — NX did
  not clear it either. This candidate does not publish; see §7.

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
- Builder (JV3 tree only): 865 tag `.CUSTOM.v6`; ROFS manifest
  counts by the shipped-ROFS parse convention (reproduces 34/1/26/7
  on the shipped v5 bytes; fixes the 35/3/28 inventory counting NW
  flagged); v6 CHANGES/build-notes text; boot acceptance extended
  with the measured v6 profile (§6).
- `be13cbb70` — the boot convict's standing refusal + named
  exclusion (§3.4).
- The candidate-landing commit (package + manifest + this file):
  its hash is the v6 generation pin (GENERATION_TREES in the
  branch builder, set in the follow-up commit — the extracted
  generation paths are `decomp/tools`, `decomp/src`,
  `decomp/ledger.json`, `decomp/census-s865.json`, identical
  between the two commits).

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

### 3.4 The boot conviction: 0x081cbf6c (NV-A port)

Build #1's set (190 placed) faulted the emulator boot. Bisection
boots on the rig (revert = restore stock bytes for a span in the
built segment, repack, boot): full set faults (4,736,827 insns,
PC 0x0); revert first 19 of the 41-record delta → clean; revert
first 10 → clean; first 5 → clean; first 2 → clean; revert only
0x081cb184 → faults; revert only 0x081cbf6c → **clean**
(20,216,853 insns, budget). Convicted alone.

Mechanism: the port's audited span is **80 B against a 30 B census
span** — a 50 B overshoot past a pointer-target-only entry. No
build guard sees a victim in the overshoot region: guard A/B
protect entries, the contained-entry guard protects census
entries, and the overshoot region holds neither. Overshoot alone
is not the defect — 116 of the 189 placed records also compile
past their census spans (census extents are lower bounds; the
overshoot normally lands in inter-function padding, as JV2's set
did). This record's overshoot evidently lands on live boot-path
bytes: the placed bytes corrupt the flow after stock's own fault
event and it reaches 0x0. The formed gate corpus cannot cover the
overshoot (it adjudicates the function's own extent). The boot is
the evidence; the arithmetic only explains why no guard fired.
Disposition: standing placement refusal in the ledger (payload
`adjudication-jv3-bootconvict.json`, placement field only, one
row) + a named exclusion in the JV3 tree's `build_segment.py`.
Rebuild (build #3): placed **189**, refused 477, segment
`34fc1de2…`, confinement PASS (23,352 diff bytes, 0 outside); the
new segment differs from build #1's exactly by the convict span
reverting to stock (77 diff bytes removed). The port itself
stands (gate-proven at its own extent); a future generation may
re-attempt it with a span-fitting recipe. Class note for NX: the
116-record overshoot class is named here for the deep audit —
per record, only the boot (collective) clears them in JV3.

Final placed split by landing programme (proof-text
classification): original pool 151 of 480 (JV2 carry-over 149 of
150; the loss is 0x08210a60, §3.2), NC audio 23 of 82 identified,
NV overnight 14 of 100 (15 placed in build #1, minus the convict).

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
- **Placed-set benchmarks (MZ basis)**: 174 of the 189 placed records
  carry snapshot-5 counting rows with sources byte-identical to the
  measurement basis (git-verified against `cff0ea1a6`): C 15,114,508
  insns (0.07267 s est) → Rust 5,429,934 insns (0.02611 s est),
  **−0.04656 s (−64.07%)**, corpus ratio 0.3593, median 1.0541 — the
  aggregate win is concentrated in the sim-render class, the same
  caveat as snapshot 5 (the typical ordinary port is ~5% slower;
  seconds are lower-bound estimates at 208 MHz, CPI 1.0; hardware
  wall-clock unmeasured). The 15 uncovered records (14 NV-line keeps
  with no snapshot-basis row + 0x082de19c, edited after the snapshot)
  are listed in `decomp/cwork/jv3/bench-placed-2.json`; a fresh
  counting leg for them is owed and named here rather than silently
  substituted.
- **Boot trace: PASS on the final set, with the v6 profile
  explained and pinned in the builder.** Story: the 190-record set
  FAULTED the package build's boot audit (4,736,827 instructions,
  `fault`, PC 0x0). The MS-pattern rig
  (`decomp/cwork/jv3/jv3_boot.py`) reproduced it digit-exact;
  bisection over the 41-record delta (boots H1–H6) convicted
  **0x081cbf6c** alone (in-Rust faults; singleton revert boots
  clean) — §3.4. With it refused, the candidate boot is:
  **20,216,853 instructions / 50,000,001 cycles / budget / end PC
  0x826934c**, exactly one fault event, identical to stock's own
  (the unmapped read at 0x081e4f22 is stock's own event, present in
  both traces). Delta vs stock: **−3,785,742 insns, 0 cycles**,
  attributed by revert boot: reverting the 23 placed audio records
  returns the trace to stock +80 insns (24,002,675), so the delta
  is the audio class's measured instruction reduction on the boot
  path (identical output per the per-record gates), and the boot
  reaches its idle phase earlier (hence the different end PC).
  The builder's boot acceptance now pins this profile for the v6
  tag alongside v5's (JV3 tree only). Boot artefacts:
  `decomp/cwork/jv3/boots/{full3,noaudio,stock-boot.json}`.
- **Presence**: PASS — the packaged CM4 segment is byte-identical
  to build #3's segment (sha 34fc1de2…; the package build's own
  segment rebuild reproduced it a third time). Manifest rustPorts:
  186 placed spans / 16,244 B + 3 contained alternates
  (0x0828bc80, 0x0828be94, 0x08294ecc) = 189 records; 477 refused.
- **MagicPairing harness on the in-package Rust module**: PASS —
  93 checks, `mpHarnessPass: true` in the manifest audit (the
  builder runs the battery on the module this build compiled).
- **Emulator smoke flash**: PASS — the builder's boot audit booted
  the packaged v6 image itself (trace above); the image loads and
  runs to the cycle budget with stock's sole fault event.
- **Full bindiff vs stock .10 (NS method, independent leg on the
  shipped bytes)**: region [0, CM4) 0 diff bytes (DSP0 sha
  identical to stock's and v5's, 3fcca1fd…); post-ROFS region 0;
  CM4 23,352 diff bytes, all inside the declared change set
  (confinement PASS in the segment build, packaged segment
  byte-equal to it); NVDM changed records exactly
  {3901, F202, F203, FC06} (1,283 diff bytes — the FC06 diff vs
  v5 is the v6 tag itself); ROFS segment sha identical to v5's
  shipped ROFS (f4cca883…), so NS's file-span attribution carries
  over byte-for-byte. **0 unattributed bytes.**
- **Divergence list for v6: EMPTY.** The one expected divergence
  (the NR fix) is not in the package — §5's build-path blocker.
  Everything else in the package is behaviour-identical to stock
  under its gates.
- Owed leg (named, not substituted): fresh MZ counting rows for
  the 15 benchmark-uncovered placed records (§6, benchmarks).

## 7. Phase 4 — publication

**HELD for Task NX clearance** (gate change 2026-12-30 06:31).
The candidate package, manifest and this file are landed on
branch `jv3`; main is untouched and the v5 witness on main is
unaffected (NK's CI run 52611390423 stands; nothing in JV3 has
pushed to main). The JV3 generation pin for the v6 witness is set
in the branch's builder (GENERATION_TREES, §2). Branch --check
witness, run 3 (log `decomp/cwork/jv3/check-witness-3.log`):
all three models rebuilt and passed their build audits; the
**S865 comparison passed** — the pinned generation tree
(90e581575) reproduces the candidate package byte-for-byte
(rebuilt hash == committed manifest hash == committed package
bytes). The run then stopped at the S705 comparison with
`KeyError: 'S705'`: the candidate landing had written a
single-model manifest (the package build ran `--model 865`), so
the branch manifest had no S705/S605 entries to compare against.
That is a branch-manifest artefact, not a package mismatch.
Remedy, applied and committed on the branch: the manifest is
merged into its publication form (main's three-model manifest
with the S865 entry replaced by the v6 entry; S705 v3 and S605
v2 entries and packages untouched; commit 59374d2bd). Witness
runs 4 and 5 against the merged manifest were both killed by VM
restarts mid-run (logs survive, empty — the builder prints at
completion); run 5 was stopped for good when the NX verdict
landed. **The branch's full all-model "check OK" line was
therefore never obtained** — what stands proven is run 3's S865
leg (the only leg JV3 changes) plus all three models' build
audits passing in that run; the S705/S605 entries in the merged
manifest are byte-identical to main's, whose witness is NK's CI
run 52611390423. A rebuilt candidate under Task OC needs its own
witness run regardless.
**NX GATE (final, 2026-12-30): NO-GO.** Publication of this
candidate is cancelled, not merely held: 76 of 189 placed
records convicted at record level (§0), package legs green.
Per the maintainer's safety reinforcement (2026-12-30 11:17),
no convicted record ships on the acceptance suite's say-so.
Clearance path = Task OC: repair the runner's tail-call blind
spot, fix the convicted C twins + ports, re-gate, rebuild the
candidate, NX legs again. The placed set as it would publish
after OC is exactly the NX-cleared set, by construction of that
programme — JV3's candidate is NOT that set. Publication —
landing the candidate on main with the pin, the models.ts entry
and the site build — happens only when NX has cleared (i) every
record in the final placed set (189) and (ii) the candidate
package (sha 997abfc2…). FREEZE STATEMENT (pre-recorded for the
publish commit): from publication, v6's placed sources are
frozen — any later edit to a v6-placed record's source requires a
republish decision (the NB-S3/NK lesson); the v6 placed set of
record is `decomp/cwork/jv3/placed-set-2.json` plus the manifest's
rustPorts block.

## 8. Open items for the parent

1. **NR fix build path** (§5): decide the `.S`-realisation tranche or
   accept v6 without the fix. The maintainer approved the fix "for
   the next build" (2026-12-29 21:51); v6 as built does not carry it.
2. Flash readiness (NJ residuals, restated for v6): the candidate is
   emulator-verified only, never hardware-tested; rollback is the
   stock .10 package (`47e72be0…`) via the same flasher; post-commit
   boot-failure fallback remains undocumented. The flash stays the
   maintainer's separate call. (Moot for this candidate — NX NO-GO;
   restated for the OC-rebuilt successor.)
3. **Handover to Task OA** (size-refused residue, rebuild route):
   JV3's final refused list — **477 records, each named with its
   mechanism** in `decomp/cwork/jv3/on-report-2.json`
   (`rust_ports.refused`: 292 contained-entry / 168 guard-A/B
   displacement / 16 object audit / 1 standing boot-conviction
   refusal) — is OA's input. JV3's placed set stands as built;
   OA rescues reach a build only after NX validation, coordinated
   by the parent. JV3's final placed list of record:
   `decomp/cwork/jv3/placed-set-2.json` (189 records).
