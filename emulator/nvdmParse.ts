/**
 * NVDM area parser (read side) — the TypeScript counterpart of
 * decomp/tools/nvdm_assemble.py's parse_records, extended to keep
 * every record instance (the Python read side keys by name and
 * drops superseded copies; the evidence inventory needs them).
 *
 * Format (proven against the stock template segment — 320
 * records, every checksum valid — and the 2026-12-14 evidence
 * capture, docs/evidence-arrival-report.md): the area is a run
 * of 4 KiB sectors, each opening with a 12-byte header ("NVDM"
 * magic, erase count, state byte at +8). Records follow from
 * +12: a 20-byte header (status byte at +0 — 0xFC live, 0xF8
 * superseded — group/item name lengths at +6/+7, payload size
 * at +8), the NUL-terminated group and item names, the payload,
 * and a 2-byte checksum (even/odd byte sums restarting at each
 * of the record's three sections: header[1:20], names, payload).
 * A sector's chain ends at the first byte that is not a record
 * status (0xFF on the free tail).
 */

export const NVDM_SECTOR_LENGTH = 0x1000;
export const NVDM_RECORD_LIVE = 0xfc;
export const NVDM_RECORD_SUPERSEDED = 0xf8;

export interface NvdmRecord {
  group: string;
  item: string;
  /** Payload length in bytes. */
  size: number;
  /** Status byte: 0xFC live, 0xF8 superseded. */
  state: number;
  /** Sector index within the area. */
  sector: number;
  /** Offset of the record header within the area. */
  offset: number;
  payload: Uint8Array;
  checksumOk: boolean;
}

function recordChecksum(bytes: Uint8Array, start: number, namesEnd: number, dataEnd: number): [number, number] {
  // Sections: header[1:20], names [20, namesEnd), payload
  // [namesEnd, dataEnd) — offsets relative to the record start;
  // even/odd indexing restarts at each section.
  const sections: [number, number][] = [
    [start + 1, start + 20],
    [start + 20, start + namesEnd],
    [start + namesEnd, start + dataEnd],
  ];
  const out: [number, number] = [0, 0];
  for (const [a, b] of sections) {
    for (let k = 0; k < 2; k++) {
      let sum = 0;
      for (let i = a + k; i < b; i += 2) sum += bytes[i];
      out[k] = (out[k] + sum) & 0xff;
    }
  }
  return out;
}

function readName(bytes: Uint8Array, start: number, length: number): string {
  let end = start;
  while (end < start + length && bytes[end] !== 0) end++;
  return new TextDecoder().decode(bytes.subarray(start, end));
}

/** Parse one NVDM area image into its record instances, in
 * flash order. Sectors without the "NVDM" magic are skipped;
 * a sector's chain stops at its first non-record byte. */
export function parseNvdmArea(bytes: Uint8Array): NvdmRecord[] {
  const records: NvdmRecord[] = [];
  const view = new DataView(bytes.buffer, bytes.byteOffset, bytes.byteLength);
  for (let sectorStart = 0; sectorStart + NVDM_SECTOR_LENGTH <= bytes.length; sectorStart += NVDM_SECTOR_LENGTH) {
    if (
      bytes[sectorStart] !== 0x4e || bytes[sectorStart + 1] !== 0x56 ||
      bytes[sectorStart + 2] !== 0x44 || bytes[sectorStart + 3] !== 0x4d
    ) continue; // no "NVDM" magic
    const sector = sectorStart / NVDM_SECTOR_LENGTH;
    let pos = sectorStart + 12;
    const sectorEnd = sectorStart + NVDM_SECTOR_LENGTH;
    while (pos < sectorEnd) {
      const state = bytes[pos];
      if (state !== NVDM_RECORD_LIVE && state !== NVDM_RECORD_SUPERSEDED) break;
      if (pos + 20 > sectorEnd) break;
      const groupLength = bytes[pos + 6];
      const itemLength = bytes[pos + 7];
      const size = view.getUint16(pos + 8, true);
      const namesEnd = 20 + groupLength + itemLength;
      const dataStart = pos + namesEnd;
      const dataEnd = dataStart + size;
      if (dataEnd + 2 > sectorEnd) break;
      const [c0, c1] = recordChecksum(bytes, pos, namesEnd, namesEnd + size);
      records.push({
        group: readName(bytes, pos + 20, groupLength),
        item: readName(bytes, pos + 20 + groupLength, itemLength),
        size,
        state,
        sector,
        offset: pos,
        payload: bytes.slice(dataStart, dataEnd),
        checksumOk: bytes[dataEnd] === c0 && bytes[dataEnd + 1] === c1,
      });
      pos = dataEnd + 2;
    }
  }
  return records;
}

/** The 2-byte checksum the firmware's rule computes for the
 * record whose header starts at `recordOffset` within an area
 * image (the record's stored checksum sits immediately after
 * its payload). Exported for test harnesses that mutate a
 * record in a COPY of an area and must keep the copy
 * well-formed. */
export function nvdmRecordChecksum(bytes: Uint8Array, recordOffset: number): [number, number] {
  const groupLength = bytes[recordOffset + 6];
  const itemLength = bytes[recordOffset + 7];
  const size = bytes[recordOffset + 8] | (bytes[recordOffset + 9] << 8);
  const namesEnd = 20 + groupLength + itemLength;
  return recordChecksum(bytes, recordOffset, namesEnd, namesEnd + size);
}

/** The live (state 0xFC) payload of one item in a group, or
 * null when the area holds no live copy. */
export function liveItem(records: NvdmRecord[], group: string, item: string): Uint8Array | null {
  for (const r of records) {
    if (r.group === group && r.item === item && r.state === NVDM_RECORD_LIVE) return r.payload;
  }
  return null;
}
