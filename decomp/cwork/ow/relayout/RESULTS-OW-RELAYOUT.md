# RESULTS-OW-RELAYOUT — Task OW Phase 3: first relayout experiment

Experiment only: emulator-only, no release package, no ledger
changes, JV4 branch/artefacts untouched. Worktree ow-wt,
branch ow-rebuild at origin/main f17cbfc17. All artefacts in
`decomp/cwork/ow/relayout/`, uncommitted.

## Verdict: PASS (region-internal relayout proven; integration boundary named)

A 6-record, 176 B all-C region was rebuilt from source at a
shifted, linker-chosen layout (base +0x800, natural compiled
sizes, new internal spacing). Every reference inside the
region was recomputed by the build; per-record gate verdicts
at the shifted layout match the stock-layout standings
exactly, record by record, tally by tally. What the build
could NOT recompute is enumerated in §4: six reference sites
in unconverted stock code/data that point INTO the region.
They are the integration boundary, not a defect of the
relayout: no gate leg executes them, and a full-image
relayout would need them as build-generated alias/equate
sections (the build_segment hook-site precedent) or as
source when their containing records convert. No hand-edited
binary byte was used anywhere in this experiment.

## 1. Region pick

Scan (pick_region.py): maximal runs of consecutive census
records (end == next start) whose ledger row is fully
converted to C — ledger field used: `c_conversion.form` in
{"C-semantic", "C-byte"} AND `c_conversion.source` ending in
`.c`. 250 runs of ≥3 exist; the chosen run optimises for
internal cross-references (the thing a relayout must
recompute), small span, few outside callers, and zero overlap
with JV4's placed set (checked against jv4 branch
placed-a.json + placed-b.json, 171 records: overlap ∅).

Region: **0x08203db8–0x08203e68**, 6 records, 176 B stock span.

| stock addr | size | source | entry symbol |
|---|---|---|---|
| 0x08203db8 | 16 | src/app/0820/app_fn_08203db8.c | fn_08203db8 |
| 0x08203dc8 | 16 | src/app/0820/app_fn_08203dc8.c | fn_08203dc8 |
| 0x08203dd8 | 24 | src/app/0820/app_fn_08203dd8.c | fn_08203dd8 |
| 0x08203df0 | 80 | src/app/0820/app_fn_08203df0.c | fn_08203df0 |
| 0x08203e40 | 4 | src/app/0820/ret_const_0_app_20.c | ret_const_0_app_20 |
| 0x08203e44 | 36 | src/app/0820/app_fn_08203e44.c | fn_08203e44 |

Why it qualifies: not the boot region (separate segment,
base 0x08000000); no record in JV4's candidate; all six have
standing gate coverage (FX formed chain; GH formed chain;
GT ae2 ladder; IJ8/MF fw-opt formed re-gate — all
gcc13@-Os); fn_08203df0 calls the other three app_fn records
(3 internal calls, the recomputation test); ledger
caller_count totals 4 across the region (1+1+1+0+0+1), and
the reference census (§4) shows the only outside callers are
4 branch sites into 0x08203e44 plus 2 pointer words.

## 2. Shifted build (build_shifted.py, region.ld)

Recipe = the standing gate recipe: gcc13 @ -Os, cprobe
CPU_FLAGS, ghidra_types.h include, Task FW flags
(-fno-isolate-erroneous-paths-dereference,
-fno-delete-null-pointer-checks). The six objects are linked
together with base **0x082045b8** (stock base + 0x800) in
stock order at natural compiled sizes — the layout is the
linker's, not the census's (compiled text totals 400 B vs
the 176 B census span; C-semantic candidates are larger
than stock, which is exactly why in-place placement refuses
such records and why layout must be build-chosen).

Two passes, both pure build output: pass 1 binds every
ext_<addr> to its stock address and reads the placed entry
addresses from the ELF; pass 2 regenerates the linker script
with equates binding the three region-internal ext_ symbols
to the pass-1 shifted entries and relinks; layout asserted
identical across passes; no undefined symbols remain.

| symbol | stock | shifted | compiled text |
|---|---|---|---|
| fn_08203db8 | 0x08203db8 | 0x082045b8 | 64 B |
| fn_08203dc8 | 0x08203dc8 | 0x082045f8 | 46 B |
| fn_08203dd8 | 0x08203dd8 | 0x08204626 | 56 B |
| fn_08203df0 | 0x08203df0 | 0x0820465e | 144 B |
| ret_const_0_app_20 | 0x08203e40 | 0x082046ee | 4 B |
| fn_08203e44 | 0x08203e44 | 0x082046f4 | 84 B |

Bindings (layout.json): internal-recomputed —
ext_08203db8 → 0x082045b8, ext_08203dc8 → 0x082045f8,
ext_08203dd8 → 0x08204626. External-stock (callees that did
not move, bound to their stock addresses) — ext_081fdb8e,
ext_081ff2dc, ext_081ff350, ext_082030dc, ext_08221a30,
ext_08221b84.

Build-level verification (asserted in build_shifted.py):
objdump of fn_08203df0 in the final ELF shows its call
targets = {0x082045b8, 0x082045f8, 0x08204626} (its three
siblings, shifted) + {0x082030dc (tail-call B.W),
0x08221b84} (external, stock). Static audit
(static_audit.py → static-audit.json): decoding every
branch target and aligned word of every shifted blob finds
**zero references into the stock region**; the only
shifted-region branch targets are internal control flow and
df0's three recomputed calls.

## 3. Equivalence proof (gate_driver.py; raw outputs gate-baseline.json, gate-shifted.json)

Method: the standing formed chain (gi_formed.
adjudicate_sized under fw_opt_driver's standing
configuration), run twice per record through the production
ae2run Blood daemon (md5 3244bc5e4d067de62ddc5fd1552c4347;
see daemon note below). Baseline: candidate compiled by the
chain at the stock entry. Shifted: compile_candidate
replaced by the record's slice of region-shifted.bin and
the daemon pair jobs carry cand_addr = the shifted entry
(Task OA's cand_addr plumbing, branch oa's
ae2run_formed.py, included as ae2run_formed_candaddr.py;
no tracked file modified, no Python adjudication).

| record | baseline verdict | comparable | fail | blocks | shifted verdict | comparable | fail | blocks | cand_addr |
|---|---|---|---|---|---|---|---|---|---|
| 0x08203db8 | C-semantic | 35 | 0 | 1/1 | C-semantic | 35 | 0 | 1/1 | 0x082045b8 |
| 0x08203dc8 | C-semantic | 35 | 0 | 1/1 | C-semantic | 35 | 0 | 1/1 | 0x082045f8 |
| 0x08203dd8 | C-semantic | 35 | 0 | 1/1 | C-semantic | 35 | 0 | 1/1 | 0x08204626 |
| 0x08203df0 | coverage-partial | 41 | 0 | 6/14 | coverage-partial | 41 | 0 | 6/14 | 0x0820465e |
| 0x08203e40 | C-semantic | 35 | 0 | 1/1 | C-semantic | 35 | 0 | 1/1 | 0x082046ee |
| 0x08203e44 | no-comparable | 0 | 0 | 0/7 | no-comparable | 0 | 0 | 0/7 | 0x082046f4 |

Every row matches its baseline on verdict, comparable,
failures and block coverage. Two rows need their caveats
stated, both layout-independent (identical in both modes):

- 0x08203df0 is coverage-partial 6/14 under today's chain
  on the migrated ledger source; its Task GH header claims
  14/14 for the pre-migration fp-band1 source. The
  experiment's claim is the layout comparison (identical
  tallies), not the historical standing.
- 0x08203e44's formed leg is vacuous (0 comparable) in both
  layouts, so it was closed with its own standing proof
  form instead (vma_leg.py → vma-e44.json): daemon VMA
  check, 32 seeded cases — stock layout PASS "8 seeded
  input cases (24 skipped): registers + non-stack memory
  writes identical", shifted layout at cand_addr
  0x082046f4 PASS with the identical detail string. This
  also matches its recorded Task GT standing exactly. Its
  blob is additionally proven address-independent by the
  static audit (no absolute references at all; only
  pc-relative internal branches).

Boot/smoke leg: none exists for this region — no boot or
smoke artefact names any of these addresses (they are
app-level functions reached from app callers, not the boot
path), so there is no trace-level differential to run. The
proof rests on the gate legs above; that is the named limit
of the proof.

Daemon note: ow-wt's fresh gv_admit rejects the production
binary with "parity sample too small (2)" — parity.
build_sample() samples probe sources from adjudication
payloads, and this worktree lacks enough of those files for
the sample to reach 4 records; a worktree-completeness
fact, not a daemon verdict. Following the Task OA precedent
(its driver pinned AE2RUN_BIN to its daemon build), the
gates ran with AE2RUN_BIN set to the os-wt copy of the
production binary — md5-identical to ow-wt's own
target-blood binary (both 3244bc5e4d067de62ddc5fd1552c4347,
verified by md5sum this run). ae2run_client spawns a
non-canonical AE2RUN_BIN directly. No fallback to Python
adjudication was taken anywhere.

## 4. References FROM stock code INTO the region (region.json)

Full census via build_segment.reference_site_index (word
sites + linear Thumb branch sites) over the stock segment.
24 sites target the region; 18 are inside the region itself
(df0's internal branches/calls and the records' own control
flow — all recomputed by the region link, §2). The 6
outside sites, by class:

- Direct branch → entry (4 sites, all → 0x08203e44):
  0x082041b2, 0x08204bf8, 0x08205a56, 0x08205b10.
- Word pointer → entry|1 (2 sites): 0x0830fe94 →
  0x08203df1 (fn_08203df0 as a table/function pointer),
  0x08340568 → 0x08203e41 (ret_const_0_app_20 pointer).
- Bare-interior targets from outside: **none**. Computed
  references (TBB/TBH tables, runtime-constructed pointers)
  are not statically enumerable — OA §0d blocker (ii) —
  and none is positively evidenced for this region: every
  outside reference the census can see is an entry
  reference of the two classes above.

Handling in this experiment: none of the 6 sites is
executed by any gate leg (the formed/VMA models abstract
callers and callees), so the equivalence proof neither
needs nor uses them, and no byte at any of the 6 sites was
touched. Handling in a real relayout integration: all 6
sit in unconverted residue, so today's build cannot
recompute them from source; the legitimate build-generated
mechanism is an equate/alias section at the old entries
(the segment build's MagicPairing hook-site precedent:
linker-placed sections naming the new addresses), i.e.
the old entries become build-generated thunks/pointer
fixups — or the sites' containing records convert and the
references become ordinary source. That is a Route C
integration step, not part of this experiment's claim.

## 5. What the build recomputed, and what still knew the old address

Recomputed by the build/linker, with no post-link editing:
all six entry addresses; the region's internal spacing
(natural sizes, alignment honoured: ret_const at +310,
fn_08203e44 4-aligned at +316); df0's three internal call
targets; every internal branch offset; every literal-pool
and pc-relative reference inside the six blobs (static
audit: zero stock-region references remain).

Still knew the old address, by design and named: (a) the
six external ext_ bindings name stock callees that did not
move — correct, they are outside the region; (b) the six
inbound sites of §4, which belong to stock residue and
were not touched; (c) the linker script's section order
follows stock record order (a layout choice, not an
address dependency).

## Files

- RESULTS-OW-RELAYOUT.md (this file)
- pick_region.py, region.json — pick + inbound census
- build_shifted.py, region.ld, layout.json,
  region-shifted.elf, region-shifted.bin, build/ (objects,
  pass-1/pass-2 scripts and ELFs)
- gate_driver.py, ae2run_formed_candaddr.py (Task OA's
  file, branch oa, verbatim), gate-baseline.json/.log,
  gate-shifted.json/.log — raw gate outputs
- static_audit.py, static-audit.json
- vma_leg.py, vma-e44.json

Not done / not claimed: no full-image segment build with
the region moved (that is the §4 integration step); no
boot trace leg (none exists for this region); df0's
historical 14/14 coverage standing not reproduced on the
migrated source in either layout.
