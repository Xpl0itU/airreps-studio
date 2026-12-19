/**
 * Acoustic plant model for the audio optimisation loop
 * (docs/audio-optimisation-loop.md §2.2). ASSUMPTION-LABELLED MODEL:
 * the plant is a labelled model in the same spirit as the DSP
 * assumption track — it is not a claim about any real ear, canal or
 * bud. Candidates are scored across the whole family; a tuning that
 * only works for one exact plant is fragile and is scored as such.
 *
 * Construction (the standard offline-ANC loop closure):
 *   fbMic = plant_leak(ambient) + plant_secondary(driverOut) + programme
 * The feedback mic is never fed an independent signal: it hears the
 * leakage of the ambient field plus the driver's own output through
 * the secondary path, plus the programme audio being played.
 *
 * All arithmetic is float64 and deterministic: same inputs, same
 * outputs, bit-for-bit, on any IEEE-754 JS engine.
 */

/** Harness working sample rate (Hz). HARNESS PARAMETER — the DSP
 * image pins no sample rate (dsp-emu/docs/dsp-control-parameters.md
 * §10.2, UNPINNED); 48 kHz is used for corpus/plant arithmetic only. */
export const HARNESS_FS = 48_000;

/** Harness period (samples). HARNESS PARAMETER — chosen equal to the
 * process entry's proven inner-kernel iteration count (64); the
 * firmware's period size is UNPINNED (§10.2). */
export const HARNESS_PERIOD = 64;

export interface PlantPath {
  /** FIR taps applied to the delayed signal. */
  taps: number[];
  /** Integer delay in samples, applied before the taps. */
  delay: number;
  /** Linear gain applied after the taps. */
  gain: number;
}

export interface Plant {
  name: string;
  leak: PlantPath;
  secondary: PlantPath;
}

/** One path applied to a block: delay (zero-padded) -> FIR -> gain. */
export function applyPath(path: PlantPath, x: ArrayLike<number>): Float64Array {
  const n = x.length;
  const out = new Float64Array(n);
  const taps = path.taps;
  for (let i = 0; i < n; i++) {
    let acc = 0;
    for (let k = 0; k < taps.length; k++) {
      const j = i - path.delay - k;
      if (j >= 0) acc += taps[k] * x[j];
    }
    out[i] = acc * path.gain;
  }
  return out;
}

/**
 * The feedback-mic signal for one block, per the spec formula.
 * `programme` is the programme audio being played (heard directly).
 */
export function fbMicSignal(
  plant: Plant,
  ambient: ArrayLike<number>,
  driverOut: ArrayLike<number>,
  programme?: ArrayLike<number>,
): Float64Array {
  const leak = applyPath(plant.leak, ambient);
  const sec = applyPath(plant.secondary, driverOut);
  const out = new Float64Array(ambient.length);
  for (let i = 0; i < out.length; i++) {
    out[i] = leak[i] + sec[i] + (programme ? programme[i] : 0);
  }
  return out;
}

/**
 * The plant family: delay, gain and filter shape varied within
 * plausible bounds (delays 0.25–1.0 ms at the harness rate). Every
 * member is a labelled model, not a measurement.
 */
export const PLANT_FAMILY: Plant[] = [
  { name: "P1", leak: { taps: [0.6, 0.25, 0.15], delay: 12, gain: 0.9 }, secondary: { taps: [0.8, 0.2], delay: 24, gain: 0.7 } },
  { name: "P2", leak: { taps: [0.6, 0.25, 0.15], delay: 24, gain: 0.8 }, secondary: { taps: [0.8, 0.2], delay: 24, gain: 0.5 } },
  { name: "P3", leak: { taps: [0.6, 0.25, 0.15], delay: 48, gain: 0.7 }, secondary: { taps: [0.5, 0.3, 0.2], delay: 48, gain: 0.9 } },
  { name: "P4", leak: { taps: [1.0], delay: 12, gain: 1.0 }, secondary: { taps: [0.8, 0.2], delay: 12, gain: 0.6 } },
  { name: "P5", leak: { taps: [0.6, 0.25, 0.15], delay: 24, gain: 0.6 }, secondary: { taps: [0.5, 0.3, 0.2], delay: 36, gain: 0.8 } },
  { name: "P6", leak: { taps: [1.0], delay: 48, gain: 0.9 }, secondary: { taps: [0.8, 0.2], delay: 24, gain: 0.4 } },
];

/**
 * Closed-loop stability probe: run a labelled processor (the block
 * that turns feedback-mic blocks into driver blocks) around one
 * plant, period by period, and report whether the loop stays
 * bounded. Block-pipeline latency is modelled honestly: the block
 * the processor computes from period p's mic block is PLAYED
 * during period p+1 (double-buffered stream), so every played
 * sample's secondary-path echo lands in a later mic block and is
 * never silently dropped. Divergence = any played |sample|
 * beyond `bound` (default 4.0, i.e. +12 dB over full scale) or a
 * non-finite sample. This evaluates the MEASUREMENT machinery
 * and, once a firmware period can run, the firmware loop; the
 * processor is supplied by the caller and labelled there.
 */
export function runClosedLoop(
  plant: Plant,
  ambient: ArrayLike<number>,
  programme: ArrayLike<number> | undefined,
  processor: (fbBlock: Float64Array, periodIndex: number) => ArrayLike<number>,
  bound = 4.0,
): { stable: boolean; periods: number; peakAbs: number; divergedAtPeriod: number | null } {
  const n = ambient.length;
  const periods = Math.floor(n / HARNESS_PERIOD);
  const driver = new Float64Array(n); // the PLAYED signal
  let pending: ArrayLike<number> | null = null;
  let peakAbs = 0;
  for (let p = 0; p < periods; p++) {
    const off = p * HARNESS_PERIOD;
    if (pending) {
      for (let i = 0; i < HARNESS_PERIOD; i++) {
        const v = pending[i] ?? 0;
        driver[off + i] = v;
        const a = Math.abs(v);
        if (!Number.isFinite(a)) return { stable: false, periods: p + 1, peakAbs: Infinity, divergedAtPeriod: p };
        if (a > peakAbs) peakAbs = a;
        if (a > bound) return { stable: false, periods: p + 1, peakAbs, divergedAtPeriod: p };
      }
    }
    const fbFull = fbMicSignal(plant, ambient, driver, programme);
    const fbBlock = fbFull.slice(off, off + HARNESS_PERIOD);
    pending = processor(fbBlock, p);
  }
  return { stable: true, periods, peakAbs, divergedAtPeriod: null };
}
