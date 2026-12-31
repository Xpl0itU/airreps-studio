# RESULTS-OW-ENUM — computed-reference enumeration (Task OW, phase 2)

Route C blocker (b) from Task OA, measured. Answer first: **the
dynamic route works and is cross-validated, but one boot trajectory
exercises only 74 of 2,113 computed-reference sites (3.5%).** The
universe is enumerable site-by-site; the *target sets* are not
completable from traces alone — 96.5% of sites sit on paths the
genuine boot never takes, and the single largest exercised target
class is RAM-resident code that no segment census covers. Detail
below; dataset in `ow_dataset.csv` / `ow_sites.json` /
`ow_harvest.json` / `ow_summary.json`, tools in `ow_static_scan.py`,
`ow_harvest.ts`, `ow_merge.py` (all in this directory).

Task OV check: **OV has not landed.** Branch `ov-proof` and worktree
`~/workspace/airreps/ov-wt` both sit at `f17cbfc17` (= this branch's
base), no `RESULTS-OV*`, `decomp/cwork/ov/` empty. This leg built on
standing tooling only: the trace-prof genuine-SoC boot
(`decomp/tools/trace-prof/cm4-boot-hist.ts`, Task ID) and its pinned
histogram `decomp/cwork/trace-prof-cm4-hist.json`. The `fi_*.py`
scratch scripts were reconned and not reused: they drive the
per-record ae2 gate (`ae2._run_vma`), not full-image traces. The
production ae2run daemon (Blood port, Task OS) was likewise not
used: it adjudicates per-function gates and has no full-image trace
mode. **No adjudication of any kind was performed in this leg** —
the harvest ran on the repo's JS CM4 emulator; Python appears only
as trace post-processing/aggregation (`ow_merge.py`).

## 1. Static universe (the denominator)

Stock S865 CM4 segment, sha256
`cc95be57057c00970c665756c29eb94c9d071a2f4734bdf1f289ededecb10f20`
(base 0x081CA000, raw offset 0xA8000, length 0x19D000 of
`unpacked_V310.1.865.10_fota.bin.raw`) — identical to OA's proven
segment. Decode: capstone 5.0.7 Thumb+M-class over **census spans
only** (`decomp/census-s865.json`, 11,646 records with size > 0),
the invocation prior tasks use (`fi_runtrace.py`, `ae2_probe.py`).
Sites deduped by PC (census spans overlap; contained records decode
the same PC more than once — the pre-dedupe count was 3,429 and is
**not** the denominator).

Site classes (target not encoded as an immediate):

| class | form | sites |
|---|---|---|
| BX_REG | `bx rN`, rN ≠ lr | 762 |
| BLX_REG | `blx rN` | 574 |
| LDR_PC | `ldr pc, [...]` | 397 |
| TBB | `tbb [pc, rN]` | 281 |
| TBH | `tbh [pc, rN, lsl #1]` | 96 |
| MOV_PC | `mov pc, rN`, rN ≠ lr | 3 |
| **headline universe** | | **2,113** |

Exclusion rule: return idioms are out — `bx lr`, `mov pc, lr`, and
`pop`/`ldmia sp!, {…, pc}` (**POP_PC: 6,288 sites**, counted
separately in the dataset). Their target is the return address a
direct caller supplied; a relayout recomputes it through the
ordinary call graph, not through this universe.

Two honest subform notes:

- LDR_PC splits into 333 stack-pop forms (`ldr pc, [sp], #4/#8` —
  functionally return/tail idioms like POP_PC) and only **64 true
  jump-table forms** (`ldr.w pc, [rN, rM, lsl #2]`). If the
  stack-pop subform were excluded on the same rule as POP_PC, the
  universe would be 1,780. Both numbers are stated; the headline
  keeps the brief's class as defined.
- BX_REG's operand is `ip` (r12) at 631 of 762 sites — the classic
  veneer/trampoline register. BLX_REG's is r3 at 427 of 574.

**Denominator status: this is the census-bounded approximation,
not the true universe.** Bytes outside census spans (data, literal
pools, any code the census does not model) were not decoded, so
sites there are in neither the numerator nor the denominator.

Per-region split (headline, deduped): 615 sites in
0x081CA000–0x08240000, 505 in 0x08240000–0x082C0000, 993 in
0x082C0000–0x08367000.

## 2. Dynamic harvest

Tool: `ow_harvest.ts` — the genuine Ab1571Soc configuration of
`cm4-boot-hist.ts` verbatim (evidence NVDM area1 + area0 from the
redacted full dump, built boot region, reconstructed security
registers, 0x1A3 = 0x00), run 260 chunks × 250k cycles with the
core's ring-buffer trace (`Cm4Core.startTrace`, Task BI) drained
per chunk. Targets: BX/BLX from the pre-instruction register file
(authoritative); TBB/TBH/LDR_PC/MOV_PC from the next executed PC.
Fail-closed on fault, halt, or a full trace ring — none occurred.

Validation legs (all pass):

- Last-discovery chunk **180** = the pinned histogram's boot path
  of 181 chunks; harvest distinct PCs **11,359** = histogram's
  `run_distinct_pcs` **11,359**.
- Exercised-site set from the harvest is **exactly** the set of
  site PCs present in the pinned histogram's `pcs` (independent
  artefact, Task ID): `crosscheck_hist_vs_harvest_exercised_equal:
  true`, both difference lists empty.
- Full run: 30,744,584 instructions over 260 chunks; site count
  already final (74) by chunk 200 — the idle suffix adds nothing,
  matching the histogram's settle rule.

## 3. Coverage

| class | sites | exercised | % |
|---|---|---|---|
| BX_REG | 762 | 49 | 6.4% |
| BLX_REG | 574 | 5 | 0.9% |
| LDR_PC | 397 | 19 | 4.8% |
| TBB | 281 | 1 | 0.4% |
| TBH | 96 | 0 | 0% |
| MOV_PC | 3 | 0 | 0% |
| **total** | **2,113** | **74** | **3.5%** |

- Of the 74 exercised sites: **68 single-target, 6 multi-target**
  (max 5 targets: `0x81e5c3e`, `ldr pc, [sp], #4`, 5 hits).
- 87 distinct (site, target) pairs, 86 distinct target addresses.
  By target class: **RAM 52 pairs**, census-interior 27,
  census-entry 8, in-segment non-census 0, outside-image 0.
- Census records reached as a computed target (entry-exact):
  **7 of 11,646 (0.06%)** — 0x81e7e30, 0x81e7e44, 0x81e7e66,
  0x823cea4, 0x8261abc, 0x8266268, 0x830816a. The hottest computed
  site in the boot is a true jump table: `0x81e7e0a`
  (`ldr.w pc, [r2, r3, lsl #2]`, 471 hits) reaching three of them.
- The one exercised TBB, `0x81de204` (`tbb [pc, r5]`, 21 hits),
  took 4 distinct table targets, all census-interior.

## 4. The unenumerable residue, by class

1. **Cold-path sites — 2,039 of 2,113 (96.5%) never executed.**
   The genuine boot + idle loop is the only trajectory driven.
   All 96 TBH sites and 280 of 281 TBB sites are here (example:
   TBB at 0x81cc094). Nothing about their targets can be learned
   from this trace; they belong to paths (connection, audio,
   FOTA, case interactions) the boot never reaches.
2. **RAM-resident code as a target — the majority of what *was*
   seen.** 52 of 87 exercised pairs (21 distinct addresses,
   0x14200339…0x14200fe9) land in RAM-resident code that the
   segment census does not cover at all. Examples: `0x81cf606`
   (`bx ip`, 43 hits) → 0x14200fe9; `0x81cf07e` (`blx r3`) →
   0x14200fa1. A relayout must recompute not just these sites but
   whatever load/registration step placed that code in RAM — a
   reference class that lives entirely outside the flash image
   census.
3. **Registrations never dereferenced on an exercised path.**
   A callback written into a RAM table is visible to this route
   only when a later BX/BLX/LDR_PC consumes it on-path (as in
   class 2's examples). Registrations installed by cold code, or
   consumed only on cold paths, are invisible in principle to
   trace harvesting — no trace volume fixes that; only path
   coverage does.
4. **Hardware/data-dependent target selection.** Even on-path,
   the taken target depends on runtime data: the two dispatch
   sites at 0x81e5c16 / 0x81e5c3e (`ldr pc, [sp], #4`) took 3 and
   5 distinct targets within this single evidence-backed NVDM
   configuration. Other NVDM/security-register states — the
   evidence config is one snapshot — can steer the same sites
   elsewhere. The harvest enumerates targets *for this
   configuration*, not for all configurations.
5. **Untaken TBB/TBH table entries.** For this one class the
   dynamic route is not the only route: table bytes sit in the
   image, so untaken entries are statically decodable (the taken
   subset at 0x81de204 is 4 entries; the table's full extent is
   bounded by the index register's range, which is data, not
   image). A complete enumeration should union static table
   decode with the harvest for TBB/TBH — not done here, named as
   the cheapest coverage win in §5.
6. **Sites outside the census** (§1): not counted, not harvested
   as sites — though the harvest would still record their
   execution if a census site's target landed there (none did:
   0 targets classified in-segment non-census or outside-image).
7. **Interrupt-vector dispatch** is not a site in this universe at
   all: ISR entry is hardware-mediated through the vector table
   (word data, enumerable by OA's word-site index, not by trace).
   It needs no computed-reference enumeration beyond that index,
   but a relayout must not mistake it for covered-by-this-leg.

## 5. Feasibility — pushing coverage higher

Evidence-tied, in cost order:

- **Union static TBB/TBH table decode** (class 5): pure image
  work, completes the target sets of all 377 table sites modulo
  the index-bound question. Cheapest, do first.
- **Drive more emulator paths.** The repo already carries SoC
  scenario tests beyond boot (connection lifecycle, case sounds,
  audio bridge — `emulator/*.test.ts`); running the harvester
  under those configurations attacks residue class 1 directly.
  The boot trajectory alone provably saturates: zero new sites
  after chunk ~200 of 260.
- **Census the RAM load image** (class 2): 52 of 87 observed
  pairs land there; without a census of RAM-resident code the
  relayout cannot even name most exercised computed targets.
- **Formed-state / full-image runs** (classes 3–4): snapshots
  taken after connection/audio state forms would expose
  registrations the boot never installs; varying the NVDM
  evidence configuration would bound class 4.
- **Hardware trace (ETM-class)** remains the only route that
  observes paths the emulator cannot reach; it is gated by the
  maintainer's hardware rules and is out of scope for this leg.

Bottom line for Route C: computed references do not block a
relayout by being uncountable — the site universe is 2,113 and
fully listed in `ow_dataset.csv`. They block it by being
*uncompletable from any single route*: traces cover 3.5% of sites
on the only trajectory yet driven, tables need static decode,
RAM-resident targets need their own census, and registrations
need formed-state observation. Budget Route C accordingly.

## Files

- `ow_static_scan.py` — static scan (capstone, census spans).
- `ow_harvest.ts` — dynamic harvester (genuine-SoC trace drain).
- `ow_merge.py` — aggregation + histogram cross-check.
- `ow_sites.json` — site universe (2,113 headline + 6,288 POP_PC).
- `ow_harvest.json` — per-site hits and target sets from the run.
- `ow_dataset.csv` — one row per site: class, text, exercised,
  hits, targets with classifications.
- `ow_summary.json` — the coverage numbers above, machine form.

Not committed, per brief. No ledger standings changed, no package
built, no other branch touched. Scratch run dir (symlink farm +
bundled harvester): `~/workspace/airreps/ow-scratch/enum/run/`.
