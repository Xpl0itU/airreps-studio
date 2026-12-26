import { describe, expect, it } from "vitest";
import { computeFrequencyResponse, createDefaultBands } from "./peq";
import {
  MAX_EQ_IMPORT_CHARS,
  MAX_SOUND_NAME,
  cleanSoundName,
  decodeEqFile,
  decodeEqImport,
  decodeSound,
  encodeSound,
  type SharedSound,
} from "./eqShare";

const v1 = (json: unknown) => "AIRREPS-EQ1:" + btoa(JSON.stringify(json));
const v2 = (json: unknown) =>
  "2." + btoa(JSON.stringify(json)).replace(/\+/g, "-").replace(/\//g, "_").replace(/=+$/, "");
const BALANCED = createDefaultBands([2, 1, 0, -1, 0, 0, 1, 1, 0, 0]);

describe("sounds as a link", () => {
  const sound: SharedSound = { name: "Late night 深夜", bands: BALANCED, onTop: true, madeOn: "pro3-v7-tb" };

  it("comes back the same", () => {
    const code = encodeSound(sound);
    expect(code).toMatch(/^2\.[\w-]+$/);
    expect(code.length).toBeLessThan(180);
    expect(decodeSound(code)).toEqual(sound);
  });

  it("keeps frequency, Q, type and switched-off bands", () => {
    const bands = BALANCED.map((b, i) =>
      i === 3 ? { ...b, freq: 317, q: 2.35, gain: -4.5 } : i === 0 ? { ...b, type: "lowshelf" as const, q: 0.71 } : i === 9 ? { ...b, enabled: false } : b,
    );
    expect(decodeSound(encodeSound({ ...sound, bands, onTop: null, madeOn: null }))).toEqual({
      ...sound, bands, onTop: null, madeOn: null,
    });
  });

  it("of Studio 1 takes the place of the earbuds' own sound, as every curve did then", () => {
    expect(decodeSound(v1({ v: 1, n: "Old", b: [[1000, 2, 1, 1]] })).onTop).toBe(false);
  });

  it("is found in a link and in a message around it", () => {
    const code = encodeSound(sound);
    expect(decodeSound(`https://example.org/#eq=${code}`).name).toBe(sound.name);
    expect(decodeEqImport(`try this https://example.org/?lang=en#eq=${code} on your Pro 3`).name).toBe(sound.name);
    expect(decodeSound(`mine: ${v1({ v: 1, n: "Old", b: [[1000, 2, 1, 1]] })} enjoy`).name).toBe("Old");
  });

  const wrapped = (link: string) => [
    `${link}.`,
    `${link}, nice`,
    `<${link}>`,
    `(${link})`,
    `[Bass](${link}).`,
    `"${link}"`,
    `试试${link}。很好`,
  ];

  it("is found with a full stop or a bracket right after it", () => {
    for (const text of wrapped(`https://example.org/#eq=${encodeSound(sound)}`)) expect(decodeEqImport(text).name, text).toBe(sound.name);
    for (const text of wrapped(v1({ v: 1, n: "Old", b: [[1000, 2, 1, 1]] }))) expect(decodeEqImport(text).name, text).toBe("Old");
    const damaged = encodeSound(sound).replace(/(.{40})./, "$1.");
    expect(() => decodeEqImport(`https://example.org/#eq=${damaged}`)).toThrow(/incomplete/i);
  });

  it("is told apart from the link of a setup", () => {
    expect(() => decodeEqImport("Try https://example.org/#setup=1.abc")).toThrow(/for a setup/);
  });

  it.each([
    ["cut off", encodeSound(sound).slice(0, 40)],
    ["not JSON", "2.AAAA"],
    ["no gains", v2({ n: "x" })],
    ["too many bands", v2({ g: Array(11).fill(0) })],
    ["no bands", v2({ g: [] })],
    ["gains that aren't numbers", v2({ g: [1, "2", null] })],
    ["a list", v2([1, 2])],
    ["old code with a broken row", v1({ b: [null] })],
    ["far too long", "2." + "A".repeat(5000)],
  ])("refuses a code that is %s", (_, code) => {
    expect(() => decodeSound(code)).toThrow(/incomplete/i);
  });

  it("keeps values inside what the earbuds take", () => {
    const { bands } = decodeSound(v2({ g: [900, -900], x: [[0, 5, 99999, 7, 1]] }));
    expect(bands[0]).toEqual({ freq: 20, gain: 12, q: 10, type: "peaking", enabled: true });
    expect(bands[1].gain).toBe(-12);
  });

  it("treats a name as one line of plain text", () => {
    expect(cleanSoundName("  a\u202Eb\nc\u0000 ")).toBe("a b c");
    expect(cleanSoundName({ n: 1 })).toBe("");
    expect([...cleanSoundName("🎧".repeat(80))]).toHaveLength(MAX_SOUND_NAME);
    expect(decodeSound(v2({ n: 42, g: [0], m: "<b>x</b>" }))).toMatchObject({ name: "", madeOn: null });
  });

  it("keeps names whole that are made of joined characters", () => {
    const family = "\u{1F468}\u200D\u{1F469}\u200D\u{1F467}";
    for (const name of [
      `${family} Family`,
      "\u{1F3C3}\u200D\u2642\uFE0F run",
      "\u{1F3CB}\u{1F3FD}\u200D\u2640\uFE0F Gym",
      "\u{1F3F3}\uFE0F\u200D\u{1F308}",
      "\u2764\uFE0F\u200D\u{1F525}",
      "\u0645\u06CC\u200C\u062E\u0648\u0627\u0647\u0645",
    ]) {
      expect(cleanSoundName(name)).toBe(name);
      expect(decodeSound(encodeSound({ ...sound, name })).name).toBe(name);
    }
    expect(cleanSoundName("\u200D\u200C\u200D")).toBe("");
    expect(cleanSoundName("Rock\u200D")).toBe("Rock");
    // The cut leaves no joiner behind, so reading a stored name again changes nothing.
    const long = cleanSoundName(family.repeat(12));
    expect([...long].length).toBeLessThanOrEqual(MAX_SOUND_NAME);
    expect(cleanSoundName(long)).toBe(long);
    expect(long.endsWith("\u200D")).toBe(false);
  });
});

describe("files of other equalizer apps", () => {
  it("parses standard Squiglink / AutoEQ ParametricEQ output including Preamp and shelves", () => {
    const sample = `
# Apple AirPods Pro 2 (Harman 2019)
Preamp: -4.6 dB
Filter 1: ON LSC Fc 105 Hz Gain 3.5 dB Q 0.71
Filter 2: ON PK Fc 250 Hz Gain -1.8 dB Q 1.40
Filter 3: ON PK Fc 1800 Hz Gain +2.4 dB Q 2.10
Filter 4: OFF PK Fc 4000 Hz Gain 1.0 dB Q 3.00
Filter 5: ON HSC Fc 9500 Hz Gain -1.5 dB Q 0.70
`;
    const res = decodeEqFile(sample);
    expect(res.source).toBe("file");
    expect(res.name).toBe("Apple AirPods Pro 2 (Harman 2019");
    expect(res.preampDb).toBe(-4.6);
    expect(res.redrawnFrom).toBeNull();
    expect(res.skipped).toBe(0);
    expect(res.bands).toEqual([
      { freq: 105, gain: 3.5, q: 0.71, type: "lowshelf", enabled: true },
      { freq: 250, gain: -1.8, q: 1.4, type: "peaking", enabled: true },
      { freq: 1800, gain: 2.4, q: 2.1, type: "peaking", enabled: true },
      { freq: 4000, gain: 1.0, q: 3.0, type: "peaking", enabled: false },
      { freq: 9500, gain: -1.5, q: 0.7, type: "highshelf", enabled: true },
    ]);
  });

  it("handles Peace / European decimal commas, LS/HS without Q, None slots, and filename fallback", () => {
    const peaceExport = `
Preamp: -2,5 dB
Filter: ON LS 6dB Fc 80Hz Gain 4,2dB
Filter 2: ON PEQ Fc 500 Hz Gain -1,5 dB Q 1,41
Filter 3: ON HS Fc 10000 Hz Gain -2,0 dB
Filter 4: ON None
Filter 5: ON LPQ Fc 18000 Hz Q 0.71
`;
    const res = decodeEqFile(peaceExport, "V5_3_TB_ParametricEQ.txt");
    expect(res.name).toBe("V5 3 TB");
    expect(res.preampDb).toBe(-2.5);
    expect(res.skipped).toBe(1);
    expect(res.bands).toEqual([
      { freq: 80, gain: 4.2, q: 0.71, type: "lowshelf", enabled: true },
      { freq: 500, gain: -1.5, q: 1.41, type: "peaking", enabled: true },
      { freq: 10000, gain: -2.0, q: 0.71, type: "highshelf", enabled: true },
    ]);
  });

  it("redraws a file with more filters than fit, and drops only what is switched off", () => {
    const line = (i: number, on: string, hz: number, db: number) => `Filter ${i}: ${on} PK Fc ${hz} Hz Gain ${db} dB Q 1.41`;
    const filters = Array.from({ length: 11 }, (_, i) => line(i + 1, "ON", 60 * 1.7 ** i, (i - 5) * 0.6));
    const res = decodeEqFile([line(12, "OFF", 30, 1), ...filters].join("\n"));
    expect(res.bands).toHaveLength(10);
    expect(res.redrawnFrom).toBe(11);
    const freqs = [60, 100, 300, 1000, 3000, 8000, 15000];
    const wanted = computeFrequencyResponse(
      Array.from({ length: 11 }, (_, i) => ({ freq: 60 * 1.7 ** i, gain: (i - 5) * 0.6, q: 1.41, type: "peaking", enabled: true })),
      freqs,
    );
    const got = computeFrequencyResponse(res.bands, freqs);
    const level = got[3] - wanted[3];
    got.forEach((v, i) => expect(Math.abs(v - level - wanted[i])).toBeLessThan(0.6));

    const nine = decodeEqFile([line(1, "OFF", 30, 1), line(2, "OFF", 40, 1), ...filters.slice(0, 9)].join("\n"));
    expect(nine.redrawnFrom).toBeNull();
    expect(nine.bands.filter((b) => b.enabled)).toHaveLength(9);
    expect(nine.bands).toHaveLength(10);
  });

  it("draws a GraphicEQ line as a curve", () => {
    const res = decodeEqFile("GraphicEQ: 20 -2.0; 60 -1; 100 0.0; 250 1.5; 1000 0; 3000 -3; 8000 1; 20000 -4", "Some_IEM GraphicEQ.txt");
    expect(res).toMatchObject({ name: "Some IEM", redrawnFrom: 8 });
    const [a, b, c] = computeFrequencyResponse(res.bands, [250, 1000, 3000]);
    expect(a - b).toBeCloseTo(1.5, 0);
    expect(b - c).toBeCloseTo(3, 0);
  });

  it("clamps out-of-range frequency, gain, and Q values safely", () => {
    const extreme = `
Filter 1: ON PK Fc 5 Hz Gain 25 dB Q 0.05
Filter 2: ON PK Fc 35000 Hz Gain -24 dB Q 50
`;
    const res = decodeEqFile(extreme);
    expect(res.bands).toEqual([
      { freq: 20, gain: 12, q: 0.3, type: "peaking", enabled: true },
      { freq: 20000, gain: -12, q: 10, type: "peaking", enabled: true },
    ]);
  });

  it("tells Studio's codes and files apart", () => {
    const fromCode = decodeEqImport(encodeSound({ name: "Balanced", bands: BALANCED, onTop: false, madeOn: null }), "ignored.txt");
    expect(fromCode).toMatchObject({ source: "studio", name: "Balanced", onTop: false, preampDb: null });
    const fromFile = decodeEqImport("Filter 1: ON PK Fc 1000 Hz Gain 2.0 dB Q 1.41");
    expect(fromFile).toMatchObject({ source: "file", onTop: null });
    expect(fromFile.bands).toHaveLength(1);
  });

  it("supports kHz units, leading-dot decimals, BW Oct conversion, and hyphenated model names", () => {
    const sample = `
Preamp: -.5 dB
Filter 1: ON PK Fc 1.5 kHz Gain -.5 dB Q .71
Filter 2: ON PK Fc 4kHz Gain +2.0 dB BW Oct 0.5
`;
    const res = decodeEqFile(sample, "Sony_WF-1000XM5_ParametricEQ.txt");
    expect(res.name).toBe("Sony WF-1000XM5");
    expect(res.preampDb).toBe(-0.5);
    expect(res.bands).toEqual([
      { freq: 1500, gain: -0.5, q: 0.71, type: "peaking", enabled: true },
      { freq: 4000, gain: 2.0, q: 2.87, type: "peaking", enabled: true },
    ]);
  });

  it("handles huge BW Oct values without producing NaN and rejects oversized inputs", () => {
    const res = decodeEqFile(
      "Filter 1: ON PK Fc 1000 Hz Gain 2.0 dB BW Oct 2000 # extreme bandwidth",
    );
    expect(Number.isFinite(res.bands[0].q)).toBe(true);
    expect(res.bands[0].q).toBe(1.41);

    expect(() => decodeEqImport(" ".repeat(MAX_EQ_IMPORT_CHARS + 1))).toThrow(/too long/i);
  });

  it("says what is wrong with a file it can't use", () => {
    expect(() => decodeEqFile("Filter 1: ON LPQ Fc 18000 Hz Q 0.71")).toThrow(/filter types/i);
    expect(() => decodeEqFile("GraphicEQ: 25")).toThrow(/can’t read/i);
    expect(() => decodeEqFile("not an eq file")).toThrow(/can’t read/i);
  });
});
