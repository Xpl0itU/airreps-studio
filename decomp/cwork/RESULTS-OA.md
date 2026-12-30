# RESULTS-OA — the rebuild route: rescuing size-refused Rust ports

Task OA, 2026-12-30. The maintainer's direction (2026-12-30
14:16): "Instead of patching the stock image (that's what I
assume you're doing), try rebuilding it from scratch, maybe
then you can avoid the size issues that prevent ports that end
up being larger than their stock counterpart from being
integrated."

The assumption is confirmed: v5 (JV2) and the running JV3
campaign place each compiled port **in place**, over its stock
span, so a port is refused whenever in-place placement would
destroy something — a neighbour's entry (guard-A), a contained
function's head bytes (contained-entry guard), or when the
port carries sections a flat flash image cannot hold (build
audit). Of the original 480-port pool, 150 are placed in v5
and **330 are refused**: 259 contained-entry guard, 56
guard-A displacement, 15 build audit (JV2 Annex, re-derived
in Phase 0c from `refusal-classes.json` + the ON report —
identical sets, 330 = 259 + 56 + 15).

This task's population is that refused residue. Nothing here
flashes; v5's package and generation pin are untouched; JV3's
in-place campaign continues independently. Any candidate
assembled here reaches a future build only through Task NX's
validation legs, exactly like JV3's placements.

**Headline (Phase 0, all measured this run):** the refusal
problem is mostly **not** size. Median overshoot is +44 B
(contained class) / +48 B (guard-A); only the 56 guard-A
refusals are pure overshoot. The dominant class (259) is an
entry-preservation problem: the port's span contains another
function's entry, and in-place placement would overwrite its
head. The route the evidence supports — **an entry thunk:
the port compiled at natural size outside its span, the
span's first 4 bytes replaced by a branch to it, every other
span byte left stock** — makes contained entries a
non-issue by construction (their bytes never change) and
makes size irrelevant (the copy lives elsewhere). Under the
fail-closed eligibility rule derived in §0b, **286 of the
330 records are rescuable in principle; 278 after excluding
8 ports whose private `.bss` statics have no RAM home**.
Space is the binding constraint, in two tiers (§0a):
in-segment caves hold **61 records** (proven package shape);
the erased flash region above the CM4 segment on the one
real unit measured holds all 278 with room to spare, but
using it extends the segment — an emulator probe decides
whether that candidate can even be assembled and booted,
and the on-device loader leg stays named as unproven
(§Phase 1, Tier 2). Route C (a true from-scratch relink) is
**blocked today by two measured facts**, stated in §0d.

Artefacts: `decomp/cwork/oa/` — `oa-caves.json`,
`oa-refcensus.json`, `oa-sizes.json`, `oa-eligibility.json`,
`oa-packing*.json`, per-shard SUMMARY files.

## 0a. Cave inventory (supply)

Stock segment proven: sha256 `cc95be57…` (base 0x081CA000,
length 1,691,648 B) — equals JV2's baseline sha and the .10
CM4 sha in RESULTS-NI; the package's header and mover
SHA-256s verify.

In-segment free space (maximal constant-byte runs ≥ 16 B,
each proven free by three legs: no census span overlaps it,
no reference site — word or branch, `reference_site_index`
over the whole image — targets it, and it lies inside no
census span):

- **198 candidate caves, 10,827 B total.** Largest single
  cave: **764 B of 0xFF at 0x08366D04**, ending exactly at
  the segment end 0x08367000. The supply is real but
  fragmented: most caves are slivers.
- 117 of 315 runs ≥ 16 B were rejected (53 census overlap,
  85 reference-targeted — zero-filled data tables among
  them, 50 inside a census span; legs overlap). The proof
  standard is the point: a run that anything references is
  data, not a cave.

Beyond the segment, in the raw package image: **0 bytes**
— NVDM follows CM4 immediately in the file, and the format
states a flash address for CM4 only, so the package alone
cannot prove what lives above 0x08367000 on a device.

On the one real unit measured (the maintainer's pair, full
8 MB flash dumps from the 2026-12-29 parity harvest, both
buds agreeing): the CM4 content ends at flash 0x08366D04
and **660,220 B of erased (0xFF) flash run from 0x08366D04
to 0x08408000**, where the NVDM partition begins ("NVDM"
magic at 0x08408000). So the physical space for a block
exists on that unit, directly above the segment, ~14× the
278-record demand. What no artefact proves: that the FOTA
mover accepts a CM4 segment longer than 1,691,648 B, and
that the boot chain executes flash above 0x08367000. That
is Tier 2's open leg (§Phase 1).

## 0b. Reference census (eligibility)

Machinery reused, not reinvented: `reference_site_index` +
`thumb_branch_target` + `standing_placement_refusal` from
`tools/build_segment.py`, over the sha-proven stock image.
Per refused record, every site targeting its census span
was classified: entry sites (target = the entry), victim
sites (target = a contained census entry — 298 victims
across the population), and bare-interior sites (target
inside the span, not an entry).

The as-briefed rule (any bare-interior site blocks) yields
only 57 eligible — and inspection shows it is wrong in a
specific, correctable way: for the overwhelming majority
the bare-interior sites sit **inside the record's own
span** (e.g. 0x081ccf70: all five are its own internal
branches). Those sites are the function's own control
flow; once the entry is thunked they are never reached
from the head, and where they are reached (via a contained
victim or an interior stock path) they execute stock bytes
that the thunk route leaves byte-identical. The soundness
invariant of the route is: **every byte except [entry,
entry+4) is identical to stock, so any execution path that
does not enter through the entry runs the exact stock
instruction stream; any path that does enter through the
entry runs the gated port.** The blockers that survive
that invariant:

- **thunk collision** — a census entry or a site target
  inside (entry, entry+4): the 4-byte thunk would destroy
  or be entered mid-instruction. 8 records.
- **standing placement refusal** on the ledger row — Task
  MS-F's rule binds every recovery route ("any future
  route must pass through this check"). 7 records,
  including 0x08339684.
- **bare-interior target with at least one site OUTSIDE
  the span** — positive evidence of an entry point into
  the function that the census does not model. The bytes
  would survive, but the route does not gamble on an
  unmodelled entry; these stay refused under the
  fail-closed standard. 35 records (the 3 known z-defect
  records are among the ineligible, on this leg).

Refined eligibility: **286 of 330** — contained-entry
guard 224/259, guard-A 49/56, build audit 13/15. The 44
ineligible split: 35 outside-interior, 8 thunk collision,
7 standing refusal (records can carry two blockers).
Per-record detail: `oa-refcensus.json`, joined verdicts in
`oa-eligibility.json`. One instrumentation note: the linear
decode finds 120,216 branch sites vs the 120,173
objdump-validated figure in RESULTS-LW (subset definition
unrecorded; the image here is sha-identical to JV2's
baseline, so the delta is in the counting, not the image).

## 0c. Refusal decomposition (demand)

All 330 records compile clean on current sources (0 rustc
failures, exactly one defined text symbol each — no class
changes), uniformly at their recorded config gcc13@-Os.
Compiled `.text` (exidx/extab stripped, alignment 2, the
build's own recipe):

| class | n | total text | overshoot min/med/p90/max | ≤ 0 |
|---|---|---|---|---|
| contained-entry guard | 259 | 38,932 B | −37,860 / +44 / +104 / +404 | 3 |
| guard-A displacement | 56 | 10,002 B | +4 / +48 / +128 / +272 | 0 |
| build audit | 15 | 2,402 B | −54 / +62 / +104 / +140 | 2 |
| **all** | **330** | **51,336 B** | | **5** |

(The −37,860 outlier is 0x081d4440, a 38,072 B container
span against a 212 B port; it is ineligible in §0b anyway.)

Demand for the rescuable set: the 286 eligible records
need 44,160 B of text; the build-audit split then bites —
of the 13 eligible audit records, **8 are `.bss`-bearing**
(private statics, seven of them a 2,048 B frame buffer: a
port-shape defect — the port invented a private static the
stock function does not have — not a placement problem)
and 5 are `.rodata`-only (4,133 B of constants, which the
cave holds as happily as text). Excluding the 8 `.bss`
records: **278 records, 46,813 B** (text + rodata) is the
full rescue demand. Packing against the §0a in-segment
caves (best-fit, one cave per record, 2-byte alignment):
**61 records / 4,201 B** smallest-first (count-maximal);
31 records / 4,487 B largest-first. 3 eligible records
exceed even the largest cave (764 B) on their own.
`oa-packing-sf.json` is the 61-record set.

## 0d. Route verdict

- **Route A mechanics, Route B allocation — adopted.**
  One mechanism serves both: ports linked at natural size
  into free regions, one 4-byte `B.W` thunk per stock
  entry, generated as placed sections by the segment build
  (the MagicPairing hook sites are the standing precedent
  for linker-resolved branch sections at fixed addresses).
  Tier 1 allocates the in-segment caves (61 records,
  segment length and package shape unchanged). Tier 2
  probes the beyond-segment block (up to 278 records) in
  the emulator only.
- **Route C (true from-scratch image) — cannot be built
  today; two measured blockers.** (i) 3,787 of 11,228
  census records are still assembly-only (11,228 − 7,441
  in C), so no linkable full-source set exists — a
  "relink" would be 81% residue carriage, i.e. the
  current build with extra steps. (ii) Absolute references
  cannot be enumerated in full: the census sees word and
  direct-branch sites, but computed references (TBB/TBH
  dispatch tables, runtime-constructed pointers) are not
  statically enumerable — the same limit that keeps 35
  records refused in §0b. A relayout that cannot enumerate
  its references cannot prove it preserved them. Route C
  unblocks only when the census is fully converted AND a
  reference story for computed pointers exists; neither is
  close, and faking either would be a brick risk, not a
  result.

Phase 1 follows: pilot first (machinery + relocated gates
proven on a small cross-class set), then the Tier 1 set,
then the Tier 2 probe.

## Phase 1 pilot — machinery + 9 records rescued end to end

Pilot set: 9 records spanning all three refusal classes
(4 contained-entry guard, 3 guard-A displacement, 2 build
audit / rodata-only), each assigned an in-segment cave from
the Phase 0 inventory (`oa/pilot/oa-rescue-pilot.json`).
Every record was re-gated at its cave address and
differential-tested relocated; the pilot segment was then
built with all 9 and boot-compared against stock. **All 9
records RESCUED; the pilot package's boot summary is
identical in full to stock's in the emulator.** Artefacts: `decomp/cwork/oa/
pilot/` (`verdicts.json`, `gate-*.json`, `fndiff-*.json`,
`segment-legs.json`, `boot-compare.json`, build reports and
logs, segment/package binaries).

### Per-record verdicts

Exact-hold = the relocated gate's comparable / failures /
blocks / tier equal the record's ledger baseline. fn_diff
comparable is corpora (a)+(b) (see Limits). All amounts
re-derived from the per-record `gate-*.json` /
`fndiff-*.json` files, which agree with `verdicts.json` on
every field.

| entry | class | cave | baseline comp/fail, blocks, tier | relocated gate comp/fail, blocks, tier | cand B / stock B | fn_diff comparable, verdict | verdict |
|---|---|---|---|---|---|---|---|
| 0x082aeb40 | build audit (rodata-only) | 0x8310430 | 80/0, 9/9, C-semantic | 80/0, 9/9, C-semantic | 41 / 50 | 210, IDENTICAL | RESCUED |
| 0x082abfb8 | guard-A displacement | 0x8335c70 | 35/0, 3/3, C-semantic | 35/0, 3/3, C-semantic | 48 / 44 | 97, IDENTICAL | RESCUED |
| 0x082b8484 | contained-entry guard | 0x8341e98 | 29/0, 3/3, C-semantic | 29/0, 3/3, C-semantic | 48 / 42 | 92, IDENTICAL | RESCUED |
| 0x082cc010 | contained-entry guard | 0x83276e0 | 22/0, 3/3, C-semantic | 22/0, 3/3, C-semantic | 50 / 40 | 91, IDENTICAL | RESCUED |
| 0x0821a27a | contained-entry guard | 0x8327b84 | 28/0, 9/9, C-semantic | 28/0, 9/9, C-semantic | 52 / 48 | 108, IDENTICAL | RESCUED |
| 0x082b7c4c | contained-entry guard | 0x8327bc6 | 28/0, 4/4, C-semantic | 28/0, 4/4, C-semantic | 52 / 42 | 96, IDENTICAL | RESCUED |
| 0x0821e0c0 | guard-A displacement | 0x8327972 | 103/0, 1/1, C-semantic | 103/0, 1/1, C-semantic | 60 / 40 | 233, IDENTICAL | RESCUED |
| 0x08202fd0 | guard-A displacement | 0x8326554 | 103/0, 4/4, C-semantic | 103/0, 4/4, C-semantic | 62 / 44 | 233, IDENTICAL | RESCUED |
| 0x082a13e4 | build audit (rodata-only) | 0x8366d04 | 30/0, 8/8, C-semantic | 30/0, 8/8, C-semantic | 132 / 90 | 91, IDENTICAL | RESCUED |

Totals: relocated gate 458 comparable, 0 failures, every
record exact-hold; fn_diff 1,251 comparable cases,
0 divergent. (0x082a13e4's fn_diff corpus (b) holds 62
cases of which 61 are comparable — 1 non-comparable case,
0 divergent; its comparable total is 30 + 61 = 91.)

### Machinery

- **`build_segment.py --oa-rescue <json>`** (S865/custom
  only, off by default). New `oa_rescue_entries`: per
  record, the standing `rust_port_entries` audit widened by
  exactly the OA route's one allowance — allocated sections
  may be the entry's `.text` plus any `.rodata*` (constants
  have a flash home, the cave; `.bss`/`.data` still refuse),
  and a standing placement refusal (Task MS-F) still
  refuses outright. Layout: `.text` at the cave, each
  `.rodata` section after it at its own alignment, the
  whole layout required to fit the cave length. Emitted
  rows: the text/rodata rows at the cave (cls
  `source-rust`) and a 4-byte thunk row at the stock entry
  (cls `source-oa-thunk`, an assembler section holding a
  `B.W` to the port's entry symbol — the MagicPairing hook
  precedent), assembled into `oa_sites.S`. The rescued set
  joins the promoted set **after** every standing placement
  guard has run (those guards govern in-place placement;
  Phase 0's fail-closed eligibility plus this per-record
  audit govern the OA route); the overlap audit still
  applies, and a post-audit check fails the build if any OA
  section was dropped by it. The build report gains an
  `oa_rescue` block (`report-pilot.json`: 9 placed,
  0 refused). One build fix rides along: the promoted
  object list is deduplicated, since an OA record's text
  and rodata rows share one object file.
- **Relocated execution in ae2run** (the gate change):
  `formed.rs` `run_pair` / `run_pair_counted` take a
  `cand_addr` — the candidate blob executes at `cand_addr`
  (its link VMA, the cave), the original at the entry;
  `main.rs` reads an optional `"cand_addr"` job field,
  absent = the entry address, so the standing in-place path
  is unchanged. The Python side mirrors it:
  `gl/ae2run_formed.py` `run_case_rs` / `run_cases_rs`
  accept `cand_addr` (job field set, candidate IT-arm
  addresses computed at the cave), and
  `cwork/tools/ft_formed.py` gains the `CAND_ADDR` global
  (default `None` = standing gate), threaded through
  `run_case` and `_run_cases`. Cross-validation that the
  daemon change does not perturb the in-place path:
  `xval-082aeb40.json` — the OA-built daemon (target-v2)
  run through the standing in-place gate on 0x082aeb40
  reproduces its ledger baseline exactly (80/0, blocks
  9/9, C-semantic).
- **New tools** (`decomp/cwork/tools/`): `oa_reloc.py` —
  the shared relocation primitive (candidate linked at the
  cave via `ft_formed._link_extract`, `CAND_ADDR`
  installed); `oa_gate_driver.py` — `fw_opt_driver_rs.py`
  with exactly those two changes and the standing chain
  otherwise (same configuration, analysis, adjudication,
  verdicts); `oa_fn_diff.py` — `fn_diff_test.py` with the
  Rust leg relocated (corpora, case ids, verdict shape
  unchanged; the C leg and the original run at the entry).
  Pilot drivers: `oa/pilot/run_gates.py`,
  `oa/pilot/segment_legs.py`, `oa/pilot/boot_leg.py`.

### Flag-off invariant

With `--oa-rescue` off, the build reproduces the standing
segment byte-for-byte: `segment-off.bin` sha256
`3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148`
(re-hashed and confirmed in the completion run), and
`report-off.json` carries no `oa_rescue` block. The flag
is the only route by which OA sections enter a build.

### Segment legs (`segment-legs.json`)

- **Confinement: pass.** Pilot segment vs flag-off segment:
  566 differing bytes, **0 outside the declared spans**
  (9 thunk spans of 4 B at the stock entries + 11 cave
  spans: 9 text layouts, with 0x082aeb40's and 0x082a13e4's
  rodata split into second spans).
- **Thunks:** all 9 decode to their assigned cave
  (`target_is_cave` true for every record), and every
  record's span bytes after the 4-byte thunk are
  stock-identical (`span_rest_stock_identical` true).
- **Census re-run on the built segment:** reference sites
  unchanged for 8 of 9 records. The one delta is explained:
  at 0x082aeb40, stock site 0x82aeb42 → target 0x82aeb68
  disappears from the built image — a branch decoded from
  the stock head bytes the thunk replaced (head-decode
  delta, recorded in `delta_explained_head_decode`).
  `delta_unexplained` is empty for all 9 records and no
  site targets the inside of any thunk window.

### Boot leg (`boot-compare.json`)

The JV2 comparison, run by `boot_leg.py` (pilot segment
spliced into the stock raw image at the CM4 offset, packed
with `fota_pack` under the stock header and version tag
with recomputed mover/header SHA-256s; Studio emulator via
vite-node, 50,000,000-cycle budget): **identical in full.**

| | stock | pilot |
|---|---|---|
| instructions | 24,002,595 | 24,002,595 |
| cycles | 50,000,001 | 50,000,001 |
| reason | budget | budget |
| pc / sp / ipsr | 0x4000920 / 0x14241180 / 5 | 0x4000920 / 0x14241180 / 5 |
| fault events | 1 (cycle 6,938,006, exc 5, read from unmapped 0x1c20b608 — stock's own) | identical |
| DSP mailbox writes | 0 | 0 |

Δ instructions 0, Δ cycles 0. The single fault event is
present in the stock boot itself; the pilot adds none.

### Limits

- **fn_diff corpus (c) is untestable for all 9 records** —
  each is absent from the harvest (`fndiff-*.json`: corpus
  (c) "untestable: record absent from the harvest"). The
  fn_diff IDENTICAL verdicts rest on corpora (a) + (b)
  only: 1,251 comparable cases, 0 divergent. The gate
  exact-holds rest on the standing gate corpora executed
  at the cave address, compared per record against the
  ledger baselines above.
- The boot leg proves the pilot package reaches the same
  budget-bound end state as stock; it does not prove any
  individual rescued record is entered during boot
  (boot-pass is necessary, not sufficient — the per-record
  gates and fn_diff are the behaviour evidence for the
  records themselves).
- Emulator only, as everywhere in this programme: nothing
  here flashes, v5 is untouched, and the pilot package is
  an emulator artefact. Tier 1 (the 61-record in-segment
  set) and the Tier 2 beyond-segment probe remain to run;
  any candidate from them reaches a future build only
  through Task NX's validation legs.

## Phase 1, Tier 2 probe — beyond-segment extended segment (oa-tier2, 2026-12-30)

Question: does a rescue block placed **past the end of the
CM4 segment** — segment length extended, mover table
rewritten — still gate, pack and boot? Probe record:
0x082a13e4 (the pilot's largest, rodata-carrying record;
ledger baseline 30/0, blocks 8/8, C-semantic; pilot fn_diff
91 comparable IDENTICAL), relocated to cave **0x08367000**
== APP_BASE + 0x19D000, the first byte past the standing
segment end (even, per the Tier 1 alignment finding). Block
size = the record's full layout size, 132 B (text 120 +
rodata 12, contiguous), already a multiple of 4. Artefacts:
`decomp/cwork/oa/tier2-probe/`.

### Step 1 (FORMAT) — inherited, re-verified where used

The blocked shard's format findings held on every point
this run touched: TLV 0x0012 at file offset 0x12E is
`{type u16, len u16 = 0x34, count u32 = 4}` then 4 x
{srcOffset, length, dstAddress} — DSP0 {0x1000, 0xA8000,
0x14000}, CM4 {0xA9000, 0x19D000, 0x1CA000}, NVDM
{0x246000, 0x20000, 0x408000}, ROFS {0x266000, 0x32000,
0x46F000} (parsed from the stock package header this run).
fota_pack.pack() indeed never rewrites TLV 0x0012 and
trusts its `bounds` argument. Nothing inherited proved
wrong.

### Step 2 (ASSEMBLE) — PASS

Probe-local wrapper `tier2-probe/tier2_build.py` runs the
standing build_segment.py main() with exactly one
in-process change: MODELS["865"]["seg_len"] += 132. The
record's layout covers the whole extension contiguously,
so no residue chunk reads the stock image past the
standing segment end (that slice would be the next raw
segment's bytes; the layout covering the extension is
what makes it unreachable, and the segment leg below
verifies the extension byte by byte).

- Flag-off build on this tree reproduces the standing
  segment: sha256
  3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148
  (`segment-off.bin`, exit 0).
- Probe segment (`segment-probe.bin`): length 1,691,780 =
  0x19D000 + 132 exactly; build exit 0, 1 placed /
  0 refused; layout .text 120 @ 0x8367000, .rodata 12 @
  0x8367078, cave_span 132 (`report-probe.json`).
- Confinement, re-derived (`segment-leg.json`): probe vs
  flag-off over the common length differs in exactly
  **4 bytes, one range at 0x82a13e4 — the thunk span; 0
  bytes outside {thunk span, block}**. The thunk bytes
  c5f00cbe decode (the build's own thumb_branch_target)
  to 0x8367000; the rest of the record's 90 B stock span
  is stock-identical. The build's own stock-confinement
  also passes (8,144 diff bytes vs stock, all inside the
  declared change set — the standing custom build's
  normal diff total).

### Step 3 (GATE AT THE NEW ADDRESS) — PASS

Daemon: in-worktree x86-64-v2 ae2run build
(`decomp/tools/ae2run/target-v2/release/ae2run`), md5
33bd44ee9f52ccd771f67f87f69d3bb1 — bit-identical to the
pilot's daemon. Cross-validation before gating (pilot
pattern, `xval-082aeb40.json`): the standing in-place
gate on 0x082aeb40 reproduces its ledger baseline
exactly (80/0, blocks 9/9, C-semantic).

- Relocated gate (`gate-082a13e4.json`, CAND_ADDR =
  0x08367000): comparable **30** (= baseline 30),
  failures **0**, blocks **8/8**, tier **C-semantic**,
  cand_blob_bytes 132 — **exact-hold**.
- Relocated fn_diff (`fndiff-082a13e4.json`): corpora
  (a) 30 comparable / 0 divergent, (b) 61 comparable /
  0 divergent (62 cases, 1 non-comparable), (c)
  untestable (record absent from the harvest, as in the
  pilot) — comparable total **91, verdict IDENTICAL**.
- `verdicts.json`: gate_hold true, fndiff IDENTICAL,
  RESCUED true. This leg is execution evidence inside
  the ae2run/Unicorn harness.

### Step 4 (PACK + BOOT) — pack PASS; boot BLOCKED (environment)

Pack (`boot_leg.py`, `pack-leg.json`): probe-local
wrapper — extended bounds (0, 0xA8000, 0x245084,
0x265084, 0x297084), raw image rebuilt by inserting the
extended segment at the CM4 raw slot (raw length
2,715,648 -> 2,715,780), TLV 0x0012 rewritten in the
header copy: CM4 length 1,691,648 -> 1,691,780; NVDM
srcOffset 2,383,872 -> 2,384,004; ROFS srcOffset
2,514,944 -> 2,515,076; all dstAddresses unchanged.
Round-trip: `unpack(pkg, extended bounds) == raw`
asserted through fota_pack's own header/mover SHA
checks — **pass**. Package `probe-fota.bin` (1,576,192 B)
and `probe-raw.bin` are in the probe directory.

Boot: **not completed — environment, not format.** The
pilot-pattern emulator boot (vite-node, generation tree,
50M-cycle budget; the pilot's stock summary is 24,002,595
instructions / 50,000,001 cycles) was attempted three
times on this box on 2026-12-30 evening:

1. Killed by the kernel OOM killer while the ae2run
   build competed for the shared 6 GB / 8 GB.
2. Killed by a service/VM restart (SIGTERM) after
   40 min / ~27 CPU-min, before either summary was
   persisted (the pilot-pattern script writes only at
   the end).
3. Re-run split (`boot_one.py`, each summary persisted
   immediately): the **stock boot alone** was still
   unfinished after 45 min elapsed / ~27 CPU-min at
   load average 23-27 (1.5 shared CPUs, other agents'
   tranches running); the attempt was abandoned at the
   landing of this section, still executing, no error
   from the emulator itself.

No boot error, divergence or fault was observed in any
attempt — the leg produced no verdict either way. What
unblocks it: one uninterrupted window at low contention
(load < ~5) long enough for two 50M-cycle emulator boots
at the observed throughput (order >25 CPU-min each), or
a quieter host; then `boot_one.py stock`,
`boot_one.py probe`, `boot_one.py compare` completes
the leg from the already-landed artefacts. Even a passed
boot would not by itself prove the block is entered
during boot (the pilot's boots never entered any rescued
record either); the gate leg above is the per-record
behaviour evidence.

### Verdict — (b) BLOCKED, at the boot leg only

Every leg that could execute in this environment
passes: extended segment assembles with exact
confinement, the record exact-holds and fn_diff-matches
**at the beyond-segment address 0x08367000**, and the
extended package packs and round-trips under extended
bounds with the mover table rewritten. The single
missing leg is the stock-vs-probe boot comparison,
blocked by box contention and service restarts, not by
any property of the extended format. Until that leg
runs, the Tier 2 verdict is NOT "viable in emulator" —
it is "viable on every leg except boot, boot unrun".

Tooling a full 278-record block build needs (from the
legs that did run): (i) build_segment gains a seg_len
extension (the probe's in-process +132, generalised to
the block size, with the extension region sourced as
placed layouts + 0xFF fill, never the next raw
segment's bytes); (ii) one --oa-rescue JSON whose
entries tile the block at even addresses with even
sub-allocations (Tier 1 alignment rule), each entry's
layout covering its slot contiguously or the fill rule
in (i) made explicit in the linker script; (iii) the
pack wrapper generalised (extended bounds + TLV 0x0012
rewrite are already parameter-shaped: bounds in,
CM4 length += block, later srcOffsets += block);
(iv) gate/fn_diff unchanged — CAND_ADDR already takes
any address in the 16 MB window.

Residual unproven leg, stated once and plainly: the
on-device FOTA mover's behaviour with a CM4 mover
length above 0x19D000 is unproven by any artefact;
emulator success is NOT device validity; any flash
decision remains the maintainer's separate call.
