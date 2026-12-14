/**
 * Security-register reconstruction (Task CK §5, implemented on
 * the arrival of the first genuine NVDM capture — see
 * docs/evidence-arrival-report.md).
 *
 * The factory calibration chain's merge family (readers 22–27
 * of docs/security-register-requirements.md) builds AB15 items
 * 2016/2017/2018/201C/201D/201E from security-register records
 * on the first boot whose item-2000 counter byte is 0: the
 * record's bytes 1–6 are copied verbatim into the item's
 * entry 0 (item bytes 1–6, identity offsets), and the merge
 * runs only after the checked wrapper has validated the
 * record, which for these offsets requires record byte 0 ==
 * 0x01. A provisioned bud's area therefore carries 30 register
 * bytes byte-exactly (six per record, five records), plus the
 * five validity bytes as a proven property.
 *
 * This module inverts exactly that, and nothing more:
 *
 *   store 0x131, 0x138, 0x13F, 0x146, 0x14D := 0x01 (property)
 *   store 0x132–0x137 := item 201C payload bytes 1–6
 *   store 0x139–0x13E := item 2016 payload bytes 1–6
 *   store 0x140–0x145 := item 2018 payload bytes 1–6
 *   store 0x147–0x14C := item 201D payload bytes 1–6
 *   store 0x14E–0x153 := item 201E payload bytes 1–6
 *
 * Everything else stays 0xFF — in particular offset 0x1A3 is
 * left blank DELIBERATELY. That byte (register 2, byte 0xA3)
 * is the calibration chain's one completion-critical input
 * (≠ 0xFF as a property), it is provably not reconstructible
 * from the area (its nibble fields are cached only in RAM and
 * nothing in the image ever writes them to NVDM), and filling
 * it with anything but a genuine capture would convert a
 * labelled gap into fabricated state. A boot fed this store
 * is therefore EXPECTED to park at the chain's line-501
 * assert; the reconstruction's own validation is the merge
 * fixed point (the area's items are reproduced byte-for-byte
 * when the merge readers run against the reconstructed
 * records with the pass counter at 0).
 *
 * Precondition (provenance, CK §5): AB15 item 2000 byte 3 —
 * the factory-pass counter — must be nonzero. At 0 the pass
 * never ran on the source bud, the merge items hold template
 * values rather than register copies, and reconstruction from
 * them would be invalid; this function throws instead.
 *
 * Cross-check (CK §5): items 2016 and 2017 were both merged
 * from record 0x138 in the same pass, by functions whose copy
 * blocks are instruction-identical, and no other writer of
 * either item exists in the image. Their entry-0 bytes 1–6
 * must agree; disagreement throws (it would mean the items
 * were modified outside this firmware's paths).
 */
import { SECURITY_REGISTERS_LENGTH } from "./machine";

export const RECONSTRUCTED_OFFSETS: readonly number[] = [
  0x131, 0x138, 0x13f, 0x146, 0x14d, // validity bytes (property)
  0x132, 0x133, 0x134, 0x135, 0x136, 0x137, // record 0x131 ← item 201C
  0x139, 0x13a, 0x13b, 0x13c, 0x13d, 0x13e, // record 0x138 ← item 2016
  0x140, 0x141, 0x142, 0x143, 0x144, 0x145, // record 0x13F ← item 2018
  0x147, 0x148, 0x149, 0x14a, 0x14b, 0x14c, // record 0x146 ← item 201D
  0x14e, 0x14f, 0x150, 0x151, 0x152, 0x153, // record 0x14D ← item 201E
];

/** item id → store offset of its source record's byte 0. */
const MERGE_SOURCES: readonly (readonly [string, number])[] = [
  ["201C", 0x131],
  ["2016", 0x138],
  ["2018", 0x13f],
  ["201D", 0x146],
  ["201E", 0x14d],
];

/**
 * Reconstruct the 0x300-byte security-register store from a
 * provisioned bud's AB15 items (payloads keyed by item id, as
 * parsed from its NVDM area 1). Throws on a failed
 * precondition or cross-check — a store this function returns
 * is exactly the CK §5 reconstruction, no more.
 */
export function reconstructSecurityRegisters(items: ReadonlyMap<string, Uint8Array>): Uint8Array {
  const counter = items.get("2000");
  if (!counter || counter.length < 4) {
    throw new Error("reconstruction precondition: AB15 item 2000 (with its pass counter at byte 3) is required");
  }
  if (counter[3] === 0) {
    throw new Error(
      "reconstruction precondition failed: item 2000 byte 3 is 0 — the factory pass never ran on the source bud, " +
      "so the merge items hold template values, not register copies",
    );
  }
  const item2016 = items.get("2016");
  const item2017 = items.get("2017");
  if (!item2016 || !item2017 || item2016.length < 7 || item2017.length < 7) {
    throw new Error("reconstruction cross-check: AB15 items 2016 and 2017 are required");
  }
  for (let i = 1; i <= 6; i++) {
    if (item2016[i] !== item2017[i]) {
      throw new Error(
        `reconstruction cross-check failed: items 2016 and 2017 disagree at entry-0 byte ${i} ` +
        "(both were merged from record 0x138 in the same pass; disagreement means the items were modified outside this firmware's paths)",
      );
    }
  }
  const store = new Uint8Array(SECURITY_REGISTERS_LENGTH).fill(0xff);
  for (const [itemId, recordOffset] of MERGE_SOURCES) {
    const payload = items.get(itemId);
    if (!payload || payload.length < 7) {
      throw new Error(`reconstruction: AB15 item ${itemId} (source of record 0x${recordOffset.toString(16)}) is missing or short`);
    }
    store[recordOffset] = 0x01; // validity byte — a proven property, not a copied value
    for (let i = 1; i <= 6; i++) store[recordOffset + i] = payload[i];
  }
  return store;
}
