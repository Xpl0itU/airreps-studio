# RESULTS — Task HG (2026-12-26)

Scope: (1) fix the daemon pair-runner divergence class HE
found (6 records FAIL on the wired daemon while the Python
reference adjudicates them divergence-free); (2) sweep HE's
corrected callees declaration census-wide over the
formed-chain records whose cases reach declared-callee
territory. Census at start: S865 7,214 in C of 11,228
active (64.3%).

## Item 1 — the daemon class: TWO pooled-state residue mechanisms, both convicted

HE's class name ("the pair runner's top-page demand
semantics") was a guess from the failing-case shape. It is
**corrected here**: the top-page demand path is byte-exact
between the backends (both map the demand page at
`addr & !0xFFF` with size `min(0x1000, -addr)`; the daemon
already carries the FO-era wrap guard). The actual class
is **pooled-instance state residue**: the daemon's VMA
pool recycles Unicorn instances between runs, and two
kinds of state the fresh Python runner always starts
clean were carried across runs. Both halves reproduce
deterministically and are convicted by cure.

### Mechanism A — stale candidate bytes in the code overlay (4 of 6 records)

Reproduction (`tools/hg_repro.py`, gate harness): on
0x082d4fac, **80 of the generated cases** adjudicate FAIL
on the pooled daemon ("r0 differs") while the Python
reference passes every case. Bisects: `AE2RUN_POOL=0`
(fresh instances) → 0 disagreements; a single prior pair
run plants the failure; self-pairs (orig/orig, cand/cand)
stay consistent while orig/cand fails; the seeded RNG
streams are identical (verified against Python's
`mt.rs`-equivalent formula); no memory mappings leak
between runs (region map after the plant equals baseline).

Root cause, convicted byte-exact: the pooled runner's
code overlay restores pristine image bytes **only over
the current run's code pages**. A previous run's longer
candidate overlay leaves its tail bytes in image pages
past a shorter original's span; the original then reads
those stale bytes as in-image data. 0x082d4fac (74 bytes)
executes `ldr r2, [pc, #0x20]` whose literal sits at
0x082d5000 — the first word of the *next* page, past its
span. The stock image word there is 0x04297720 (exactly
Python's r2); after a candidate run (136 bytes, 2 pages)
the word is 0x3c04f844 (exactly the failing daemon's r2).

Fix (`decomp/tools/ae2run/src/runner.rs`, `VmaPool::run`):
the overlay's pages are collected and merged into the
cleanup restore set, so the image window is pristine
between pooled runs as an invariant, not per-span luck.
Post-fix: 0 disagreeing cases on 0x082d4fac.

### Mechanism B — MSR-writable special registers missing from the pool reset set (2 of 6 records)

The two entry-LR records 0x08342dd8 / 0x08342ea8 still
FAILed after fix A ("memory writes differ (['scratch'])",
35 disagreeing cases on 0x08342dd8) while the fresh path
(`AE2RUN_POOL=0`) and Python agree exactly. Both are
interrupt-mask helpers: `mrs r3, basepri_max; …; msr
basepri, r3`. The pool's `RESET_REGS` set did not include
BASEPRI (nor PRIMASK / FAULTMASK / CONTROL), so a run
that executed `msr basepri` left the value in the pooled
instance; the next run's `mrs basepri_max` read the
residue (0x10) instead of the fresh 0, and the stored
value diverged.

Fix: BASEPRI, BASEPRI_MAX, PRIMASK, FAULTMASK and CONTROL
join `RESET_REGS` (captured from the fresh instance at
pool build, restored per run). Post-fix: 0 disagreeing
cases on 0x08342dd8 (pooled), Python adjudication
unchanged (C-semantic, 36 comparable, 5/5).

### Rebuilt daemon + battery

Rebuilt via `build.sh --pgo` (native md5
`7eecffa41e5389b740e3749682800ea5`) and `build.sh --v2`
(v2 md5 `173bb42c51d4b1cf0374df9f4251e7a4`); **GV
admission: both ADMITTED** (mini-parity ok, fail probe
36/36, 0 mismatches each). Battery on the final binary,
all forced-fresh:

- GL parity (`tools/gl/parity.py`): **46/46 records, 0
  errored, 0 mismatched** (single clean pass).
- Fail probe (in GV admission): **36/36**, both variants.
- Formed parity (`tools/gm/formed_parity.py`): **44/44
  records, 8,554 comparisons, 0 mismatches** (resumed
  across host migrations; every completed record matched
  in every pass).

### The 6 records, re-adjudicated on the fixed daemon

Driver `tools/hg_readjudicate.py` (daemon chain only;
Python figures are HE's recorded reference):

| record | daemon (fixed) | Python reference | match |
|---|---|---|---|
| 0x0825ceec | coverage-partial, 114 comparable, 15/18 | coverage-partial, 114, 15/18 | exact |
| 0x082cbe78 | coverage-partial, 112, 3/34 | coverage-partial, 112, 3/34 | exact |
| 0x082d4fac | coverage-partial, 81, 2/3 | coverage-partial, 81, 2/3 | exact |
| 0x08359f4c | **C-semantic, 36, 6/6** | C-semantic, 36, 6/6 | exact — PROMOTE |
| 0x08342dd8 | **C-semantic, 36, 5/5** | C-semantic, 36, 5/5 | exact — PROMOTE |
| 0x08342ea8 | **C-semantic, 36, 5/5** | C-semantic, 36, 5/5 | exact — PROMOTE |

Item 1 net: **+3 promotions**. Raw results:
`cwork/hg-readjudication.json`.

## Item 2 — callees-declaration sweep

**Headline: zero convicted-unsound promotions.** No record
that stands in C was promoted by the old missing
declaration; the toggle control (below) proves it. The
one known unsound pass, 0x081cad98, was a stay and is
re-classed to FAIL.

Population rule (derivation in `tools/hg_population.py`,
output `cwork/population-hg.json`): a record is in scope
iff (1) it was adjudicated by the formed chain before
HE's callees fix — evidenced by a formed-band payload
entry (fv/fw/fx/fy/fz/ft payloads are formed bands by
construction; gc/gj/gt/gu/gw/ha/hb entries count only
when they record a formed-stage adjudication) or by
membership in the GU/GX/HB formed populations; (2) its
ledger row is active; (3) it is not one of HE's 56
(already re-adjudicated on the corrected chain) nor one
of item 1's 6; (4) the original's span contains at least
one out-of-span direct call target
(`ft_formed._callees_for` non-empty) — only then can the
old missing declaration have shaped the verdict.

Universe: 6,514 formed-adjudicated records with a usable
prior. In scope: **5,418** — 3,072 currently in C
(C-semantic; the critical set, swept first), 2,346 asm
stays; 1,031 excluded by rule (4), 56 by rule (3), 9 had
no usable prior. 0x081cad98 is in scope (via the GX
population). Each record is re-run under the configuration
of the tranche that produced its prior (shared post-GI
flag set; hb records add HA_EXT + the per-record
ha_produce entry table; gw records would add M1 — none
survived as latest-prior). Driver `tools/hg_sweep.py`
(per-record subprocess with a hard 300 s wall-clock
budget — in-process signal budgets fail here: the formed
chain swallows timer exceptions per case and the daemon
client retries a dropped daemon once; first specimen
0x0826f72c, >700 s CPU-bound in the steering loop),
raw results `cwork/hg-sweep-results.json`.

Sweep verdicts over the 5,418: C-semantic 3,038;
coverage-partial 2,039; FAIL 53; no-comparable 278;
timeout 6; harness error 4.

### The toggle control (decisive)

A verdict change under the sweep is confounded: the
sweep's post-GI configuration is not identical to the
FV/FZ/GC/GW-era chains that produced many standing
verdicts. So every record whose sweep verdict changed
class (76 in-C records, 42 asm stays, plus 0x081cad98 as
the named case — 119 total) was re-run a second time with
the callees declaration suppressed
(`ft_formed._callees_for -> []`, `tools/hg_toggle.py`,
raw `cwork/hg-toggle-results.json`). Declared vs
suppressed under the same config isolates the declaration
as the only changed variable:

- **In-C records: 0 of 76 are callees effects.** Every
  one changes identically with the declaration suppressed
  (74 coverage-partial in both arms, 0x082ba358 FAIL in
  both arms, 0x082197b8 harness link error in both arms).
  The differences are sweep-config vs era-chain artefacts.
  **No promotion is impugned; no demotions in the
  payload.** (The same fidelity gap cuts the other way —
  see the 41 below — which is why none of these rows is
  re-classed on sweep evidence alone. Era-faithful
  re-adjudication of the 117 config-sensitive records is
  a named follow-up, not done here.)
- **Asm stays: 1 of 42 is a genuine callees effect.**
  0x081d719c passes only with the declaration (83
  comparable, 7/7) and FAILs without it (steered case
  through the declared callee does not return at cap) —
  **promoted in the payload**. The other 41 pass in both
  arms (config artefacts, listed in the raw files; not
  promoted on sweep evidence).
- **0x081cad98: FAIL in both arms, identical figures**
  (35 comparable, 5/11, same joint-case detail). Its GX
  coverage-partial pass was unsound, as HE disclosed —
  but the flip is NOT caused by the pair-job callees
  declaration: it is identical with the declaration
  suppressed, so it rides with the ext-target-in-blob
  half of HE's fix (which targets the abstraction finds)
  or later chain state. Re-classed to FAIL in the payload
  (form stays asm; no promotion was ever based on it).

### Non-results

- Timeouts (300 s budget, standing verdicts untouched,
  not re-classed): 0x0826f72c, 0x08282810, 0x08294f04,
  0x082b1a84, 0x082ed764, 0x0833d920.
- Harness errors (no verdict taken): 0x082197b8 and
  0x081de7f0 (candidate link: undefined symbol not an
  ext binding, both arms), 0x08242830 and 0x0824701c
  (candidate compile error in the sweep harness).

### Payload

`cwork/adjudication-hg.json`, 8 rows: item 1's 6 (3
promotions, 3 coverage-partial confirmations) + item 2's
0x081d719c (promotion) + 0x081cad98 (re-classed FAIL).
Net census effect on merge: **+4 promotions → 7,218 in C
of 11,228 active (64.3%)**.

## §gates

- (a) Promotion headers vs raw chain output: all 4
  promotions checked 100% — staged header figures match
  `hg-readjudication.json` / `hg-sweep-results.json`
  exactly (36/6/6, 36/5/5, 36/5/5, 83/7/7). PASS.
- (b) Counts re-derived from raw files: sweep 5,418 of
  5,418 population records; verdict mix re-counted from
  `hg-sweep-results.json` (3,038 / 2,039 / 53 / 278 / 6 /
  4); toggle set 119 = 76 + 42 + control, re-derived.
  PASS.
- (c) Staged sources syntax-checked as a set: the 4
  staged files (`src/app/0835/app_fn_08359f4c.c`,
  `src/app/0834/app_fn_08342dd8.c`,
  `src/app/0834/app_fn_08342ea8.c`,
  `src/app/081d/app_fn_081d719c.c`) pass
  `arm-none-eabi-gcc -fsyntax-only` with the chain's
  flags. PASS.
- (d) Name-scrub: 0 matches across all HG artifacts,
  staged sources, tools and the daemon diff. PASS.
- (e) Confinement: `build_segment.py --model 865
  --baseline custom` with the 4 sources staged →
  `"confinement_pass": true`. PASS.
- Daemon battery on the final fixed binary (item 1):
  GV admission both variants (fail probe 36/36 each);
  GL parity 46/46 records, 0 mismatched, forced-fresh;
  formed parity 44/44 records, 8,554 comparisons, 0
  mismatches. (The native binary was later rebuilt on a
  migrated host — md5 456d7122 — and re-admitted, fail
  probe 36/36; the sweep ran under whichever admitted
  variant the GV resolver handed out, both carrying the
  identical runner fix.)
