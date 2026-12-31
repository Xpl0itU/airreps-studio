# RESULTS-OW — Route C programme: from-scratch rebuild of the whole firmware from source

Maintainer directive (2026-12-31 19:51): "continue work towards being able to rebuild the whole firmware itself so we stop needing to do binary patching". Goal state: a firmware built entirely from our source at a layout we choose, equivalence proven — placement gymnastics (spans, caves, thunks) gone. Emulator-only; nothing flashed; no release package built; no ledger standings changed.

Phase reports: `census/RESULTS-OW-CENSUS.md`, `enum/RESULTS-OW-ENUM.md`, `relayout/RESULTS-OW-RELAYOUT.md` (this directory). Branch `ow-rebuild`, base origin/main `f17cbfc17`.

## 1. Blocker census (re-derived, headline verified with zero delta)

- Active census 11,228 (11,650 total − 422 dissolved); **in C 7,441** (`c_conversion.form`: C-semantic 7,424 + C-byte 17). 5 further C-semantic conversions sit out-of-census (7,441 + 5 + 3,782 = 11,228 closes). **Asm-only residue: 3,782 records.**
- Bytes (union, honest — span sums double-count contained records): active spans cover 1,455,938 / 1,691,648 B (86.1%); **bytes not covered by any C span: 741,492 B = 43.8% of the segment.** Blocker (a) stands, quantified: a source rebuild today could not emit two-fifths of the image.
- Residue confidence: probable 3,124 / heuristic 393 / confirmed 265 — most of the residue is low-confidence census entries, so part of blocker (a) is census quality, not just conversion labour.
- Blocker classes (keyword classification of the free-text `reason`; no structured field exists; sums exactly to 3,782, gap = 3 named unclassified): **coverage-partial 1,939 (51.3%)**, unit-member-head-asm 547, no-comparable-cases 469, fragment-of-unit 329, no-candidate 117, unit-head-asm 64, candidate-nontermination 51, divergence-convicted 41, + 17 smaller classes. Never-attempted = 0. Symbolic-pointer mentions = 0 (the class lives in the coverage-partial prose, not as its own tag). Explicit callee-blocked = 1.
- Contiguity: 1,501 pure-C runs; largest by span only **7,694 B (0.45% of segment)** — no relayout anchor exists yet. Largest by records: 364 records at 0x08308A5C–0x0830A40A. No 32 KiB bank reaches 90% C (best 87.0%); at 8 KiB granularity: **7 almost-banks ≥90% C, held by 47 keystone records, 36 of them coverage-partial**; bank 0x08366000 already 100% C. 919 single asm records bridge two C runs (top leverage 0x082F2278: one conversion merges an 11,466 B span).
- Conversion order that serves the rebuild: (1) coverage-partial steering — the bulk lever and 36 of 47 keystones; (2) finish the 7 almost-banks (3-record banks 0x082DC000, 0x08202000 first); (3) keystone singles by leverage; (4) unit heads before members (940 rows move via heads); (5) honest census shrink (28 non-function + 10 undecodable dissolutions owed; confidence audit of near-zero banks 0x08310000 / 0x08328000 / 0x08330000; repair anomalous extents, e.g. 272,110 B at 0x083199aa); (6) bulk low-C regions last.

## 2. Computed-reference enumeration (blocker (b), measured)

Task OV had not landed when this leg ran (branch `ov-proof` and `ov-wt` at base, no RESULTS-OV) — built on standing tooling only: genuine-SoC boot trace + pinned histogram cross-check.

- Static universe (capstone over census spans of the stock segment, sites deduped by PC): **2,113 computed-reference sites** — BX_REG 762, BLX_REG 574, LDR_PC 397, TBB 281, TBH 96, MOV_PC 3. Return idioms excluded and counted separately (POP_PC et al. 6,288). Honesty note: 333 of the 397 LDR_PC are stack-pop forms; excluding them like POP_PC gives a 1,780-site universe. Denominator is census-bounded (non-census bytes not decoded) — an approximation, stated as such.
- Dynamic harvest (boot path, validated against the pinned histogram: exercised-site set exactly equal, both diff lists empty): **74 of 2,113 sites exercised = 3.5%** (BX 49/762, BLX 5/574, LDR_PC 19/397, TBB 1/281, TBH 0/96). Boot saturates by chunk ~200 of 260 — more boot runs buy nothing; only new exercised paths buy coverage. 87 distinct (site, target) pairs: **RAM-resident targets are the majority (52 pairs)**; census entries reached as a computed target: **7 of 11,646 (0.06%)**.
- Unenumerable residue, by class: (i) cold-path sites — 2,039 of 2,113 never exercised by boot (all 96 TBH among them); (ii) RAM-resident target code — 21 distinct addresses 0x14200339…0x14200FE9, no census exists for RAM at all; (iii) registrations never dereferenced on any exercised path — invisible to trace in principle; (iv) hardware/NVDM-dependent target selection (sites 0x81E5C16 / 0x81E5C3E took different target sets under one config); (v) untaken TBB/TBH table entries — statically decodable, the cheapest fix in the programme (union static table decode with the dynamic set); (vi) sites in non-census bytes, outside the denominator entirely; (vii) interrupt-vector dispatch.
- Next enumeration steps, evidence-ordered: static TBB/TBH table decode (377 tables) → drive the standing SoC scenario tests under the harvester → census the RAM load image → formed-state / config-varied runs → hardware trace last (gated, out of scope here).

## 3. First relayout experiment — PASS, with the integration boundary named

Region **0x08203DB8–0x08203E68** (6 records, 176 B stock span, all C, standing gate coverage, zero overlap with JV4's placed set). Rebuilt from source at **+0x800 (base 0x082045B8)**, two-pass link, natural compiled sizes (400 B), **zero post-link byte edits, zero hand-edited bytes anywhere**.

- Equivalence: all 6 records gate-identical at the shifted layout vs the same-session stock-layout baseline (comparable/fail/blocks match per record; the one coverage-partial record is partial identically in both layouts; the one no-comparable record closed by its standing VMA proof form, PASS with identical detail in both layouts). Static audit: zero references from any shifted blob back into the stock region. No boot/smoke leg exists for this region — named as the proof's limit.
- What the build recomputed: all 18 region-internal references (incl. 3 internal calls). What it could not: **6 inbound sites from outside the region, all in unconverted residue** — 4 direct branches into 0x08203E44's entry, 2 word pointers (entry|1) at 0x0830FE94 and 0x08340568. No bare-interior outside targets; no computed inbound ref positively evidenced. In a real integration these are handled as build-generated alias/equate sections at the old entries (MagicPairing hook-site precedent) — legitimate build output, not patching — but they cannot be generated from source until the holding records convert or the sites are modelled.
- **Verdict: region-internal relayout is proven. The programme's next blocker is precise: inbound references held by unconverted code.** A region can move only when every inbound reference is either (a) in converted source, (b) statically decoded (tables), or (c) carried by a build-generated alias whose target the build knows.

## 4. Programme plan — stages, entry evidence, exit gates

**Stage 0 — Baselines (DONE, this task).** Census re-derived; enumeration universe + boot coverage measured; region-internal relayout proven. Exit: this report.

**Stage 1 — Contiguity foundations.** Work: coverage-partial steering (the 1,939 class), the 47 keystones, the 7 almost-banks, unit heads before members, honest census shrink + confidence audit. Entry: §1 tables (`ow-keystones.json`, `ow-almost-banks.csv`). Exit gate: at least one 32 KiB bank ≥99% C by bytes AND largest pure-C run ≥32 KiB. Feeds from: conversion line; MU follow-on (symbolic-pointer / coverage-partial population).

**Stage 2 — Enumeration closure for one target bank.** Work: static TBB/TBH table decode unioned with dynamic harvest; scenario-test drives under the harvester; RAM load-image census (the 0x1420xxxx target space gets records or a named exclusion). Entry: Stage 1 exit bank chosen; §2 tooling (`ow_static_scan.py`, `ow_harvest.ts`). Exit gate: for the chosen bank, every inbound reference enumerated with evidence class (source / decoded table / harvested target / build alias) — zero "unknown" inbound refs, or each residue item named hardware-only with its reason.

**Stage 3 — First integrated relayout.** Work: rebuild the Stage 2 bank at a shifted layout inside a full image; inbound refs from still-stock neighbours carried by build-generated alias sections at the old entries. Entry: Stage 2 exit. Exit gate: emulator boot trace identical to stock (modulo the bank's own addresses, each attributed) + the bank's full gate legs identical + 0 hand-edited bytes (build artefacts audited). This is the experiment of §3 at bank scale, with the boundary crossed deliberately.

**Stage 4 — Bank-by-bank takeover.** Work: repeat Stages 2–3 per bank in the §1 order; the linker layout becomes ours bank by bank; alias sections shrink as neighbours convert. Entry: Stage 3 exit. Exit gate: segment-majority (>50% of bytes) emitted from source at our layout, boot + acceptance legs green. Feeds from: pulled-records runner follow-ups (RAM-callee modelling, formed-state/full-image — they unblock both conversion and enumeration), OC Phase-2 dynamic-confirmation queue (2,095 static tail-pattern + 122 register-indirect records; the register-indirect class overlaps the computed-ref universe directly), OV full-image work when it lands.

**Stage 5 — Whole-image source build.** Work: residue → 0 (converted, or dissolved with proof they are not functions); data, ROFS and NVDM initial contents as source artefacts; bootloader segment stays stock and untouchable until separately gated (standing safety rule). Entry: Stage 4 exit + conversion complete. Exit gate: image emitted from source + linker script only; emulator boot + full acceptance suite vs stock green; bindiff demoted to an audit (0 unattributed bytes expected by construction, verified, not achieved by patching).

**What could still kill it (honest list):**
- Registrations never dereferenced on any emulatable path — unenumerable in principle; mitigation is static decode + alias carry, and any site that resists both keeps its region pinned to stock layout.
- RAM-resident code (0x1420xxxx) has no census; any region whose computed targets live there cannot fully move until a RAM census exists.
- Hardware-dependent target selection and hardware-only behaviour (DSP/RF paths the emulator does not model) — some references may only ever be enumerable on hardware, which is gated and out of this programme's emulator-only scope.
- The .8/.10 delta: the corpus is .10; the maintainer's pair runs .8 (133,459 differing bytes, 99.8% in one CM4 region). A source rebuild reproduces the .10 source tree; a .8 build needs its own harvest/conversion delta or the vendor path — undecided, and it decides what "the whole firmware" means at Stage 5.
- Conversion throughput: 43.8% of segment bytes are still asm. Stages 1–4 are paced by the conversion line, not by the relayout mechanics — §3 shows the mechanics already work at region scale.
- Formed-state limits: records whose gates cannot form state today (the pulled population) cannot prove equivalence at a new layout either; the runner follow-ups are on the critical path, not a side queue.

No stage rests on byte patching: every stage's artefact is source + a linker layout, with equivalence gates at the boundary.

## Token-savers (coordinator)

See the coordinator's final report for the audited counts; child legs reported: census rtk 2 / ctx 3, enum rtk 14 / ctx 0 (justified in its report), relayout rtk 7 / ctx 0.
