# RESULTS-OV-P0 — Task OV Phase 0: recon + capability verdicts

Date: 2026-12-31. Worker 1 under coordinator OV. Emulator /
harness / document work only; nothing flashed, no package
bytes modified, jv4-wt read-only.

## 1. Artefacts — all four located, sha256 recomputed this run

| artefact | path | size (B) | sha256 | match |
|---|---|---:|---|---|
| stock .10 | `~/workspace/airreps/firmware/V310.1.865.10_fota.bin` | 1,624,576 | `47e72be03d235be7607bf3ec632df9a8120a7c6a1815623709a33dbfcad44615` | n/a (reference; no charter hash) |
| v5 (.CUSTOM v5) | `~/workspace/airreps/fork-rewrite/public/firmware/custom/V310.1.865.10_custom_fota.bin` | 1,618,432 | `2bf34988bfe18fe7eb3493b12a6f743690f71e137e62f1e88da06ed856df46ee` | YES |
| v5 (second copy) | `~/workspace/airreps/ns-scratch/v5.bin` | 1,618,432 | `2bf34988bfe18fe7eb3493b12a6f743690f71e137e62f1e88da06ed856df46ee` | YES (byte-identical to the copy above) |
| v7 Artefact A | `~/workspace/airreps/jv4-wt/public/firmware/custom/V310.1.865.10_custom_fota.bin` | 1,621,504 | `ceb2786692f056dfa6b84ff805bac95475301c494d770c692ce9770e2652c471` | YES |
| v7 Artefact B (extended) | `~/workspace/airreps/jv4-wt/decomp/cwork/jv4/extended/V310.1.865.10_custom_fota_v7-extended.bin` | 1,621,504 | `7cc5594498354df92c0d055a4e81f7c6ae018384cf5f850e81998b36529f8429` | YES |

Notes: JV4's `decomp/cwork/jv4/package/` holds only logs and
audits, no `.bin` — Artefact A lives at the manifest path
above (RESULTS-JV4.md §5 table). All sizes match the JV4
records (A and B both 1,621,504 B).

## 2. Emulator inventory

### 2.1 Studio TS emulator — `emulator/` (the full-image engine)

- `emulator/cli.ts`: boot mode loads a SHA/chip-verified
  package + unpacked raw, resets the CM4 at 0x081CA000,
  runs to a cycle budget (default 50,000,000), breakpoint,
  reset or fault; `--json` emits instructions, cycles, PC,
  SP, IPSR, fault events, first-touch MMIO list.
  `--soc` mode runs `Ab1571Soc` (soc.ts): CM4 + Xtensa DSP
  (dspCore.ts) in lockstep quanta, CCNI inter-core model.
- `emulator/machine.ts` + `cm4.ts`: a real Thumb-2 CM4 core
  (the README's "Layer C execution stub / 0 % claimed"
  accuracy table is STALE — superseded by machine.ts,
  peripherals.ts and the JV4 boot legs; do not quote it).
- `emulator/peripherals.ts`: 15 firmware-proven MMIO models
  (GPT counters, engine blocks 0xA21E0000, CKSYS clock
  switch, CCNI, commit/status, interrupt and power
  handshake blocks; header list at peripherals.ts:12–563).
  Everything else is store-and-return with a first-touch
  log. **No Bluetooth / HCI / UART / audio-stream model
  exists** (grep for bluetooth|HCI|UART in peripherals.ts
  and machine.ts: 0 hits).
- What boot actually reaches today (JV4 evidence,
  `jv4/package/boot-independent.json`, RESULTS-JV4 §2):
  every image runs 24,002,595 (stock) / 24,002,696 (v7)
  instructions to the 50,000,000-cycle budget and ends at
  PC 0x4000920, IPSR 5 — i.e. spinning in the BusFault
  handler after stock's own fault at cycle 6,938,003
  (read from unmapped 0x1c20b608). This is a pinned,
  reproducible endpoint, **not** an RTOS-idle state.
- `emulator/virtualDevice.ts` (Layer B): a stateful RACE
  endpoint *model* (ByteTransport) — NVKEY, YFY 0x2100,
  FOTA commit, dual-bud stores. It executes **no artefact
  code**; it proves protocol shape only.
- Factory state: machine.ts can form a synthetic factory
  state (`syntheticFactoryState` flag, machine.ts:206–244);
  JV4's boot legs ran without it (`"syntheticFactoryState":
  false` in boot-independent.json).

### 2.2 Formed-state function engine — ft_formed + ae2run

- `decomp/cwork/tools/ft_formed.py` (note: under
  `decomp/cwork/tools/`, not `decomp/tools/`): derives each
  function's input structure from its own instruction
  stream, seeds self-consistent buffers/globals, runs
  original-vs-candidate pair jobs through the ae2run
  daemon and compares r0, r4–r11, SP and non-stack memory
  (the ae2_probe semantic set), with tail-exec handled
  post-OJ/OS. This is per-function formed state, not a
  booted image.
- ae2run production daemon: `decomp/tools/gl/ae2run_host.py`
  `ensure_binary()` (line 265) serves the Blood build,
  `BLOOD_BIN = decomp/tools/ae2run/target-blood/release/ae2run`
  (line 64); pin in `decomp/tools/ae2run-blood/build.sh:32`
  `EXPECTED_MD5=3244bc5e4d067de62ddc5fd1552c4347`
  (cand_addr + tail-exec, Task OJ, adopted Task OS).
  **Verified this run:** the binary exists in os-wt with
  md5 `3244bc5e4d067de62ddc5fd1552c4347` (also oh-wt, ok-wt).
  It is **absent in ov-wt** (build output, not committed):
  first `ensure_binary()` here pays the deterministic
  rebuild (build.sh hash-pins the result) + gv_admit
  admission (RESULTS-OS: cold ensure 588.4 s under load,
  cached serves in 0.019 s). Fail-closed: no Python
  fallback exists in the resolver.

### 2.3 Scenario-specific harnesses already in tree

- NR differential: `jv4-wt/decomp/cwork/jv4/nr/` —
  `nr_scenario_diff.py` (original NR corpus: refresh
  0x081FA540, 192 cases; handler 0x081FAB14, 212 cases)
  and `jv4_scenario_diff.py` (same corpus against built
  *segment slices* via ft_formed.run_case; RESULTS-NR-JV4:
  in-class 5/5 and 20/20 diverge, out-of-class 187/187
  and 192/192 identical).
- MagicPairing: `scripts/magicpairing/unicorn_harness.py`
  — Unicorn Cortex-M4 harness for the MP *module* binary
  (stubs stock callees with recording mocks; crypto
  vectors + provisioning + CID 0x0030 handshake + …).
  JV4 acceptance ran it 93/93 PASS on both A (builder
  audit) and B (standalone, log at
  `jv4/extended/mp-harness.log`). Host-side TS model in
  `emulator/magicpairing.ts` is a reference, not the
  harness.
- NC sim-render: `decomp/cwork/nc/` + RESULTS-NC3.md —
  function-level "sim renders": gen_band corpora for
  audio-path census classes (CONTROL / DSP-IPC / MIC-IN /
  CODEC) executed via ae2run. These are per-function
  renders against a segment, not a full-image audio path.
- RACE/FlyEQ material: `docs/firmware-analysis.md:110–117`
  catalogues the RACE command set (YFY vendor channel =
  0x2100); the only executable RACE surface in tree is
  Layer B's VirtualTbDevice + Studio's unmodified
  RaceClient/YfyDevice (emulator/anc.test.ts etc.).

## 3. Scenario feasibility verdicts

| # | scenario | verdict | basis / missing capability |
|---|---|---|---|
| a | boot to idle | **RUNNABLE AS-IS, with a naming caveat** | cli.ts boot leg already runs all four images to the pinned endpoint (50M cycles, PC 0x4000920). The endpoint is a BusFault-handler spin after stock's cycle-6,938,003 fault, not RTOS idle: no image reaches scheduler idle in this emulator. Report it as "boot to pinned boot endpoint", never "idle". |
| b | BT connection establishment + teardown cycles | **BLOCKED (full-image)** | Missing, exactly: (1) a Bluetooth controller / HCI / UART transport model in peripherals.ts (none exists, 0 grep hits); (2) any host-event injection path into a running image; (3) boot never reaches BT service anyway — it dies at the 0x1c20b608 fault wall at cycle ~6.9M. Function-level formed cases on individual BT functions are possible via ft_formed but are not connection establishment and must not be reported as such. |
| c | single-bud partner-absent role-refresh (NR scenario, image level) | **RUNNABLE WITH GLUE** | Corpus, engine and tallies exist (jv4/nr/). Glue: extract each package's CM4 segment (existing unpack tooling) and parameterise jv4_scenario_diff.py's segment/IMAGE inputs per artefact — it currently takes two segment files for one stock-vs-fixed pair. Expected results are pre-registered by JV4: stock ≡ v5 (NR fix not in v5), v7 A/B diverge in-class only (refresh 5/5, handler 20/20), identical out-of-class. |
| d | RACE surface exercise (0x2100, 0xFB05 read-backs) | **SPLIT: protocol-model RUNNABLE AS-IS / image-level BLOCKED** | VirtualTbDevice + RaceClient runs today (anc.test.ts pattern) but executes no artefact bytes — it can only prove the four images' *packages* parse/install (already JV4-proven), not their RACE behaviour. Image level is blocked by the same missing capability as (b): no transport injection into the running image, and boot stops at the fault wall before any RACE service runs. A formed-state harness for the in-image 0x2100 dispatch entry is a possible downgrade — not built, entry/state formation unproven; do not substitute it silently. |
| e | MagicPairing flows (93-step suite) | **RUNNABLE WITH GLUE** | unicorn_harness.py is complete and JV4-proven 93/93 on A and B, but JV4 fed it the *build* module. Glue: extract the MP module from each packaged CM4 segment at its link base (or bind each artefact to its build module with a byte-identity check against the segment). Stock .10 leg: no MP module exists in stock — the correct stock result is "module absent", recorded as such, not a failure. v5 carries the older module build; expect the shipped-behaviour characterisation, not the v7 build's. |
| f | audio-path render exercise | **SPLIT: function-level RUNNABLE WITH GLUE / full-image BLOCKED** | NC's sim-render corpora + ae2run can be re-pointed at each artefact's segment (glue: segment parameter, same pattern as (c)) and diff executed-instruction / memory results per audio-path record. A full-image render is blocked: the SoC steps the DSP (soc.ts/dspCore.ts) but no audio stream source/sink model exists and boot stops at the fault wall, so no artefact ever renders a frame end-to-end. |

No verdict above downgrades a scenario to a weaker proof
than its charter: (b), (d-image) and (f-image) are blocked
on named capabilities, not re-scoped.

## 4. Runner design (for the glue cases)

Smallest design reusing what exists; one new file:

- `decomp/cwork/ov/ov_run.py` (~200–300 lines): takes an
  artefact path, unpacks it once (existing fota/unpack
  tooling) to a per-artefact raw + CM4 segment under
  `decomp/cwork/ov/runs/<tag>/`, then runs the legs below
  and writes one JSON summary per leg. Diffing is a
  separate pure compare of the JSON summaries (stock as
  reference), so legs are re-runnable individually.
- Legs: (1) boot — `emulator/cli.ts --pkg --raw --json`
  via vite-node, exactly JV4's boot_ext.py pattern,
  compare {instructions, cycles, pc, sp, ipsr,
  faultEvents, dspMailboxWrites}; (2) NR — import
  jv4_scenario_diff with per-artefact segment arguments
  (the wrapper in (c)); (3) MP — unicorn_harness.py
  against the extracted module, PASS/FAIL per step;
  (4) NC audio — NC corpora driven through ft_formed /
  ae2run with the artefact segment as the image.
- No new emulator code, no new harness engines. The only
  genuinely new logic is segment/module extraction
  bookkeeping and the JSON compare.

## 5. Skipped / risks

- ae2run binary not rebuilt in ov-wt this phase (recon
  only); Phase 1's first leg pays rebuild + admission
  (~10 min under load, one-time, cached after).
- ctx_execute was attempted once and timed out (server
  cold start under load); artefact hashes — the
  verdict-deciding evidence — were therefore taken by
  direct sha256sum in full, not via the index.
