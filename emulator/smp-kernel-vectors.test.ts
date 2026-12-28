/**
 * Kernel SMP self-test vector pack (Task KG-1) against the TS
 * MagicPairing model (emulator/magicpairing.ts).
 *
 * The vectors are the Bluetooth Core Specification sample values
 * embedded in the Linux kernel's CONFIG_BT_SELFTEST_SMP tests
 * (torvalds/linux @ a79543c1, net/bluetooth/smp.c) — a third,
 * independent implementation's pinned data. Provenance and licence
 * note: emulator/smp-kernel-vectors.json.
 *
 * Byte order: the pack is in the kernel's in-memory (LSB-first)
 * array order. The kernel's smp_e / smp_aes_cmac swap buffers to
 * MSB-first before calling the standard primitives (swap_buf,
 * smp.c:155-161, 164-190, 355-380), so the reference constructions
 * below wrap the model's MSB-first aes128Ecb / aes128Cmac with the
 * same reversals, and lay out message buffers byte-for-byte as the
 * kernel functions do (each construction cites its kernel source).
 * The ah vector additionally runs against the model's own
 * deriveBleRpa directly.
 *
 * A failure here is a defect report against a spec vector, not a
 * test to adjust.
 */
import { describe, expect, it } from "vitest";
import { aes128Cmac, aes128Ecb, deriveBleRpa } from "./magicpairing";
import pack from "./smp-kernel-vectors.json";

const hex = (s: string) => new Uint8Array(Buffer.from(s.replace(/\s+/g, ""), "hex"));
const toHex = (b: Uint8Array) => Buffer.from(b).toString("hex");
const rev = (b: Uint8Array) => new Uint8Array([...b].reverse());
const cat = (...parts: Uint8Array[]) => {
  const out = new Uint8Array(parts.reduce((n, p) => n + p.length, 0));
  let off = 0;
  for (const p of parts) {
    out.set(p, off);
    off += p.length;
  }
  return out;
};
const xor = (a: Uint8Array, b: Uint8Array) => a.map((v, i) => v ^ b[i]);

/** Kernel smp_e (smp.c:355): swap key+data in, AES, swap out. */
const eLsb = (k: Uint8Array, block: Uint8Array) => rev(aes128Ecb(rev(k), rev(block)));
/** Kernel smp_aes_cmac (smp.c:164): swap key+message in, CMAC, swap out. */
const cmacLsb = (k: Uint8Array, m: Uint8Array) => rev(aes128Cmac(rev(k), rev(m)));

/** Kernel smp_ah (smp.c:453): e(k, r || 0^13), first 3 bytes. */
function smpAh(irk: Uint8Array, r: Uint8Array): Uint8Array {
  return eLsb(irk, cat(r, new Uint8Array(13))).subarray(0, 3);
}

/** Kernel smp_c1 (smp.c:382). */
function smpC1(
  k: Uint8Array, r: Uint8Array, preq: Uint8Array, pres: Uint8Array,
  iat: number, ia: Uint8Array, rat: number, ra: Uint8Array,
): Uint8Array {
  const p1 = cat(new Uint8Array([iat, rat]), preq, pres);
  const p2 = cat(ra, ia, new Uint8Array(4));
  return eLsb(k, xor(eLsb(k, xor(r, p1)), p2));
}

/** Kernel smp_s1 (smp.c:435): e(k, r2[0..8] || r1[0..8]). */
function smpS1(k: Uint8Array, r1: Uint8Array, r2: Uint8Array): Uint8Array {
  return eLsb(k, cat(r2.subarray(0, 8), r1.subarray(0, 8)));
}

/** Kernel smp_f4 (smp.c:193): CMAC(x, z || v || u). */
function smpF4(u: Uint8Array, v: Uint8Array, x: Uint8Array, z: number): Uint8Array {
  return cmacLsb(x, cat(new Uint8Array([z]), v, u));
}

/** Kernel smp_f5 (smp.c:212): two-stage CMAC key derivation. */
function smpF5(
  w: Uint8Array, n1: Uint8Array, n2: Uint8Array, a1: Uint8Array, a2: Uint8Array,
): { mackey: Uint8Array; ltk: Uint8Array } {
  const salt = hex("be83605adb0b376038a5f5aa9183886c");
  const t = cmacLsb(salt, w);
  const m = cat(hex("0001"), a2, a1, n2, n1, hex("656c7462"), new Uint8Array([0]));
  const mackey = cmacLsb(t, m);
  m[52] = 1;
  const ltk = cmacLsb(t, m);
  return { mackey, ltk };
}

/** Kernel smp_f6 (smp.c:262): CMAC(w, a2 || a1 || ioCap || r || n2 || n1). */
function smpF6(
  w: Uint8Array, n1: Uint8Array, n2: Uint8Array, r: Uint8Array,
  ioCap: Uint8Array, a1: Uint8Array, a2: Uint8Array,
): Uint8Array {
  return cmacLsb(w, cat(a2, a1, ioCap, r, n2, n1));
}

/** Kernel smp_g2 (smp.c:285): LE32 of CMAC(x, y || v || u), mod 10^6. */
function smpG2(u: Uint8Array, v: Uint8Array, x: Uint8Array, y: Uint8Array): number {
  const tmp = cmacLsb(x, cat(y, v, u));
  const val = (tmp[0] | (tmp[1] << 8) | (tmp[2] << 16) | (tmp[3] << 24)) >>> 0;
  return val % 1000000;
}

/** Kernel smp_h6 (smp.c:307): CMAC(w, keyId). */
function smpH6(w: Uint8Array, keyId: Uint8Array): Uint8Array {
  return cmacLsb(w, keyId);
}

const V = pack.vectors;

describe("kernel SMP vectors — ah", () => {
  it("ah matches test_ah via the kernel construction over the model's e()", () => {
    expect(toHex(smpAh(hex(V.ah.irk), hex(V.ah.r)))).toBe(V.ah.expected);
  });

  it("ah matches test_ah through the model's own deriveBleRpa", () => {
    // deriveBleRpa takes the IRK in the stored LSB-first form (the
    // kernel array verbatim) and the prand most-significant byte
    // first: rand3 = [r[2], r[1], r[0]]. It forces that byte's top
    // bits to 01; the vector's r[2] = 0x70 already has the 01 form,
    // so the forcing is a no-op and the vector applies verbatim.
    // Output is hash(3) || prand(3) with prand in kernel r order.
    const r = hex(V.ah.r);
    const rpa = deriveBleRpa(hex(V.ah.irk), new Uint8Array([r[2], r[1], r[0]]));
    expect(toHex(rpa)).toBe(V.ah.expected + V.ah.r);
  });
});

describe("kernel SMP vectors — legacy pairing (c1, s1)", () => {
  it("c1 matches test_c1", () => {
    const v = V.c1;
    const res = smpC1(
      hex(v.k), hex(v.r), hex(v.preq), hex(v.pres),
      parseInt(v.iat, 16), hex(v.ia), parseInt(v.rat, 16), hex(v.ra),
    );
    expect(toHex(res)).toBe(v.expected);
  });

  it("s1 matches test_s1", () => {
    expect(toHex(smpS1(hex(V.s1.k), hex(V.s1.r1), hex(V.s1.r2)))).toBe(V.s1.expected);
  });
});

describe("kernel SMP vectors — Secure Connections (f4, f5, f6, g2, h6)", () => {
  it("f4 matches test_f4", () => {
    const v = V.f4;
    expect(toHex(smpF4(hex(v.u), hex(v.v), hex(v.x), parseInt(v.z, 16)))).toBe(v.expected);
  });

  it("f5 matches test_f5 (MacKey and LTK)", () => {
    const v = V.f5;
    const { mackey, ltk } = smpF5(hex(v.w), hex(v.n1), hex(v.n2), hex(v.a1), hex(v.a2));
    expect(toHex(mackey)).toBe(v.expectedMacKey);
    expect(toHex(ltk)).toBe(v.expectedLtk);
  });

  it("f6 matches test_f6", () => {
    const v = V.f6;
    const res = smpF6(hex(v.w), hex(v.n1), hex(v.n2), hex(v.r), hex(v.ioCap), hex(v.a1), hex(v.a2));
    expect(toHex(res)).toBe(v.expected);
  });

  it("g2 matches test_g2", () => {
    const v = V.g2;
    expect(smpG2(hex(v.u), hex(v.v), hex(v.x), hex(v.y))).toBe(v.expectedValue);
  });

  it("h6 matches test_h6", () => {
    expect(toHex(smpH6(hex(V.h6.w), hex(V.h6.keyId)))).toBe(V.h6.expected);
  });
});
