/**
 * Segment-layout view over the clean-room FOTA parser — family-agnostic.
 *
 * The original parser work (fotaPackage.ts) targeted AB157x packages, which
 * carry chip/board TLVs (0x0020/0x0021) and NVDM/ROFS partition names. AB1562
 * packages (AirFirmwareDL corpus) use the SAME header/TLV/mover format but:
 *  - compression type 1 (LZMA only, no AES) instead of 2,
 *  - no chip/board/NVDM-flag TLVs at all,
 *  - a version TLV containing the literal placeholder "version_string"
 *    (the real version lives only in the filename / unpacked segment 0),
 *  - per-side (left/right) packages instead of one dual-bud package,
 *  - different segment roles: [header/config page, Xtensa application,
 *    NVKEY-style default record store, dual-volume ROFS] — see
 *    docs/firmware-analysis.md AB1562 section. In particular the AB1562 app
 *    is Xtensa, NOT Cortex-M, and there is no bootloader segment.
 *
 * This module exposes that layout parse-only. Actual decompression lives in
 * scripts/unpack_tb.py (Python stdlib lzma); the golden tests byte-match this
 * layout against that tool's manifests on the real AB1562 packages.
 */
import { parseFotaPackageEmu, type EmuFotaPackage } from "./fotaPackage";

export type TbFamily = "AB157x" | "AB1562" | "unknown";

export interface SegmentLayout {
  index: number;
  /** Role name — family-specific; see AB1562_SEGMENT_ROLES / AB157X_SEGMENT_ROLES. */
  role: string;
  /** Offset in the *unpacked* image (TLV srcOffset − 0x1000 package header). */
  unpackedOffset: number;
  length: number;
  /** Flash destination (masked form, as stored in the TLV). */
  dstAddress: number;
  /** Expected SHA-256 of the unpacked segment (TLV 0x0014), or null. */
  sha256: string | null;
}

export const AB157X_SEGMENT_ROLES = [
  "bootloader/fota-mover region",
  "CM4 application",
  "NVDM",
  "ROFS (chimes & voice prompts)",
] as const;

export const AB1562_SEGMENT_ROLES = [
  "header/config page (identity strings, partition table — not code)",
  "Xtensa application (MCU + HiFi DSP code, strings, rodata)",
  "NVKEY-style factory/default record store",
  "ROFS (two volumes: voice-command DB + MP3 chimes/prompts)",
] as const;

/**
 * Family detection from package evidence only:
 *  - chip TLV naming AB1571 → AB157x.
 *  - no chip TLV + compression type 1 + placeholder version → AB1562
 *    (every one of the 12 corpus packages matches this exactly).
 */
export function detectFamily(pkg: EmuFotaPackage): TbFamily {
  if (pkg.targetChip && /AB1571/i.test(pkg.targetChip)) return "AB157x";
  if (!pkg.targetChip && pkg.compressionType === 1) return "AB1562";
  return "unknown";
}

export function segmentLayout(pkg: EmuFotaPackage): SegmentLayout[] {
  const family = detectFamily(pkg);
  const roles = family === "AB1562" ? AB1562_SEGMENT_ROLES : family === "AB157x" ? AB157X_SEGMENT_ROLES : [];
  return pkg.movers.map((m, i) => ({
    index: i,
    role: roles[i] ?? `region ${i}`,
    unpackedOffset: m.srcOffset - 0x1000,
    length: m.length,
    dstAddress: m.dstAddress,
    sha256: pkg.regionShas[i] ?? null,
  }));
}

/** Total size of the unpacked image implied by the mover table. */
export function unpackedSize(pkg: EmuFotaPackage): number {
  return pkg.movers.reduce((max, m) => Math.max(max, m.srcOffset - 0x1000 + m.length), 0);
}

export interface UnpackView {
  family: TbFamily;
  compressionType: number;
  /** "lzma" for type 1, "aes-cbc+lzma" for type 2, otherwise "unknown". */
  compression: "lzma" | "aes-cbc+lzma" | "unknown";
  /** True when this package can be unpacked today with no key (type 1). */
  unpackableWithoutKey: boolean;
  version: string | null;
  /** AB1562 packages carry the placeholder "version_string" — flagged here. */
  versionIsPlaceholder: boolean;
  segments: SegmentLayout[];
  unpackedSize: number;
}

export function unpackView(data: Uint8Array): UnpackView {
  const pkg = parseFotaPackageEmu(data);
  return {
    family: detectFamily(pkg),
    compressionType: pkg.compressionType,
    compression: pkg.compressionType === 1 ? "lzma" : pkg.compressionType === 2 ? "aes-cbc+lzma" : "unknown",
    unpackableWithoutKey: pkg.compressionType === 1,
    version: pkg.version,
    versionIsPlaceholder: pkg.version === "version_string",
    segments: segmentLayout(pkg),
    unpackedSize: unpackedSize(pkg),
  };
}
