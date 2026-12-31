/**
 * PA-1 ANC tuning delta records (Task PB-B1) — Studio side of the
 * versioned NVKEY records implemented firmware-side in
 * `decomp/src/rust/anc_delta.rs`. This module mirrors that Rust
 * module's layout, validation and clamps exactly; the two must
 * change together.
 *
 * Four records, NVKEY ids 0xFC23..0xFC26 (slots 0..3), mirroring
 * the four PEQ custom slots. 16 bytes, little-endian:
 *   0..1  magic 'A','D' (0x41, 0x44)
 *   2     layout version (1)
 *   3     content version (1); anything else is stale, never applied
 *   4     slot id 0..3 (must match the record's NVKEY slot)
 *   5     seal/occlusion model version (PA-13), opaque byte
 *   6     flags: bit 0 = enabled; other bits must be 0
 *   7     reserved, 0
 *   8..9  ANC delta, s16 LE in 0.01 dB
 *   10..11 PassThru delta, s16 LE in 0.01 dB
 *   12..13 reserved, 0
 *   14..15 checksum: NVDM convention (even-index byte sum, odd-index
 *          byte sum, each mod 256) over bytes 0..13, stored LE pair
 *
 * Caps (programme-standing): ANC delta -6.00..+3.00 dB, PassThru
 * delta -6.00..+6.00 dB, 0.01 dB steps — clamped here at write time
 * and again in the firmware module at apply time.
 */
import { ANC_GAIN_BOUNDS } from "./dspControls";

export const ANC_DELTA_NVKEY_BASE = 0xfc23;
export const ANC_DELTA_SLOT_COUNT = 4;
export const ANC_DELTA_RECORD_LEN = 16;
export const ANC_DELTA_LAYOUT_VERSION = 1;
export const ANC_DELTA_CONTENT_VERSION = 1;

export function ancDeltaNvkey(slot: number): number {
  if (!Number.isInteger(slot) || slot < 0 || slot >= ANC_DELTA_SLOT_COUNT) {
    throw new Error(`ANC delta slot out of range (${slot})`);
  }
  return ANC_DELTA_NVKEY_BASE + slot;
}

export interface AncDelta {
  slot: number;
  /** PA-13 seal/occlusion model version byte. */
  sealModelVersion: number;
  enabled: boolean;
  ancDeltaDb: number;
  passthruDeltaDb: number;
}

function roundToCentiDb(db: number): number {
  return Math.round(db * 100) / 100;
}

/** Clamp an ANC delta to -6.00..+3.00 dB in 0.01 dB steps (dspControls precedent). */
export function clampAncDeltaDb(db: number): number {
  if (!Number.isFinite(db)) return 0;
  return roundToCentiDb(
    Math.max(ANC_GAIN_BOUNDS.ancMinDb, Math.min(ANC_GAIN_BOUNDS.ancMaxDb, db)),
  );
}

/** Clamp a PassThru delta to -6.00..+6.00 dB in 0.01 dB steps (dspControls precedent). */
export function clampPassthruDeltaDb(db: number): number {
  if (!Number.isFinite(db)) return 0;
  return roundToCentiDb(
    Math.max(
      ANC_GAIN_BOUNDS.passthruMinDb,
      Math.min(ANC_GAIN_BOUNDS.passthruMaxDb, db),
    ),
  );
}

/** NVDM checksum pair (even/odd byte sums, mod 256) over the given bytes. */
export function ancDeltaChecksum(bytes: Uint8Array): [number, number] {
  let even = 0;
  let odd = 0;
  bytes.forEach((b, i) => {
    if (i % 2 === 0) even = (even + b) & 0xff;
    else odd = (odd + b) & 0xff;
  });
  return [even, odd];
}

function readInt16LE(raw: Uint8Array, off: number): number {
  const v = raw[off] | (raw[off + 1] << 8);
  return v >= 0x8000 ? v - 0x10000 : v;
}

function writeInt16LE(out: Uint8Array, off: number, v: number): void {
  const u = v & 0xffff;
  out[off] = u & 0xff;
  out[off + 1] = (u >> 8) & 0xff;
}

/**
 * Parse a 16-byte ANC delta record. Throws on any structural
 * problem (length, magic, layout version, stale content version,
 * slot mismatch/range, reserved bits/bytes, checksum) — the same
 * rejections as the firmware module. Out-of-range deltas are not
 * a parse error; they are returned clamped, as at apply time.
 */
export function parseAncDeltaRecord(raw: Uint8Array, slot: number): AncDelta {
  ancDeltaNvkey(slot); // range-checks the slot argument
  if (raw.length !== ANC_DELTA_RECORD_LEN) {
    throw new Error(
      `ANC delta record too short/long (${raw.length} bytes, expected ${ANC_DELTA_RECORD_LEN})`,
    );
  }
  if (raw[0] !== 0x41 || raw[1] !== 0x44) throw new Error("ANC delta record: bad magic");
  if (raw[2] !== ANC_DELTA_LAYOUT_VERSION) {
    throw new Error(`ANC delta record: layout version ${raw[2]}, expected ${ANC_DELTA_LAYOUT_VERSION}`);
  }
  if (raw[3] !== ANC_DELTA_CONTENT_VERSION) {
    throw new Error(`ANC delta record: stale content version ${raw[3]}, expected ${ANC_DELTA_CONTENT_VERSION}`);
  }
  if (raw[4] !== slot) {
    throw new Error(`ANC delta record: slot id ${raw[4]} does not match slot ${slot}`);
  }
  if (raw[6] & ~0x01) throw new Error("ANC delta record: reserved flag bits set");
  if (raw[7] !== 0 || raw[12] !== 0 || raw[13] !== 0) {
    throw new Error("ANC delta record: reserved bytes nonzero");
  }
  const [even, odd] = ancDeltaChecksum(raw.subarray(0, 14));
  if (raw[14] !== even || raw[15] !== odd) {
    throw new Error("ANC delta record: checksum mismatch");
  }
  return {
    slot,
    sealModelVersion: raw[5],
    enabled: (raw[6] & 0x01) !== 0,
    ancDeltaDb: clampAncDeltaDb(readInt16LE(raw, 8) / 100),
    passthruDeltaDb: clampPassthruDeltaDb(readInt16LE(raw, 10) / 100),
  };
}

/** Encode a record for `delta.slot`, clamping the deltas at write time. */
export function encodeAncDeltaRecord(delta: AncDelta): Uint8Array {
  ancDeltaNvkey(delta.slot); // range-checks
  if (
    !Number.isInteger(delta.sealModelVersion) ||
    delta.sealModelVersion < 0 ||
    delta.sealModelVersion > 0xff
  ) {
    throw new Error(`seal model version out of range (${delta.sealModelVersion})`);
  }
  const out = new Uint8Array(ANC_DELTA_RECORD_LEN);
  out[0] = 0x41;
  out[1] = 0x44;
  out[2] = ANC_DELTA_LAYOUT_VERSION;
  out[3] = ANC_DELTA_CONTENT_VERSION;
  out[4] = delta.slot;
  out[5] = delta.sealModelVersion;
  out[6] = delta.enabled ? 0x01 : 0x00;
  writeInt16LE(out, 8, Math.round(clampAncDeltaDb(delta.ancDeltaDb) * 100));
  writeInt16LE(out, 10, Math.round(clampPassthruDeltaDb(delta.passthruDeltaDb) * 100));
  const [even, odd] = ancDeltaChecksum(out.subarray(0, 14));
  out[14] = even;
  out[15] = odd;
  return out;
}
