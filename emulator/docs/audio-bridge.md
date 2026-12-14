# Audio I/O bridge for ANC testing (Phase 1)

Purpose: feed real audio into the emulated firmware's ANC path and
measure what comes out — per-band attenuation, residual, transient
leakage, and deadline behaviour — on the integrated SoC's single
time base (timing-model.md §§7–8). Implementation:
emulator/audioBridge.ts.

## Interface

| Aspect | Contract | Grade |
|---|---|---|
| Input | WAV (PCM 8/16/24/32-bit, float32), any channel count ≥ 1 | — |
| Channel mapping | WAV ch0 → feedforward mic; ch1 (if present) → feedback/error mic; mono feeds both (the acoustic path between mics is the environment model's job, as in dsp-emu/anc_lab) | MODELLED |
| Sample rates | The DSP image enumerates 16/48/96/192 kHz; the ANC path's rate is UNKNOWN (48k / 192k candidates). The bridge runs at the WAV's rate and reports it; resampling is the caller's explicit step, never silent | FIRMWARE-PROVEN (table) / UNKNOWN (ANC rate) |
| Frame size | UNKNOWN for the ANC path; bridge parameter, swept (16/32 samples in the timing model's budget table) | UNKNOWN |
| Processor | `AncProcessor.process(frame) -> { antiNoise, cyclesUsed }` | — |
| Output | Processed residual (error-mic signal after cancellation), per-band attenuation (9 bands, 31 Hz–16 kHz), RMS figures, frames on-time / overruns in modelled cycles | — |
| Deadline artefact | An overrun frame's anti-noise is DROPPED (never silently late) and counted — docs/fault-model.md | MODELLED |

## Phase status

- **Phase 1**: bridge + WAV loader + frame mapping + measurements +
  deadline accounting, all test-ready.
- **Tranche 8 (current)**: the Xtensa core executes the DSP firmware
  (timing-model.md §5): the reset boot stops fail-loud at
  instruction 399,892 on the narrowed density-group word at XIP
  0x0804A7D2, anc_init completes on the booted core, the PISPLIT
  vivid module load completes (exports installed), and stream_init
  runs into the loaded module, stopping at the unimplemented FP
  step instruction maddn.s at XIP 0x0805D946; the per-frame process
  entry (file `0x53608`), driven with a labelled constructed ctx,
  stops at the unidentified MAC-dialect word 0x601514 at XIP
  0x0806764A, so the process entry does not yet run end-to-end.
  `FirmwareAncProcessor` therefore still throws a precise status
  error naming those blockers, and no modelled substitute is
  silently swapped in for the real firmware path.
- **Next**: the remaining blockers are evidence-class (maddn.s and
  the MAC dialect need a hardware differential, the vendor TIE/FP
  reference, or a symbolised build — see the Task CC record) plus a
  genuine stream-open sequence to build the process entry's true
  ctx, so `FirmwareAncProcessor.process` can call the real process
  entry per frame — the bridge, measurements and deadline
  accounting do not change.

## Transient test set

Impulses, click trains, door slams and keyboard strikes exercise the
leak window (timing-model §7.3): `transientLeakageDb` measures
residual/input energy in the first N ms after onset. The ANC lab
(dsp-emu/anc_lab) generates these environments at model fidelity
today (environments.py, labelled as a model); the bridge applies the
same metric at firmware fidelity in Phase 2, swept over frame size
and modelled latency so optimisations are judged on the leak, not
just steady-state attenuation.
