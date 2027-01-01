# RESULTS-PU-P1-W2 — Item 1(b)+(c): setBootRegion() wired into the acceptance boot leg, leg re-run, leg re-pinned

Task PU-P1-W2, 2027-01-01. Branch `pu-tooling`, worktree
`pu-wt`. Ground truth: RESULTS-PU-P1-W1 (same directory) —
the erased-configuration fault event is exactly
{cycle: 6938006, exc: 5, addr: 0x1C20B608, pc: 0x081E5A82},
and 0x081e50d2 is a transcription error in prose, in no
machine output. Blanket authorization on record (the
maintainer, 2026-12-29): "I authorize everything, there are
no execution risks at all", renewed 2027-01-01.

## Headline

- The acceptance boot leg now runs the MAPPED configuration
  (source-built boot region at flash phys [0, 0x14000)) as
  its declared configuration, in both entry points
  (`emulator/cli.ts` boot mode and, through it,
  `scripts/build_custom_firmware.py` `boot_trace()`). Every
  boot report carries the declaration verbatim (see §2).
  The erased configuration survives only as the explicit
  CLI opt-in `--erased-boot-region`, and reproduces the old
  endpoint byte-for-byte (§3).
- The registry fault event is ABSENT in all four mapped
  runs (stock .10, v7 A, v7 B, v8). Stock reaches the
  expected successor wall: the line-501 fatal assert
  (assert entry 0x08267E20; deliberate crash store fault
  {exc 6, addr 0xFFFFFFF1, pc 0x08267E62} at cycle
  37,198,443), handler cycling to the budget — the B-1
  accepted unknown past it stands, verified not assumed.
- FINDING (candidates, not stock): v7 A and v7 B stop at a
  DIFFERENT, earlier wall in the mapped configuration — a
  BusFault on an unmapped read at 0x142C0000 from RAM2 code
  at 0x14200CDC, cycle 27,825,526 — and v8 faults even
  earlier, at cycle 6,929,369, executing erased bytes at
  0x240. Neither candidate reaches stock's assert wall.
  These divergences were invisible in the erased
  configuration (all images died at the registry fault
  first). They are reported here and handed to Task PR
  (§6); nothing was adjudicated or fixed in this task —
  the registry model itself matched stock evidence
  throughout (stock run), so the charter stop condition
  (registry model wrong vs stock) did not trigger.
- Function-gate controls before vs after the wiring:
  NO DELTA (§4).

## 0. Step 0 — bootregion.bin produced and verified; mapped test un-skipped

Build: `python3 decomp/tools/bootregion_build.py` →
`decomp/build/bootregion/bootregion.bin`, 81,920 bytes
(0x14000), sha256
`f0860892721a4311d4ae5ae38405e6266498c9c17972ddebd79245afba1ed5f2`.

Provenance (source-built, per the build's own contract):
the build reads only checked-in sources —
`decomp/src/data/bootregion-registry.json` (11 records,
record_size 48, DUMMYEND terminator) for the registry
extent [0, 576), `decomp/src/boot/boot_*.S` plus the
`cbuild.json`-compiled C sources for the code extent
[12288, 50416), and declared 0xFF erased extents per
`decomp/src/boot/extents.json`. Verification performed
here, independently of the build: the built bytes are
BYTE-IDENTICAL (0 differing bytes of 81,920) to the
corrected re-capture
`~/workspace/airreps/firmware/bootregion_s865_V310.1.865.10_fixed.bin`
— the `--verify` gate's capture leg. The gate's second
leg (comparison against
`decomp/build/bootregion/reconstruction.bin`) could not
run: that file is absent in this worktree (as W1 found
for the build output itself; both are local build
artefacts, git-ignored, not tracked). Named, not hidden.

Mapped-configuration test, un-skipped (the corpus package
at `public/firmware/V310.1.865.10_fota.bin` is byte-identical
to the corpus stock package, sha256 47e72be0…):
`vitest run emulator/bootregion.test.ts` → **3 passed (3)**,
including the full boot acceptance (index builds, search(3)
found, storage probe completes, host-init reached, NVDM
directory fully built, furthest point the line-501 assert
whose handler cycles its service body). The registry fault
is absent there, confirmed BEFORE any wiring.

## 1. Control (before) — standing function-gate control sample, untouched tree

Two controls, named exactly:

(a) The chain's production-daemon control (the control
RESULTS-OS ran through the production daemon after the
daemon switch): `decomp/cwork/tools/fn_diff_test.py
0x0834615c --corpora a`, decomp-tools venv python.
Verdict, verbatim:

```
0x0834615c UNTESTABLE [a:error: RuntimeError: ae2run Blood daemon unavailable on this host (hostsig 999f08362a63de18): /home/hatch/workspace/airreps/pu-wt/decomp/tools/ae2run/target-blood/release/ae2run: admission gate failed] — no comparable case in any corpus
```

The daemon admission failure pre-dates this task (tree
untouched at that point; the daemon lane is PQ's and was
not touched). It is recorded as the before-picture, and
the after-run (§4) is judged against exactly it.

(b) The erased-configuration boot pins:
`vitest run emulator/cm4.test.ts -t "AH4"` →
**4 passed | 65 skipped (69)**.

## 2. Wiring — diff summary and the configuration statement

Two files changed (`git diff --stat`: 89 insertions,
19 deletions across both, the deletions all in the
re-pinned comparison block, §5):

`emulator/cli.ts` (boot mode only; bench and `--soc` modes
untouched):
- Header comment documents the default and the opt-in.
- After `loadImage`, before `boot()`: by default the CLI
  loads `decomp/build/bootregion/bootregion.bin` and calls
  `m.setBootRegion(...)`; if that file is missing it exits
  2 with `BOOT REGION MISSING: … — run
  decomp/tools/bootregion_build.py first (…)` — a hard
  stop, never a silent fall back to erased.
  `--erased-boot-region` skips the mapping (explicit
  opt-in).
- The report object gains `bootRegion` as its first field;
  the human-readable output prints it as its first line.

The configuration statement, exact wording (JSON field
`bootRegion`, and the human output line `boot region : …`):

- mapped: `mapped (source-built boot region at flash phys [0, 0x14000): decomp/build/bootregion/bootregion.bin)`
- erased: `erased (opt-in --erased-boot-region: flash phys [0, 0x14000) reads as erased flash)`

`scripts/build_custom_firmware.py`:
- `boot_trace()` unchanged in invocation (the CLI default
  now IS the mapped configuration); a comment at the
  function records that, and that the erased configuration
  is not used by the leg.
- `trace_summary()` now carries `bootRegion` through into
  the audit records, so a built package's audit states
  which configuration its boot proof ran.

## 3. Acceptance boot leg re-run — stock + candidates, mapped configuration

Method: the leg's own path — `boot_trace(pkg, raw)` imported
from `scripts/build_custom_firmware.py` (driver:
`decomp/cwork/pu/w2/run_boots.py`; traces:
`decomp/cwork/pu/w2/boot-<image>.json`). Default 50,000,000-cycle
budget, exactly as the leg runs it. Raws for the candidates
are `fota_pack.unpack()` of the shipped packages (mover
SHA-256s verified by the unpacker); every CM4 segment
sha256 below was recomputed here and matches the owning
report's published value.

Packages run:

| image | package | sha256 |
|---|---|---|
| stock .10 | `firmware/V310.1.865.10_fota.bin` (corpus) | 47e72be03d235be7607bf3ec632df9a8120a7c6a1815623709a33dbfcad44615 |
| v7 Artefact A | `jv4-wt/public/firmware/custom/V310.1.865.10_custom_fota.bin` | ceb2786692f056dfa6b84ff805bac95475301c494d770c692ce9770e2652c471 |
| v7 Artefact B | `jv4-wt/decomp/cwork/jv4/extended/V310.1.865.10_custom_fota_v7-extended.bin` | 7cc5594498354df92c0d055a4e81f7c6ae018384cf5f850e81998b36529f8429 |
| v8 | `oz-wt/public/firmware/custom/V310.1.865.10_custom_fota.bin` | db039284ecb08f9644f03c2e6baab2143c08410274f692bf7531ccfeb627004b |

CM4 segment sha256 (recomputed): stock cc95be57…, v7 A
815cd3b5…, v7 B 28310fdb…, v8 0c9f3406… — all match
RESULTS-JV4 §5 / RESULTS-OZ-P3B2(R). v7 B was unpacked
under JV4's extended bounds (0, 0xa8000, 0x245084,
0x265084, 0x297084); v8 under OZ's extended bounds
(0, 0xa8000, 0x2593e8, 0x2793e8, 0x2ab3e8).

Results (all four declare `bootRegion` = the mapped
statement of §2, verbatim in every trace JSON):

| | stock .10 | v7 A | v7 B | v8 |
|---|---|---|---|---|
| instructions (total) | 23,129,684 | 23,091,725 | 23,091,725 | 24,195,325 |
| cycles | 50,000,001 | 50,000,000 | 50,000,000 | 50,000,001 |
| instructions @ cycle 6,938,006 | 3,392,782 | 3,393,824 | 3,393,824 † | 3,393,384 |
| instructions PAST cycle 6,938,006 | 19,736,902 | 19,697,901 | 19,697,901 † | 20,801,941 |
| registry fault {6938006, exc 5, 0x1C20B608, 0x081E5A82} | ABSENT | ABSENT | ABSENT | ABSENT |
| fault events | 1: {cycle 37,198,443, exc 6, addr 0xFFFFFFF1, pc 0x08267E62, "Unaligned 32-bit write at 0xfffffff1 (UNALIGN_TRP set)"} | 1: {cycle 27,825,526, exc 5, addr 0x142C0000, pc 0x14200CDC, "Read from unmapped address 0x142c0000"} | identical to v7 A in every field | 1: {cycle 6,929,369, exc 6, addr 0x240, pc 0x240, "Undefined/unimplemented instruction at 0x240: ffff ffff"} |
| stop reason / end pc / ipsr | budget / 0x4000A6A / 6 | budget / 0x08309B52 / 5 | budget / 0x08309B52 / 5 | budget / 0x40005F6 / 6 |

† v7 B's @-cycle row is inferred from its full trace being
identical to v7 A's in every reported field; the @-cycle
measurement was run on A only. Stated, not hidden.

Per-image endpoint and next blocker, verified from the runs:

- **stock .10**: the successor wall named in Phase 0 is
  confirmed — the boot crosses the registry, the storage
  probe and the NVDM scan, and stops at the line-501 fatal
  assert (assert entry 0x08267E20; the fault event is its
  deliberate crash store at 0x08267E62). The handler then
  cycles its service body in the UsageFault context until
  the budget ends. Past that wall sits the B-1 accepted
  unknown (docs/emulator-completeness-audit.md) — no new
  blocker was encountered on stock.
- **v7 A / v7 B**: do NOT reach stock's assert. At cycle
  27,825,526 RAM2-resident code at 0x14200CDC reads
  0x142C0000, which the machine leaves unmapped (BusFault,
  exc 5); the run ends in the BusFault context (ipsr 5).
  That read is the candidates' next blocker, and it is
  upstream of the assert wall. Whether 0x142C0000 is an
  emulator model gap or a placed-set trajectory defect is
  NOT adjudicated here (see §6 hand-off). v7 A was re-run
  end-to-end: identical in every field (deterministic).
- **v8**: diverges earliest. At cycle 6,929,369 — 8,637
  cycles BEFORE the old erased fault point — execution
  reaches 0x240, inside the boot region's erased extent
  [576, 12288), and faults on the erased word 0xFFFFFFFF
  (UsageFault, exc 6); the run ends in the UsageFault
  handler context (ipsr 6). The registry search fault
  never occurs because execution never returns to it.
  v8's next blocker is whatever transfer takes it to
  0x240; not adjudicated here (§6).

Erased opt-in regression check (stock, `--erased-boot-region`):
24,002,595 instructions, 50,000,001 cycles, reason budget,
pc 0x4000920, faultEvents exactly [{cycle: 6938006, exc: 5,
addr: 471905800 (0x1C20B608), pc: 136206978 (0x081E5A82),
info: "Read from unmapped address 0x1c20b608"}] — the old
endpoint reproduced verbatim under its declared opt-in.

## 4. Control (after) — identical sample, wired tree

(a) `fn_diff_test.py 0x0834615c --corpora a` →
**byte-identical to the before verdict** — the same
UNTESTABLE line, same hostsig 999f08362a63de18, same
admission-gate failure text (§1(a) quoted verbatim).
(The first after-attempt was killed by a 900 s timeout
under host load average ~28 and produced no verdict; the
re-run at a 1700 s timeout completed in ~1,270 s with the
verdict above. The timeout kill is recorded, not hidden.)

(b) `vitest run emulator/cm4.test.ts -t "AH4"` →
**4 passed | 65 skipped (69)** — identical to before.

Delta vs §1: none. The daemon admission failure in (a) is
byte-identical before and after: a pre-existing PQ-lane
state, unmoved by this change (the wiring touches only
`emulator/cli.ts` boot mode and
`scripts/build_custom_firmware.py`'s boot leg, neither of
which the function gates import).

## 5. Re-pin — the acceptance suite's boot expectations

In `scripts/build_custom_firmware.py`, `build_model()`'s
boot comparison (the only place the leg's expectations
live in code):

- Both traces must now declare the mapped configuration:
  `require(str(t.get("bootRegion", "")).startswith("mapped"))`
  for custom and stock — a trace without the declaration
  fails the leg closed.
- The comparison block's comment is rewritten as the pin's
  attribution, in place: which configuration (mapped,
  source-built registry), which fault identity (the
  line-501 assert crash {exc 6, addr 0xFFFFFFF1}), why it
  changed (one fault — the registry search's read of the
  corpus-missing phys-0 table — is gone because the
  registry is now mapped; citation to RESULTS-PU-P1-W1's
  reconciliation, fault PC 0x081E5A82), and the note that
  the erased endpoint remains reproducible only via the
  `--erased-boot-region` opt-in, where the old expectations
  still hold verbatim (§3 regression check).
- The identical-in-full path (no Rust ports) is unchanged.
- The identical-or-explained profile (Rust ports) is
  re-based on the mapped endpoint: same "budget" stop,
  same single stock fault event in (exc, addr, info, pc),
  same end exception context (ipsr — the assert handler's;
  the end PC is the handler's phase at the budget cut and
  is explicitly not an endpoint identity), and the
  instruction/cycle delta recorded in
  `audit["bootTraceDelta"]` with its attribution note —
  NOT pinned to +74/+1, which was measured on the erased
  trajectory (RESULTS-MSF §7, RESULTS-MSG §5, RESULTS-JV2)
  and does not transfer. Consequence, stated plainly:
  on the evidence of §3, v7-class and v8-class candidates
  do NOT meet this profile in the mapped configuration
  (different fault events from stock's) — the re-pinned
  leg will fail them until the §6 questions are answered.
  That is the leg doing its job, not a pin defect.

Other places hard-coding the old endpoint (searched for
24002595 / 24_002_595 / 0x4000920 / 6938006 across
scripts/, emulator/, docs/, src/, decomp/*.md,
decomp/tools/):

- `src/lib/custom-manifest.json:337,340,343` — the
  committed manifest carries a past build's audit
  (`bootTrace`/`bootTraceStock` with pc 0x4000920,
  instructions 24002595). FLAGGED, not edited: it is a
  generated record of the build that produced it (the
  build script rewrites it on the next build, whose audit
  will now carry the mapped traces and the `bootRegion`
  declaration); hand-editing a historical audit record
  would falsify it.
- Historical RESULTS-*.md reports throughout decomp/cwork/
  quote the erased endpoint as their runs' results. Those
  are records of erased-configuration runs and remain
  true of that configuration; not edited.
- No test file asserts the old endpoint: the erased
  configuration's live pins are in `emulator/cm4.test.ts`
  (AH4, §1/§4 — untouched, still passing), and the mapped
  pins in `emulator/bootregion.test.ts` (§0 — untouched,
  passing).

## 6. Hand-off to Task PR (report text only; no PR files touched)

1. The acceptance boot leg is now mapped. Any PR build
   gated on `build_custom_firmware.py`'s boot proof will
   be judged against stock's MAPPED endpoint (line-501
   assert crash, §5), not the erased registry fault.
2. Open question 1 (v7 A/B): the mapped boot of the
   shipped v7 packages faults at cycle 27,825,526 —
   RAM2 code at 0x14200CDC reading unmapped 0x142C0000 —
   where stock proceeds to its assert at cycle
   37,198,443. Adjudicate: emulator RAM2 window model gap
   vs placed-set trajectory defect. Traces:
   `decomp/cwork/pu/w2/boot-v7a.json` (branch pu-tooling).
3. Open question 2 (v8): the mapped boot of the shipped
   v8 package transfers to 0x240 (boot-region erased
   extent) and faults at cycle 6,929,369, before the
   registry search would fault in the erased
   configuration. Trace: `decomp/cwork/pu/w2/boot-v8.json`.
4. Until 1–2 are answered, v7/v8 do not pass the
   re-pinned leg (§5). Stock does, and the non-Rust-ports
   identical-in-full path is unaffected in structure.

## Artefacts

- Wiring + re-pin: `emulator/cli.ts`,
  `scripts/build_custom_firmware.py` (committed on
  pu-tooling with this report).
- Run artefacts: `decomp/cwork/pu/w2/` — `run_boots.py`
  (the boot_trace driver), `boot-stock.json`,
  `boot-v7a.json`, `boot-v7b.json`, `boot-v8.json`,
  `at6938006-stock.json`, `at6938006-v7a.json`,
  `at6938006-v8.json` (the @-cycle measurements; candidate
  raws were regenerated locally by fota_pack.unpack and
  are not committed — reproducible from the packages
  cited in §3).
- `decomp/build/bootregion/bootregion.bin` — build output
  (git-ignored), sha256 in §0.

Skipped: no full `build_custom_firmware.py` build run
(the leg's boot path was exercised directly through its
own `boot_trace()` on all four shipped packages; a full
build also runs the segment build and harness battery,
which are other tasks' gates — and the harness battery's
daemon is in the §1(a) admission-failed state on this
host). No downstream prose corrections of the 0x081e50d2
transcription (W1 follow-up, out of scope here).

Token-savers: rtk 8 calls, ctx 0 calls
