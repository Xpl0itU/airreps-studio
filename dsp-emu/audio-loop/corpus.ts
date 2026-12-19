/**
 * Fixed probe corpus for the audio optimisation loop
 * (docs/audio-optimisation-loop.md §2.3). Deterministic and seeded:
 * the same generator version produces the same samples bit-for-bit
 * on any IEEE-754 JS engine. The committed data files under
 * corpus-data/ are exactly this generator's output; the manifest
 * pins each probe's SHA-256 so any drift is a hard failure, not a
 * silent change of the measurement basis.
 *
 * All probes are mono float samples at the harness working rate
 * (48 kHz — a HARNESS PARAMETER; the firmware's sample rate is
 * UNPINNED, dsp-emu/docs/dsp-control-parameters.md §10.2).
 * `speech-synth` is a SYNTHETIC speech-like probe (harmonic stack
 * with a syllabic envelope), labelled as such everywhere: it is
 * not recorded speech, and metrics computed on it are
 * harness-relative only.
 */
import { createHash } from "node:crypto";
import { HARNESS_FS } from "./plant";

/** mulberry32: small deterministic PRNG, identical across engines. */
export function mulberry32(seed: number): () => number {
  let a = seed >>> 0;
  return () => {
    a = (a + 0x6d2b79f5) >>> 0;
    let t = a;
    t = Math.imul(t ^ (t >>> 15), t | 1);
    t ^= t + Math.imul(t ^ (t >>> 7), t | 61);
    return ((t ^ (t >>> 14)) >>> 0) / 4294967296;
  };
}

const dbToLin = (db: number) => Math.pow(10, db / 20);

function rms(x: ArrayLike<number>): number {
  let s = 0;
  for (let i = 0; i < x.length; i++) s += x[i] * x[i];
  return Math.sqrt(s / x.length);
}

function scaleToRms(x: Float64Array, targetDb: number): Float64Array {
  const cur = rms(x);
  const k = dbToLin(targetDb) / cur;
  for (let i = 0; i < x.length; i++) x[i] *= k;
  return x;
}

/** Approximate gaussian white noise from the seeded PRNG. */
function whiteNoise(seed: number, n: number, rmsDb: number): Float64Array {
  const rnd = mulberry32(seed);
  const x = new Float64Array(n);
  for (let i = 0; i < n; i++) x[i] = (rnd() + rnd() + rnd() + rnd() - 2) / 2;
  return scaleToRms(x, rmsDb);
}

export interface Probe {
  name: string;
  /** What the probe is for, per the loop spec §2.3. */
  role: string;
  samples: Float32Array;
}

function buildProbes(): Probe[] {
  const fs = HARNESS_FS;
  const probes: Probe[] = [];

  probes.push({ name: "silence", role: "idle noise floor / artefacts", samples: new Float32Array(4800) });

  probes.push({ name: "white-noise", role: "noise field, broadband ANC", samples: Float32Array.from(whiteNoise(0xA5A50001, fs, -20)) });

  { // pink noise: white through the Paul Kellet filter bank, seeded identically
    const rnd = mulberry32(0xA5A50002);
    const n = fs;
    const x = new Float64Array(n);
    let b0 = 0, b1 = 0, b2 = 0, b3 = 0, b4 = 0, b5 = 0, b6 = 0;
    for (let i = 0; i < n; i++) {
      const w = (rnd() + rnd() + rnd() + rnd() - 2) / 2;
      b0 = 0.99886 * b0 + w * 0.0555179;
      b1 = 0.99332 * b1 + w * 0.0750759;
      b2 = 0.96900 * b2 + w * 0.1538520;
      b3 = 0.86650 * b3 + w * 0.3104856;
      b4 = 0.55000 * b4 + w * 0.5329522;
      b5 = -0.7616 * b5 - w * 0.0168980;
      x[i] = (b0 + b1 + b2 + b3 + b4 + b5 + b6 + w * 0.5362) * 0.11;
      b6 = w * 0.115926;
    }
    scaleToRms(x, -20);
    probes.push({ name: "pink-noise", role: "noise field, ambient-scene stand-in", samples: Float32Array.from(x) });
  }

  { // 1 kHz tone
    const n = 4800;
    const x = new Float32Array(n);
    const a = dbToLin(-12);
    for (let i = 0; i < n; i++) x[i] = a * Math.sin((2 * Math.PI * 1000 * i) / fs);
    probes.push({ name: "tone-1k", role: "per-band transfer measurement", samples: x });
  }

  { // logarithmic sweep 20 Hz -> 16 kHz
    const n = fs;
    const x = new Float32Array(n);
    const a = dbToLin(-12);
    const f0 = 20, f1 = 16000, T = n / fs;
    const k = Math.log(f1 / f0);
    for (let i = 0; i < n; i++) {
      const t = i / fs;
      const phase = 2 * Math.PI * ((f0 * T) / k) * (Math.exp((k * t) / T) - 1);
      x[i] = a * Math.sin(phase);
    }
    probes.push({ name: "sweep", role: "per-band transfer measurement", samples: x });
  }

  { // level step: -40 dBFS RMS noise, stepping to -10 dBFS at the midpoint.
    // The loud half is peak-capped at 0.9899 (a DAC cannot exceed
    // full scale; the margin absorbs float32 rounding so the stored
    // peak is strictly under 0.99); its true RMS lands a fraction
    // under -10 dB and is what the manifest records — measured,
    // not assumed.
    const lo = whiteNoise(0xA5A50003, fs / 2, -40);
    const hi = whiteNoise(0xA5A50004, fs / 2, -10);
    let hiPeak = 0;
    for (let i = 0; i < hi.length; i++) hiPeak = Math.max(hiPeak, Math.abs(hi[i]));
    if (hiPeak > 0.9899) for (let i = 0; i < hi.length; i++) hi[i] *= 0.9899 / hiPeak;
    const x = new Float32Array(fs);
    x.set(Float32Array.from(lo), 0);
    x.set(Float32Array.from(hi), fs / 2);
    probes.push({ name: "level-step", role: "Adaptive response / transient stability", samples: x });
  }

  { // onset: 100 ms silence, then a 2 kHz burst (latency reference)
    const x = new Float32Array(9600);
    const a = dbToLin(-12);
    for (let i = 4800; i < 9600; i++) x[i] = a * Math.sin((2 * Math.PI * 2000 * (i - 4800)) / fs);
    probes.push({ name: "onset", role: "detection-latency reference (burst at sample 4800)", samples: x });
  }

  { // SYNTHETIC speech-like probe: 120 Hz harmonic stack, syllabic envelope
    const n = fs;
    const x = new Float64Array(n);
    const rnd = mulberry32(0xA5A50005);
    // Deterministic syllable pattern: bursts of ~120 ms with ~60 ms gaps.
    const syllables: Array<[number, number]> = [];
    let t = 0;
    while (t < n) {
      const len = Math.floor((0.09 + rnd() * 0.06) * fs);
      syllables.push([t, Math.min(n, t + len)]);
      t += len + Math.floor((0.04 + rnd() * 0.04) * fs);
    }
    let lp = 0;
    for (let i = 0; i < n; i++) {
      let v = 0;
      const inSyllable = syllables.some(([s, e]) => i >= s && i < e);
      if (inSyllable) {
        for (let h = 1; h <= 12; h++) v += Math.sin((2 * Math.PI * 120 * h * i) / fs + 0.3 * h) / (h * h);
        const env = Math.min(1, Math.min(i - (syllables.find(([s, e]) => i >= s && i < e)?.[0] ?? i), 240) / 240);
        v *= env;
      }
      lp += 0.25 * (v - lp); // crude band shaping
      x[i] = lp;
    }
    scaleToRms(x, -23);
    probes.push({ name: "speech-synth", role: "SYNTHETIC speech-like probe (not recorded speech): conversation-awareness / ENC", samples: Float32Array.from(x) });
  }

  return probes;
}

let cache: Probe[] | null = null;

/** The full probe set, generated deterministically in memory. */
export function generateCorpus(): Probe[] {
  if (!cache) cache = buildProbes();
  return cache;
}

export function probeByName(name: string): Probe {
  const p = generateCorpus().find((q) => q.name === name);
  if (!p) throw new Error(`corpus: no probe named ${name}`);
  return p;
}

export function sha256OfSamples(samples: Float32Array): string {
  const buf = Buffer.from(samples.buffer, samples.byteOffset, samples.byteLength);
  return createHash("sha256").update(buf).digest("hex");
}

export interface CorpusManifestEntry {
  name: string;
  role: string;
  samples: number;
  sha256: string;
  peak: number;
  rms: number;
}

export function corpusManifest(): CorpusManifestEntry[] {
  return generateCorpus().map((p) => {
    let peak = 0;
    for (let i = 0; i < p.samples.length; i++) peak = Math.max(peak, Math.abs(p.samples[i]));
    return {
      name: p.name,
      role: p.role,
      samples: p.samples.length,
      sha256: sha256OfSamples(p.samples),
      peak,
      rms: rms(p.samples),
    };
  });
}

/** Corpus identity: one hash over the ordered per-probe hashes. */
export function corpusId(): string {
  const h = createHash("sha256");
  for (const e of corpusManifest()) h.update(`${e.name}:${e.sha256}\n`);
  return h.digest("hex");
}
