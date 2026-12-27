import { describe, expect, it } from "vitest";
import { crc16Ccitt, type HuilianCustomEqCapabilities } from "./huilian";
import { bandsFor, buildHuilianEq, parseHuilianEq } from "./huilianEq";
import { fourteenBands, FIXED_BANDS } from "../testing/fixedBands";
import { CURATED_PRESETS, computeFrequencyResponse, createDefaultBands, type EqBand } from "./peq";

/** What a Pro 3 V7 answers to `C0 92` (AR-BC4D42): 14 bands, and only gains can change. */
const caps: HuilianCustomEqCapabilities = FIXED_BANDS;
const curve = (gains: readonly number[]): EqBand[] => createDefaultBands().map((b, i) => ({ ...b, gain: gains[i] }));
const layout = parseHuilianEq(fourteenBands(), caps).layout!;

describe("earbuds with fixed bands", () => {
  it("say where their bands are, in the file they come with", () => {
    const { config } = parseHuilianEq(fourteenBands({ 0: -3.7, 7: -0.41 }), caps);
    expect(layout.bands.map((b) => b.freq)).toEqual([
      25, 50, 75, 150, 300, 600, 1000, 2000, 3000, 6000, 8000, 10000, 12000, 16000,
    ]);
    expect(config!.bands).toHaveLength(14);
    expect(config!.bands[0].gain).toBeCloseTo(-3.7);
    // The kind of filter is 0 for all of them, which would be fourteen low shelves.
    expect(new Set(config!.bands.map((b) => b.type))).toEqual(new Set(["peaking"]));
  });

  it("get every value back that they had, with new gains", () => {
    const { bands } = bandsFor(curve(CURATED_PRESETS[1].gains), caps, layout);
    const file = buildHuilianEq({ preGain: 0, bands }, caps, layout);
    const before = fourteenBands();
    expect(file.length).toBe(before.length);
    expect(new TextDecoder().decode(file.subarray(0, 4))).toBe("UDEQ");
    expect(file.subarray(4, 12)).toEqual(before.subarray(4, 12));
    const view = new DataView(file.buffer);
    expect(view.getUint16(12, true)).toBe(crc16Ccitt(0xffff, file.subarray(0, 12)));
    expect(view.getUint16(14, true)).toBe(crc16Ccitt(0xffff, file.subarray(16)));
    for (let at = 16; at < file.length; at += 8) {
      expect(file.subarray(at, at + 4)).toEqual(before.subarray(at, at + 4));
      if (file[at + 1] !== 2) expect(file.subarray(at + 4, at + 8)).toEqual(before.subarray(at + 4, at + 8));
    }
  });

  it.each(CURATED_PRESETS.map(({ id, gains }) => [id, gains] as const))("come close to %s", (_, gains) => {
    const wanted = curve(gains);
    const { bands, errorDb } = bandsFor(wanted, caps, layout);
    expect(bands).toHaveLength(14);
    expect(errorDb).toBeLessThan(1.5);
    for (const b of bands) expect(Math.abs(b.gain)).toBeLessThanOrEqual(12);
    // Neighbours don't fight each other with opposite gains.
    const most = Math.max(...gains.map(Math.abs));
    expect(Math.max(...bands.map((b) => Math.abs(b.gain)))).toBeLessThanOrEqual(most + 4);
    const at = [40, 100, 400, 1000, 4000, 12000];
    const [a, b] = [computeFrequencyResponse(wanted, at), computeFrequencyResponse(bands, at)];
    a.forEach((v, i) => expect(Math.abs(v - b[i])).toBeLessThan(1.5));
  });

  it("stay flat for a flat curve, all fourteen of them", () => {
    const { bands, errorDb } = bandsFor(createDefaultBands(), caps, layout);
    expect(bands.map((b) => b.gain)).toEqual(Array(14).fill(0));
    expect(errorDb).toBe(0);
  });

  // The first 64 bytes of a ten-band SLEQ file over the earbuds' own one: what AR-BC4D42 was left with.
  it("are found again in a file a save damaged", () => {
    const half = fourteenBands();
    half.set(
      Uint8Array.from(
        ("534c45510201000010000a00af481cd3" + "00020000cdcc6cc0" + "00020100cdcc6cc0" + "00020200000040c0" +
          "000203006666a6bf" + "0002040000000000" + "0002050000000000").match(/../g)!,
        (h) => parseInt(h, 16),
      ),
    );
    const found = parseHuilianEq(half, caps);
    expect(found.config).toBeNull();
    expect(found.layout!.bands.map((b) => b.freq)).toEqual(layout.bands.map((b) => b.freq));
    expect(found.layout!.kinds).toEqual(layout.kinds);
  });
});

describe("earbuds whose bands can move", () => {
  const free: HuilianCustomEqCapabilities = { ...caps, paramTypes: [0, 1, 2] };

  it("take the curve as it is, and the bands it doesn't need are flat", () => {
    const wanted = curve(CURATED_PRESETS[1].gains);
    const { bands, errorDb } = bandsFor(wanted, free, layout);
    expect(bands.slice(0, 10)).toEqual(wanted);
    expect(bands.slice(10).map((b) => b.gain)).toEqual([0, 0, 0, 0]);
    expect(errorDb).toBe(0);
  });
});

it("reads nothing from something else", () => {
  expect(parseHuilianEq(new Uint8Array(464), caps)).toEqual({ config: null, layout: null });
  expect(parseHuilianEq(new Uint8Array(3), caps)).toEqual({ config: null, layout: null });
});
