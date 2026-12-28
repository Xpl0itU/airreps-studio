# RESULTS-JV — S865 .CUSTOM v5 build: STOPPED at the boot-trace gate

Task JV, 2026-12-28. The maintainer's v5 acceptance
requirements (2026-12-28): "actual proof that rust is there
and working, and full-on benchmarks of with-rust and
without-rust, along with its advantages and disadvantages
(if any)".

**Outcome: v5 is NOT built and NOT published. The
Rust-bearing package faults during emulator boot, the
full package audit therefore fails, and per this task's
gates nothing was waived and nothing shipped.** The
segment-level proof that Rust is *there* is complete and
positive (§3). The proof that it *works* fails at exactly
the leg JC2 and JU could not rehearse — the boot trace on
the real packaged build (§4). Localising the fault is a
follow-on tranche; this report is the evidence it starts
from. Nothing was flashed; flashing was never authorised
for v5.

## 1. Build provenance, witnesses, isolation

- Built in a pristine detached checkout of origin/main at
  **1fe4ed483cff94c472a8c038ccb82284ff61723c** (Task IR6
  complete) — `~/workspace/airreps/jv-build`. The dirty
  main tree was never a build input. FOTA keys from the
  gitignored env file (values never printed); MP_GCC =
  Arm GCC 15.2.1; harness Python = decomp-tools venv.
- Witness A (this tree, pre-edit script):
  `build_custom_firmware.py --check` → "check OK: rebuild
  matches the committed packages + manifest" (641 s) —
  the tree reproduces the committed v4 package
  (`427ff193…`) and the S705 v3 / S605 v2 packages
  byte-identically.
- Witness B (pristine checkout of 33eb2c06, the v4 release
  commit's parent — `~/workspace/airreps/jv-witness-v3`):
  `--check` → "check OK" (743 s; the first attempt was
  killed by a runtime restart at 301 s and re-run in
  full) — the v3-era tree reproduces the committed S865
  v3 package (`032b10df…`) byte-identically.
- Script changes (in the pristine tree only, NOT
  committed — §7): tag bump .CUSTOM.v4 → .CUSTOM.v5
  (TAG_SUFFIX + MODELS["865"]), and JC2 §4 step 1's
  plumbing: `build_custom_firmware.py --rust-ports`
  passes `--rust-ports` to the segment build for S865
  and records the placed set in the manifest's per-model
  `rustPorts` block (addresses, audited sizes, source
  identities, refusals by name, short sections),
  reconciled inside the build against the change set's
  source-rust regions.

## 2. The segment builds (same tree, flag off vs on)

| | OFF (control) | ON (--rust-ports) |
|---|---|---|
| segment sha256 | `3996c307f25244d3…` | `eccbd602e6a8a2c5…` |
| confinement | PASS (17 regions / 8,012 diff B) | PASS (250 regions / 39,175 diff B, 0 outside) |
| provenance | source 305,442 B; residue 1,377,790 B; **source-rust 0 B** | source 295,880 B; **source-rust 32,308 B**; residue 1,355,044 B |
| wall time (standalone, contended box) | 28 s | 608 s |

The OFF build reproduces the standing v4 segment
byte-for-byte. The ON build reproduces Task JU's
prototype segment byte-for-byte (same sha `eccbd602…`)
on this later tree: **233 Rust sections placed
(32,308 B), 9 contained alternates, 27 refused by name**
— JU's recommendation was followed: build with the 233,
waive nothing. The refusals are the same 27 JU named
(17 of JC2's set at their measured floors + the 10
post-JC2 displacement refusals), re-derived by the build
itself in `decomp/cwork/jv/on-report.json`.

## 3. Proof Rust is there (segment level — complete)

- **As-built verification (JU's `asbuilt_verify.py`,
  legs 1–2) on the real build: 233/233.** Every placed
  slice of `segment.bin` equals its linked ELF section
  bytes, and differs from its build object's raw .text
  only inside that object's relocation sites — the link
  patched exactly the audited bindings.
- **Manifest reconciliation:** the release build's own
  audit reconciled the manifest `rustPorts` placed set
  against the packaged segment report before packaging
  (233 placed == 233 source-rust change-set regions,
  32,308 B) — that check is inside `build_model` and it
  passed (the build died later, at the boot leg).
- **ON-vs-OFF invariant:** 1,185 diff ranges / 31,163
  bytes between the two segment images, **0 ranges
  outside the 233 placed Rust spans**; no proven C byte
  moved.
- **Absence in the control:** the OFF build's provenance
  carries 0 source-rust bytes and its sha is the standing
  C-only segment.
- **Spot disassembly** (segment ELF, sample of 5 across
  the size range; all five entry symbols present as `T`
  at their stock addresses): `fn_0828ca60` (14 B — the
  push {r7, lr} / movw+movt constant-return leaf IU
  classed C), `fn_08265674` (98 B — the frame-zeroing
  port: 2,048 B stack frame, the 4-instruction-per-byte
  volatile zero loop of IU class A), `fn_0822d1fc`
  (858 B, the largest placed), `fn_081d4440` (212 B,
  short-section record), `fn_082b2c50` (112 B, median).
  The disassembly is the Rust ports' compiled code, at
  the ports' stock addresses, in the built image.

## 4. Proof Rust works (package level — FAILED at boot)

The release build (`--model all --rust-ports`) packaged
S865 and ran the full audit in `build_model` order. Every
leg before the boot trace **passed** on the Rust-bearing
package: header SHA-256 valid; version TLV ==
`V310.1.865.10.CUSTOM.v5`; chip TLV; pack/unpack
round-trip exact; TLV 0x0014 region SHAs recomputed and
matching; packaged CM4 == the ON segment (`eccbd602…`);
DSP0 == stock; the independent confinement re-check
(0 CM4 diff ranges outside the 250-region change set);
NVDM record diff vs stock exactly {3901, F202, F203,
FC06} with FC06 carrying the v5 tag; ROFS exact-state
audit (35 files: 28 adopted + 3 ours + prompt tables);
**MagicPairing harness battery 93/93** against the
module this build compiled.

**The boot-trace leg failed, deterministically:**

| | instructions | cycles | stopReason | pc |
|---|---|---|---|---|
| stock package | 24,002,595 | 50,000,001 | budget | 0x4000920 |
| v5 OFF control package | 24,002,595 | 50,000,001 | budget | 0x4000920 |
| **v5 ON package (Rust)** | **1,085,909** | **1,836,449** | **fault** | **0x41001004** |

The fault reproduced identically on an independent
re-run of the emulator CLI against the packaged file.
The faulting PC lies outside the CM4 segment image.
The build raised at the boot require; no manifest was
written (the committed v4 manifest is untouched), and
S705/S605 were never reached in the release run. The
faulting package (sha256
`3b052d60fb276fb11da4246dd5394b706756f393f88676b9435cd8ace982ec6b`,
1,620,736 B) exists only in the JV worktree
(`~/workspace/airreps/jv-build/public/firmware/custom/`),
uncommitted, preserved for the localisation tranche.

Context, stated plainly: JC2's and JU's package-audit
rehearsals both recorded that the boot-trace leg could
not be rehearsed on a prototype — only a real v5 build
runs it. It has now run, and the Rust-bearing image does
not survive it. Every per-record exact-hold gate behind
the 233 ports stands (they are formed-chain proofs over
each record's case corpus); what failed is the packaged
whole booting in the emulator model. No mechanism is
claimed here: candidates (a placed section whose bytes
the boot path executes or reads as data in a form its
per-record corpus never exercised, a binding/relocation
edge the as-built legs don't cover, an interaction with
the module-slot supersede) are the localisation
tranche's to convict, by bisection over the placed set.

## 5. Benchmarks, with vs without Rust (what was measured)

All figures are EMULATOR numbers (Unicorn-executed
instructions) where instructions are counted; wall times
are this contended box's and are labelled as such.

- **Package size:** OFF 1,616,128 B; ON 1,620,736 B —
  **+4,608 B** for the Rust-bearing package (the FOTA
  image is fixed-length; the packaged size moves with
  the compressed movers).
- **CM4 segment:** fixed length 1,691,648 B both ways.
  Content delta: +32,308 B source-rust provenance,
  −9,562 B C-source provenance, −22,746 B stock residue.
- **Boot trace:** OFF == stock (24,002,595 insns). ON:
  fault at 1,085,909 insns (§4) — there is no ON boot
  total to compare; the boot path does not complete.
- **Build wall-times:** segment build OFF 28 s vs ON
  608 s (the ON build compiles 269 Rust objects with
  rustc, serially); full S865 package build OFF 1,189 s
  (control, completed, auditStatus verified); the ON
  release run reached the boot leg at 2,178 s and
  stopped there.
- **Per-record executed instructions (IU's counting
  route): NOT completed for the placed set, by
  decision.** With the ship gate failed, the placed set
  is expected to change under fault localisation, and
  the maintainer's benchmark requirement attaches to a
  shipped v5; measuring all 233 now would spend hours of
  box time on a population that may not ship. State of
  the work: the reuse/fresh split under JV's rule (IU
  row valid iff its rs_text_bytes equals the placed
  audited span and neither source moved since IU's
  commit c4b7b9d2) is **147 reusable from IU snapshot 1 /
  86 requiring fresh measurement**; the JV driver
  (`decomp/cwork/jv/jv_bench.py`, IU's daemon-count
  route unchanged, counting daemon built fresh in the
  pristine tree) smoke-measured two fresh records:
  0x081ddc9c done (RS/C ratio 0.8663 over 35 shared
  cases) and 0x081cb26c (ratio 0.6757 over 103 cases;
  counts clean under the cross-leg assertions, flagged
  only by the stale IR-table .text size — IU §5's
  quarantine shape; the driver's reclassification rule
  is documented in its source). Rows:
  `decomp/cwork/jv/jv-rows.jsonl`. One harness caveat:
  the fw-opt drivers import `fw_readjudicate`, which is
  **untracked** in the main tree and absent from any
  pristine checkout; JV copied it byte-identical
  (sha256 `1b8de045bbb0e31f8d0a4da1e632f6ac665367d4eb2f0151268cd3ff2327096d`)
  into the JV worktree for the measurement only. It is
  not a firmware build input and is not committed here.

## 6. Advantages / disadvantages (honest account)

**Disadvantage, disqualifying today:** the Rust-bearing
package faults at boot in the emulator (§4). Until that
is localised and fixed, the Rust content does not work
in package form — this outweighs every other entry in
this section, and it is exactly the class of fact the
maintainer's proof demand exists to surface before a
package ships rather than after.

Measured disadvantages (real builds, this tree):
package +4,608 B; segment build ~20× slower (rustc
per-object, 608 s vs 28 s — a pipeline cost, paid on
every --rust-ports build); 27 of 269 ports (10%) still
unplaceable at measured floors, a standing exclusion
the C build does not have.

Measured advantages: at segment level, placement is
exact (233/233 as-built; 0 bytes outside the placed
spans; confinement PASS at 250 regions). At per-record
level, IU snapshot 1's emulator counts stand as
measured for the 147 reusable records (corpus RS/C
0.679 over IU's population, driven by the frame-zeroing
family where the Rust codegen executes 4 instructions
per byte to GCC's 6) — per-record work metrics over
proof corpora, not package behaviour, and §4 is what
package behaviour currently is.

Unmeasured / unclaimed: any on-device effect (nothing
has been flashed; all figures are emulator numbers);
any boot-path behaviour of the Rust content (the boot
does not complete); the full placed-set instruction
profile (§5).

## 7. State left behind

- Nothing committed or pushed from the JV build tree
  except this RESULTS file and the `decomp/cwork/jv/`
  artefacts (on-report.json, verification.json,
  jv_bench.py, jv-rows.jsonl).
- The build-script v5 changes are deliberately NOT
  committed: with the package unshipped, a v5-tagged
  script against the committed v4 manifest would break
  the tree's own `--check` witness. The patch is
  preserved at `~/workspace/airreps/jv-scratch/
  build-script-v5.patch` and applied in both JV
  worktrees.
- The generation-pin test updates were NOT made (they
  follow a successful build; the committed tests still
  pin v4, which is what is published).
- Worktrees preserved for the localisation tranche:
  `~/workspace/airreps/jv-build` (faulting package +
  ON/OFF build artefacts + counting daemon),
  `~/workspace/airreps/jv-control` (the verified OFF
  control build and its manifest), `~/workspace/
  airreps/jv-witness-v3` (v3 witness tree).
- Suggested follow-on (parent's call): bisect the
  placed set under the boot trace (place subsets via
  the ledger-selection the build already supports by
  source, or binary-split the 233) to convict the
  faulting record(s); a record whose placed form faults
  the boot loses its placement until its port is fixed
  and re-gated — the refusal machinery already has the
  shape for it.

## §gates

(a) Figures read from the builds' own artefacts
    (segment reports, the release build's traceback and
    audit order, the control manifest, the emulator
    CLI's JSON), not from summaries. (b) Counts
    re-derived: placed/refused/bytes recomputed from
    `on-report.json` against the change set; the
    ON-vs-OFF invariant recomputed over the raw segment
    images. (c) Staged sources syntax-checked: the build
    script edits pass `py_compile` and ran both the
    control build (verified) and the release build to
    its gate; `jv_bench.py` ran its smoke records.
    (d) Name scrub: 0 hits across this file and the
    committed JV artefacts (pattern read from
    ~/workspace/.scrub-name, never printed). (e)
    Confinement: OFF reproduces the standing segment
    sha; ON confinement PASS in the segment build and
    in the packaging re-check — and the v5 ship gate
    FAILED at the boot-trace leg, so no package,
    manifest, script change or pin update is committed.
    Nothing flashed.
