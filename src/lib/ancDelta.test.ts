import { describe, expect, it } from "vitest";
import {
  ANC_DELTA_NVKEY_BASE,
  ancDeltaNvkey,
  clampAncDeltaDb,
  clampPassthruDeltaDb,
  encodeAncDeltaRecord,
  parseAncDeltaRecord,
  type AncDelta,
} from "./ancDelta";

const base: AncDelta = {
  slot: 1,
  sealModelVersion: 7,
  enabled: true,
  ancDeltaDb: -1.25,
  passthruDeltaDb: 2.5,
};

describe("ancDelta NVKEY ids", () => {
  it("maps slots 0..3 to 0xFC23..0xFC26", () => {
    expect(ANC_DELTA_NVKEY_BASE).toBe(0xfc23);
    expect([0, 1, 2, 3].map(ancDeltaNvkey)).toEqual([0xfc23, 0xfc24, 0xfc25, 0xfc26]);
    expect(() => ancDeltaNvkey(4)).toThrow();
    expect(() => ancDeltaNvkey(-1)).toThrow();
  });
});

describe("ancDelta clamps", () => {
  it("clamps ANC to -6..+3 dB and PassThru to -6..+6 dB", () => {
    expect(clampAncDeltaDb(-9)).toBe(-6);
    expect(clampAncDeltaDb(4.2)).toBe(3);
    expect(clampAncDeltaDb(1.234)).toBe(1.23);
    expect(clampPassthruDeltaDb(-9)).toBe(-6);
    expect(clampPassthruDeltaDb(9)).toBe(6);
    expect(clampPassthruDeltaDb(-2.344)).toBe(-2.34);
  });
});

describe("ancDelta record round-trip", () => {
  it("round-trips every field including the PA-13 seal byte", () => {
    const raw = encodeAncDeltaRecord(base);
    expect(raw.length).toBe(16);
    expect(parseAncDeltaRecord(raw, 1)).toEqual(base);
  });

  it("clamps out-of-range deltas at encode time", () => {
    const raw = encodeAncDeltaRecord({ ...base, ancDeltaDb: 12, passthruDeltaDb: -12 });
    const parsed = parseAncDeltaRecord(raw, 1);
    expect(parsed.ancDeltaDb).toBe(3);
    expect(parsed.passthruDeltaDb).toBe(-6);
  });

  it("rejects a bad checksum", () => {
    const raw = encodeAncDeltaRecord(base);
    raw[8] ^= 0xff;
    expect(() => parseAncDeltaRecord(raw, 1)).toThrow(/checksum/);
  });

  it("rejects a stale content version", () => {
    const raw = encodeAncDeltaRecord(base);
    raw[3] = 2;
    // byte 3 is odd-indexed: fix the odd checksum byte so only
    // the version is wrong
    raw[15] = (raw[15] + 1) & 0xff;
    expect(() => parseAncDeltaRecord(raw, 1)).toThrow(/stale content version/);
  });

  it("rejects a slot mismatch and a short record", () => {
    const raw = encodeAncDeltaRecord(base);
    expect(() => parseAncDeltaRecord(raw, 2)).toThrow(/slot/);
    expect(() => parseAncDeltaRecord(raw.subarray(0, 12), 1)).toThrow(/16/);
  });

  it("keeps a disabled record parseable but flagged off", () => {
    const raw = encodeAncDeltaRecord({ ...base, enabled: false });
    expect(parseAncDeltaRecord(raw, 1).enabled).toBe(false);
  });
});
