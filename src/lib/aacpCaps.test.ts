import { describe, expect, it } from "vitest";
import {
  AACP_CAPS_FLAGS,
  AACP_CAPS_FLAGS_DEFAULT,
  AACP_CAPS_FLAGS_KNOWN,
  AACP_CAPS_FLAGS_TRIM_TO_SERVICED_SET,
  AACP_CAPS_FLAG_CASE_TONE_ENABLE,
  AACP_CAPS_FLAG_CASE_TONE_VOLUME,
  AACP_CAPS_FLAG_TRIM_TO_SERVICED,
  AACP_SERVICED_CONTROL_IDS,
  AACP_STOCK_ADVERTISED,
  evaluateAacpCaps,
} from "./aacpCaps";

describe("aacpCaps flag definitions (mirror of decomp/src/rust/aacp_caps.rs)", () => {
  it("uses the Rust module's bit positions", () => {
    expect(AACP_CAPS_FLAG_CASE_TONE_ENABLE).toBe(1 << 0);
    expect(AACP_CAPS_FLAG_CASE_TONE_VOLUME).toBe(1 << 1);
    expect(AACP_CAPS_FLAG_TRIM_TO_SERVICED).toBe(1 << 2);
    expect(AACP_CAPS_FLAGS_KNOWN).toBe(0b111);
  });

  it("defaults reproduce the stock set and keep the trim off", () => {
    expect(AACP_CAPS_FLAGS_DEFAULT & AACP_CAPS_FLAG_TRIM_TO_SERVICED).toBe(0);
    for (const flag of AACP_CAPS_FLAGS) {
      expect(Boolean(AACP_CAPS_FLAGS_DEFAULT & flag.bit)).toBe(flag.defaultOn);
    }
  });

  it("(a) default flags evaluate to the stock advertised set exactly", () => {
    expect(evaluateAacpCaps(AACP_CAPS_FLAGS_DEFAULT)).toEqual(AACP_STOCK_ADVERTISED);
    expect(AACP_STOCK_ADVERTISED).toHaveLength(46);
  });

  it("(b) the trim preset evaluates to exactly the serviced subset, in stock order", () => {
    const serviced = AACP_STOCK_ADVERTISED.filter(([id]) =>
      AACP_SERVICED_CONTROL_IDS.includes(id),
    );
    expect(evaluateAacpCaps(AACP_CAPS_FLAGS_TRIM_TO_SERVICED_SET)).toEqual(serviced);
    expect(serviced).toEqual([
      [0x40, 0x01],
      [0x31, 0x01],
    ]);
  });

  it("(c) clearing a serviced flag removes exactly its identifiers", () => {
    for (const base of [AACP_CAPS_FLAGS_DEFAULT, AACP_CAPS_FLAGS_TRIM_TO_SERVICED_SET]) {
      for (const [id, bit] of [
        [0x31, AACP_CAPS_FLAG_CASE_TONE_ENABLE],
        [0x40, AACP_CAPS_FLAG_CASE_TONE_VOLUME],
      ] as const) {
        const withFlag = evaluateAacpCaps(base | bit);
        const without = evaluateAacpCaps(base & ~bit);
        expect(without).toEqual(withFlag.filter(([entryId]) => entryId !== id));
        expect(withFlag.filter(([entryId]) => entryId === id)).toEqual(
          AACP_STOCK_ADVERTISED.filter(([entryId]) => entryId === id),
        );
      }
    }
  });

  it("unknown bits are ignored", () => {
    expect(evaluateAacpCaps(AACP_CAPS_FLAGS_DEFAULT | (1 << 17))).toEqual(
      evaluateAacpCaps(AACP_CAPS_FLAGS_DEFAULT),
    );
  });
});
