/**
 * Minimal ZIP archive writer/reader — STORE method only (no
 * compression), no external dependency.
 *
 * Studio's downloads are single files everywhere else; the one place
 * that needs a multi-file bundle is the emulator evidence dump
 * (src/lib/dumper.ts, `dumpEmulatorEvidence`): the NVDM area binary,
 * the security-register bytes when they exist, and a JSON manifest
 * must travel as ONE download. A stored (uncompressed) ZIP is the
 * smallest format every OS opens natively, and at these sizes
 * (128 KB of flash + a few hundred bytes) compression would buy
 * nothing. The reader exists so tests — and the emulator's evidence
 * intake — can consume exactly what the writer produced.
 */

export interface ZipEntryInput {
  name: string;
  data: Uint8Array;
}

const CRC_TABLE = (() => {
  const table = new Uint32Array(256);
  for (let n = 0; n < 256; n++) {
    let c = n;
    for (let k = 0; k < 8; k++) c = c & 1 ? 0xedb88320 ^ (c >>> 1) : c >>> 1;
    table[n] = c >>> 0;
  }
  return table;
})();

/** Standard ZIP CRC-32 (IEEE 802.3 polynomial, as in PKZIP). */
export function crc32(bytes: Uint8Array): number {
  let crc = 0xffffffff;
  for (let i = 0; i < bytes.length; i++) {
    crc = CRC_TABLE[(crc ^ bytes[i]) & 0xff] ^ (crc >>> 8);
  }
  return (crc ^ 0xffffffff) >>> 0;
}

function dosDateTime(d: Date): { time: number; date: number } {
  const time =
    ((d.getHours() & 0x1f) << 11) |
    ((d.getMinutes() & 0x3f) << 5) |
    ((d.getSeconds() >> 1) & 0x1f);
  const date =
    (((Math.max(1980, d.getFullYear()) - 1980) & 0x7f) << 9) |
    (((d.getMonth() + 1) & 0xf) << 5) |
    (d.getDate() & 0x1f);
  return { time, date };
}

/**
 * Build a ZIP archive (STORE method, UTF-8 file names) from the given
 * entries, in order. Deterministic layout: local header + data per
 * entry, then the central directory, then the end record.
 */
export function createZip(entries: ZipEntryInput[], now = new Date()): Uint8Array {
  const { time, date } = dosDateTime(now);
  const enc = new TextEncoder();
  const chunks: Uint8Array[] = [];
  const central: Uint8Array[] = [];
  let offset = 0;

  for (const entry of entries) {
    const nameBytes = enc.encode(entry.name);
    const crc = crc32(entry.data);
    const local = new Uint8Array(30);
    const lv = new DataView(local.buffer);
    lv.setUint32(0, 0x04034b50, true); // local file header
    lv.setUint16(4, 20, true); // version needed
    lv.setUint16(6, 0x0800, true); // flags: UTF-8 names
    lv.setUint16(8, 0, true); // method: stored
    lv.setUint16(10, time, true);
    lv.setUint16(12, date, true);
    lv.setUint32(14, crc, true);
    lv.setUint32(18, entry.data.length, true);
    lv.setUint32(22, entry.data.length, true);
    lv.setUint16(26, nameBytes.length, true);
    lv.setUint16(28, 0, true); // extra length
    chunks.push(local, nameBytes, entry.data);

    const cd = new Uint8Array(46);
    const cv = new DataView(cd.buffer);
    cv.setUint32(0, 0x02014b50, true); // central directory header
    cv.setUint16(4, 20, true); // version made by
    cv.setUint16(6, 20, true); // version needed
    cv.setUint16(8, 0x0800, true);
    cv.setUint16(10, 0, true);
    cv.setUint16(12, time, true);
    cv.setUint16(14, date, true);
    cv.setUint32(16, crc, true);
    cv.setUint32(20, entry.data.length, true);
    cv.setUint32(24, entry.data.length, true);
    cv.setUint16(28, nameBytes.length, true);
    // extra / comment / disk / attrs all zero
    cv.setUint32(42, offset, true); // local header offset
    central.push(cd, nameBytes);

    offset += local.length + nameBytes.length + entry.data.length;
  }

  const cdStart = offset;
  let cdSize = 0;
  for (const c of central) cdSize += c.length;
  const eocd = new Uint8Array(22);
  const ev = new DataView(eocd.buffer);
  ev.setUint32(0, 0x06054b50, true); // end of central directory
  ev.setUint16(8, entries.length, true);
  ev.setUint16(10, entries.length, true);
  ev.setUint32(12, cdSize, true);
  ev.setUint32(16, cdStart, true);

  const out = new Uint8Array(cdStart + cdSize + eocd.length);
  let pos = 0;
  for (const c of [...chunks, ...central, eocd]) {
    out.set(c, pos);
    pos += c.length;
  }
  return out;
}

/**
 * Read a ZIP archive produced by {@link createZip} (STORE entries
 * only) into a name → bytes map. Throws on anything malformed or
 * compressed — this reader deliberately covers only the bundles this
 * project writes.
 */
export function readZip(bytes: Uint8Array): Map<string, Uint8Array> {
  const dv = new DataView(bytes.buffer, bytes.byteOffset, bytes.byteLength);
  // Find the end-of-central-directory record (no archive comment).
  let eocd = -1;
  for (let i = bytes.length - 22; i >= 0; i--) {
    if (dv.getUint32(i, true) === 0x06054b50) {
      eocd = i;
      break;
    }
  }
  if (eocd < 0) throw new Error("not a ZIP archive (no end-of-central-directory record)");
  const count = dv.getUint16(eocd + 10, true);
  let pos = dv.getUint32(eocd + 16, true);
  const dec = new TextDecoder();
  const out = new Map<string, Uint8Array>();
  for (let n = 0; n < count; n++) {
    if (dv.getUint32(pos, true) !== 0x02014b50) {
      throw new Error("malformed ZIP archive (bad central directory header)");
    }
    const method = dv.getUint16(pos + 10, true);
    const crc = dv.getUint32(pos + 16, true);
    const size = dv.getUint32(pos + 20, true);
    const nameLen = dv.getUint16(pos + 28, true);
    const extraLen = dv.getUint16(pos + 30, true);
    const commentLen = dv.getUint16(pos + 32, true);
    const localOffset = dv.getUint32(pos + 42, true);
    const name = dec.decode(bytes.subarray(pos + 46, pos + 46 + nameLen));
    if (method !== 0) {
      throw new Error(`unsupported ZIP entry method ${method} for "${name}" (only stored entries are read)`);
    }
    // The data sits after this entry's local header, whose name/extra
    // lengths may differ from the central record's.
    if (dv.getUint32(localOffset, true) !== 0x04034b50) {
      throw new Error("malformed ZIP archive (bad local file header)");
    }
    const localNameLen = dv.getUint16(localOffset + 26, true);
    const localExtraLen = dv.getUint16(localOffset + 28, true);
    const dataStart = localOffset + 30 + localNameLen + localExtraLen;
    const data = bytes.slice(dataStart, dataStart + size);
    if (crc32(data) !== crc) {
      throw new Error(`CRC mismatch for ZIP entry "${name}"`);
    }
    out.set(name, data);
    pos += 46 + nameLen + extraLen + commentLen;
  }
  return out;
}
