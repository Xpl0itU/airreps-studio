# RESULTS-FN — S865 phase 4 opens: the audio-optimisation loop's harness prerequisites

Task FN, 2026-12-19. Work order: the four remaining prerequisites
in `docs/audio-optimisation-loop.md` §5 (items 2–5). Everything
below that involves DSP execution is **ASSUMPTION-TRACK data**
(`dsp-emu/docs/assumption-track.md`): relative benchmarking only,
never audit evidence, never a D-claim. The verified track was not
touched (`emulator/xtensa.ts`, `emulator/xtensaAssumptions.ts`
unmodified; their suites re-run green, §6).

## 1. What was built

| Prerequisite (spec §5) | Deliverable |
|---|---|
| 2. Buffer-format pinning | `dsp-emu/docs/dsp-control-parameters.md` **§10** — every stream-layer fact cited to its evidence; UNPINNED items marked, not guessed (§2 below) |
| 3. Plant model + probe corpus | `dsp-emu/audio-loop/plant.ts` (labelled plant family + closed-loop evaluator), `dsp-emu/audio-loop/corpus.ts` + `gen-corpus.ts` + committed `corpus-data/` (8 probes, SHA-256-pinned manifest) |
| 4. Metrics harness | `dsp-emu/audio-loop/metrics.ts` (per-mode measurements + delta machinery), `drive.ts` (firmware drives), `harness.ts` (run record), `run-harness.ts` (CLI); baseline pinned at `dsp-emu/audio-loop/baseline-stock.json` |
| 5. Zero-delta self-check | **PASS** — `dsp-emu/audio-loop/zero-delta-evidence.json` (`zero: true`, 0 nonzero leaves) and a standing vitest gate (`emulator/audioLoop.test.ts`, 14/14) |

## 2. Buffer-format pinning (§10 of the control-parameters doc)

Pinned PROVEN, each with its source: the AFE block
`0xC9010000`–`0xC9012000` store-and-return contract with no
completion semantics (Task CB); stream id `0x89`, init
`0x08067368`, process entry `0x08067608`; port-buffer getters
(`ctx+76/+80/+84` bases + shared u16 at `ctx+126`); 32-bit sample
words with 16-bit MAC operands; inner-kernel loop count 64;
work buffer `0x04563020`/38,556 B; the CCNI drive surface
(ANC gain `0x0D33`/`0x063F`, PEQ `0x0052`, §9 of the same doc).

Marked **UNPINNED** (harness parameters, labelled as such in
every artefact — never presented as firmware facts): the port
buffers' runtime addresses (framework-assigned at stream-open),
the stored words' signedness/Q-format, the **period size** (64
is an inner-kernel count, not a proven period), the **sample
rate** (no constant exists in the DSP0 image), and the sample
channel layout / FF-vs-FB assignment.

## 3. Plant + corpus

- **Plant** (`plant.ts`): `fbMic = leak(ambient) +
  secondary(driver) + programme`, per the spec's §2.2 formula.
  Family of 6 labelled plants (delays 12–48 samples, gains
  0.4–1.0, two filter shapes). The closed-loop evaluator models
  block-pipeline latency honestly — a computed block is *played*
  the next period — after a first version that silently dropped
  intra-period echoes was caught by its own test and fixed.
  Plant tests: stated delay/gain reproduced exactly on impulses;
  a ×3-gain synthetic loop is flagged runaway, a ×0.5 loop tame.
- **Corpus** (`corpus.ts`, `corpus-data/`): 8 deterministic
  seeded probes — silence, white noise, pink noise, 1 kHz tone,
  log sweep, level step (−40 → ≈−10 dBFS, loud half peak-capped
  at 0.9899; true levels in the manifest), onset burst at a known
  sample, and `speech-synth` — a **synthetic** speech-like probe
  (harmonic stack + syllabic envelope), labelled synthetic
  everywhere; it is not recorded speech. Corpus identity:
  SHA-256 over the per-probe hashes, `5105b411a8b8647c…`,
  embedded in every run record. The committed `.f32` data is
  byte-identical to the generator's output (test-enforced).

## 4. The harness run (stock baseline, measured)

One candidate run = boot + anc_init on two cores, then: core A
completes the PISPLIT load and runs `stream_init`; core B drives
the PEQ handler, the ANC-gain handler and the process entry from
the pinned labelled constructions. Stock results (segment
SHA-256 `3fcca1fd8de11c17…`):

| Drive | Outcome | Insns | Cycles |
|---|---|---|---|
| boot (assumption track) | fault at `0x0469158A` (window-spill gap, as pinned) | 541,424 | 744,653 |
| anc_init | returnValue **0**; terminal status fault `'ill'` at RAM `0x045576FC` after the work (see note) | 4,020 | 5,818 |
| stream_init | **returned 1**, work-buffer guard installed | 278,932 | 396,168 |
| PEQ handler (constructed descriptor) | **returned** | 577 | 834 |
| ANC-gain handler `0x0D33`/`0x063F` (constructed frame) | **returned** | 784 | 1,129 |
| process entry (constructed ctx) | fault at the **A5 wall**: store addr **1**, pc `0x08067658` | 232 | 391 |

Assumption executions across the run: r=8 ×4, r=9 ×3, maddn.s
×1, MAC-TIE ×1, FE-vendor ×2, trace-hook ×10, divn.s ×0 — the
record carries the resolved assumption set and these counts, so
any run can be checked for which assumptions fired.

**Note on anc_init:** the DH/DJ pins assert only its return
value (0 in the post-A6 boot state); the harness records the
fuller truth — the call ends in a fault *after* its effective
work, because the extended boot already performed the
registration. Every downstream pinned distance reproduces
exactly from this state (stream_init 278,932; PEQ 577; process
232), in vitest and standalone alike. Documented in `drive.ts`.

**New drive:** the ANC-gain handler was not previously driven on
the standalone core (Task CG drove it through the integrated
SoC's CCNI model, 621 insns through dispatch). Delivered
directly at the registered handler (`0x0805D18C`, a2 = word0,
a3 = word1, all-zero six-s16 gain block — inside the §1.1 caps
by construction) it **returns after 784 instructions**. The
frame is harness-constructed and labelled as such in the record.

## 5. Per-mode coverage state (the wall, named)

| Mode (spec §3) | State | Why |
|---|---|---|
| ANC attenuation (per band + overall) | **BLOCKED** | A5 wall |
| Transparency fidelity (gain error + delay) | **BLOCKED** | A5 wall |
| Adaptive (settling / tracking / oscillation) | **BLOCKED** | A5 wall |
| Conversation awareness (latency / dip / false triggers) | **BLOCKED** | A5 wall |
| ENC / call voice (suppression / preservation) | **BLOCKED** | A5 wall; additionally the uplink stream is not the characterised stream and is not driven |
| Cost (cycles per drive) | **MEASURED** | Table in §4; the process-entry figure is labelled PARTIAL — cost *to the wall*, not a completed period |
| Stability (plant family) | **NOT_EVALUABLE** | The feedback loop cannot close through a kernel that stops at its first store; a PASS would be fabricated. The evaluator is built, verified on synthetic loops, and plugs in unchanged |

**The wall, precisely:** assumption **A5** — the FE82/FE86
vendor unary-op family. In the ANC kernel the op's operand
register holds the constant **1**; the loop body's only store
takes its base from that register, and under A5's least-committal
identity reading the store address is 1 and faults. Task AV's
store-addressing puzzle stands: no evidence supports any address
computation a stronger assumption could supply, so none is
invented. **No firmware audio period completes on either track
today, so no DAC block exists to measure** — the per-mode metric
*functions* are all built and verified against synthetic
captures with analytically known answers (0.25× residual →
12.0412 dB; planted delay 37 recovered exactly; planted dip
found with exact depth/duration; ENC suppression/preservation
separated exactly), so the day a period runs, the modes light
up without further harness work. Blocked modes are reported
BLOCKED with this wall named in every run record — never
skipped, never zero-filled.

## 6. Verification (fresh, this run)

- `emulator/audioLoop.test.ts`: **14/14 pass** — plant transfer,
  closed-loop divergence detection, corpus SHA-256 identity
  (committed data == generator output), probe shapes, metrics
  known-answer tests, feeder/capture sample-exact alignment
  (including the shared-offset path), delta-machinery unit tests,
  and the zero-delta self-check against the pinned baseline.
- `emulator/xtensaAssumptions.test.ts`: **22/22 pass** — the
  verified track and the assumption register are untouched.
- `npx tsc -b`: clean.
- Zero-delta evidence committed at
  `dsp-emu/audio-loop/zero-delta-evidence.json` (baseline
  `stock-baseline` vs candidate `noop-stock`, same segment
  bytes): **zero = true, 0 nonzero leaves** — no tolerances
  anywhere; numeric leaves subtract, status leaves must match
  exactly. (One regeneration lesson, recorded: the run record
  embeds the corpus identity, so if the corpus ever changes,
  the baseline must be re-pinned in the same change — FN hit
  this once itself when the level-step cap was tightened, and
  the self-check caught it, which is what it's for.)

## 7. How a first real iteration runs

1. Build the candidate DSP0 segment (one change, per spec §4).
2. `node run-harness.mjs run <candidate-id> <segment.bin> <out.json>`
   (bundle once with esbuild; see the script header).
3. `node run-harness.mjs delta baseline-stock.json <out.json> delta.json`
   — the per-mode delta table + stability verdict is the report.
4. Keep/discard per spec §4.3–4.4: no metric regresses beyond
   tolerance, at least one improves, stability failure discards
   unconditionally. Today the *movable* metrics are the cost
   axis and the drive outcomes (e.g. a change that lets
   stream_init or a handler complete differently shows up
   immediately); the signal metrics join the table when the A5
   wall falls. ANC keeps additionally wait for the
   listening-triple gate, which needs captured audio — also
   behind the wall.
5. Sensitivity duty (spec §6): any conclusion that an assumption
   could plausibly move must be re-checked across the assumption
   candidate set — the core exposes per-item execution counts
   precisely so a run can be audited for which assumptions its
   numbers rest on.

## 8. Files

New: `dsp-emu/audio-loop/{plant,corpus,metrics,drive,harness,
run-harness,gen-corpus}.ts`, `dsp-emu/audio-loop/corpus-data/`
(8 `.f32` + `manifest.json`), `dsp-emu/audio-loop/
baseline-stock.json`, `dsp-emu/audio-loop/
zero-delta-evidence.json`, `emulator/audioLoop.test.ts`.
Modified: `dsp-emu/docs/dsp-control-parameters.md` (§10 added).
Nothing else in the tree was touched by this task.
