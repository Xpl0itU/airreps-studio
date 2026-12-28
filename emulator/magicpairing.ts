/**
 * MagicPairing (iCloud Connect) — host-side reference model.
 *
 * A faithful TypeScript model of the constructions used by the upstream
 * v1.5.0 firmware patch in scripts/magicpairing/ (analysis:
 * docs/icloud-connect-analysis.md):
 *
 *   - RFC 4493 AES-128-CMAC and RFC 5297 AES-SIV (general form, with AD),
 *     plus the zero-AD SIV configuration the patch actually uses
 *     (s2v_no_ad in siv_crypto.c, matching macOS bluetoothd behaviour).
 *   - The patch's three KDFs: KDF1 ratchet, KDF2 SIV-key derivation,
 *     KDF3 BR/EDR link-key derivation.
 *   - The Bluetooth ah() RPA derivation as byte-ordered by the patch.
 *   - The NVKEY 0xFC20 persistent record codec (mp_nv_record_t, 100 bytes).
 *
 * This is a *model* for testing and tooling (e.g. a future NVKEY-lab
 * decoder), validated against the RFC 5297 Appendix A and RFC 4493 test
 * vectors in magicpairing.test.ts. It is not firmware code and it never
 * touches a real device. AES itself comes from node:crypto (single-block
 * ECB), mirroring how the patch uses the stock hardware AES driver.
 */
import { createCipheriv } from "node:crypto";

/* ------------------------------------------------------------------ */
/* AES-128 single block (ECB, no padding)                              */
/* ------------------------------------------------------------------ */

export function aes128Ecb(key: Uint8Array, block: Uint8Array): Uint8Array {
  if (key.length !== 16 || block.length !== 16) {
    throw new Error("aes128Ecb: key and block must be 16 bytes");
  }
  const c = createCipheriv("aes-128-ecb", key, null);
  c.setAutoPadding(false);
  return new Uint8Array(Buffer.concat([c.update(block), c.final()]));
}

function xor16(a: Uint8Array, b: Uint8Array): Uint8Array {
  const out = new Uint8Array(16);
  for (let i = 0; i < 16; i++) out[i] = a[i] ^ b[i];
  return out;
}

/** RFC 5297 §2.3 dbl() in GF(2^128), polynomial x^128 + x^7 + x^2 + x + 1. */
export function gf128Dbl(input: Uint8Array): Uint8Array {
  const out = new Uint8Array(16);
  const carry = (input[0] & 0x80) !== 0 ? 0x87 : 0x00;
  for (let i = 0; i < 15; i++) {
    out[i] = ((input[i] << 1) | (input[i + 1] >> 7)) & 0xff;
  }
  out[15] = ((input[15] << 1) ^ carry) & 0xff;
  return out;
}

/* ------------------------------------------------------------------ */
/* RFC 4493 AES-128-CMAC                                               */
/* ------------------------------------------------------------------ */

export function aes128Cmac(key: Uint8Array, msg: Uint8Array): Uint8Array {
  const zero = new Uint8Array(16);
  const l = aes128Ecb(key, zero);
  const k1 = gf128Dbl(l);
  const k2 = gf128Dbl(k1);

  let n = Math.ceil(msg.length / 16);
  let complete: boolean;
  if (n === 0) {
    n = 1;
    complete = false;
  } else {
    complete = msg.length % 16 === 0;
  }

  const tail = msg.subarray((n - 1) * 16);
  let lastBlock: Uint8Array;
  if (complete) {
    lastBlock = xor16(tail, k1);
  } else {
    const padded = new Uint8Array(16);
    padded.set(tail);
    padded[tail.length] = 0x80;
    lastBlock = xor16(padded, k2);
  }

  let x = new Uint8Array(16);
  for (let i = 0; i + 1 < n; i++) {
    x = aes128Ecb(key, xor16(x, msg.subarray(i * 16, i * 16 + 16)));
  }
  return aes128Ecb(key, xor16(x, lastBlock));
}

/* ------------------------------------------------------------------ */
/* RFC 5297 AES-SIV                                                    */
/* ------------------------------------------------------------------ */

/** RFC 5297 §2.4 S2V over a vector of AD strings plus the plaintext. */
export function s2v(cmacKey: Uint8Array, ad: Uint8Array[], pt: Uint8Array): Uint8Array {
  let d = aes128Cmac(cmacKey, new Uint8Array(16));
  for (const adElement of ad) {
    d = xor16(gf128Dbl(d), aes128Cmac(cmacKey, adElement));
  }
  let t: Uint8Array;
  if (pt.length >= 16) {
    t = new Uint8Array(pt);
    for (let i = 0; i < 16; i++) t[t.length - 16 + i] ^= d[i];
  } else {
    const padded = new Uint8Array(16);
    padded.set(pt);
    padded[pt.length] = 0x80;
    t = xor16(gf128Dbl(d), padded);
  }
  return aes128Cmac(cmacKey, t);
}

/** RFC 5297 §2.5 CTR with the synthetic-IV bit masking. */
function ctrCrypt(ctrKey: Uint8Array, siv: Uint8Array, input: Uint8Array): Uint8Array {
  const ctr = new Uint8Array(siv);
  ctr[8] &= 0x7f;
  ctr[12] &= 0x7f;
  let low = ((ctr[12] << 24) | (ctr[13] << 16) | (ctr[14] << 8) | ctr[15]) >>> 0;
  const out = new Uint8Array(input.length);
  for (let off = 0; off < input.length; off += 16) {
    ctr[12] = (low >>> 24) & 0xff;
    ctr[13] = (low >>> 16) & 0xff;
    ctr[14] = (low >>> 8) & 0xff;
    ctr[15] = low & 0xff;
    const ks = aes128Ecb(ctrKey, ctr);
    const chunk = Math.min(16, input.length - off);
    for (let i = 0; i < chunk; i++) out[off + i] = input[off + i] ^ ks[i];
    low = (low + 1) >>> 0;
  }
  return out;
}

/** AES-SIV encrypt: returns SIV (16 bytes) ‖ ciphertext. sivKey is 32 bytes (CMAC ‖ CTR). */
export function aesSivEncrypt(sivKey: Uint8Array, ad: Uint8Array[], pt: Uint8Array): Uint8Array {
  if (sivKey.length !== 32) throw new Error("aesSivEncrypt: SIV key must be 32 bytes");
  const v = s2v(sivKey.subarray(0, 16), ad, pt);
  const ct = ctrCrypt(sivKey.subarray(16, 32), v, pt);
  const out = new Uint8Array(16 + ct.length);
  out.set(v, 0);
  out.set(ct, 16);
  return out;
}

/** AES-SIV decrypt; returns the plaintext, or null on verification failure. */
export function aesSivDecrypt(sivKey: Uint8Array, ad: Uint8Array[], sivCt: Uint8Array): Uint8Array | null {
  if (sivKey.length !== 32) throw new Error("aesSivDecrypt: SIV key must be 32 bytes");
  if (sivCt.length < 16) return null;
  const pt = ctrCrypt(sivKey.subarray(16, 32), sivCt.subarray(0, 16), sivCt.subarray(16));
  const expected = s2v(sivKey.subarray(0, 16), ad, pt);
  let diff = 0;
  for (let i = 0; i < 16; i++) diff |= expected[i] ^ sivCt[i];
  return diff === 0 ? pt : null;
}

/**
 * The patch's configuration (siv_crypto.c `mp_aes_siv_*`): SIV with ZERO AD
 * components, as used on the MagicPairing CID 0x0030 channel.
 */
export function aesSivEncryptNoAd(sivKey: Uint8Array, pt: Uint8Array): Uint8Array {
  return aesSivEncrypt(sivKey, [], pt);
}

export function aesSivDecryptNoAd(sivKey: Uint8Array, sivCt: Uint8Array): Uint8Array | null {
  return aesSivDecrypt(sivKey, [], sivCt);
}

/* ------------------------------------------------------------------ */
/* The patch's KDFs (siv_crypto.c)                                     */
/* ------------------------------------------------------------------ */

/** KDF1: acc_key := AES-128-ECB(acc_key, 0^128), repeated `steps` times. Mutates and returns the key. */
export function kdf1Ratchet(key: Uint8Array, steps: number): Uint8Array {
  const zero = new Uint8Array(16);
  let current = new Uint8Array(key);
  for (let i = 0; i < steps; i++) {
    current = aes128Ecb(current, zero);
  }
  return current;
}

const KDF2_AUTH = new TextEncoder().encode("bt_aessivauthent");
const KDF2_ENC = new TextEncoder().encode("bt_aessivencrypt");

/** KDF2: SIV key = AES(acc_key, "bt_aessivauthent") ‖ AES(acc_key, "bt_aessivencrypt"). */
export function kdf2SivKey(accKey: Uint8Array): Uint8Array {
  const out = new Uint8Array(32);
  out.set(aes128Ecb(accKey, KDF2_AUTH), 0);
  out.set(aes128Ecb(accKey, KDF2_ENC), 16);
  return out;
}

/** KDF3: link key = AES(rand2, remote_rand) ⊕ AES(remote_rand, 0^128). */
export function kdf3LinkKey(rand2: Uint8Array, remoteRand: Uint8Array): Uint8Array {
  const zero = new Uint8Array(16);
  const t1 = aes128Ecb(rand2, remoteRand);
  const t2 = aes128Ecb(remoteRand, zero);
  return xor16(t1, t2);
}

/**
 * BLE RPA derivation (Bluetooth ah()) with the patch's byte ordering:
 * irk_le is LSB-first as stored/sent on the wire; the AES input is
 * 0^13 ‖ prand with prand's top bits forced to 01; the output is the
 * 3 hash bytes + 3 prand bytes in HCI LSB-first order.
 */
export function deriveBleRpa(irkLe: Uint8Array, rand3: Uint8Array): Uint8Array {
  if (irkLe.length !== 16 || rand3.length !== 3) {
    throw new Error("deriveBleRpa: need a 16-byte IRK and 3 prand bytes");
  }
  const irkBe = new Uint8Array(16);
  for (let i = 0; i < 16; i++) irkBe[i] = irkLe[15 - i];
  const pt = new Uint8Array(16);
  pt[13] = (rand3[0] & 0x3f) | 0x40;
  pt[14] = rand3[1];
  pt[15] = rand3[2];
  const e = aes128Ecb(irkBe, pt);
  return new Uint8Array([e[15], e[14], e[13], pt[15], pt[14], pt[13]]);
}

/* ------------------------------------------------------------------ */
/* NVKEY 0xFC20 persistent record (mp_nv_record_t, packed, 100 bytes)  */
/* ------------------------------------------------------------------ */

export const MP_NVKEY_ID = 0xfc20;
export const MP_NV_MAGIC = 0x31504d41; // 'AMP1'
export const MP_NV_RECORD_SIZE = 100;
export const MP_CID = 0x0030;
export const MP_AWS_EVENT_ID = 0x5a;
export const MP_MAX_RATCHET_JUMP = 64;

/**
 * Provisioning-state bits in the record's reserved[0] (byte 6), design P1.
 * The C tracks the two provisioning halves independently so accKey and
 * accHint may arrive in separate SendKeys packets; `has_cloud_keys` is
 * the derived summary (both bits set), maintained by mp_prov_sync().
 */
export const MP_PROV_HAS_KEY = 0x01;
export const MP_PROV_HAS_HINT = 0x02;
export const MP_PROV_MASK = MP_PROV_HAS_KEY | MP_PROV_HAS_HINT;

/**
 * Case-tone state (design D3/B1): flags in the record's reserved[1]
 * (byte 7), volume in pad[0] (byte 98). A record written before the
 * case-tone fields existed has MP_CASE_INIT clear, which the C's
 * mp_case_migrate() distinguishes from a stored "off / volume 0" state
 * and upgrades to the genuine defaults (enabled, volume 100) on load.
 */
export const MP_CASE_INIT = 0x01;
export const MP_CASE_ENABLED = 0x02;
export const MP_CASE_VOLUME_DEFAULT = 100;

export interface MpNvRecord {
  magic: number;
  hasCloudKeys: boolean;
  hasFcCloud: boolean;
  /** reserved[0] & MP_PROV_MASK: which provisioning halves are held. */
  provisionedMask: number;
  /** reserved[1] & MP_CASE_INIT: case-tone fields carry stored state. */
  caseToneInit: boolean;
  /** reserved[1] & MP_CASE_ENABLED: Charging Case Sounds on/off. */
  caseToneEnabled: boolean;
  accRatchet: number;
  accIrk: Uint8Array; // 16
  accEncKey: Uint8Array; // 16
  accKey: Uint8Array; // 16
  accHint: Uint8Array; // 16
  fcCloudIrkWire: Uint8Array; // 16
  masterCloudAddr: Uint8Array; // 6
  /**
   * pad[0]: case-tone volume, stored raw. The C clamps to 100 at read
   * time (mp_case_volume) as well as at write time, so an out-of-range
   * byte synced from a partner can never reach the host; the raw byte
   * is preserved here so records round-trip byte-identically.
   */
  caseToneVolume: number;
}

export function parseMpNvRecord(bytes: Uint8Array): MpNvRecord {
  if (bytes.length !== MP_NV_RECORD_SIZE) {
    throw new Error(`MP NV record must be ${MP_NV_RECORD_SIZE} bytes, got ${bytes.length}`);
  }
  const dv = new DataView(bytes.buffer, bytes.byteOffset, bytes.byteLength);
  return {
    magic: dv.getUint32(0, true),
    hasCloudKeys: bytes[4] !== 0,
    hasFcCloud: bytes[5] !== 0,
    provisionedMask: bytes[6] & MP_PROV_MASK,
    caseToneInit: (bytes[7] & MP_CASE_INIT) !== 0,
    caseToneEnabled: (bytes[7] & MP_CASE_ENABLED) !== 0,
    accRatchet: dv.getUint32(8, true),
    accIrk: new Uint8Array(bytes.subarray(12, 28)),
    accEncKey: new Uint8Array(bytes.subarray(28, 44)),
    accKey: new Uint8Array(bytes.subarray(44, 60)),
    accHint: new Uint8Array(bytes.subarray(60, 76)),
    fcCloudIrkWire: new Uint8Array(bytes.subarray(76, 92)),
    masterCloudAddr: new Uint8Array(bytes.subarray(92, 98)),
    caseToneVolume: bytes[98],
  };
}

export function serializeMpNvRecord(rec: MpNvRecord): Uint8Array {
  const out = new Uint8Array(MP_NV_RECORD_SIZE);
  const dv = new DataView(out.buffer);
  dv.setUint32(0, rec.magic, true);
  out[4] = rec.hasCloudKeys ? 1 : 0;
  out[5] = rec.hasFcCloud ? 1 : 0;
  out[6] = rec.provisionedMask & MP_PROV_MASK;
  out[7] =
    (rec.caseToneInit ? MP_CASE_INIT : 0) |
    (rec.caseToneEnabled ? MP_CASE_ENABLED : 0);
  dv.setUint32(8, rec.accRatchet, true);
  out.set(rec.accIrk.subarray(0, 16), 12);
  out.set(rec.accEncKey.subarray(0, 16), 28);
  out.set(rec.accKey.subarray(0, 16), 44);
  out.set(rec.accHint.subarray(0, 16), 60);
  out.set(rec.fcCloudIrkWire.subarray(0, 16), 76);
  out.set(rec.masterCloudAddr.subarray(0, 6), 92);
  out[98] = rec.caseToneVolume & 0xff;
  return out;
}

/** True when the record is one the patched firmware would accept at boot. */
export function mpNvRecordLooksValid(rec: MpNvRecord): boolean {
  const nonzero = (b: Uint8Array) => b.some((v) => v !== 0);
  return rec.magic === MP_NV_MAGIC && nonzero(rec.accIrk) && nonzero(rec.accEncKey);
}

/**
 * AACP 0x0032 DeleteKeys semantics — the FIXED behaviour (fork fix F3,
 * see docs/icloud-connect-analysis.md). This models the patched
 * `mp_aacp_handle_ext` after the fix and is the spec the C is held to:
 *
 * A host-side "forget this device" must drop the whole iCloud identity,
 * not just the session keys. The record keeps its magic, but:
 *  - hasCloudKeys / hasFcCloud are cleared and the ratchet resets to 1,
 *  - accKey / accHint are zeroed (as in the shipped build),
 *  - fcCloudIrkWire and masterCloudAddr are zeroed (NEW in the fix —
 *    the shipped build left both in place),
 *  - accIrk / accEncKey are REGENERATED fresh and non-zero (NEW in the
 *    fix — the shipped build kept them, so the BLE identity, RPA
 *    lineage and advertisement encryption survived the "forget").
 *  - the provisioning bits (reserved[0]) are cleared with the keys
 *    they describe; the case-tone state (reserved[1] / pad[0]) is NOT
 *    touched — the C's full clear leaves it in place.
 *
 * `random16` supplies fresh randomness (the firmware uses
 * mp_gen_nonzero_16 over the stock RNG: retry while all-zero, up to 8
 * tries, then force 0xA5 into byte 0; that policy is mirrored here).
 * The input record is not mutated.
 */
export function applyDeleteKeys(
  rec: MpNvRecord,
  random16: () => Uint8Array,
): MpNvRecord {
  const genNonzero16 = (): Uint8Array => {
    for (let tries = 0; tries < 8; tries++) {
      const b = new Uint8Array(random16().subarray(0, 16));
      if (b.some((v) => v !== 0)) return b;
    }
    const b = new Uint8Array(16);
    b[0] = 0xa5;
    return b;
  };
  return {
    magic: rec.magic,
    hasCloudKeys: false,
    hasFcCloud: false,
    provisionedMask: 0,
    caseToneInit: rec.caseToneInit,
    caseToneEnabled: rec.caseToneEnabled,
    accRatchet: 1,
    accIrk: genNonzero16(),
    accEncKey: genNonzero16(),
    accKey: new Uint8Array(16),
    accHint: new Uint8Array(16),
    fcCloudIrkWire: new Uint8Array(16),
    masterCloudAddr: new Uint8Array(6),
    caseToneVolume: rec.caseToneVolume,
  };
}
