/**
 * Layer A — Clean-room reimplementation of the Airoha AB157x FOTA package parser.
 *
 * Written from the format evidence in docs/firmware-analysis.md (header SHA-256 at
 * [0..32] over file[0x100..], TLV records from 0x100), independently of src/lib/fota.ts.
 * The golden test (golden.test.ts) byte-matches this parser's output against the
 * original `parseFotaPackage()` on every bundled firmware sample — that comparison
 * is the binary-matching harness for the reimplementation effort.
 *
 * SHA-256 is the shared pure-TS implementation in ./ui/nodeCryptoShim.ts
 * (NIST-vector-tested), so this parser runs identically in Node, the
 * emulator UI bundle, and the Studio web app — no node:crypto, no Buffer.
 */
import { sha256Hex } from "./ui/nodeCryptoShim";

function toHex(bytes: Uint8Array): string {
  return Array.from(bytes, (b) => b.toString(16).padStart(2, "0")).join("");
}

export interface EmuMover { srcOffset: number; length: number; dstAddress: number }
export interface EmuFotaPackage {
  fileSize: number;
  headerSha256: string;
  computedSha256: string;
  sha256Valid: boolean;
  compressionType: number;
  version: string | null;
  targetProject: string | null;
  targetChip: string | null;
  targetBoard: string | null;
  movers: EmuMover[];
  regionShas: string[];
  nvdmIncompatible: boolean;
  isAB1571Compatible: boolean;
  /** Payload descriptor at header offset 0x106: [payloadOffset u32, payloadLength u32]. */
  payloadOffset: number;
  payloadLength: number;
}

export function extractProjectCodeEmu(version: string | null | undefined): string | null {
  if (!version) return null;
  const parts = version.trim().split(".");
  if (parts.length < 4 || !/^\d+$/.test(parts[2])) return null;
  return parts[2] === "1" ? "F01" : `S${parts[2]}`;
}

function asciiTrim(bytes: Uint8Array): string {
  let end = bytes.length;
  while (end > 0 && (bytes[end - 1] === 0 || bytes[end - 1] === 0xff)) end--;
  let s = "";
  for (let i = 0; i < end; i++) if (bytes[i] >= 32 && bytes[i] < 127) s += String.fromCharCode(bytes[i]);
  return s.trim();
}

export function parseFotaPackageEmu(data: Uint8Array): EmuFotaPackage {
  if (data.length < 0x1100) throw new Error("File is too small to be a valid Airoha FOTA package.");
  const headerSha256 = toHex(data.subarray(0, 32));
  const computedSha256 = sha256Hex(data.subarray(0x100));
  const dv = new DataView(data.buffer, data.byteOffset, data.byteLength);
  const payloadOffset = data.length >= 0x10a ? dv.getUint32(0x106, true) : 0;
  const payloadLength = data.length >= 0x10e ? dv.getUint32(0x10a, true) : 0;

  let compressionType = -1, version: string | null = null, targetChip: string | null = null, targetBoard: string | null = null;
  let nvdmIncompatible = false;
  const movers: EmuMover[] = []; const regionShas: string[] = [];
  let off = 0x100;
  while (off + 4 <= Math.min(data.length, 0x1000)) {
    const rtype = dv.getUint16(off, true); const rlen = dv.getUint16(off + 2, true);
    if (rtype === 0xffff || rtype === 0 || off + 4 + rlen > 0x1000) break;
    const val = data.subarray(off + 4, off + 4 + rlen);
    const vdv = new DataView(val.buffer, val.byteOffset, val.byteLength);
    if (rtype === 0x0011 && val.length >= 1) compressionType = val[0];
    else if (rtype === 0x0013) version = asciiTrim(val);
    else if (rtype === 0x0012 && val.length >= 4) {
      const n = vdv.getUint32(0, true);
      for (let i = 0; i < n && 4 + (i + 1) * 12 <= val.length; i++)
        movers.push({ srcOffset: vdv.getUint32(4 + i * 12, true), length: vdv.getUint32(4 + i * 12 + 4, true), dstAddress: vdv.getUint32(4 + i * 12 + 8, true) });
    } else if (rtype === 0x0014 && val.length >= 4) {
      const n = vdv.getUint32(0, true);
      for (let i = 0; i < n && 4 + (i + 1) * 32 <= val.length; i++)
        regionShas.push(toHex(val.subarray(4 + i * 32, 4 + (i + 1) * 32)));
    } else if (rtype === 0x0020) targetChip = asciiTrim(val);
    else if (rtype === 0x0021) targetBoard = asciiTrim(val);
    else if (rtype === 0x00f0 && val.length >= 1) nvdmIncompatible = val[0] !== 0;
    off += 4 + rlen;
  }
  return {
    fileSize: data.length, headerSha256, computedSha256, sha256Valid: headerSha256 === computedSha256,
    compressionType, version, targetProject: extractProjectCodeEmu(version), targetChip, targetBoard,
    movers, regionShas, nvdmIncompatible,
    isAB1571Compatible: Boolean(targetChip && /AB1571/i.test(targetChip)),
    payloadOffset, payloadLength,
  };
}

/** Partition view of a package: one entry per mover, in flash-destination order. */
export function partitionTable(pkg: EmuFotaPackage) {
  const names = ["bootloader/fota-mover region", "CM4 application", "NVDM", "ROFS (chimes & voice prompts)"];
  return pkg.movers.map((m, i) => ({
    index: i,
    name: names[i] ?? `region ${i}`,
    // TLV srcOffset is in the *unpacked* image space offset by the 0x1000 package header
    // (evidence: scripts/build_ultra_launch.py BOUNDS vs TLV values, see analysis doc).
    unpackedOffset: m.srcOffset - 0x1000,
    length: m.length,
    dstAddress: m.dstAddress,
    dstAddressUnmasked: (m.dstAddress | 0x08000000) >>> 0,
    regionSha256: pkg.regionShas[i] ?? null,
  }));
}
