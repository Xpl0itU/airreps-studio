/**
 * KEY-READY HOOK — AB157x (type-2) FOTA payload decryption.
 *
 * The AB157x payload pipeline, mirrored from scripts/build_ultra_launch.py
 * `unpack()`:  AES-CBC decrypt the whole payload (descriptor at 0x106), then
 * LZMA (FORMAT_ALONE) decompress, then verify per-segment SHA-256s.
 *
 * The key/IV are NOT in this repo. Studio's builders read them from the
 * environment — and so does this module:
 *
 *   FOTA_KEY_HEX   AES key as hex: 32 chars (AES-128), 48 (AES-192) or
 *                  64 (AES-256). The builders do `bytes.fromhex(env)` and
 *                  pass it straight to `algorithms.AES(...)`, so any of
 *                  those lengths is accepted; which one the real key is
 *                  will be evident from the value the maintainer supplies.
 *   FOTA_IV_HEX    CBC IV as hex: exactly 32 chars (16 bytes).
 *
 * When the maintainer supplies the real values, AB157x decryption is a configuration
 * change (set the env vars), not new code: `decryptFotaPayload()` below is
 * exercised end-to-end by tests using random test keys on synthetic
 * ciphertext. Node has no stdlib LZMA, so the decompressor is injected —
 * in tests an identity/fake is used; in production pass a real LZMA-ALONE
 * decoder (or use scripts/unpack_tb.py, which does the whole pipeline in
 * Python stdlib and reads the same env vars).
 */
import { createCipheriv, createDecipheriv } from "node:crypto";
import { parseFotaPackageEmu, type EmuFotaPackage } from "./fotaPackage";

export const FOTA_KEY_ENV = "FOTA_KEY_HEX";
export const FOTA_IV_ENV = "FOTA_IV_HEX";

export interface FotaKeyMaterial { key: Buffer; iv: Buffer; aesBits: 128 | 192 | 256 }

/** Parse + validate the env-var key contract. Throws with a precise message. */
export function parseFotaKeyEnv(env: Record<string, string | undefined>): FotaKeyMaterial {
  const kh = env[FOTA_KEY_ENV];
  const ih = env[FOTA_IV_ENV];
  if (!kh || !ih) {
    throw new Error(
      `Missing ${!kh ? FOTA_KEY_ENV : ""}${!kh && !ih ? " and " : ""}${!ih ? FOTA_IV_ENV : ""}: ` +
      "AB157x FOTA payloads are AES-CBC encrypted and the key/IV are not in this repo.",
    );
  }
  if (!/^[0-9a-fA-F]+$/.test(kh) || kh.length % 2 !== 0) throw new Error(`${FOTA_KEY_ENV} is not valid hex`);
  if (!/^[0-9a-fA-F]+$/.test(ih) || ih.length % 2 !== 0) throw new Error(`${FOTA_IV_ENV} is not valid hex`);
  const key = Buffer.from(kh, "hex");
  const iv = Buffer.from(ih, "hex");
  if (![16, 24, 32].includes(key.length)) {
    throw new Error(`${FOTA_KEY_ENV} must be 16/24/32 bytes (32/48/64 hex chars) for AES-128/192/256, got ${key.length} bytes`);
  }
  if (iv.length !== 16) throw new Error(`${FOTA_IV_ENV} must be 16 bytes (32 hex chars), got ${iv.length} bytes`);
  return { key, iv, aesBits: (key.length * 8) as 128 | 192 | 256 };
}

/** True when both env vars are present (values not validated). */
export function hasFotaKeyEnv(env: Record<string, string | undefined>): boolean {
  return Boolean(env[FOTA_KEY_ENV] && env[FOTA_IV_ENV]);
}

export function aesCbcDecrypt(key: Buffer, iv: Buffer, data: Uint8Array): Buffer {
  if (data.length % 16 !== 0) throw new Error("AES-CBC ciphertext length must be a multiple of 16");
  const algo = `aes-${key.length * 8}-cbc`;
  const d = createDecipheriv(algo, key, iv);
  d.setAutoPadding(false); // FOTA payloads use no PKCS#7 padding (0xFF stream padding to a 256-byte multiple)
  return Buffer.concat([d.update(data), d.final()]);
}

export function aesCbcEncrypt(key: Buffer, iv: Buffer, data: Uint8Array): Buffer {
  if (data.length % 16 !== 0) throw new Error("AES-CBC plaintext length must be a multiple of 16");
  const algo = `aes-${key.length * 8}-cbc`;
  const c = createCipheriv(algo, key, iv);
  c.setAutoPadding(false);
  return Buffer.concat([c.update(data), c.final()]);
}

/** An LZMA FORMAT_ALONE decompressor, injected (Node stdlib has none). */
export type LzmaAloneDecompress = (stream: Uint8Array) => Uint8Array;

export interface DecryptedFota {
  pkg: EmuFotaPackage;
  /** The decrypted LZMA-ALONE stream (still compressed). */
  lzmaStream: Buffer;
  /** The unpacked image, present only when a decompressor was injected. */
  raw: Uint8Array | null;
}

/**
 * Full type-2 pipeline up to the LZMA step (and through it, when a
 * decompressor is injected). Throws for non-type-2 packages — use
 * scripts/unpack_tb.py / the type-1 path for those.
 */
export function decryptFotaPayload(
  data: Uint8Array,
  km: FotaKeyMaterial,
  lzmaDecompress?: LzmaAloneDecompress,
): DecryptedFota {
  const pkg = parseFotaPackageEmu(data);
  if (!pkg.sha256Valid) throw new Error("Package header SHA-256 mismatch — refusing to decrypt");
  if (pkg.compressionType !== 2) {
    throw new Error(`Package compression type is ${pkg.compressionType}, not 2 (AES-CBC+LZMA) — nothing to decrypt`);
  }
  const payload = data.subarray(pkg.payloadOffset, pkg.payloadOffset + pkg.payloadLength);
  const lzmaStream = aesCbcDecrypt(km.key, km.iv, payload);
  const raw = lzmaDecompress ? lzmaDecompress(lzmaStream) : null;
  return { pkg, lzmaStream, raw };
}
