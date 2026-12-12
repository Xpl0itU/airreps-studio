/**
 * Tests for the ANC audition MODEL (ancModel.ts). This is a listening model,
 * not firmware DSP output — the tests pin the model's math, not any claim
 * about real buds.
 */
import { describe, expect, it } from "vitest";
import { DEFAULT_ANC_MODEL, ancGainDb, auditionBandGains, encodeWavPcm16, type AncModelOptions } from "./ancModel";

const NO_SHELF: AncModelOptions = { ...DEFAULT_ANC_MODEL, bassShelfDb: 0 };

describe("ANC audition model — attenuation curve", () => {
  it("holds the full plateau at and below plateauHz (exact, shelf off)", () => {
    expect(ancGainDb(20, NO_SHELF)).toBe(-25);
    expect(ancGainDb(50, NO_SHELF)).toBe(-25);
    expect(ancGainDb(100, NO_SHELF)).toBe(-25);
  });

  it("tapers log-linearly to 0 dB at the cutoff and stays 0 above it", () => {
    // Geometric midpoint of 100..3000 Hz = ~548 Hz → half the plateau.
    expect(ancGainDb(Math.sqrt(100 * 3000), NO_SHELF)).toBeCloseTo(-12.5, 6);
    expect(ancGainDb(3000, NO_SHELF)).toBeCloseTo(0, 9);
    expect(ancGainDb(4000, NO_SHELF)).toBe(0);
    expect(ancGainDb(16000, NO_SHELF)).toBe(0);
  });

  it("attenuation decreases monotonically across the taper band", () => {
    const gains = [150, 300, 600, 1200, 2400].map((f) => ancGainDb(f, NO_SHELF));
    for (let i = 1; i < gains.length; i++) expect(gains[i]).toBeGreaterThan(gains[i - 1]);
    expect(gains.every((g) => g < 0)).toBe(true);
  });

  it("matches the typical ANC profile shape: strong lows, ~nothing by 2–4 kHz", () => {
    expect(ancGainDb(125, NO_SHELF)).toBeLessThan(-20);
    expect(ancGainDb(2000, NO_SHELF)).toBeGreaterThan(-6);
    expect(ancGainDb(2000, NO_SHELF)).toBeLessThan(0);
  });

  it("bass shelf adds a slight low-end presence that fades by ~4× its corner", () => {
    const withShelf = ancGainDb(50, DEFAULT_ANC_MODEL);
    expect(withShelf).toBeGreaterThan(-25); // shelf lifts the deep bass a little
    expect(withShelf).toBeLessThan(-23.5);
    // By 600 Hz (4× 150) the shelf contributes < 0.1 dB.
    expect(ancGainDb(600, DEFAULT_ANC_MODEL) - ancGainDb(600, NO_SHELF)).toBeLessThan(0.1);
    expect(ancGainDb(600, DEFAULT_ANC_MODEL) - ancGainDb(600, NO_SHELF)).toBeGreaterThan(0);
  });

  it("disabled model is exactly 0 dB everywhere", () => {
    const off: AncModelOptions = { ...DEFAULT_ANC_MODEL, enabled: false };
    for (const f of [20, 100, 500, 1000, 3000, 12000]) expect(ancGainDb(f, off)).toBe(0);
  });

  it("audition band gains sample the same curve at the 10 band frequencies", () => {
    const bands = auditionBandGains(NO_SHELF);
    expect(bands.length).toBe(10);
    for (const b of bands) expect(b.gainDb).toBe(ancGainDb(b.freq, NO_SHELF));
    expect(bands[0].gainDb).toBe(-25); // 31 Hz
    expect(bands[9].gainDb).toBe(0); // 16 kHz
  });
});

describe("encodeWavPcm16", () => {
  it("writes a canonical WAV header and interleaved samples", () => {
    const wav = encodeWavPcm16([new Float32Array([0, 0.5, -1, 1]), new Float32Array([0.25, -0.25, 0, 0])], 48000);
    expect(wav.length).toBe(44 + 4 * 2 * 2);
    const ascii = (o: number, n: number) => String.fromCharCode(...wav.subarray(o, o + n));
    expect(ascii(0, 4)).toBe("RIFF");
    expect(ascii(8, 4)).toBe("WAVE");
    expect(ascii(36, 4)).toBe("data");
    const dv = new DataView(wav.buffer);
    expect(dv.getUint32(24, true)).toBe(48000);
    expect(dv.getUint16(22, true)).toBe(2);
    expect(dv.getUint32(40, true)).toBe(16);
    // Frame 1: L=0.5 → 16384 (0.5 × 0x7FFF rounded), R=-0.25 → -8192.
    expect(dv.getInt16(44 + 4, true)).toBe(16384);
    expect(dv.getInt16(44 + 6, true)).toBe(-8192);
    // Clamping: -1 → -32768, +1 → 32767.
    expect(dv.getInt16(44 + 8, true)).toBe(-32768);
    expect(dv.getInt16(44 + 12, true)).toBe(32767);
  });
});
