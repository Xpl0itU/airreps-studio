/**
 * CRC generation proof (Task KG-3): differential-test the fork's CRC
 * implementations against tables generated from the polynomial — the
 * Linux kernel's crc8_populate / crc-ccitt approach (lib/crc/crc8.c,
 * lib/crc/crc-ccitt.c: a CRC table is derived from its polynomial,
 * never transcribed). If an implementation's effective table ever
 * disagrees with its polynomial generation, this suite convicts it
 * entry by entry.
 *
 * crc8Airoha (race.ts) already generates its table from poly 0x31 in
 * code; this test proves that generation entry-for-entry against an
 * independent populate, and pins the function's documented final
 * bit-reversal of the result. bluetrumCrc16 (bluetrum.ts) is a
 * bitwise CRC-16/CCITT-FALSE; this test proves it against a
 * polynomial-generated table-driven reference.
 */
import { describe, expect, it } from "vitest";
import { crc8Airoha } from "./race";
import { bluetrumCrc16 } from "./bluetrum";

/** Kernel crc8_populate_msb: table[i] = CRC-8 of the single byte i,
 *  MSB-first, from the polynomial alone. */
function crc8PopulateMsb(poly: number): Uint8Array {
  const table = new Uint8Array(256);
  for (let i = 0; i < 256; i++) {
    let crc = i;
    for (let bit = 0; bit < 8; bit++) {
      crc = (crc & 0x80) !== 0 ? ((crc << 1) ^ poly) & 0xff : (crc << 1) & 0xff;
    }
    table[i] = crc;
  }
  return table;
}

/** Kernel crc-ccitt style populate: 16-bit MSB-first table from 0x1021. */
function crc16PopulateMsb(poly: number): Uint16Array {
  const table = new Uint16Array(256);
  for (let i = 0; i < 256; i++) {
    let crc = i << 8;
    for (let bit = 0; bit < 8; bit++) {
      crc = (crc & 0x8000) !== 0 ? ((crc << 1) ^ poly) & 0xffff : (crc << 1) & 0xffff;
    }
    table[i] = crc;
  }
  return table;
}

function bitReverse8(v: number): number {
  let out = 0;
  for (let i = 0; i < 8; i++) {
    out = (out << 1) | ((v >> i) & 1);
  }
  return out & 0xff;
}

/** Deterministic buffer set: empty, every single byte, the standard
 *  check string, a full FOTA-page-sized pattern, and LCG bytes. */
function* testBuffers(): Generator<Uint8Array> {
  yield new Uint8Array(0);
  for (let b = 0; b < 256; b++) yield new Uint8Array([b]);
  yield new TextEncoder().encode("123456789");
  yield new Uint8Array(256).fill(0x11);
  let state = 0x12345678;
  for (const len of [3, 16, 255, 264, 1024]) {
    const buf = new Uint8Array(len);
    for (let i = 0; i < len; i++) {
      state = (state * 1664525 + 1013904223) >>> 0;
      buf[i] = state >>> 24;
    }
    yield buf;
  }
}

describe("crc8Airoha vs polynomial-generated CRC-8 (poly 0x31)", () => {
  const generated = crc8PopulateMsb(0x31);
  const refCrc = (data: Uint8Array) => {
    let crc = 0;
    for (const byte of data) crc = generated[(crc ^ byte) & 0xff];
    return crc;
  };

  it("the implementation's effective table equals the generated table, all 256 entries", () => {
    // With init 0x00, crc8Airoha([b]) is the bit-reversal of the
    // implementation's table entry for b; un-reverse and compare.
    const differing: number[] = [];
    for (let b = 0; b < 256; b++) {
      const effective = bitReverse8(crc8Airoha(new Uint8Array([b])));
      if (effective !== generated[b]) differing.push(b);
    }
    expect(differing).toEqual([]);
  });

  it("matches bitReverse8(generated-table CRC) over the buffer set", () => {
    for (const buf of testBuffers()) {
      expect(crc8Airoha(buf)).toBe(bitReverse8(refCrc(buf)));
    }
  });

  it("pins the JX F5 fixture value (256 x 0x11 -> 0x17)", () => {
    expect(crc8Airoha(new Uint8Array(256).fill(0x11))).toBe(0x17);
  });
});

describe("bluetrumCrc16 vs polynomial-generated CRC-16/CCITT-FALSE (poly 0x1021, init 0xFFFF)", () => {
  const generated = crc16PopulateMsb(0x1021);
  const refCrc = (data: Uint8Array, seed = 0xffff) => {
    let crc = seed & 0xffff;
    for (const byte of data) {
      crc = ((crc << 8) ^ generated[((crc >>> 8) ^ byte) & 0xff]) & 0xffff;
    }
    return crc;
  };

  it("matches the generated-table reference over the buffer set", () => {
    for (const buf of testBuffers()) {
      expect(bluetrumCrc16(buf)).toBe(refCrc(buf));
    }
  });

  it("matches under a non-default seed", () => {
    for (const buf of testBuffers()) {
      expect(bluetrumCrc16(buf, 0x1234)).toBe(refCrc(buf, 0x1234));
    }
  });

  it("pins the canonical CCITT-FALSE check value (\"123456789\" -> 0x29B1)", () => {
    expect(bluetrumCrc16(new TextEncoder().encode("123456789"))).toBe(0x29b1);
  });
});
