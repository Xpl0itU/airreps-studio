# Audio optimisation loop — specification

Status: design, authorised 2026-12-14. The loop is the measurement engine
for the optimisation phase's audio workstream (ANC, transparency, Adaptive,
conversation awareness, ENC/call voice). It runs entirely in emulation.
Nothing in this loop flashes hardware; the standing flashing gate is
unchanged and separate.

## 1. Purpose and rules

- Compare a candidate firmware build against the stock baseline on
  identical inputs, keep changes that improve the metrics with no
  regressions, discard the rest.
- Results are **relative** (candidate vs baseline under identical harness
  conditions). The loop ranks candidates and catches regressions; it does
  not certify absolute real-world figures.
- DSP execution for this loop runs on the **labelled-assumption track**
  (`dsp-emu/docs/assumption-track.md`): the four evidence-walled Xtensa
  items are implemented under labelled assumptions behind a default-off
  switch. Assumption-track results are valid for relative benchmarking
  only. The verified track stays evidence-pure, and no audit item or
  D-claim may cite an assumption-track run.
- ANC candidates that pass the metrics reach the maintainer as curated
  **listening triples** rendered from harness output — never the whole
  corpus. The maintainer's listening check is the subjective gate.
- Apple firmware is the behavioural reference for target curves and mode
  behaviour. It is a reference, not an oracle: it cannot be executed here.

## 2. Harness architecture

### 2.1 Signal injection at the buffer level

The DSP never touches a microphone directly; it reads digital sample
blocks from the audio front-end's buffers in memory. That front-end's
register block (0xC9010000) is contract-proven as store-and-return, so the
harness works at the buffer level:

- Each audio period, a feeder writes one block of feedforward-mic samples
  and one block of feedback-mic samples into the exact buffers the
  firmware's stream layer reads (addresses, block size, sample rate and
  channel layout per the stream-table mapping in
  `dsp-emu/docs/dsp-control-parameters.md`).
- The DSP runs its period; the harness captures the block the firmware
  writes toward the DAC.
- Mode behaviour (ANC on/off, transparency, Adaptive) is driven through
  the same inter-core CCNI messages the firmware itself uses (e.g. the
  ANC gain message and PEQ message already observed end-to-end), not by
  poking DSP internals.

### 2.2 The acoustic plant (closing the feedback loop)

The feedback microphone must not be fed an independent signal: in a real
bud it hears the result inside the ear canal. The harness therefore
includes an acoustic plant model, the standard offline-ANC construction:

- **Leakage path**: ambient sound → ear canal (filter + delay).
- **Secondary path**: driver output → ear canal → feedback mic
  (filter + delay).
- Feedback-mic block = plant_leak(ambient) + plant_secondary(driver
  output) + programme audio.

The plant is a labelled model, in the same spirit as the assumption
track. Candidates are evaluated across a **family** of plants (varying
delay, gain and filter shape within plausible bounds): a tuning that only
works for one exact plant is fragile and is scored as such.

### 2.3 Probe corpus

Fixed, versioned probe set, identical for baseline and candidate:

- Noise fields: white/pink noise, recorded-style ambient scenes
  (transport, street, office, wind) at several levels.
- Sweeps and tones for per-band transfer measurement.
- Speech in noise (conversation-awareness and ENC/call probes).
- Level steps and onsets (Adaptive response, transient stability).
- Silence and near-silence (idle noise floor, artefacts).

## 3. Measurements per mode

- **ANC**: residual noise at the feedback mic, reported as attenuation
  per band (third-octave) against the no-ANC reference run; overall
  level reduction; artefact check (added noise, pumping).
- **Transparency**: fidelity of the ear-canal signal to the ambient
  signal — per-band gain error and delay against the natural-hearing
  target.
- **Adaptive**: attenuation tracking across noise-level steps; settling
  time after a step; no oscillation between levels.
- **Conversation awareness**: detection latency on speech onset,
  attenuation dip depth/duration, false-trigger rate on non-speech
  probes.
- **ENC / call voice**: uplink-path speech level and noise suppression
  on the speech-in-noise probes.
- **Cost**: DSP cycles per audio period (headroom against the period
  budget) and CM4 cycles attributable to the mode logic — the
  performance/battery axis of the optimisation.
- **Stability**: on every plant in the family, the feedback loop must
  not diverge; any runaway is an automatic reject regardless of other
  scores.

## 4. Iteration protocol

1. Baseline: stock firmware, harness + corpus + plant family, metrics
   recorded once and pinned.
2. Candidate: one change (or one coherent change set) per iteration.
3. Both builds run the identical matrix; the report is a per-mode delta
   table against baseline, plus the stability verdict.
4. Keep/discard: keep only if no metric regresses beyond its stated
   tolerance and at least one improves; stability failure discards
   unconditionally.
5. ANC keeps go to the listening-triple gate (§1) before landing.
6. Every landed change keeps its delta table in the change record, so
   the optimisation history is auditable build by build.

## 5. Prerequisites (build order)

1. Assumption track lands; stream initialisation completes and the ANC
   kernel executes under assumptions (in progress).
2. Buffer-format pinning: exact stream buffer addresses, block size,
   sample rate, channel layout, written into
   `dsp-emu/docs/dsp-control-parameters.md`.
3. Plant model + probe corpus implemented as harness code with its own
   tests (plant applied to known signals reproduces the model's stated
   transfer; feeder/capture alignment is sample-exact).
4. Metrics harness: per-mode measurements of §3 computed from captured
   blocks; baseline run pinned.
5. First loop iteration: a no-op candidate (rebuilt stock) must produce
   a zero delta table — the harness's self-check — before any real
   candidate runs.

## 6. Honest limits

- Plant-relative numbers: the loop compares, it does not certify.
  Real-world attenuation depth additionally depends on fit and hardware
  the model abstracts.
- Assumption-track DSP semantics may differ from silicon on the four
  walled items; benchmark conclusions must be re-checked for sensitivity
  where an assumption could plausibly move them (the assumption track's
  sensitivity runs are part of its deliverable).
- Subjective quality is only settled by the listening gate, and final
  validation remains real hardware under the standing flashing gate.
