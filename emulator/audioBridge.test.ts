import { describe, expect, it } from "vitest";
import {
  FirmwareAncProcessor,
  measureAnc,
  parseWav,
  toFrames,
  transientLeakageDb,
  type AncProcessor,
} from "./audioBridge";

function makeWav(samples: Float32Array, channels = 1, sampleRate = 48000): Uint8Array {
  const blockAlign = channels * 2;
  const dataSize = samples.length * 2;
  const buf = new Uint8Array(44 + dataSize);
  const dv = new DataView(buf.buffer);
  const wstr = (off: number, s: string) => { for (let i = 0; i < s.length; i++) dv.setUint8(off + i, s.charCodeAt(i)); };
  wstr(0, "RIFF"); dv.setUint32(4, 36 + dataSize, true); wstr(8, "WAVE");
  wstr(12, "fmt "); dv.setUint32(16, 16, true); dv.setUint16(20, 1, true);
  dv.setUint16(22, channels, true); dv.setUint32(24, sampleRate, true);
  dv.setUint32(28, sampleRate * blockAlign, true); dv.setUint16(32, blockAlign, true);
  dv.setUint16(34, 16, true); wstr(36, "data"); dv.setUint32(40, dataSize, true);
  for (let i = 0; i < samples.length; i++) {
    dv.setInt16(44 + i * 2, Math.round(Math.max(-1, Math.min(1, samples[i])) * 32767), true);
  }
  return buf;
}

const sine = (n: number, freq: number, sr = 48000) =>
  Float32Array.from({ length: n }, (_, i) => 0.5 * Math.sin((2 * Math.PI * freq * i) / sr));

const OPTS = { sampleRate: 48000, frameSize: 32, processorClockHz: 416_000_000 };

describe("audio bridge (Phase 1)", () => {
  it("round-trips a WAV and maps channels to FF/FB frames", () => {
    const n = 4800;
    const inter = new Float32Array(n * 2);
    const a = sine(n, 1000), b = sine(n, 500);
    for (let i = 0; i < n; i++) { inter[2 * i] = a[i]; inter[2 * i + 1] = b[i]; }
    const wav = parseWav(makeWav(inter, 2));
    expect(wav.sampleRate).toBe(48000);
    expect(wav.channels).toBe(2);
    const frames = toFrames(wav, 32);
    expect(frames.length).toBe(n / 32);
    expect(frames[0].ff.length).toBe(32);
    expect(frames[0].ff[10]).toBeCloseTo(a[10], 2);
    expect(frames[0].fb[10]).toBeCloseTo(b[10], 2);
  });

  it("measures strong attenuation for a perfect-cancellation processor", () => {
    // Short signal: the bridge's band analysis is a direct DFT.
    const sig = sine(2400, 1000);
    const wav = parseWav(makeWav(sig, 1));
    // The bridge applies anti-noise to the NEXT frame (one frame of
    // chain latency, §7), so a perfect processor predicts: it emits
    // the negation of the upcoming frame, not of the current one.
    const perfect: AncProcessor = {
      name: "perfect-predictive",
      process: (f) => {
        const start = (f.frameIndex + 1) * 32;
        const antiNoise = new Float32Array(32);
        for (let i = 0; i < 32; i++) antiNoise[i] = -(sig[start + i] ?? 0);
        return { antiNoise, cyclesUsed: 1000 };
      },
    };
    const m = measureAnc(toFrames(wav, 32), perfect, OPTS);
    expect(m.framesOnTime).toBe(75);
    expect(m.framesOverrun).toBe(0);
    // Only the first frame leaks (nothing emitted for it yet).
    const overallDb = 20 * Math.log10(m.inputRms / m.residualRms);
    expect(overallDb).toBeGreaterThan(15);
    const band = m.perBandAttenuationDb.find((b) => b.band === "1-2 kHz")!;
    expect(band.db).toBeGreaterThan(15);
  }, 30_000);

  it("drops anti-noise and counts overruns for a deadline-missing processor", () => {
    const wav = parseWav(makeWav(sine(2400, 1000), 1));
    // Frame budget at 48 kHz / 32 samples / 416 MHz = 277,333 cycles.
    const slow: AncProcessor = {
      name: "slow",
      process: (f) => ({ antiNoise: Float32Array.from(f.fb, (v) => -v), cyclesUsed: 300_000 }),
    };
    const m = measureAnc(toFrames(wav, 32), slow, OPTS);
    expect(m.framesOnTime).toBe(0);
    expect(m.framesOverrun).toBe(75);
    // Every frame dropped -> no attenuation at all (fail-faithful artefact).
    expect(m.residualRms).toBeCloseTo(m.inputRms, 5);
  }, 30_000);

  it("quantifies transient leakage shrinking over longer windows", () => {
    const sr = 48000;
    const input = new Float32Array(sr);
    for (let i = 0; i < 2000; i++) input[4800 + i] = Math.exp(-i / 300) * (i % 2 ? 1 : -1) * 0.8;
    // Residual: first 40 samples after onset leak fully, then ~-26 dB.
    const residual = Float32Array.from(input, (v, i) => (i >= 4800 && i < 4840 ? v : v * 0.05));
    const leak1ms = transientLeakageDb(input, residual, 4800, 48);
    const leak20ms = transientLeakageDb(input, residual, 4800, 960);
    expect(leak1ms).toBeGreaterThan(-6);
    expect(leak20ms).toBeLessThan(leak1ms - 4.5);
  });

  it("firmware processor fails honestly instead of substituting a model", () => {
    const p = new FirmwareAncProcessor();
    expect(p.name).toContain("per-frame process blocked");
    expect(() => p.process({ ff: new Float32Array(32), fb: new Float32Array(32), frameIndex: 0 }))
      .toThrowError(/not yet reachable/);
  });
});
