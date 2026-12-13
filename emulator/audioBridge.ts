/**
 * Audio I/O bridge for ANC testing (Phase 1) — docs/audio-bridge.md.
 *
 * Loads a WAV file, maps its channels onto the modelled microphone set
 * (feedforward mic, feedback/error mic), chops it into frames at the
 * modelled sample rate, and drives an AncProcessor with those frames.
 * Measurements: per-band attenuation (band-energy ratio in/out) and
 * transient leakage (residual energy in the first milliseconds after a
 * transient onset — the part of the sound the chain physically cannot
 * cancel because of its latency, timing-model.md §7).
 *
 * Phase split (honest): the REAL firmware ANC path runs on the DSP.
 * The Xtensa core now executes it (tranche 8): the DSP reset boot
 * reaches the RTOS steady state, the stream-function table is
 * populated by the boot itself, and anc_init / stream_init run on the
 * live core via XtensaCore.callLive — but both currently stop at
 * localised unimplemented points inside framework code (see
 * dsp-emu/docs/xtensa-execution.md), so the per-frame process entry
 * (stream id 0x89, file offset 0x53608) is not yet reachable and
 * FirmwareAncProcessor still fails honestly rather than substituting
 * a model. When the process entry runs, this bridge drives real
 * firmware frames with no API change.
 */

export interface WavData {
  sampleRate: number;
  channels: number;
  /** Interleaved float samples in [-1, 1). */
  samples: Float32Array;
}

/** Minimal PCM WAV reader: 8/16/24/32-bit int and 32-bit float. */
export function parseWav(bytes: Uint8Array): WavData {
  const dv = new DataView(bytes.buffer, bytes.byteOffset, bytes.byteLength);
  const tag = (o: number) => String.fromCharCode(bytes[o], bytes[o + 1], bytes[o + 2], bytes[o + 3]);
  if (tag(0) !== "RIFF" || tag(8) !== "WAVE") throw new Error("not a WAV file");
  let fmt: { format: number; channels: number; rate: number; bits: number } | null = null;
  let dataOff = -1, dataLen = 0;
  for (let o = 12; o + 8 <= bytes.length; ) {
    const id = tag(o), size = dv.getUint32(o + 4, true);
    if (id === "fmt ") {
      fmt = { format: dv.getUint16(o + 8, true), channels: dv.getUint16(o + 10, true), rate: dv.getUint32(o + 12, true), bits: dv.getUint16(o + 22, true) };
    } else if (id === "data") { dataOff = o + 8; dataLen = size; break; }
    o += 8 + size + (size % 2);
  }
  if (!fmt || dataOff < 0) throw new Error("WAV missing fmt/data chunks");
  const bytesPer = fmt.bits / 8;
  const frames = Math.floor(dataLen / (bytesPer * fmt.channels));
  const out = new Float32Array(frames * fmt.channels);
  for (let i = 0; i < out.length; i++) {
    const o = dataOff + i * bytesPer;
    if (fmt.format === 3 && fmt.bits === 32) out[i] = dv.getFloat32(o, true);
    else if (fmt.bits === 16) out[i] = dv.getInt16(o, true) / 32768;
    else if (fmt.bits === 24) { const v = bytes[o] | (bytes[o + 1] << 8) | (bytes[o + 2] << 16); out[i] = ((v << 8) >> 8) / 8388608; }
    else if (fmt.bits === 32) out[i] = dv.getInt32(o, true) / 2147483648;
    else if (fmt.bits === 8) out[i] = (bytes[o] - 128) / 128;
    else throw new Error(`unsupported WAV format ${fmt.format}/${fmt.bits}`);
  }
  return { sampleRate: fmt.rate, channels: fmt.channels, samples: out };
}

/** Channel roles in the modelled ANC microphone set. */
export type MicRole = "feedforward" | "feedback";
export interface FrameSet {
  /** One frame of feedforward-mic samples (the outside sound). */
  ff: Float32Array;
  /** One frame of feedback/error-mic samples (sound at the ear, pre-cancellation). */
  fb: Float32Array;
  frameIndex: number;
}

/**
 * Map a WAV onto the mic set and chop it into frames.
 * Mapping (docs/audio-bridge.md): WAV ch0 -> feedforward mic; WAV ch1
 * (when present) -> feedback mic; mono WAV feeds the same signal to both
 * (the acoustic path between them is the caller's environment model).
 */
export function toFrames(wav: WavData, frameSize: number): FrameSet[] {
  const frames: FrameSet[] = [];
  const per = wav.channels;
  const total = Math.floor(wav.samples.length / per);
  for (let start = 0, idx = 0; start < total; start += frameSize, idx++) {
    const ff = new Float32Array(frameSize);
    const fb = new Float32Array(frameSize);
    for (let i = 0; i < frameSize; i++) {
      const s = start + i;
      ff[i] = s < total ? wav.samples[s * per] : 0;
      fb[i] = s < total ? wav.samples[s * per + (per > 1 ? 1 : 0)] : 0;
    }
    frames.push({ ff, fb, frameIndex: idx });
  }
  return frames;
}

export interface AncFrameResult {
  /** Anti-noise samples the processor emits for this frame. */
  antiNoise: Float32Array;
  /** Modelled cycles the frame's processing consumed (processor's clock). */
  cyclesUsed: number;
}

export interface AncProcessor {
  readonly name: string;
  /** Process one frame; throws/reports when the firmware path is unavailable. */
  process(frame: FrameSet): AncFrameResult;
}

/**
 * Firmware processor: the bridge-to-SoC wiring point. Status: the
 * Xtensa core boots the DSP firmware to its RTOS steady state and
 * anc_init / stream_init execute on the live core, but the per-frame
 * process entry does not yet run end-to-end — anc_init runs 3,717
 * instructions and faults in its registration loop because the core
 * never raises window overflow/underflow exceptions (its PS_WOE
 * gate tests bit 14; the firmware's PS carries WOE at bit 18), so
 * the registration call subtree wraps the register file and
 * overwrites anc_init's live window; stream_init dies in the
 * hw_vivid portable layer's library-not-loaded fatal (the DSP
 * middleware's parameter registration for
 * hw_vivid_pt_default_function_parameter, performed by the stream
 * framework's library-load sequence at stream-open, is missing);
 * and the process entry itself (driven with a constructed ctx)
 * stops at the unidentified MAC-dialect word 0x601514 at XIP
 * 0x0806764A. All are pinned by tests in emulator/xtensa.test.ts
 * and documented in dsp-emu/docs/xtensa-execution.md. Until the
 * process entry runs, process() throws this precise status error —
 * the fail-honest behaviour: no modelled substitute is silently
 * swapped in for the real firmware path.
 */
export class FirmwareAncProcessor implements AncProcessor {
  readonly name = "firmware-dsp (per-frame process blocked: MAC-dialect kernel word at XIP 0x0806764A)";
  process(_frame: FrameSet): AncFrameResult {
    throw new Error(
      "ANC firmware per-frame path not yet reachable: the DSP boots to its RTOS steady state and anc_init/stream_init run on the live Xtensa core, but anc_init faults in its registration loop (the core's window-exception gate never opens for the firmware's PS layout, so its call subtree overwrites its live window), stream_init dies in the firmware's library-not-loaded fatal (the hw_vivid_pt parameter registration a stream-open library-load performs is missing), and the process entry stops at the unidentified MAC-dialect word 0x601514 at XIP 0x0806764A (dsp-emu/docs/xtensa-execution.md). No modelled substitute is used for the firmware filter path.",
    );
  }
}

// ---- measurements ----------------------------------------------------------

const BANDS: [string, number, number][] = [
  ["31-63 Hz", 31, 63], ["63-125 Hz", 63, 125], ["125-250 Hz", 125, 250],
  ["250-500 Hz", 250, 500], ["500-1k Hz", 500, 1000], ["1-2 kHz", 1000, 2000],
  ["2-4 kHz", 2000, 4000], ["4-8 kHz", 4000, 8000], ["8-16 kHz", 8000, 16000],
];

/** Band energy via direct DFT bins (test-signal sizes, not production FFT). */
function bandEnergies(x: Float32Array, sampleRate: number): number[] {
  const n = x.length;
  return BANDS.map(([, lo, hi]) => {
    let e = 0;
    const kMin = Math.max(1, Math.floor((lo * n) / sampleRate));
    const kMax = Math.min(n / 2, Math.ceil((hi * n) / sampleRate));
    for (let k = kMin; k < kMax; k++) {
      let re = 0, im = 0;
      for (let t = 0; t < n; t++) {
        const a = (-2 * Math.PI * k * t) / n;
        re += x[t] * Math.cos(a);
        im += x[t] * Math.sin(a);
      }
      e += re * re + im * im;
    }
    return e;
  });
}

export interface AncMeasurement {
  perBandAttenuationDb: { band: string; db: number }[];
  /** Residual (error-mic) signal after cancellation. */
  residualRms: number;
  inputRms: number;
  framesOnTime: number;
  framesOverrun: number;
}

/**
 * Run a processor over frames and measure the outcome.
 * Residual model: the error mic hears fb + antiNoise (the anti-noise is
 * emitted one frame-period of chain latency after the frame that produced
 * it is already accounted by the processor's own buffering; the bridge
 * applies the processor output to the NEXT frame's fb, which is exactly
 * the frame-latency term of timing-model.md §7).
 * Deadline accounting: cyclesUsed vs the per-frame cycle budget
 * (frameDuration x processor clock) — overruns are counted, and an
 * overrun frame's anti-noise is treated as DROPPED (the hardware
 * artefact for a missed deadline: the DAC repeats/drops rather than
 * emitting a late result — docs/fault-model.md).
 */
export function measureAnc(
  frames: FrameSet[],
  processor: AncProcessor,
  opts: { sampleRate: number; frameSize: number; processorClockHz: number },
): AncMeasurement {
  const budgetCycles = (opts.frameSize / opts.sampleRate) * opts.processorClockHz;
  const residual: number[] = [];
  const input: number[] = [];
  let pendingAnti: Float32Array | null = null;
  let onTime = 0, overrun = 0;
  for (const f of frames) {
    const res = processor.process(f);
    const late = res.cyclesUsed > budgetCycles;
    if (late) overrun++; else onTime++;
    for (let i = 0; i < f.fb.length; i++) {
      input.push(f.fb[i]);
      residual.push(f.fb[i] + (pendingAnti ? pendingAnti[i] : 0));
    }
    // A missed deadline drops this frame's anti-noise entirely.
    pendingAnti = late ? null : res.antiNoise;
  }
  const rms = (xs: number[]) => Math.sqrt(xs.reduce((s, v) => s + v * v, 0) / Math.max(1, xs.length));
  const inE = bandEnergies(Float32Array.from(input), opts.sampleRate);
  const outE = bandEnergies(Float32Array.from(residual), opts.sampleRate);
  return {
    perBandAttenuationDb: BANDS.map(([band], i) => ({
      band,
      db: inE[i] > 0 && outE[i] > 0 ? 10 * Math.log10(inE[i] / outE[i]) : 0,
    })),
    residualRms: rms(residual),
    inputRms: rms(input),
    framesOnTime: onTime,
    framesOverrun: overrun,
  };
}

/**
 * Transient leakage: energy of the residual in the first `windowMs` after
 * a transient onset at `onsetSample`, relative to the input's energy in
 * the same window. 0 dB = the transient passed unattenuated (the leading
 * edge always leaks — the chain cannot react before its own latency);
 * the metric shows how the leak shrinks as the window extends past the
 * chain latency, and how it grows with frame size (timing-model §7).
 */
export function transientLeakageDb(
  input: Float32Array,
  residual: Float32Array,
  onsetSample: number,
  windowSamples: number,
): number {
  let ein = 0, eout = 0;
  for (let i = onsetSample; i < Math.min(input.length, onsetSample + windowSamples); i++) {
    ein += input[i] * input[i];
    eout += residual[i] * residual[i];
  }
  if (ein === 0) return 0;
  return 10 * Math.log10(eout / ein);
}
