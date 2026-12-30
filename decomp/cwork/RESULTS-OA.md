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
