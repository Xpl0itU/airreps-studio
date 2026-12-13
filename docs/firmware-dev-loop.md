# Firmware development loop — plan

Status: **plan, not implementation** (2026-12-13). This document plans
how the maintainer will bug-fix, optimize, build, repackage, test and
iterate on the TigerBuilder (AB1571AM) firmware once the
decompilation programme (`decomp/COVERAGE.md`) and the integrated
emulator (`emulator/`) are complete; how every existing patch is
ported into that source-level world; and how the DSP gets accurate
emulation **without any paid software** (§3 is the research core).

Grounding: `decomp/COVERAGE.md`, `decomp/TOOLCHAIN.md`,
`emulator/docs/timing-model.md`, `emulator/docs/fault-model.md`,
`emulator/docs/audio-bridge.md`, `docs/icloud-connect-analysis.md`,
`docs/case-analysis.md`, `~/workspace/airreps/icloud-anydevice-pairing.md`,
`scripts/magicpairing/build_magicpairing.py`,
`scripts/build_ultra_launch.py` / `build_pro2_705_ultra.py`, and the
Pages workflow (`.github/workflows/pages.yml`).

Effort classes used throughout: **S** = days, single component, known
technique · **M** = 1–3 weeks or one hard sub-problem · **L** = a
month-scale programme piece · **XL** = open-ended / research-grade.

**Safety rule (standing, non-negotiable, restated for this plan):**
everything in this loop happens in source, in the emulator, and in
CI. Nothing is flashed to real buds at any stage of the loop. A build
leaves the loop only as a file; flashing it remains a separate,
maintainer-approved, per-step act with the full audit chain
(byte-diff vs stock, recomputed header/segment SHA-256, model/chip
match, dual-bud integrity, verified stock rollback package in hand).
DSP/ANC gains stay within the documented safe caps at every stage —
the emulator's numbers never override the caps.

**Amendment (2026-12-13, maintainer directive): the baseline is
ULTRA, not stock.** All changes are made on top of the ULTRA builds.

**Clarification (2026-12-13, maintainer, same night): "work upon
ULTRA" means ULTRA's changes are ported into our own native
system.** The destination is the recompiled source tree carrying
ULTRA behaviour as ordinary native code — not a binary patch layer
on top of stock/ULTRA packages. The `build_ultra.py` port layer is
the verified specification and the transitional build path, never
the end state. First landing under this clarification (Task R):
the three §2.5 code patches now exist as native source forms with
whole-span byte proof, and the data ports have native homes —
`decomp/ultra-native/` (see §2.5's updated status and §4, M5).
The complete ULTRA-vs-stock delta is catalogued in
`docs/ultra-delta-catalogue.md` (zero unexplained ranges, both
models) and is implemented as a toggleable port layer in
`scripts/ultra/build_ultra.py`, verified to reproduce the shipped
v1.4.x ULTRA packages **byte-for-byte** and the v1.5.0 packages with
all differences confined to the MagicPairing envelope. Consequences
for this plan: the M3 no-op round-trip target (§1.2 Gate B, §4) is
now *ULTRA-equivalence* — stock-equivalence remains the intermediate
check underneath it (port layer off ⇒ stock segments; port layer on
⇒ shipped ULTRA segments) — and §2.5's ports are **done at the
patch/port layer**; what remains of them is only their native-source
form inside the M3 whole-segment build.

---

## 1. The dev loop, stage by stage

The loop's shape in one line:

```
edit → build → repackage → emulator test battery → diff-confinement audit → (CI rebuild) → file out
```

Every stage below names its inputs, its tool, and its **gate** — the
check that must pass before the next stage is allowed to start. The
gates are the point: the loop exists so that a firmware change is
*proven* before it is ever a candidate for hardware.

### 1.1 Edit — work on decomp-derived source

Two source forms exist, per chip, per `TOOLCHAIN.md`:

- **CM4 app — asm-exact is the production form today.** The pipeline
  (`decomp/tools/pipeline.py`) holds 441 functions byte-identical and
  harness-proven; later tranches grow this. Editing means editing the
  per-function assembly (or the C comprehension shadow that sits next
  to it) and re-proving the function through the pipeline. C becomes
  a production form **only if** the Arm Compiler 6 evaluation
  experiment (§4, milestone M2) finds a point release whose codegen
  byte-matches the C candidates; until then C is for comprehension
  and for *new* code (see the MagicPairing precedent, §2.1).
- **DSP0 — C for comprehension, asm-exact for anything modified.**
  Full C byte-matching is not realistic (XCC is Cadence-licensed
  against a specific core config). A DSP edit is: understand in the
  Ghidra C, change at the asm level, re-assemble, byte-diff the
  extent (see §3.6 for the assembler gap this depends on).

Edit-stage rules:

- **One logical change per loop iteration.** The diff-confinement
  audit (§1.5) is only meaningful if the intended change is declared
  up front: which functions/regions may change, and why.
- **The baseline is sacred — and the baseline is ULTRA** (see the
  amendment at the top). Before any deliberate modification to a
  function, that function must be at the byte-identical tier (CM4)
  or byte-diff-clean asm-exact tier (DSP) *in the ULTRA image* —
  which, for every function the ULTRA delta does not touch, is the
  stock bytes, and for the delta's sites is the catalogued ULTRA
  bytes (`docs/ultra-delta-catalogue.md`). This is the maintainer's
  standing rule — matching first, modification second — enforced by
  the ledger, not by convention.
- New code (features that don't exist in stock) follows the
  MagicPairing pattern: freestanding C, compiled with the identified
  GCC, linked into a proven-free region, hooked minimally — and, once
  the recompiled-source build exists (§1.2), folded into the source
  tree as a native module instead of a carve-in (§2.1).

**Gate E:** the change's target functions are at the required tier in
`decomp/ledger.json` / the DSP census, and the intended-change
declaration (functions + rationale) is written down with the change.

### 1.2 Build — assemble a complete firmware from source

A "firmware build" is not one compiler invocation; it assembles four
artefacts with four provenances:

| Artefact | Source form | Toolchain / process | State today |
|---|---|---|---|
| CM4 app segment | asm-exact function corpus + C for new modules | GNU as / Arm GCC 13.2.1 for assembly; GCC 15.2.1 for new C modules (the MagicPairing fingerprint); AC6 only if the §4 experiment pays off | Function corpus exists (441); **whole-segment link does not exist yet** — this is the build programme's core deliverable (§4, M3) |
| DSP0 image | Ghidra C (comprehension) + asm-exact extents | Re-assembly path is the open gap (§3.6); until it closes, the DSP segment is carried through **byte-identical** from stock in every build | Carried-through is the default and is safe: v1.5.0's DSP0 was bit-identical even across upstream's own feature release |
| NVDM defaults segment | Structured data (record-level edits with recomputed checksums) | The decomp track's NVDM record model (320/320 real records verified); Studio's NVKEY tooling for the runtime side | Record format proven; a defaults-builder is **S** once the segment assembler exists |
| ROFS segment | Data: chime/prompt files | The ULTRA builders already do exactly this (`patch_rofs`: level-matched 48 kHz transcodes with Airoha-safe framing) | Proven in the existing builders; folds into the segment assembler as a data step |

The whole-segment build (CM4) needs three things the function-level
pipeline deliberately did not: a **link map** (function placement at
stock addresses — placement *is* part of byte-identity for
pc-relative code), the **non-function residue** (literal pools, jump
tables, rodata, the scatter-loaded data images — all already located
by the census/app-map work), and a **linker script generated from the
census** rather than written by hand. The MagicPairing build is the
working miniature of this pattern: explicit section order recovered
from the shipped binary, symbols driving the patch sites
(`build_magicpairing.py`).

**Gate B:** the build of the *unmodified* source reproduces the
baseline segments byte-for-byte, in two stages: (a) with the ULTRA
port layer at its no-op setting, the stock segments; (b) with the
port layer on, the **shipped ULTRA segments** (CM4: byte-for-byte,
or with an enumerated, shrinking list of characterised exceptions —
today exactly one, the MagicPairing module near-match envelope).
Stage (b) is the loop's founding milestone (§4, M3) and is already
proven for the patch-layer form of the build
(`scripts/ultra/build_ultra.py`, catalogue §10); M3 is its
recompiled-source form. Until a no-op change round-trips
byte-identical, no deliberate change is trustworthy. DSP:
byte-identical by construction (carried through — ULTRA never
modifies DSP0) until §3's route gives it an execution-checked edit
path.

### 1.3 Repackage — FOTA packaging

Fully solved today; the plan keeps it that way:

- The packer is the builders' proven `unpack()`/`pack()` pair
  (AES-CBC + LZMA, header SHA-256 over `file[0x100:]`, per-region
  SHA-256s in TLV 0x0014, mover table) — `scripts/unpack_tb.py` and
  `build_magicpairing.py repack` both implement it and are
  cross-verified against the corpus (all 9 AB157x packages decrypt
  with every segment SHA matching).
- **Keys via environment only** (`FOTA_KEY_HEX` / `FOTA_IV_HEX`),
  locally from the gitignored `fota-keys.env`, in CI from repo
  Actions secrets. Never in git, never printed, never in a build
  artefact other than the finished package. This is already the
  contract in every builder and in the Pages workflow.
- Version discipline: the version tag (TLV 0x0013 + NVDM 0xFC06,
  ≤28 bytes) is set by the build, names the fork's build honestly,
  and is **never** a stock tag on a modified build (upstream's CI
  rebuild keeps `…ULTRA.v1.5.0` with the difference declared in the
  run summary; a loop-produced build with behaviour changes gets its
  own tag suffix — decided once, in the build script, not per build).

**Gate R:** repack verification — header SHA valid, every segment SHA
matches the digest table, package decrypts back to exactly the built
segments (round-trip through `unpack_tb.py`), target chip/board TLVs
match the intended model. All four are already implemented checks in
the existing builders; the loop promotes them to a single mandatory
`verify` step no build skips.

### 1.4 Test — the integrated-emulator battery

The emulator (`emulator/soc.ts`, one image in → CM4 + DSP endpoint on
one clock tree, lockstep quanta) is the loop's test bench. A build
candidate runs the battery in a fixed order; a failure stops the
loop, not just the test:

1. **Boot gate.** The candidate image boots from the real entry to
   `main` and into the runtime, with zero unexpected faults
   (fault-model.md semantics: faults the hardware would take are
   failures, and the stock image's known wall — the `0x00800000`
   read at ~60.5M cycles escalating to lockup — is a *golden*
   behaviour: the candidate must reach the same wall the same way
   unless the change intends to move it, in which case the new trace
   becomes the reviewed golden).
2. **Golden-trace comparison.** The stock image's recorded traces
   (boot instruction/cycle profile, MMIO access log, CCNI event log)
   are the reference. The candidate's traces are diffed; every
   divergence must map to the declared intended change (§1.1). This
   is the system-level form of diff confinement.
3. **Function benchmarks, before/after.** `emulator/bench/` runs the
   named-function suite (today: CRC-8 859 cycles, NVDM checksum 865,
   scatter_copy 584, AES-SIV 10,858 @ the modelled clocks — all
   output-verified). Any function the change touches gets a
   before/after cycle + output row; an optimization that changes
   output bytes is a bug, not an optimization. Cycle deltas are exact
   under the timing model; absolute microseconds are reported at a
   stated clock (CM4 208 MHz default) because DVFS operating points
   are still UNKNOWN (timing-model §1).
4. **ANC audio tests.** The audio bridge (audio-bridge.md) feeds WAV
   → FF/FB channels and measures per-band attenuation, transient
   leakage, and **deadline behaviour** (on-time frames, overruns in
   modelled cycles; an overrun's anti-noise is dropped, never
   silently late — fault-model.md). Today this runs at ANC-lab model
   fidelity (140/140 assertions); at firmware fidelity it waits on
   DSP execution (§3) — the bridge, metrics and accounting do not
   change when it lands. Gain-related changes additionally check the
   documented safe caps mechanically: a build whose ANC/PEQ gains
   exceed caps fails the battery regardless of its other results.
5. **Protocol batteries.** The harnesses that already exist, run as
   regression suites: the MagicPairing Unicorn harness
   (`scripts/magicpairing/unicorn_harness.py` — KDF/SIV/RPA vectors,
   full Msg1→Msg3 handshake, DeleteKeys semantics, hook-word
   assertions), the TS reference models (`emulator/magicpairing.ts`
   RFC 4493/5297 vectors; `emulator/aacpCaseSounds.ts` packet-level
   spec), the RACE/FOTA parser goldens (byte-matched against Studio's
   parser on every bundled package), and Studio's own test suite
   (which also covers the virtual device the web emulator toggle
   drives).
6. **Fail-faithful regression.** The fault battery (cm4.test.ts:
   divide-by-zero in both CCR configurations, unmapped access,
   undefined instruction in both modes, corrupted-image rejection) —
   plus the meta-rule from fault-model.md: any candidate run that
   *succeeds* where the stock image faults is an automatic failure,
   whether the fault is in the firmware or in the emulator.

**Gate T:** battery green, with every golden-trace divergence and
every benchmark delta explained by the declared change.

### 1.5 Iterate — regression discipline and diff confinement

The loop's working rules, generalised from the Task H precedent
(where the F3/F5 fixed build was accepted only after a pairwise
instruction audit confined its diff to the two intended functions):

- **Diff confinement is the acceptance test.** For every candidate:
  byte-diff vs the ULTRA-baseline build, classified into
  (a) the declared change regions, (b) mechanical consequences
  (recomputed hashes, version tag, literal-pool address shifts inside
  changed functions), (c) **anything else — which fails the build**.
  Class (c) is never waived by inspection; it is investigated or the
  change is redone.
- **A regression is a behavioural delta without a declaration.** If
  the battery or the trace diff shows one, the iteration stops: the
  change is bisected at function level (the pipeline + bench make
  this cheap) before any new change is layered on. No "fix it in the
  next change" — stacked unreviewed deltas are how the confinement
  audit loses meaning.
- **What may change vs what must not:** outside the declared regions,
  bytes are frozen. In particular the stock AACP capability surface,
  the DSP segment (until §3 lands), and other models' images are
  never collateral. Cross-model work (865 vs 705) is two loop runs
  with two audits, not one build with fingers crossed — the
  MagicPairing build's per-model target tables are the template.
- **Ledger hygiene:** every function whose tier changes (identified →
  decompiled → byte-identical → modified-and-verified) updates
  `decomp/ledger.json` in the same commit as the change. The ledger
  is the programme's memory; a change that isn't in it didn't happen.

### 1.6 The CI dimension

The Pages workflow already rebuilds the ULTRA firmware in GitHub
Actions on every push (Arm GCC 15.2.Rel1 pinned + cached, FOTA
secrets presence-gated, best-effort by design so a firmware failure
never blocks the site deploy) and drops the rebuilt packages into
the deployed Studio. The loop plugs into that as follows:

- **What CI becomes:** the loop's *reproducibility witness*. A change
  is not done when it builds locally; it is done when the CI job
  rebuilds it from a clean checkout and produces the identical
  package (hash compared against the local build's). This catches
  the entire class of "works on this VM" failures — unpinned
  toolchains, files that live only in the work copy, env leakage.
- **Emulator gates in CI — split by cost.** The cheap battery runs in
  CI on every firmware-affecting push: parser goldens, TS reference
  models, the Unicorn harness (pure Python + the `unicorn` wheel),
  and the bench suite. The expensive parts (full boot-to-wall trace
  on both models, ANC lab) run in CI on a schedule or on demand
  (workflow_dispatch), not per push — the current workflow already
  treats tests as non-blocking for the *site*; the firmware job gets
  its own, stricter gate: **a failed firmware battery blocks the
  firmware artefact, never the site** (the deploy falls back to the
  last good packages, exactly the existing fallback pattern, with the
  failure loud in the run summary).
- **What cannot run in CI:** anything needing the local corpus'
  decrypted plaintexts that aren't in the repo (they stay out of git
  — CI works from the committed packages + secrets, decrypting in
  the job, as `scripts/ci/build-ultra-magicpairing.sh` already does),
  anything needing Ghidra-scale analysis per push, and — obviously —
  anything touching hardware.
- **Artefacts:** each CI firmware run publishes the rebuilt packages
  + the battery report (benchmark table, trace-diff summary,
  confinement audit) as run artefacts, so the evidence travels with
  the build rather than living in a chat log.

---

## 2. Patch-porting inventory

Every modification this project knows about, its current form, and
what it becomes in the source-level world. "Port" means: re-expressed
as a change to decomp-derived source, built by the §1.2 build,
verified by the §1.4 battery, and diff-confined per §1.5 — not
re-applied as a binary patch.

### 2.1 MagicPairing module (iCloud Connect) — the template port

- **Current form:** standalone C (`scripts/magicpairing/*.c`),
  compiled by the reconstructed build, carved into a stock region
  (0x1F80 slot at 0x0822F300/0x0822F2E0), held in place by 6 branch
  hooks + pointer patches per model. Behaviourally verified under the
  Unicorn harness; 99.85% byte-reproduction of upstream's shipped
  module.
- **Source-level future:** when the whole-segment CM4 build exists
  (§4, M3), the module stops being a carve-in: it becomes a native
  source unit linked *by the build* at its slot, the hooks become
  ordinary call-site edits in the decompiled AACP/AWS/GAP functions
  (which the tranches will have made editable), and the two
  trampolines retire (they exist only to preserve displaced stock
  instructions — in source, there is nothing to displace). The
  displaced AT+ENVDM/AT+EVIB handlers get a real decision at that
  point: restore them (the space conflict disappears once placement
  is ours) or keep the stub deliberately.
- **Native-integration specification (Task R, 2026-12-13):**
  `decomp/ultra-native/magicpairing-native-integration.md` is the
  site-by-site checklist M3/M5 execute: all 9 patch sites (6 branch
  hooks, 1 literal-pool pointer, 2 ATCI entries) mapped to their
  ordinary source constructs, the trampoline retirements, and the
  AT-handler decision — **restore** the stock AT+ENVDM/AT+EVIB
  handlers (the stub was a space accident of the patch form, not
  an ULTRA feature; keeping them dead would need a deliberate
  maintainer decision instead). Verification gates for the landing:
  the Unicorn harness battery against the natively-built module
  plus the TS reference model, and a declared-list confinement
  audit replacing the MagicPairing envelope.
- **Effort: M** once M3 exists (the C is done, the harness is done;
  the work is linkage + hook-site conversion). **Depends on:** M3;
  the AACP-path functions reaching editable tier.

### 2.2 F3 / F5 fixes — already source, port is free

- **Current form:** fixes in the MagicPairing C itself (DeleteKeys
  rotates/clears identity material, F3; streaming S2V for >80-byte
  inputs, F5), pinned by TS spec tests, proven under the harness,
  shipped in the CI-rebuilt packages.
- **Source-level future:** nothing to port — they *are* source. They
  ride along with §2.1 automatically. Their role in the plan is as
  the loop's proof-of-concept: the F3/F5 change already went through
  edit → build → repack → harness-verify → CI, i.e. the §1 loop in
  miniature, before the loop formally existed.
- **Effort: —** (done). **Depends on:** —.

### 2.3 Any-device pairing (P1–P6) — designed, source-first

- **Current form:** analysis + patch design only
  (`icloud-anydevice-pairing.md`): P1 accumulating provisioning
  state, P2 full CID 0x0030 message surface (Ping/Ratchet/unknown-op
  status), P3 RequestKeys completeness, P4 scoped DeleteKeys
  (interlocks with F3), P5 DID/advertisement classification audit,
  P6 diagnostics build flag.
- **Source-level future:** this is the first feature that should be
  implemented *source-first, never as a binary patch*: the changes
  are all inside `magicpairing.c`'s handlers plus the P5 stock-data
  audit. Implement against the reconstructed build now; when §2.1's
  port happens, P1–P6 are already native. The design's one external
  dependency is unchanged: a maintainer-run Mac-first capture settles
  which locus dominates (P5's DID check is doable from the stock
  images today, no hardware needed — schedule it with the
  implementation, not after it).
- **Effort: M** (P1–P4, P6 are bounded C work + harness extension;
  P5's advertisement-construction hook, if the audit shows the gap,
  is the only open-ended piece). **Depends on:** the reconstructed
  build (exists); harness extensions for the new message surface;
  optionally the Mac-first capture (hardware, maintainer-run,
  stock build — diagnosis only).

### 2.4 Case D3 — AACP case-sounds (0x31/0x40 state push)

- **Current form:** patch-ready design (case-analysis §7) + a tested
  TS reference model (`emulator/aacpCaseSounds.ts`, 16 tests):
  persist `caseTone`/`caseVol`, append 0x31/0x40 to the
  post-registration control-state push, handle writes on both bearers
  (control command + the `12 3A` packet) with cross-bearer sync.
- **Source-level future:** lands in the same AACP hook family as
  MagicPairing — in the patch world it extends
  `mp_aacp_handle_ext` and the send path; in the source world it
  becomes part of the decompiled AACP handler's control-state table
  (the push becomes *data* — two more entries in the state list —
  rather than appended packets). State storage decision carries
  over: keep the AACP case-tone flag **separate** from YFY id 23
  (CASE_CHIME), or D2 is re-created by aliasing.
- **Effort: S–M** for the D3 surface fix. **Depends on:** the AACP
  send-path hook (exists in the MagicPairing infrastructure).
- **D1/D2 audible gating is a separate, harder item:** it needs the
  VP-trigger disassembly around `start_air_pair` (which prompt fires
  on the wake transition, and how pairing entry differs) before any
  gating can be hooked or edited. **Effort: M**, mostly analysis.
  **Depends on:** a targeted decomp tranche on the voice-prompt
  trigger path (CM4, ordinary priority in the tranche queue).
  B5/B6 (LED, case speaker) are **not portable at all** — no case
  firmware exists to change; the plan records them as permanently
  out of scope rather than as backlog.

### 2.5 Upstream ULTRA build-time features

From `build_ultra_launch.py` / `build_pro2_705_ultra.py` — the
existing builders are already half of the §1.2 build; their patch
functions port as follows:

**Status (2026-12-13): ported.** Every item in the table below —
plus the MagicPairing module of §2.1 — now lives in the generalised
port layer `scripts/ultra/build_ultra.py`, each behind its own
toggle, on top of the complete evidence catalogue
(`docs/ultra-delta-catalogue.md`, which also adds what this section
missed: the catalogue is the *whole* delta, including the header,
the NVDM sector-rebuild layout, and the sibling PATCH/ARCADE
variants). Verified: the v1.4.x ULTRA packages reproduce
**byte-for-byte** from stock + port layer, both models; v1.5.0
reproduces with all CM4 differences inside the MagicPairing
envelope and every other segment byte-identical. What the table
below still describes — the *native-source* form of each port
inside the recompiled segment — remains M3 work; the port layer is
the specification those source edits must reproduce.

**Native-form status (Task R, 2026-12-13): the three code patches
have landed as native source.** `decomp/ultra-native/` holds, per
model: the containing functions' stock forms — promoted to
byte-identical tier via a VMA-linked extension of the asm-exact
route (the batch pipeline's object-only path cannot express
non-leaf functions with external calls and literal pools; the four
S865 promotions take the ledger to 445 byte-identical) — and their
native ULTRA forms, written as ordinary source with the behaviour
in them (the gate as the constant-true getter; the popup fallback
as the natural cache-0/return-1 default; the swipe routing as a
labelled prompt dispatch). Byte proof: each native form assembles
to the shipped ULTRA bytes over the function's whole span, in both
ULTRA generations and against both build paths (patch-layer builds
and the from-source ultra150 packages) — 38/38 checks in
`decomp/ultra-native/tools/verify_ultra_native.py --full`. The
data ports have native homes in the same directory: the ROFS asset
set as build inputs with a manifest (`data/rofs/`), the NVDM name/
version defaults as builder data (`data/nvdm-defaults.json`). What
remains for M5 is the *landing* of these forms in the recompiled
segment once M3 exists — the forms themselves, and their proofs,
are done.

**Source-build status (Task AD, 2026-12-13): the landing is done,
and the patch layer is retired from every build path.** The
maintainer inspected the repo and widened the rule: ALL changes —
upstream's, ULTRA's, and our own — must exist as actual source
code, never as byte patches in any build path. As of this date:
`decomp/tools/build_segment.py` is the build of record and builds
the ULTRA v1.5.0 segment entirely from source inputs (promoted
forms, the native forms — now in `decomp/src/ultra/`, folded in
from the former `decomp/ultra-native/` tree — the BT-name data
definition `src/ultra/bt_name.S`, and the MagicPairing module
compiled from `decomp/src/magicpairing/` and placed, with its
hook/pointer sections, through the segment link). The DID opt-in
is a source data definition (`src/ultra/did_legacy_vendor.S` +
`targets.json`), placed only under `--did-apple-vendor`.
`build_ultra.py`, `build_magicpairing.py` and upstream's vendored
builders are demoted to oracles (`decomp/tools/verify_ultra_oracle.py`,
`decomp/tools/verify_magicpairing_oracle.py`,
`decomp/tools/oracle_upstream/`) — reference/checking roles only;
CI (`scripts/ci/verify-source-firmware.sh`) runs the source
build's gates plus the oracle checks and produces no packages.
The decomp tree was also cleaned: tracked run-output
(`decomp/results/`, Ghidra logs, per-flag dumps) is deleted and
gitignored, and the Ghidra C views are quarantined as reference
under `decomp/src/reference/decompiled/`. **M5 status: the
§2.5/§2.1 source landing is complete for S865/S705**, with three
named exceptions recorded in `decomp/segment-build.md` (hook
sites are linker-placed sections pending their containing
functions' promotion; the ATCI restore awaits placement freedom;
S605 and the Max/AB1562 packs have no source build yet —
`decomp/tools/oracle_upstream/README.md`, E-605/E-MAX). F3/F5 and
any-device P1–P6 are ordinary source in
`decomp/src/magicpairing/magicpairing.c`. Case D3 remains a model
+ spec, **not landed firmware**, and is not counted anywhere as a
build input.

| Feature | Current form | Source-level form | Class |
|---|---|---|---|
| Apple-mode gate unlock (NVKEY 0xFC04 gate function replaced by `movs r0,#1; bx lr`) | 4-byte code patch at a fixed address | A one-line source edit to the decompiled gate function — the cleanest port in the inventory | **Data→code, S** |
| Popup default-ON fallback (2 sites, when NVKEY 0xFB03 absent) | code patches | Source edit to the same fallback logic; the NVKEY semantics (0=ON, 1=OFF, 2=conditional) become readable code instead of folklore | **S** |
| Directional volume-swipe clicks (prompt remap at one site) | code patch | Source edit; the prompt-id mapping becomes a table | **S** |
| BT default name "cc ultimate" → "AirPods Pro" (rodata + NVDM records F202/F203/3901) | data patches with recomputed checksums | A build-time string in the source tree + NVDM defaults-builder (§1.2) emitting the records | **Data, S** |
| Version tag (TLV 0x0013 + NVDM 0xFC06) | builder constant | Build parameter (§1.3) | **Data, S** |
| ROFS chime set (14 level-matched 48 kHz chimes, click set, prompt languages) | `patch_rofs` transcode step | Already a data pipeline; becomes the ROFS step of the segment assembler unchanged | **Data, S** |
| AACP 0x0002 stock caps **kept untouched** | a verification function (`verify_aacp_stock_caps`) | A standing battery assertion (§1.4): the caps surface changes only by declared change, never by accident | **Invariant, —** |
| v1.4.2 chime-tail / EQ-presentation changes | data + models.ts text | Data (ROFS/EQ tables) ports with the above; Studio-side text is Studio's, not firmware | **Data, S** |

- **Effort: S each; S–M as a bundle** (the work is the segment
  assembler they plug into, §4 M3). **Depends on:** M3 for the code
  patches; the NVDM defaults-builder for the data ones. *(Patch-layer
  port: done, see the status note above — this effort line now
  covers only the native-source form.)*

### 2.6 NVKEY-level features Studio already performs

- **Current form:** runtime writes from Studio over RACE — popup /
  serial / name identity work (NVKEY 0xFB01 serial, 0xFB03 popup
  mode, name records), the NVKEY lab, and the 0xFC20 MagicPairing
  record (created by the firmware at first boot; a display-only
  Studio decoder for it is an open item in the iCloud analysis §9).
- **Source-level future:** these are **not firmware patches and do
  not port** — they are the device's designed configuration surface.
  What the loop changes is their *defaults*: anything Studio must
  fix up after flashing is a candidate to become an NVDM default in
  the build (§1.2) so a loop-produced image is correct before any
  host touches it. The 0xFC20 record stays firmware-owned; Studio
  gains at most the read-only decoder.
- **Effort: S** (defaults decisions + the read-only decoder).
  **Depends on:** the NVDM defaults-builder.

### 2.7 Queued bug fixes

- **Double-connection (connect → ~1 s drop → reconnect, iOS *and*
  Android).** Status: suspect-ranked (RHO/MCSync role handover #1;
  the cross-platform repro rules the AACP layer out as primary
  cause), 101 CM4 functions tagged high-interest in the ledger
  (`decomp/high-interest.md`), `LM_RoleSwitch.c` proven present.
  **In the loop:** this is the programme's flagship *original* fix —
  it cannot be ported, only developed: high-interest tranches first
  (the tagged functions to editable tier), hypothesis formed against
  the decompiled connection-manager/RHO code, fix edited in source,
  and the emulator battery extended with a connection-sequence
  scenario (the emulator's RACE/virtual-device layer plus the SoC
  boot gives a partial bench; a full BT-link repro in emulation is
  **not** claimed — the honest verification ceiling is code-level
  proof + trace comparison, with on-hardware confirmation remaining
  a maintainer-gated step outside the loop).
  **Effort: L** (analysis-dominated). **Depends on:** the
  high-interest tranches; M3 for the fix to ship as source.
- **Stability items from the findings backlog:** F2 (ratchet desync
  window — needs a genuine-bud behaviour reference before a fix can
  be specified; park as *spec-blocked*), F4 (single MagicPairing
  session slot — bounded C fix, **S–M**, rides with §2.3), F7
  (pre-init fallback to the shared stock EncKey — fixable in source
  once the init ordering is editable; **M**, security-relevant, keep
  high on the list), F9 (does factory reset wipe NVKEY 0xFC20 —
  answerable in the emulator's NVDM model, **S**, no hardware), F10
  (link-key cache eviction wart — **S**, rides with §2.3).
- **Huilian persona-split volume policy** (the macOS-volume gap the
  Huilian reference identified; TB has no equivalent): a *feature*,
  not a port — AACP volume-family state coherence (per the LibrePods
  rescoping of candidate C2). **Effort: M–L**, design-first, after
  the AACP handler is editable source. Recorded here so it isn't
  lost; not scheduled in §4's first milestones.

---

## 3. DSP emulation without paid software

### 3.0 The wall, restated precisely

The DSP is a Cadence Tensilica **HiFi Mini** (Xtensa) on the
AB1571AM (distributor spec + this project's firmware-map analysis;
416 MHz max, PUBLIC-DOC; operating point UNKNOWN). The only
cycle-faithful simulator, Cadence's XT-ISS / `xt-run`, is commercial
and config-licensed — excluded by the maintainer's constraint. The
question is therefore not "which free ISS is cycle-accurate" (none)
but: **which free route gives (a) functional execution of the real
DSP code, (b) the best achievable timing model for *this* firmware,
and (c) a clean plug into the integrated emulator** — in that
priority order, because a functional core is what unblocks the ANC
audio bridge's Phase 2 and every DSP-side regression test, while
timing for ANC is dominated by per-frame budgets that a documented
cycle model can serve (timing-model §7.2).

First, identify the target more tightly than "HiFi Mini", from
evidence already in hand:

- Toolchain stamp in every DSO and the main image:
  `XtensaTools-14.08 clang 10.0.1` — Cadence's Xtensa toolchain
  generation, but the stamp carries **no core-config name**, and the
  DSO ELF headers carry no `.xtensa.info` core section (checked:
  `e_flags 0x300`, sections are plain `.text/.data/.bss/.comment`).
  The config must be fingerprinted from the code, which the census
  (§3.1) does as a by-product.
- Config options already **proven used** by decoded code (pilot
  census, §3.1): windowed registers (`entry`/`retw.n` ≈ 5,400 uses),
  density (16-bit) instructions, zero-overhead loops
  (`loop`/`loopnez` ≈ 500), MUL32 + MUL32_HIGH (`muluh`/`mulsh`
  present), DIV32 (`quou/quos/rems/remu`), MAC16, S32C1I, single-
  precision FP coprocessor (`.s` ops), and the FLIX/variable-length
  decode hazards (`FLIX`, `cust0`, `cust1` pseudo-instructions in
  Ghidra's listing — the places its model and the real decoder may
  disagree).

### 3.1 Pilot instruction census (run for this plan)

The full census is §3.7's specified first step; a **pilot** was run
now to size it, over what Ghidra 11.4.2 has already disassembled
(script + raw output kept in `dsp-emu/census-pilot/`):

| Corpus | Instructions decoded | Distinct mnemonics | AE_* (HiFi) instructions |
|---|---|---|---|
| DSP0 main image (Ghidra listing) | 87,599 | 169 | **0** |
| DSO #0 (largest, auto-analysis only) | 2,908 (of ~14k expected in its `.text`) | 87 | **0** |

Findings that shape the route choice:

1. **Everything decoded so far is base Xtensa ISA + FP + a trace of
   legacy Vectra-LX** (`mul.ad.lh`, `umul.aa.ll` — 1 use each). The
   top-33 mnemonics cover 95% of the main image; top-68 cover 99%.
   The control plane of this firmware is ordinary Xtensa code that
   any correct base-ISA core executes.
2. **Zero AE instructions in 90k+ decoded instructions is not
   evidence they don't exist** — it is evidence they are not where
   Ghidra has decoded yet. Two known coverage gaps: (a) DSO
   auto-analysis under-decodes badly (2,908/~14k in DSO #0 — the
   decomp track seeded the *main* image's functions; the DSOs were
   never seeded), and (b) the ANC per-frame filtering entry is
   reached via a runtime vtable (anc-audio-interface.md) and its
   code — the likeliest AE consumer — is exactly what a listing-
   based census can miss. The full census (§3.7) therefore combines
   seeded disassembly **and** a decoder-coverage audit (which bytes
   in code regions no decoder claims), so "zero AE" becomes a
   *measured* statement per region instead of an accident of seeding.
3. The pilot validates the census tooling end-to-end (Ghidra
   headless script over the existing project; ~3 minutes for the
   main image).

### 3.2 Route A — QEMU, upstream Xtensa target

- **What exists:** `qemu-system-xtensa` ships core configs
  `dc232b, dc233c, de212, de233_fpu, dsp3400, lx106,
  sample_controller, test_mmuhifi_c3`. Xtensa in QEMU is
  config-driven: each core is a Cadence-generated *overlay*
  (xtensa-modules) imported via `import_core.sh`; the ISA a given
  `-cpu` executes is exactly that overlay's.
- **The HiFi question:** `test_mmuhifi_c3` is the only HiFi-named
  config — a *test* core regenerated from a 1999–2009-era
  Tensilica core-isa (its `core-isa.h` shows e.g. `XCHAL_HAVE_MUL32_HIGH 0`
  — which our firmware provably uses — and no FP). It is a HiFi-2-
  era test vehicle for QEMU's own regression tests, not a HiFi Mini
  model. The SOF project's QEMU fork (thesofproject/qemu) adds
  Intel-ADSP platform support around the same upstream core set; its
  HiFi coverage is the same vintage. **No stock or fork config
  implements the HiFi Mini AE set.** Writing a new overlay is not an
  option: overlays are generated by Cadence's (paid) core-design
  tools from the licensee config; the format is not hand-authorable
  at AE fidelity.
- **Fidelity:** functional only (TCG translation; no cycle model at
  all), and for our firmware: base ISA yes, AE no → the ANC filter
  path would hit unimplemented instructions. Useful as a
  *cross-check oracle for base-ISA control code* (it executes the
  same DSO control paths our own core would, independently
  implemented), and its per-core option tables are a free reference
  for what a config fingerprint looks like.
- **Effort to use: S** (build, load DSO ELFs via its ELF loader /
  semihosting, compare traces). **Integration:** poor as a resident
  core (separate process, no shared time base); good as an offline
  differential oracle in the test battery.
- **Verdict:** adopt as an *oracle*, not as the emulator's DSP core.

### 3.3 Route B — Espressif's QEMU fork

- **What exists:** Espressif's fork adds full ESP32 (LX6) and
  ESP32-S2/S3 (LX7) system emulation — the most complete free Xtensa
  *system* emulation anywhere.
- **The HiFi question:** LX6/LX7 are application-processor configs.
  They have no HiFi AE coprocessor (the ESP32-S3's vector
  instructions are Espressif's own `ee.*` SIMD, a different
  extension). Nothing here executes HiFi Mini code beyond the base
  ISA the two happen to share.
- **Fidelity/effort:** functional, no cycles; effort S to run, but
  the overlap with our target ends at the base ISA — strictly
  dominated by Route A for our purpose (A's configs are closer and
  upstream-maintained).
- **Verdict:** not adopted; noted so the option is on record as
  evaluated.

### 3.4 Route C — Renode

- **What exists:** Renode's Xtensa CPU was written (Antmicro +
  Google, for the Sound Open Firmware project) specifically against
  **Intel audio DSPs — HiFi 2/3/4-class cores** — i.e. it is the one
  free emulator whose Xtensa was built *for HiFi firmware*, and SOF
  runs on it. It has since gained ESP32 platform work, but the core's
  heritage is the audio-DSP one. Renode models are C# peripheral/CPU
  descriptions; its timing is instruction-count/quanta-based, not
  cycle-accurate.
- **The HiFi question:** best free AE coverage prior of any route —
  but "HiFi 3/4 for Intel ADSP" ≠ "HiFi Mini for Airoha": the AE
  register files and instruction subsets differ between HiFi
  generations (Mini is the reduced, 32-bit-datapath member of the
  family), and Renode's model would need a config audit against our
  census (§3.7) before trusting it on the DSOs. Its ESP32 experience
  also shows the pattern: the *core* exists, the *specific config*
  is the work.
- **Fidelity:** functional; timing = Renode's quantum/instruction
  accounting (better than nothing, not a HiFi pipeline model).
- **Effort: M–L** (learn the framework, write an AB1571 DSP platform
  description, audit/patch AE semantics against the census, bridge
  to our SoC). **Integration:** weakest of the serious routes —
  Renode is its own world (C#, its own machine descriptions); our
  `EmulatorCore` lockstep contract would be served through an
  out-of-process or interop bridge, and the shared-memory/CCNI
  fidelity would be re-implemented inside Renode's platform model
  instead of reusing `soc.ts`. That duplicates the SoC we already
  have.
- **Verdict:** the credible *fallback* if Route E's AE subset turns
  out large; not the primary route. Its SOF heritage also makes it a
  second differential oracle for AE semantics (two independent
  implementations agreeing on an AE instruction's result is strong
  evidence short of silicon).

### 3.5 Route D — Ghidra P-code emulation

- **What exists:** Ghidra's emulator framework executes the same
  Sleigh semantics its disassembler/decompiler use — and its Xtensa
  Sleigh demonstrably decodes our firmware (it produced the census
  and the ANC decompilation). Headless execution via the Java API is
  a documented pattern.
- **Fidelity:** functional, at P-code granularity — semantics are
  exactly as good as the Sleigh spec, which for the AE space is the
  open question the census answers (if Ghidra's Xtensa model lacks
  an AE instruction, it also can't execute it; the `cust0/cust1`
  entries in the pilot are the warning signs to audit). **Zero
  timing**: P-code has no cycle model; a cycle layer would be a
  per-mnemonic table charged at the Ghidra instruction boundary —
  the same table Route E needs, so the timing work is shared, not
  duplicated.
- **Effort: M** (headless harness, memory/CCNI bridging from Java,
  state extraction). **Integration:** out-of-process (JVM) like
  QEMU; state hand-off per audio frame is feasible (frames are
  coarse-grained), per-instruction lockstep with the CM4 is not
  realistic.
- **Verdict:** adopt as the **semantics reference** — the oracle
  Route E's instruction implementations are differentially tested
  against (Ghidra already decompiles these functions to C; its
  P-code execution is the closest free thing to a second
  implementation of the same semantics). Not the resident core.

### 3.6 Route E — custom used-subset interpreter (recommended core)

Extend the project's own emulator with an Xtensa core behind the
existing `EmulatorCore` interface, exactly as the CM4 core was
built — but scoped by evidence instead of by the ISA manual:

- **Scope from the census, not the datasheet.** The pilot says the
  main image's executed universe is ≤169 base-ISA/FP mnemonics. The
  full census (§3.7) fixes the real number per region and, crucially,
  measures the AE footprint where it actually lives (the DSOs and
  the vtable-reached filter path). The interpreter implements:
  (1) the full base-ISA subset the census proves is used —
  realistically ~120–180 mnemonics, the same order of work as the
  CM4 interpreter's used subset; (2) the FP coprocessor ops present;
  (3) AE instructions **as the census finds them**, each implemented
  from the HiFi ISA reference semantics and differentially tested
  against Route D (and Route C where they overlap). If the AE
  footprint is the small, hot, filter-shaped set the architecture
  suggests (loads/stores with alignment, MAC variants, rounding/
  saturation), it is a bounded problem; if the census finds the full
  AE catalogue in play, the plan falls back to Route C for the DSP
  and Route E covers the control plane only (§3.8, phase split).
- **Cycle model — documented, per-instruction, evidence-graded,**
  mirroring the CM4 model's honesty rules: base costs from the
  Xtensa ISA's documented issue behaviour for a HiFi Mini-class
  in-order core (most ALU ops 1 cycle; loads with documented
  load-use penalties; AE MACs at their documented per-op issue
  rates), memory waits from the SoC's region table (the same table
  `machine.ts` already charges the CM4), and every number graded
  FIRMWARE-PROVEN / PUBLIC-DOC / MODELLED in the timing model. This
  is **cycle-approximate by construction and says so** — but for the
  ANC deadline question (does this frame's compute fit the budget in
  timing-model §7.2, and by how much did a change move it) an
  approximate model with known error bars beats QEMU/Renode's
  no-model, and it improves as the census and any future hardware
  traces refine the table.
- **Fail-faithful, same contract as the CM4 core:** unimplemented
  instruction = a loud emulator fault naming the PC and opcode
  (never a silent NOP) — the census makes "unimplemented" a
  shrinking, enumerated set, and any DSP code path the firmware
  takes that we haven't modelled stops the run and files itself as
  census work. Illegal/config-mismatched accesses fault per the
  fault model.
- **Integration: native.** Same process, same `ClockTree`, same
  lockstep quanta, same shared memory and CCNI model the DSP
  endpoint already implements (timing-model §8) — the endpoint's
  modelled 200-cycle service latency is replaced by the real core's
  measured cycles, and the stock boot's DSP release stops being a
  stub contract and becomes the actual CCNI register sequence once
  the CM4-side init trace identifies it (already named as the next
  evidence step in timing-model §8).
- **Effort: L** for the base-ISA core + integration (the CM4 core is
  the existence proof and the code template); **+M per AE tranche**
  as the census sizes it. The assembler gap for DSP *edits*
  (TOOLCHAIN.md) is a sibling problem: candidates are Ghidra's
  Sleigh-based assembler and binutils `as` with a community Xtensa
  core overlay (the GNU toolchain ships overlays for standard
  configs; a HiFi Mini overlay may need assembling from the census
  fingerprint) — the census's config fingerprint (§3.7, output 3)
  is the input that decides which.

### 3.7 First concrete step — the full instruction census (spec)

- **Tool:** Ghidra 11.4.2 headless (installed, `decomp-tools/`),
  extending the pilot script (`CensusPilot.java` pattern) plus the
  decomp track's seeding approach; cross-checked with Capstone 6's
  new Xtensa backend (free, LLVM-derived, includes AE register
  classes and HiFi3 feature gating — an independent decoder to catch
  Ghidra-model blind spots, and vice versa).
- **Inputs:** DSP0 main image (all three models' — S865 primary,
  S705/S605 as deltas), all 11 DSO ELFs, the census function lists
  (`census-dsp0.json`, `ghidra_out/main_funcs.txt`).
- **Method:** (1) seeded disassembly of every census function in the
  main image and every DSO `.text`; (2) mnemonic + operand-class
  histogram per region (main / per-DSO / ANC-path functions);
  (3) **coverage audit** — bytes inside proven code extents that no
  decoder claims, listed by address (these are the candidate hidden
  AE/FLIX regions; each gets manual resolution); (4) config
  fingerprint — the XCHAL-style option table implied by used
  instructions (the pilot already proves WINDOWED, DENSITY, LOOPS,
  MUL32, MUL32_HIGH, DIV32, MAC16, S32C1I, FP).
- **Outputs:** `dsp-emu/census-full/` — per-region histograms, the
  AE instruction inventory (the Route E worklist, sized), the
  coverage-audit list, and the config fingerprint. **Effort: S**
  (tooling proven by the pilot; the work is seeding + audit
  resolution).
- **Decision it feeds:** the Route E / Route C split in §3.8 is made
  on the AE inventory's size, not before it exists.

### 3.8 Recommended phased route

1. **Census (§3.7).** S. Everything else waits on its numbers.
2. **Route E base-ISA core** behind `EmulatorCore`, differentially
   tested against Route A (QEMU, control code) and Route D (Ghidra
   P-code, semantics) on the census functions. The DSP boots its
   control plane in the integrated emulator; the ANC control path
   (already decompiled) executes for real. L.
3. **AE tranches** in census order (hot first), each differentially
   tested; the audio bridge's Phase 2 (`FirmwareAncProcessor`)
   lights up per-tranche — a frame path is firmware-fidelity only
   when every instruction on it is implemented, and the bridge
   reports which regime a run is in rather than blending them. M
   per tranche.
4. **Cycle-table refinement** as evidence arrives (any future
   hardware trace, the ANC lab's measured budgets); the timing
   model's DSP section is rewritten from "contract-level" to the
   per-instruction table with its grades. Continuous, S at a time.
- **Fallback trigger:** if the census shows the AE footprint is
  large *and* diffuse (no hot subset — e.g. >150 distinct AE
  mnemonics spread evenly), Route C (Renode) is promoted to primary
  for DSP execution and Route E stops at the control plane; the
  integration cost is accepted then, with the numbers as the reason.

---

## 4. Sequencing & dependencies

Milestones in dependency order. (Decomp phases 1 and emulator phase
1 are done; numbering continues from them.)

| # | Milestone | Depends on | Unlocks |
|---|---|---|---|
| M1 | Decomp tranches continue: CM4 coverage grows (high-interest set first: the 101 double-connection-tagged functions), DSP census functions seeded | — (running) | Editable surface for every fix below |
| M2 | AC6 evaluation experiment: build the semantically-verified C candidates with an Arm Compiler 6 evaluation licence; settle 5-vs-6 + point release | Semantically-verified C set (exists: NVDM checksum + growing) | Whether CM4 production editing is C or stays asm-exact (§1.1) |
| M3 | **ULTRA-equivalent whole-segment CM4 build**: census-generated link map + residue assembly; a no-op change round-trips byte-identical through build → repack → Gate R, where "identical" means the shipped ULTRA segments (stock segments with the §2.5/§2.1 port layer at no-op as the intermediate check). The patch-layer form of this reproduction already exists and is byte-proven (`scripts/ultra/build_ultra.py`); M3 is its recompiled-source form | M1 (enough of the segment at byte-identical tier), §1.2 assembler | The loop itself; §2.1, §2.5 ports |
| M4 | NVDM defaults-builder + ROFS assembler folded into the build | M3's segment assembler | §2.5 data ports, §2.6 defaults |
| M5 | Patch ports land as native source: MagicPairing native (§2.1), ULTRA features (§2.5), F4/F10 with any-device P1–P6 (§2.3), case D3 (§2.4). **Status (Task AD, 2026-12-13): LANDED for S865/S705** — the build of record (`decomp/tools/build_segment.py`) builds the ULTRA segment from source only; the patch builders are oracles (`decomp/tools/verify_ultra_oracle.py`, `verify_magicpairing_oracle.py`, `oracle_upstream/`). Remaining M5 work is the three named exceptions in `decomp/segment-build.md` (call-site conversion pending containing-function promotion; ATCI restore pending placement freedom; S605/Max source builds) and D3, which is still a model + spec, not landed firmware | M3 (M4 for data items) | A fork firmware that is *source*, not patches on the ULTRA baseline |
| M6 | DSP census (§3.7) → Route E base core → AE tranches (§3.8) | Census tooling (proven); DSP endpoint contract (exists) | Audio bridge Phase 2; DSP-side testing; D1/D2's DSP-adjacent questions if any |
| M7 | **First original fix shipped through the full loop** — the double-connection fix, developed per §2.7 (or F7, if the tranches land it sooner — whichever reaches a provable fix first) | M1 high-interest tranches, M3, M5's harness extensions | Proof the loop produces original work, not just ports |
| M8 | DSP asm-exact edit path (assembler decision from the census fingerprint) + first DSP source change through the loop (an ANC-path change judged by the Phase-2 bridge: attenuation + deadline + transient leak, inside the safety caps) | M6, assembler route | DSP modifications with the same discipline as CM4 |

**What blocks what, plainly:** M3 is the critical path — every port
and every original CM4 fix waits on the ULTRA-equivalent build, and
M3 waits on tranche coverage, so tranche order *is* programme order
(high-interest and AACP-path functions first is a deliberate choice,
not a convenience). The DSP line (M6/M8) is independent of M3 and
runs parallel to it; it blocks only DSP-touching work. M2 is a
side-quest that can change §1.1's centre of gravity but blocks
nothing.

**Definition of done — for the loop itself.** The loop is done (and
a change is "loop-produced") when a single commit can show:
(1) the source change with its intended-change declaration;
(2) a build whose no-op twin is byte-identical to the ULTRA
baseline (stock-equivalent with the port layer at no-op);
(3) a repack passing Gate R; (4) the §1.4 battery green, with
benchmark and trace deltas confined to the declaration;
(5) the §1.5 confinement audit attached (zero class-(c) ranges);
(6) the CI rebuild reproducing the identical package hash; and
(7) the ledger updated. At that point the file is a *candidate* —
handing it to hardware remains the maintainer's separate,
per-step-approved act under the standing safety rule, with the
rollback package verified before, not after. The loop's job is to
make that decision an easy one to take with open eyes; it never
takes it itself.

---

## Appendix — what this plan changed about prior assumptions

1. **"No AE instructions" would have been the wrong headline.** The
   pilot census (§3.1) shows the decoded corpus is base-ISA-only,
   but the decode coverage is provably incomplete exactly where AE
   code would live. Prior docs (timing-model §5) framed the DSP
   problem as "replicate the AE extension exactly, in full" — the
   census reframes it as a *measured subset* problem, which is what
   makes Route E credible.
2. **QEMU's HiFi-named core is older than the firmware's needs.**
   `test_mmuhifi_c3` lacks MUL32_HIGH, which the firmware provably
   uses; "use QEMU's HiFi core" is not a shortcut that survives
   contact with the config table.
3. **The ULTRA builders are more than chime tools.** Their patch
   functions (§2.5) include three genuine code patches (gate unlock,
   popup fallback, swipe remap) that belong in the porting inventory
   alongside MagicPairing — the porting list is longer, and mostly
   easier, than the headline items suggest.
4. **The DSP segment's stability is a planning asset.** DSP0 was
   bit-identical across upstream's own v1.4.2→v1.5.0 changes; the
   loop's carry-through default (§1.2) matches how the vendor itself
   ships, so deferring DSP edits behind M6 costs nothing in the
   interim.
