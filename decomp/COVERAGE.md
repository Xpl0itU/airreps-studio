# Coverage ledger — matching decompilation programme

The standing progress ledger for both firmware images of the
AB1571AM bud. Updated per phase; per-function state lives in the
machine-readable files (`ledger.json`, `census-s865.json`,
`../dsp-emu/census-dsp0.json`) — this document is the human summary
and the counting method. The maintainer's rule governs every tier:
a function counts as *matching* only when the harness proves it;
anything less is labelled with the weaker tier it actually reached.

Phase 1 completed 2026-12-12. Restructure (Task Q) completed
2026-12-13: the flat per-function layout became a module source
tree (see `MODULES.md`); Task U promoted the high-interest set and
Task Y (2026-12-13) reconciled this document with `ledger.json`
after the held/adjacent/largest tranches and the first M3
whole-segment builds (`segment-build.md`). Task Q counts were
unchanged by the restructure itself —
the pipeline re-verified the restructured tree at byte PASS
441 / FAIL 0 with **zero ledger verdict changes** (byte/semantic/
tier compared row-by-row against the pre-restructure snapshot).

## CM4 bud app (S865 stock, segment 1,691,648 B)

### How the total is counted

CFG traversal from proven roots (reset/vector entries translated
back to flash via the scatter table), `bl/blx` targets as entries,
literal pools marked as data, then two discovery phases for
pointer-only functions (pointer-target scan; residual prologue
scan). A first pure-linear-scan attempt (10,404) was discarded — it
desynchronises in data regions. Raw census: **11,650 entries**
(1,369 confirmed / 9,108 probable / 1,173 heuristic); traversed code
covers 71.5 % of the segment.

Calibration against Ghidra 11.4.2 headless (sample slice
0x0820A000–0x0821A000, full auto-analysis): Ghidra found 262
functions vs 438 census entries in-slice; 244 exact entry matches,
17 Ghidra functions the census missed.

- **Hard floor (proven functions): 1,369**
- **Calibrated point estimate: ≈ 7,000** (plausible range 5,500–9,000)
- Raw census 11,650 is an **upper bound**, inflated mainly by the
  probable tier (pointer-referenced addresses that are data, not
  distinct entries — e.g. NEON/`vmov` decodes near 0x08322300 are
  data, not Cortex-M4F code). Extents are lower bounds for
  jump-table (`tbb/tbh`) functions.

### Tiers

| Tier | Before phase 1 | After phase 1 | After Task Y (2026-12-13) |
|---|---|---|---|
| Identified / bounded (in census) | ~4–6 k estimate only | 11,196 in ledger | **10,638** (of 11,650 census entries) |
| Decompiled to readable C | 0 | 12 functions (24 Ghidra exports in `src/reference/decompiled/`) | **12** |
| Recompiled **byte-identical** (harness-proven) | 1 | 441 | **999** |
| Semantically verified only | 1 | 1 (`nvdm_cksum_section`, 320/320 real records) | **1** |

Tranche method: generator turns capstone disassembly into GNU-as
source (IT-block reconstruction, `.w`/cc normalisation); 500
smallest leaf candidates (≤64 B, no literal pool) attempted →
440 promoted byte-identical (+ the pre-existing `scatter_copy`),
10 byte/build failures, 50 skipped. The pipeline then independently
re-verified all 441: **byte PASS 441 / FAIL 0**. Skip/fail classes:
branches leaving the extent (shared/tail code — the biggest class),
pc-relative literal-pool loads, NEON/data regions, `svc/bkpt`, and
single-byte GNU-as encoding choices vs ARM Compiler.

### Pipeline

`tools/pipeline.py` — census-driven batch loop: select
(`--limit/--only-leaf/--min-size/--max-size/--confidence`) → extract
original bytes → compile candidate from `src/` (harness flags) →
byte-compare → optional Unicorn semantic equivalence (`--semantic`;
faults/no-return are INCONCLUSIVE, never passes) → idempotent
update of `ledger.json` + re-rendered `ledger-summary.md`.
Candidates are resolved through the module manifest
`src/modules.json` (addr → module file + section symbol, written by
`tools/restructure.py`); each asm function keeps its own
`.text.func_<addr>` section inside its per-module file, so the
byte-compare is the same check as in the flat layout.
`tools/ghidra_decompile.py` folds Ghidra decompile exports into the
ledger. Smoke-tested: corrupted candidates are correctly not passed.

### Restructure (Task Q, 2026-12-13)

- **Module tree**: `src/{startup,nvdm,bt/dm2l,bt/lc,unassigned}/` +
  recovered shared headers in `src/include/` (NVDM/NVKEY/RACE/CCNI/
  MagicPairing layouts + asm equates, each evidence-cited);
  `src/reference/decompiled/` split by the same modules. Attribution grades:
  known 3, evidence 3, locality 158, unassigned 290 of 454 mapped
  functions — method and full map in `MODULES.md`. Caller evidence
  was measured and rejected as a primary signal (see MODULES.md §1).
- **Readable-C body cleanup**: of the 24 Ghidra views, 11 bodies
  were candidates for source-shaped restructuring (self-contained,
  no callees/globals). 9 were rewritten and **proven** by the
  Unicorn semantic check against the original bytes
  (`tools/verify_c_cleanup.py`, all PASS on re-run); 2 attempts
  were reverted on the gate (0x0826B9D4 INCONCLUSIVE — the original
  faults on all synthetic inputs; 0x082A35E4 FAIL — the original
  leaves r0 = arg1+3, unrecorded by its void Ghidra signature) and
  keep their Ghidra shape with the reason recorded in-file. The
  remaining 13 keep their Ghidra shape with a per-file structure
  note (unproven callees/absolute globals, Ghidra-unrecovered
  control flow, or bad-data extents).

### Tranches after phase 1 (Tasks U and Y)

Task U (2026-12-13) promoted 84 of the 101 high-interest functions
by the VMA-linked route (`tools/gen_asm_vma.py`: assemble, link at
the real flash VMA with external targets bound by address,
byte-compare over the full span including literal pool), taking the
ledger 441 → 525. 9 were held because their structural extents
absorbed a neighbouring function; 7 were census false positives.

Task Y (2026-12-13, `tools/tranche_vma.py`) took the ledger
**525 → 999** byte-identical (+474 functions, pipeline verdict
byte PASS 999 / FAIL 1, the FAIL being the semantic-only NVDM
checksum):

- **Held tranche: 9/9 promoted** with extents trimmed at the
  absorbed neighbour's entry — in every case the function's own
  literal pool ends exactly at the neighbour, so the trimmed span
  (1,252 B total) is the whole function. Two Task U names did not
  survive trimming: the `bt_avrcp_partner_set_rho_data` name string
  belongs to the following function (0x082927A0), and the
  `[aws_mce_lib_vern]` strings belong to two constant getters after
  0x08296754, whose trimmed body is a callback-table walk. Both
  carry pattern names now; the correction is recorded in-file.
- **Adjacent tranche: +265 functions, 40,376 B** — remaining
  connection/RHO/AWS/profile-adjacent census callees and callers of
  the high-interest set, most-adjacent first, until the adjacent
  set was exhausted.
- **Largest-coverage tranche: +200 functions, 224,526 B** —
  remaining entries by census size descending (largest single
  extent 6,320 B, corroborated by its Ghidra body).

Guards added in Task Y, applied to every candidate: the structural
walk is capped at the next known function start (next census or
Ghidra entry), so no extent can absorb a neighbour again; no
Ghidra entry inside the extent; no overlap with a promoted span;
the entry must be corroborated (Ghidra function or census-confirmed);
staging byte-compare exact. RESISTs were recorded, never forced
(uncorroborated probable-tier entries are the largest class; full
class counts in `segment-build.md`). Naming follows `STYLE.md`:
evidence names only where the function's own pool references the
name string (41 evidence / 502 pattern / 458 unresolved / 2 known
in `names.json`); bulk-tranche summaries state mechanically-derived
facts only.

Promoted source now covers **306,700 B = 18.130 %** of the S865 CM4
segment (union of placed spans; 11 contained alternate leaf entries
counted once). The M3 whole-segment build on this coverage —
generated link map + residue assembly, byte-identical no-op
round-trips for S865/S705 × stock/ULTRA — is documented in
`segment-build.md`.

### High-interest tags

101 functions tagged for the double-connection bug (reproduces on
iOS **and** Android → common BT Classic / RHO machinery, not AACP):
BT connection manager 36, role-switch/RHO 28, AWS-MCE bud link 28,
profile sequencing 19. See `high-interest.md` /
`tags-high-interest.json`. **Resolved (Tasks U+Y): 94 promoted
byte-identical, 7 census false positives; none held.**

## DSP0 firmware (Xtensa HiFi, main image + 11 ELF DSOs)

### How the total is counted

Main image code region (file 0x120–0x5A80C): `ENTRY a1` byte scan
(Xtensa function-entry instruction is a strong start signal) →
Ghidra 11.4.2 (`Xtensa:LE:32:default`) validation. String xrefs
required solving the image's L32R address views (proven deltas
+0x08014000 / +0x08010000 / +0x841F0000 across 12,492 literals).

| Population | Identified/bounded | Decompiled to C | Byte-identical | Semantically verified |
|---|---|---|---|---|
| Main image | **1,670** (of 2,085 ENTRY candidates; 1,448 also contain RET/RETW; Ghidra sees 2,235 incl. 565 auto-analysis-only) | **10** (the ANC set) | 0 | 0 |
| 11 DSOs | **531** total (109/54/25/17/29/59/89/97/17/19/16 per DSO) | 0 | 0 | 0 |

DSO symbol tables are empty in all 11 (no `.symtab`/`.dynsym`), so
DSO identities rest on log strings only. Byte-identical is 0 by
construction this phase: XCC is proprietary/absent (see
`TOOLCHAIN.md`). Semantically-verified is 0 because there is **no
execution route**: Unicorn 2.1.4 has no Xtensa arch and capstone
5.0.7 has no Xtensa backend (a capstone-6 feature) — Ghidra carried
all DSP disassembly/decompilation. (Task Q: the 11 ANC Ghidra
views each gained a structure note recording exactly this — no
equivalence proof route exists, so their bodies keep the Ghidra
shape; cleanup there remains rename/comment-only.)

### ANC path (decompiled set)

ANC init (file 0x51130; state struct 796 B at 0x04561E7C; `ANC_timer`
+ mic-switch timers; 6 mic/device channels), mic-enum device lookup
(0x46590), ADAP_PT OMIX switch (0x29880), `hal_audio_device_set_anc`
wrapper family (0x2B0D8), stream-init (0x53368), ramp-mutex helper,
CCNI RX pool init (0x322F4). Findings: the control path **selects,
not computes** — the OMIX switch picks 1 of 11 config tables +
a config code (0x21/0x2B/0x97/0x98/0x9A) and calls the coefficient
setter at runtime 0x0803D38C; **no static ANC coefficient table
exists** (proven negative); mode/gain changes are timer-driven and
ramped under a mutex. Full detail: `../dsp-emu/docs/anc-control-path.md`.

### Named interface deliverables

- **ANC audio interface spec** — `../dsp-emu/docs/anc-audio-interface.md`.
  Proven/emulator-usable now: full-adapt work buffer 38,556 B at
  0x04563020; all ANC state in the shared 0x045… sysram cluster;
  OMIX tables/codes as golden structural references; control-plane
  cadence is timer-based. **Not yet determinable (explicitly not
  guessed):** the per-frame filtering entry (reached via a runtime
  vtable at 0x045451F0 — closing step documented: registration trap
  under an Xtensa ISS), sample rate (set CM4/codec-side; the DSP
  image holds rates only as variables), frame/DMA block size,
  sample format, FF/FB buffer addresses, delay-line lengths, audio
  IRQ trigger, DSP core clock. No end-to-end latency figure is
  derivable yet; the spec carries the arithmetic template and the
  dynamic step per term.
- **CM4↔DSP boundary spec, DSP side** — `../dsp-emu/docs/cm4-dsp-boundary.md`
  (CCNI RX context at 0x04557E90 + 1,536 B callback pool; boot header
  table at file 0x48; no DSP-written liveness magic — liveness is
  most plausibly "CCNI gets answered"; 9-item shared-address
  checklist for cross-checking).
- **CM4↔DSP boundary spec, CM4 side** —
  `../dsp-emu/docs/cm4-dsp-boundary-cm4side.md`. Headlines: DSP
  loading and reset-release are **not in the app at all** (proven
  negative — zero references to the DSP flash address; it's ROM /
  FOTA-mover work before the app runs). CCNI is fully mapped:
  `ccni_cm4` 0xA2200000 / `ccni_dsp0` 0xA2210000, ISR on IRQ 19,
  2-word messages, doorbell = channel bitmask, callback table at
  0x0830C850 (ch 0 → audio handler 0x081DA06C with dense msgid space
  0x8000–0x8Cxx; ch 8 → DSP-alive flag callback 0x081D014C). The
  **only** proven shared RAM is the CCNI window (0x0428FC5C–
  0x0428FD5C): CM4 ANC control reaches the DSP **only as channel-0
  CCNI messages, never via a shared ANC struct**. Clock: a
  399,000,000 Hz reference constant in the CM4 clock-report code
  (DSP PLL output is the inferred reading, not proven); PLL
  programming is sysram-resident and table-driven.

## Tooling state (this VM)

Installed under `~/workspace/airreps/decomp-tools/` (outside git):
Ghidra 11.4.2 (ARM + Xtensa processors both work), full Temurin
JDK 21 (a JRE alone is rejected by Ghidra's launcher — JDK is in
`jdk-21.0.13.1+2/`), Arm GNU Toolchain 13.2.1, Python venv with
capstone 5.0.7 + unicorn 2.1.4. Decisions and gaps: `TOOLCHAIN.md`.
