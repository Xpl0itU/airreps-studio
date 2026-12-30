# RESULTS-NX-S1 — Package-level stress on the shipped .CUSTOM v5 (Task NX, Scope A, package legs)

Test only; nothing was fixed. Worktree `~/workspace/airreps/nx-s1-wt`,
branch `nx-s1` at origin/main `ad6b6806a`. Artefacts in
`decomp/cwork/nx/s1/`.

Artefact under test: committed S865 package
`public/firmware/custom/V310.1.865.10_custom_fota.bin`, sha256
`2bf34988bfe18fe7eb3493b12a6f743690f71e137e62f1e88da06ed856df46ee`
(re-derived this run by `s1/unpack.py`; stock .10 control sha
`47e72be03d235be7607bf3ec632df9a8120a7c6a1815623709a33dbfcad44615`,
matches the fota_pack config digest; v4 control extracted from git
commit `f173018d6`, sha
`427ff193d836a2e26fbbab6d6117a0035642074b485d898d09e3ff928ed2337d`).

Boot runner (reused from NS/JV2, not reinvented): packages unpacked
with `decomp/tools/fota_pack.py` (NS's `ns_unpack.py` pattern), boots
run with the repo emulator CLI,
`npx -y tsx emulator/cli.ts --pkg <pkg> --raw <unpacked.raw> --json`
(default 50,000,000-cycle budget). Plain `node emulator/cli.ts` fails
in this worktree with ERR_MODULE_NOT_FOUND on the extensionless
`./machine` import; tsx (npx cache) is the working route.

## Leg 1 — Repeated boots (N=20 v5, N=5 stock control)

Command: `s1/run_boots.sh` (log `s1/run_boots.log`, all exits 0).

- v5: **20/20 cycles identical.** Every run: instructions
  **24,002,669**, cycles **50,000,002**, reason `budget`, pc
  `0x4000920`, sole fault event = BusFault (exc 5) read of
  `0x1c20b608` at PC `0x081e50d2` (136206978), cycle 6,938,000.
  All 20 full JSON reports are byte-identical (one distinct sha256
  across the 20 files). This matches the standing NS §2 figure
  exactly (+74 insns / +1 cycle vs stock, fault is stock's own).
- Stock control: **5/5 identical**, 24,002,595 insns / 50,000,001
  cycles, same sole fault at cycle 6,938,006 — as expected.
- Divergent cycles: **none. No finding.**

Artefacts: `s1/boot-v5-01..20.json`, `s1/boot-stock-1..5.json`.

## Leg 2 — Studio emulator smoke suite

Command: `npx vitest run emulator/ src/lib/customFirmware.test.ts`
(full output `s1/smoke-suite.log`).

First (parallel, under load) run:

```
Test Files  3 failed | 22 passed | 9 skipped (34)
Tests       246 passed | 33 skipped (279)   — 0 tests failed
```

The 3 failed files (`emulator/cm4.test.ts`,
`emulator/customFirmware.test.ts`, `emulator/xtensa.test.ts`) failed
at suite load, before any test ran, with
`ViewLoadError: Could not load a part of Studio: no answer in 20 s`
(`src/platform/fetchPart.ts:27`) — a load-time timeout, not a test
assertion. JV2's generation-pin file `src/lib/customFirmware.test.ts`
passed in the same run (7/7, 700 ms).

Solo re-runs of the 3 affected files (per the standing
upstream-merge verification rule), output `s1/smoke-rerun3.log` and
`s1/smoke-solo-s865.log`:

- `cm4.test.ts` + `xtensa.test.ts`: **pass** (batch total 111 passed,
  1 skipped).
- `customFirmware.test.ts` in the 3-file batch: S705 and S605 smoke
  flashes passed (88 s / 70 s); the **S865 flash hit the test's own
  180 s timeout at 256 s elapsed** — no assertion failed; the flash
  simply had not finished on the loaded box (1.5 shared CPUs; the
  concurrent leg-1 boot batch and sibling NX work were running).
- Solo re-run of just the S865 case, nothing else running:
  **PASS in 25.5 s** (test limit 180 s).

Verdict: the suite is green on v5 when run at solo load. The two
load-related failures are the same environmental timing class NK
recorded for the Huilian files (controls green, no merged-behaviour
assertion ever failed); they are reported here as observed, with the
solo-pass evidence, not hidden. No package-behaviour finding.

## Leg 3 — Install-over paths (emulator flasher)

Route: the repo's own flasher path, `flashTwsFota` (src/lib/fota.ts)
+ `RaceClient` against `VirtualTbDevice` — the exact route of
`emulator/customFirmware.test.ts`'s smoke flash, driven by the
purpose-built harness `s1/install-over.test.ts` (2 cases, S865).
Post-install boot verdict = leg 1's emulator boot of the identical
shipped v5 bytes (the virtual device adopts the staged image's
version at commit; it does not re-execute the image).

Command: `npx vitest run decomp/cwork/nx/s1/install-over.test.ts`
(output `s1/install-over.log`):

```
✓ stock .10 -> v5   (57,130 ms under load)
✓ v4 -> v5          (50,154 ms under load)
Tests  2 passed (2)
```

Per path: package parses (header SHA valid, AB1571-compatible,
version `V310.1.865.10.CUSTOM.v5`, project S865), flash reaches
`ready-to-commit`, commit completes (`complete` stage), device
disconnects, and **version read back from NVKEY 0xFC06 is
`V310.1.865.10.CUSTOM.v5`** on both paths — including the v4-seeded
device (`V310.1.865.10.CUSTOM.v4` → v5). Post-install boot verdict
for the installed bytes: leg 1, 20/20 clean budget boots.

No path was NOT RUNNABLE; nothing was simulated.

## Leg 4 — In-situ trace diff, C-build (Rust OFF) vs Rust-build (ON)

The OFF side is the committed v4 package (JV2/NS established v4 as
the C-only generation: its CM4 delta vs v3 is empty and NS §2's fresh
OFF build is byte-identical in trace to it); the ON side is the
shipped v5 package. Workload: the full emulator boot (50M-cycle
budget, 24.0M instructions) — the longest scripted workload in the
tree; no longer harvest/parity workload exists in the tree (the LZ
harvest is per-record, not a package workload).

- Boot traces (this run, `s1/boot-v4-1..3.json`): v4 reports are
  **byte-identical to the stock reports** (same full-JSON sha256 as
  the 5 stock runs): 24,002,595 insns / 50,000,001 cycles, fault at
  cycle 6,938,006. v5: +74 insns / +1 cycle, fault 6 cycles earlier
  at 6,938,000 — the standing explained delta (placed Rust spans
  execute differently in-span; nothing else moves).
- Segment byte diff, fresh this run (`s1/segdiff.log`, spans from
  NS's `on-report-fresh.json` change set, 149 source-rust spans,
  merged before containment as the build's own check does):
  - CM4: **653 diff ranges / 12,754 bytes, 0 bytes outside the
    merged union of the 149 placed spans** — exactly NS's figures.
  - DSP0: 0 diff bytes (sha-equal). ROFS: 0 diff bytes (sha-equal).
  - NVDM: 2 diff bytes, both inside FC06 (the `.CUSTOM.v4` →
    `.CUSTOM.v5` tag byte + its record checksum) — as recorded by NS.

No divergence beyond the placed spans and the explained +74/+1.
**No finding.**

## Findings summary

- Leg 1: none (20/20 deterministic, matches standing figure).
- Leg 2: no package-behaviour finding; two environmental load
  failures (suite-load 20 s timeout; S865 flash 180 s test timeout
  under load), both green on solo re-run (S865 flash 25.5 s solo).
- Leg 3: none (both install-over paths complete, version read back).
- Leg 4: none (diff confined to placed spans; boot delta explained).

## Limits

- Emulator/virtual-device numbers only; nothing flashed, no
  hardware claim.
- Leg 2's full-suite run was taken under box load; the solo re-runs
  are the load-clean evidence. A full-suite solo re-run was not
  repeated (the 3 affected files were re-run solo instead, per the
  standing rule).
- The unpacked raw images and the extracted v4 package are
  regenerable (`s1/unpack.py`) and are not committed; all boot JSONs,
  logs and scripts are.
