/**
 * Huilian (StarFun / SmartLinkCore) OTA firmware parser, validator, and flasher.
 *
 * Wire protocol and `.up` container format verified directly from StarFun:
 * - `com.sjbt.base.ui.SettingMoreActivity` (live OTA state machine & framing)
 * - `com.shenju.ota.BtOtaHelper` & `com.shenju.ota.OtaCmdConfig` (preflight & chunk packing)
 * - `com.shenju.ota.utils.BtUtils` (`getUploadContent` `.up` parser)
 * - `libuparser-lib.so` (`SmartLinkCore::CLFSR::crc8_maxim`, `SmartLinkCore::CLFSR::get_crc`)
 *
 * Wire summary (over Bluetooth Classic SPP 0x1101):
 * - Preflight (`0xC0`): `C009` battery/charging, `C013` OTA support (`0x01`/`0x03`),
 *   `C012` dual-bud status (`0x02` = single bud blocked), `C011` work/OTA mode.
 * - OTA control (`55 AA`): `[55, AA, cmd, side, 00, crc8]` for `0x80` Enter, `0x81` Prepare,
 *   `0x84` Verify CRC-16, `0x04` Reboot.
 * - OTA metadata (`55 AA 82`): `[55, AA, 82, side, 08, crc16 LE32, totalLen LE32, crc8]`
 *   where `crc16` is CRC-16/CCITT (init `0xFFFF`, poly `0x1021`) over `[indexPosition..otaPosition)`.
 * - OTA data (`55 AA 83`): `[55, AA, 83, (len+8) LE16, offset LE32, len LE32, data..., crc8]`
 *   sent in 512-byte chunks across `[firmwarePosition..otaPosition)`, followed LAST by the
 *   partition index table at `indexPosition`.
 *
 * IMPORTANT: Unlike TigerBuilder / Airoha TWS FOTA (which relays to the partner bud in a single
 * transaction), StarFun flashes Huilian buds sequentially (Left `0x11`, then Right `0x22`,
 * unless firmware reports dual-sync `0x33`). After the first bud finishes and reboots, reconnect
 * and run the same `.up` image to update the second bud.
 */

import { crc16Ccitt, crc8Maxim, type HuilianClient } from "./huilian";

export const HUILIAN_OTA_HEADER_0 = 0x55;
export const HUILIAN_OTA_HEADER_1 = 0xaa;

export const HUILIAN_OTA_CMD = {
  REBOOT: 0x04,
  ENTER: 0x80,
  PREPARE: 0x81,
  METADATA: 0x82,
  DATA: 0x83,
  VERIFY: 0x84,
} as const;

export const HUILIAN_OTA_SIDE = {
  LEFT: 0x11,
  RIGHT: 0x22,
  BOTH: 0x33,
} as const;

export type HuilianOtaSide =
  | typeof HUILIAN_OTA_SIDE.LEFT
  | typeof HUILIAN_OTA_SIDE.RIGHT
  | typeof HUILIAN_OTA_SIDE.BOTH
  | number;

export const HUILIAN_UP_MAGIC = "CONFIG";
export const HUILIAN_UP_HEADER_LENGTH = 256;
export const HUILIAN_OTA_CHUNK_SIZE = 512;
export const HUILIAN_OTA_MAX_RETRIES = 6;
export const HUILIAN_OTA_TIMEOUT_MS = 6000;
export const HUILIAN_MIN_BATTERY_PERCENT = 40;
export const HUILIAN_MAX_UP_FILE_BYTES = 16 * 1024 * 1024;

export interface HuilianUpPartition {
  tag: string;
  offset: number;
  length: number;
  crc: number;
}

export interface HuilianUpPackageInfo {
  magic: string;
  fileSize: number;
  version: string;
  indexPosition: number;
  indexLength: number;
  partitionCount: number;
  partitions: HuilianUpPartition[];
  firmwarePosition: number;
  firmwareLength: number;
  otaPosition: number;
  /** Length of `[indexPosition .. otaPosition)` covered by CRC-16/CCITT in `55AA82`. */
  transferRegionLength: number;
  /** Length of `[firmwarePosition .. otaPosition)` transferred in 512-byte chunks before the index table. */
  dataRegionLength: number;
  /** Total `55AA83` frames: ceil(dataRegionLength / 512) + 1 trailing index table frame. */
  chunkCount: number;
  /** CRC-16/CCITT (init 0xFFFF, poly 0x1021) over `[indexPosition .. otaPosition)`. */
  crc16Ccitt: number;
  /** Full-file lowercase hex SHA-256 digest. */
  sha256: string;
  /** Partition index table bytes (`(partitionCount + 1) * 16` bytes), written LAST. */
  indexBytes: Uint8Array;
  /** Firmware payload region (`[firmwarePosition .. otaPosition)`). */
  dataRegionBytes: Uint8Array;
  /** Full indexed region (`[indexPosition .. otaPosition)`). */
  withIndexBytes: Uint8Array;
}

export interface HuilianOtaChunk {
  index: number;
  offset: number;
  length: number;
  isIndexChunk: boolean;
  frame: Uint8Array;
}

export interface HuilianOtaResponse {
  cmd: number;
  side: number;
  payloadLength: number;
  status: number;
  payload: Uint8Array;
  /** Echoed offset (u32 LE) when `cmd === 0x83` and payload length >= 9. */
  echoedOffset?: number;
  /** Echoed data length (u32 LE) when `cmd === 0x83` and payload length >= 9. */
  echoedLength?: number;
  /** `true` if trailing CRC-8 matched, `false` if mismatched, `null` if omitted by device. */
  crcValid: boolean | null;
  raw: Uint8Array;
}

export interface HuilianOtaPreflightResult {
  ok: boolean;
  reasons: string[];
  minBatteryPercent: number;
  leftConnected: boolean;
  rightConnected: boolean;
  leftBattery: number | null;
  rightBattery: number | null;
  caseBattery: number | null;
  leftCharging: boolean;
  rightCharging: boolean;
  otaSupported: boolean | null;
  otaSupportRaw: number | null;
  inOtaMode: boolean | null;
  dualStatusRaw: number | null;
  singleBudOnly: boolean;
  versionMismatch: boolean;
}

export type HuilianOtaStage =
  | "preflight"
  | "enter-ota"
  | "prepare"
  | "metadata"
  | "transfer"
  | "verify"
  | "reboot"
  | "complete";

export interface HuilianOtaProgress {
  stage: HuilianOtaStage;
  percent: number;
  message: string;
  activeSide?: number;
  sideLabel?: string;
  chunksSent?: number;
  chunksTotal?: number;
  bytesSent?: number;
  bytesTotal?: number;
}

export interface HuilianOtaOptions {
  signal?: AbortSignal;
  minBatteryPercent?: number;
  timeoutMs?: number;
  maxRetries?: number;
  /** Skip `55AA04` reboot at the end (for diagnostics/tests only; defaults to false). */
  skipReboot?: boolean;
  onProgress?: (progress: HuilianOtaProgress) => void;
}

export interface HuilianOtaResult {
  activeSide: number;
  sideLabel: string;
  version: string;
  chunksSent: number;
  bytesTransferred: number;
  crc16Ccitt: number;
  rebooted: boolean;
  needsSecondBudPass: boolean;
}

export function sideLabel(side: number): string {
  if (side === HUILIAN_OTA_SIDE.LEFT) return "Left bud";
  if (side === HUILIAN_OTA_SIDE.RIGHT) return "Right bud";
  if (side === HUILIAN_OTA_SIDE.BOTH) return "Both buds";
  return `Side 0x${(side & 0xff).toString(16).toUpperCase().padStart(2, "0")}`;
}

function bytesToHexLower(bytes: Uint8Array): string {
  let out = "";
  for (let i = 0; i < bytes.length; i++) {
    out += bytes[i].toString(16).padStart(2, "0");
  }
  return out;
}

function decodeAsciiTag(bytes: Uint8Array): string {
  let out = "";
  for (let i = 0; i < bytes.length; i++) {
    const b = bytes[i];
    if (b === 0) break;
    if (b < 0x20 || b > 0x7e) return "";
    out += String.fromCharCode(b);
  }
  return out;
}

async function sha256Hex(bytes: Uint8Array): Promise<string> {
  const copy = new Uint8Array(bytes.byteLength);
  copy.set(bytes);
  const digest = await crypto.subtle.digest("SHA-256", copy.buffer);
  return bytesToHexLower(new Uint8Array(digest));
}

/**
 * Strictly parse and validate a Huilian / StarFun `.up` firmware package.
 * Matches `BtOtaHelper.getUpInfo` + `BtUtils.getUploadContent` byte-for-byte
 * and rejects non-Huilian, truncated, or structurally inconsistent files.
 */
export async function parseHuilianUpPackage(
  bytes: Uint8Array,
): Promise<HuilianUpPackageInfo> {
  if (bytes.length < HUILIAN_UP_HEADER_LENGTH + 96) {
    throw new Error(
      `File is too small to be a Huilian .up firmware image (${bytes.length} bytes; minimum ${HUILIAN_UP_HEADER_LENGTH + 96} bytes).`,
    );
  }
  if (bytes.length > HUILIAN_MAX_UP_FILE_BYTES) {
    throw new Error(
      `File exceeds the 16 MB safety limit for Huilian .up images (${bytes.length} bytes).`,
    );
  }

  const magic = decodeAsciiTag(bytes.subarray(0, 6));
  if (magic.toUpperCase() !== HUILIAN_UP_MAGIC) {
    throw new Error(
      `Invalid Huilian .up header magic (expected "CONFIG", got ${magic ? `"${magic}"` : "non-ASCII bytes"}). Make sure you selected a Huilian StarFun .up firmware image, not a TigerBuilder/Airoha .bin.`,
    );
  }

  const body = bytes.subarray(HUILIAN_UP_HEADER_LENGTH);
  const bodyDv = new DataView(body.buffer, body.byteOffset, body.byteLength);

  // BtUtils.getUploadContent: body[32..36] (u32 LE) = indexPosition
  const indexPosition = bodyDv.getUint32(32, true);
  if (indexPosition < 96 || indexPosition + 16 > body.length) {
    throw new Error(
      `Invalid Huilian partition index offset 0x${indexPosition.toString(16).toUpperCase()} (body size ${body.length} bytes).`,
    );
  }

  const partitionCount = bodyDv.getUint32(indexPosition, true);
  if (partitionCount < 2 || partitionCount > 64) {
    throw new Error(
      `Unexpected Huilian partition count (${partitionCount}); expected between 2 and 64 partitions.`,
    );
  }

  const indexLength = (partitionCount + 1) * 16;
  if (indexPosition + indexLength > body.length) {
    throw new Error(
      `Partition index table (${indexLength} bytes at 0x${indexPosition.toString(16).toUpperCase()}) extends past end of file.`,
    );
  }

  const versionNum = bodyDv.getUint32(indexPosition + 4, true);
  const version = String(versionNum);

  const partitions: HuilianUpPartition[] = [];
  let firmPart: HuilianUpPartition | null = null;
  let otapPart: HuilianUpPartition | null = null;

  for (let i = 1; i <= partitionCount; i++) {
    const entryOff = indexPosition + i * 16;
    const tag = decodeAsciiTag(body.subarray(entryOff, entryOff + 4));
    if (!tag) {
      throw new Error(
        `Partition #${i} has an invalid non-ASCII tag; refusing corrupted .up index table.`,
      );
    }
    const offset = bodyDv.getUint32(entryOff + 4, true);
    const length = bodyDv.getUint32(entryOff + 8, true);
    const crc = bodyDv.getUint32(entryOff + 12, true);
    const part: HuilianUpPartition = { tag, offset, length, crc };
    partitions.push(part);
    if (tag === "FIRM") firmPart = part;
    if (tag === "OTAP") otapPart = part;
  }

  if (!firmPart) {
    throw new Error(
      'Missing required "FIRM" partition in Huilian .up index table.',
    );
  }
  if (!otapPart) {
    throw new Error(
      'Missing required "OTAP" partition marker in Huilian .up index table.',
    );
  }

  const firmwarePosition = firmPart.offset;
  const firmwareLength = firmPart.length;
  const otaPosition = otapPart.offset;

  if (firmwareLength <= 0) {
    throw new Error('"FIRM" partition has zero length.');
  }
  if (firmwarePosition < indexPosition + indexLength) {
    throw new Error(
      `"FIRM" partition offset (0x${firmwarePosition.toString(16).toUpperCase()}) overlaps the partition index table.`,
    );
  }
  if (otaPosition <= firmwarePosition || otaPosition > body.length) {
    throw new Error(
      `"OTAP" boundary offset (0x${otaPosition.toString(16).toUpperCase()}) is out of range for firmware at 0x${firmwarePosition.toString(16).toUpperCase()} (body size ${body.length}).`,
    );
  }
  if (firmwarePosition + firmwareLength > otaPosition) {
    throw new Error(
      `"FIRM" partition (${firmwareLength} bytes at 0x${firmwarePosition.toString(16).toUpperCase()}) exceeds "OTAP" boundary 0x${otaPosition.toString(16).toUpperCase()}.`,
    );
  }

  const indexBytes = body.slice(indexPosition, indexPosition + indexLength);
  const withIndexBytes = body.slice(indexPosition, otaPosition);
  const dataRegionBytes = body.slice(firmwarePosition, otaPosition);

  // Exact match to StarFun BtOtaHelper / SettingMoreActivity:
  // CRC-16/CCITT (poly 0x1021, init 0xFFFF) streamed over upPartByteArrayWithIndex.
  const crc16 = crc16Ccitt(0xffff, withIndexBytes);
  const sha256 = await sha256Hex(bytes);
  const chunkCount =
    Math.ceil(dataRegionBytes.length / HUILIAN_OTA_CHUNK_SIZE) + 1;

  return {
    magic: magic.toUpperCase(),
    fileSize: bytes.length,
    version,
    indexPosition,
    indexLength,
    partitionCount,
    partitions,
    firmwarePosition,
    firmwareLength,
    otaPosition,
    transferRegionLength: withIndexBytes.length,
    dataRegionLength: dataRegionBytes.length,
    chunkCount,
    crc16Ccitt: crc16,
    sha256,
    indexBytes,
    dataRegionBytes,
    withIndexBytes,
  };
}

/**
 * Build a 6-byte StarFun `55 AA` OTA control command (`0x80`, `0x81`, `0x84`, `0x04`).
 * Wire format: `[0x55, 0xAA, cmd, side, 0x00, crc8Maxim(bytes[0..5])]`.
 */
export function buildHuilianOtaControlFrame(
  cmd: number,
  side: number = HUILIAN_OTA_SIDE.LEFT,
): Uint8Array {
  const frame = new Uint8Array(6);
  frame[0] = HUILIAN_OTA_HEADER_0;
  frame[1] = HUILIAN_OTA_HEADER_1;
  frame[2] = cmd & 0xff;
  frame[3] = side & 0xff;
  frame[4] = 0x00;
  frame[5] = crc8Maxim(frame.subarray(0, 5));
  return frame;
}

/**
 * Build the 14-byte StarFun `55 AA 82` OTA metadata frame (CRC-16/CCITT + length).
 * Wire format: `[0x55, 0xAA, 0x82, side, 0x08, crc16(u32 LE), totalLength(u32 LE), crc8]`.
 */
export function buildHuilianOtaMetadataFrame(
  crc16: number,
  totalLength: number,
  side: number = HUILIAN_OTA_SIDE.LEFT,
): Uint8Array {
  const frame = new Uint8Array(14);
  const dv = new DataView(frame.buffer);
  frame[0] = HUILIAN_OTA_HEADER_0;
  frame[1] = HUILIAN_OTA_HEADER_1;
  frame[2] = HUILIAN_OTA_CMD.METADATA;
  frame[3] = side & 0xff;
  frame[4] = 0x08;
  dv.setUint32(5, crc16 & 0xffff, true);
  dv.setUint32(9, totalLength >>> 0, true);
  frame[13] = crc8Maxim(frame.subarray(0, 13));
  return frame;
}

/**
 * Build a StarFun `55 AA 83` data chunk frame.
 * Wire format: `[0x55, 0xAA, 0x83, (len+8)(u16 LE), offset(u32 LE), len(u32 LE), data..., crc8]`.
 */
export function buildHuilianOtaChunkFrame(
  offset: number,
  data: Uint8Array,
): Uint8Array {
  const frame = new Uint8Array(13 + data.length + 1);
  const dv = new DataView(frame.buffer);
  frame[0] = HUILIAN_OTA_HEADER_0;
  frame[1] = HUILIAN_OTA_HEADER_1;
  frame[2] = HUILIAN_OTA_CMD.DATA;
  dv.setUint16(3, (data.length + 8) & 0xffff, true);
  dv.setUint32(5, offset >>> 0, true);
  dv.setUint32(9, data.length >>> 0, true);
  frame.set(data, 13);
  frame[frame.length - 1] = crc8Maxim(frame.subarray(0, frame.length - 1));
  return frame;
}

/**
 * Pack a validated `.up` package into ordered `55 AA 83` chunk frames matching
 * `OtaCmdConfig.packCmd83Data` / `SettingMoreActivity.packCmd83Data`:
 * 1. All 512-byte slices of `dataRegionBytes` starting at `firmwarePosition`.
 * 2. The partition index table (`indexBytes`) at `indexPosition` written LAST.
 */
export function packHuilianOtaChunks(
  pkg: HuilianUpPackageInfo,
): HuilianOtaChunk[] {
  const chunks: HuilianOtaChunk[] = [];
  const data = pkg.dataRegionBytes;
  let idx = 0;

  for (let off = 0; off < data.length; off += HUILIAN_OTA_CHUNK_SIZE) {
    const slice = data.subarray(
      off,
      Math.min(off + HUILIAN_OTA_CHUNK_SIZE, data.length),
    );
    const flashOffset = pkg.firmwarePosition + off;
    chunks.push({
      index: idx++,
      offset: flashOffset,
      length: slice.length,
      isIndexChunk: false,
      frame: buildHuilianOtaChunkFrame(flashOffset, slice),
    });
  }

  chunks.push({
    index: idx,
    offset: pkg.indexPosition,
    length: pkg.indexBytes.length,
    isIndexChunk: true,
    frame: buildHuilianOtaChunkFrame(pkg.indexPosition, pkg.indexBytes),
  });

  return chunks;
}

/**
 * Parse a single complete `55 AA` OTA response frame.
 */
export function parseHuilianOtaResponse(
  frame: Uint8Array,
): HuilianOtaResponse | null {
  if (
    frame.length < 6 ||
    frame[0] !== HUILIAN_OTA_HEADER_0 ||
    frame[1] !== HUILIAN_OTA_HEADER_1
  ) {
    return null;
  }
  const cmd = frame[2];
  const side = frame[3];
  const payloadLength = frame[4];
  if (frame.length < 5 + payloadLength || payloadLength < 1) {
    return null;
  }

  const payload = frame.slice(5, 5 + payloadLength);
  const status = payload[0];

  let crcValid: boolean | null = null;
  if (frame.length >= 5 + payloadLength + 1) {
    const expectedCrc = crc8Maxim(frame.subarray(0, 5 + payloadLength));
    crcValid = expectedCrc === frame[5 + payloadLength];
  }

  let echoedOffset: number | undefined;
  let echoedLength: number | undefined;
  if (cmd === HUILIAN_OTA_CMD.DATA && payload.length >= 9) {
    const dv = new DataView(
      payload.buffer,
      payload.byteOffset,
      payload.byteLength,
    );
    echoedOffset = dv.getUint32(1, true);
    echoedLength = dv.getUint32(5, true);
  }

  return {
    cmd,
    side,
    payloadLength,
    status,
    payload,
    echoedOffset,
    echoedLength,
    crcValid,
    raw: frame.slice(),
  };
}

/**
 * Stateful byte-stream parser for `55 AA` Huilian OTA responses over RFCOMM/SPP.
 * Safely skips non-OTA (`0xC0`) bytes and reassembles fragmented responses.
 */
export class HuilianOtaStreamParser {
  private buf: Uint8Array = new Uint8Array(0);

  reset(): void {
    this.buf = new Uint8Array(0);
  }

  feed(chunk: Uint8Array): HuilianOtaResponse[] {
    if (chunk.length === 0) return [];
    const merged = new Uint8Array(this.buf.length + chunk.length);
    merged.set(this.buf, 0);
    merged.set(chunk, this.buf.length);
    this.buf = merged;

    const out: HuilianOtaResponse[] = [];
    while (this.buf.length >= 2) {
      // Scan forward to `55 AA`
      let start = -1;
      for (let i = 0; i <= this.buf.length - 2; i++) {
        if (
          this.buf[i] === HUILIAN_OTA_HEADER_0 &&
          this.buf[i + 1] === HUILIAN_OTA_HEADER_1
        ) {
          start = i;
          break;
        }
      }
      if (start === -1) {
        // Keep trailing 0x55 in case next chunk starts with 0xAA
        this.buf =
          this.buf[this.buf.length - 1] === HUILIAN_OTA_HEADER_0
            ? this.buf.slice(this.buf.length - 1)
            : new Uint8Array(0);
        break;
      }
      if (start > 0) {
        this.buf = this.buf.slice(start);
      }

      if (this.buf.length < 6) break;

      const payloadLen = this.buf[4];
      if (payloadLen === 0 || payloadLen > 64) {
        // Not a valid OTA response header; advance past 0x55
        this.buf = this.buf.slice(1);
        continue;
      }

      const bodyEnd = 5 + payloadLen;
      if (this.buf.length < bodyEnd) break;

      // Determine whether a trailing CRC-8 byte is present
      let frameEnd = bodyEnd;
      if (this.buf.length >= bodyEnd + 1) {
        const expectedCrc = crc8Maxim(this.buf.subarray(0, bodyEnd));
        const nextIsHeader =
          this.buf.length >= bodyEnd + 2 &&
          this.buf[bodyEnd] === HUILIAN_OTA_HEADER_0 &&
          this.buf[bodyEnd + 1] === HUILIAN_OTA_HEADER_1;
        if (this.buf[bodyEnd] === expectedCrc || !nextIsHeader) {
          frameEnd = bodyEnd + 1;
        }
      }

      const parsed = parseHuilianOtaResponse(this.buf.subarray(0, frameEnd));
      this.buf = this.buf.slice(frameEnd);
      if (parsed) out.push(parsed);
    }

    return out;
  }
}

/**
 * Run live Huilian OTA preflight checks over `0xC0`:
 * - `C0 09` battery & connection state (both buds connected, not charging, >= minBatteryPercent)
 * - `C0 13` OTA support flag (`0x01` or `0x03`, matching `BtOtaHelper.java`)
 * - `C0 12` dual-bud link & version status (`0x02` = single bud blocked; `0x01` = L/R mismatch warning)
 * - `C0 11` work / OTA mode status (`0x01` = already in OTA mode)
 */
export async function checkHuilianOtaPreflight(
  client: HuilianClient,
  opts: { minBatteryPercent?: number } = {},
): Promise<HuilianOtaPreflightResult> {
  const minBatteryPercent =
    opts.minBatteryPercent ?? HUILIAN_MIN_BATTERY_PERCENT;
  const reasons: string[] = [];

  const safeCmd = async (hex: string): Promise<Uint8Array | null> => {
    try {
      return await client.sendHex(hex, 2000);
    } catch {
      return null;
    }
  };

  const battResp = await safeCmd("C009");
  const otaCapResp = await safeCmd("C013");
  const dualResp = await safeCmd("C012");
  const workResp = await safeCmd("C011");

  const rightRaw = battResp && battResp.length >= 6 ? battResp[3] : 0xff;
  const leftRaw = battResp && battResp.length >= 6 ? battResp[4] : 0xff;
  const caseRaw = battResp && battResp.length >= 6 ? battResp[5] : 0xff;

  const rightConnected = rightRaw !== 0xff;
  const leftConnected = leftRaw !== 0xff;
  const rightCharging = rightConnected && rightRaw >= 0x80;
  const leftCharging = leftConnected && leftRaw >= 0x80;
  const rightBattery = rightConnected
    ? rightCharging
      ? rightRaw & 0x7f
      : rightRaw
    : null;
  const leftBattery = leftConnected
    ? leftCharging
      ? leftRaw & 0x7f
      : leftRaw
    : null;
  const caseBattery =
    caseRaw === 0xff ? null : caseRaw >= 0x80 ? caseRaw & 0x7f : caseRaw;

  const otaSupportRaw =
    otaCapResp && otaCapResp.length >= 4 ? otaCapResp[3] : null;
  const otaSupported =
    otaSupportRaw === null
      ? null
      : otaSupportRaw === 0x01 || otaSupportRaw === 0x03;

  const dualStatusRaw = dualResp && dualResp.length >= 4 ? dualResp[3] : null;
  const singleBudOnly = dualStatusRaw === 0x02;
  const versionMismatch = dualStatusRaw === 0x01;

  const inOtaMode =
    workResp && workResp.length >= 4 ? workResp[3] === 0x01 : null;

  if (!battResp || battResp.length < 6) {
    reasons.push("Could not read live battery status (C009) from the earbuds.");
  } else {
    if (!leftConnected || !rightConnected) {
      const missing = [
        !leftConnected ? "Left" : null,
        !rightConnected ? "Right" : null,
      ]
        .filter(Boolean)
        .join(" and ");
      reasons.push(
        `Both earbuds must be out of the case and connected (${missing} bud not detected).`,
      );
    }
    if (leftCharging || rightCharging) {
      reasons.push(
        "Take both earbuds out of the charging case before flashing.",
      );
    }
    if (
      (leftBattery !== null && leftBattery < minBatteryPercent) ||
      (rightBattery !== null && rightBattery < minBatteryPercent)
    ) {
      reasons.push(
        `Battery too low (Left ${leftBattery ?? "?"}%, Right ${rightBattery ?? "?"}%). Charge both earbuds to at least ${minBatteryPercent}% before flashing.`,
      );
    }
  }

  if (singleBudOnly) {
    reasons.push(
      "Earbuds reported single-bud mode (C012 = 0x02). Both earbuds must be linked before flashing.",
    );
  }

  if (otaSupported === false) {
    reasons.push(
      `This Huilian firmware reported OTA unsupported (C013 = 0x${(otaSupportRaw ?? 0).toString(16).toUpperCase().padStart(2, "0")}).`,
    );
  } else if (otaSupported === null) {
    reasons.push(
      "Could not verify OTA support flag (C013) from the earbuds; refusing to flash blind.",
    );
  }

  return {
    ok: reasons.length === 0,
    reasons,
    minBatteryPercent,
    leftConnected,
    rightConnected,
    leftBattery,
    rightBattery,
    caseBattery,
    leftCharging,
    rightCharging,
    otaSupported,
    otaSupportRaw,
    inOtaMode,
    dualStatusRaw,
    singleBudOnly,
    versionMismatch,
  };
}

function throwIfAborted(signal?: AbortSignal): void {
  if (signal?.aborted) {
    throw new Error(
      "Huilian firmware update aborted before completion. If cancelled before the final index chunk, the previous firmware remains intact.",
    );
  }
}

/**
 * Execute the verified StarFun `55 AA` OTA flash state machine on a connected Huilian device.
 *
 * Stages:
 * 1. `preflight` — Validate `.up` package + query `C009`, `C013`, `C012`, `C011`
 * 2. `enter-ota` — Send `55 AA 80` (detect active side `0x11`/`0x22`/`0x33`, reject `0x03` multipoint)
 * 3. `prepare` — Send `55 AA 81` (prepare/erase target OTA slot)
 * 4. `metadata` — Send `55 AA 82` (CRC-16/CCITT + transfer region length)
 * 5. `transfer` — Send `55 AA 83` 512-byte chunks + trailing index table, verifying echoed offset+length
 * 6. `verify` — Send `55 AA 84` (on-bud CRC-16/CCITT integrity verification)
 * 7. `reboot` — Send `55 AA 04` (reboot updated bud to apply image)
 */
export async function flashHuilianOta(
  client: HuilianClient,
  pkgOrBytes: HuilianUpPackageInfo | Uint8Array,
  options: HuilianOtaOptions = {},
): Promise<HuilianOtaResult> {
  const {
    signal,
    minBatteryPercent = HUILIAN_MIN_BATTERY_PERCENT,
    timeoutMs = HUILIAN_OTA_TIMEOUT_MS,
    maxRetries = HUILIAN_OTA_MAX_RETRIES,
    skipReboot = false,
    onProgress,
  } = options;

  const emit = (p: HuilianOtaProgress) => onProgress?.(p);

  throwIfAborted(signal);
  emit({
    stage: "preflight",
    percent: 0,
    message: "Validating Huilian .up image and running earbud preflight checks…",
  });

  const pkg =
    pkgOrBytes instanceof Uint8Array
      ? await parseHuilianUpPackage(pkgOrBytes)
      : pkgOrBytes;

  throwIfAborted(signal);
  const preflight = await checkHuilianOtaPreflight(client, {
    minBatteryPercent,
  });
  if (!preflight.ok) {
    throw new Error(preflight.reasons[0] ?? "Huilian OTA preflight failed.");
  }

  const chunks = packHuilianOtaChunks(pkg);
  const parser = new HuilianOtaStreamParser();
  const pendingWaiters: Array<{
    cmd: number;
    resolve: (res: HuilianOtaResponse) => void;
    reject: (err: Error) => void;
    timer: ReturnType<typeof setTimeout>;
  }> = [];

  const rejectAll = (err: Error) => {
    while (pendingWaiters.length > 0) {
      const w = pendingWaiters.shift()!;
      clearTimeout(w.timer);
      w.reject(err);
    }
  };

  const unsubData = client.transport.onData((chunk) => {
    const frames = parser.feed(chunk);
    for (const f of frames) {
      const idx = pendingWaiters.findIndex((w) => w.cmd === f.cmd);
      if (idx !== -1) {
        const [w] = pendingWaiters.splice(idx, 1);
        clearTimeout(w.timer);
        w.resolve(f);
      }
    }
  });

  const unsubDisc = client.transport.onDisconnect(() => {
    rejectAll(
      new Error("Bluetooth SPP link dropped during Huilian OTA transfer."),
    );
  });

  const onAbort = () => {
    rejectAll(
      new Error(
        "Huilian firmware update cancelled by user before completion.",
      ),
    );
  };
  signal?.addEventListener("abort", onAbort, { once: true });

  const sendOtaAndWait = async (
    frame: Uint8Array,
    expectedCmd: number,
  ): Promise<HuilianOtaResponse> => {
    throwIfAborted(signal);
    if (!client.transport.connected) {
      throw new Error("Huilian Bluetooth SPP transport is not connected.");
    }
    const respPromise = new Promise<HuilianOtaResponse>((resolve, reject) => {
      const timer = setTimeout(() => {
        const idx = pendingWaiters.findIndex((w) => w.timer === timer);
        if (idx !== -1) pendingWaiters.splice(idx, 1);
        reject(
          new Error(
            `Timeout waiting for Huilian OTA response 0x${expectedCmd.toString(16).toUpperCase().padStart(2, "0")}.`,
          ),
        );
      }, timeoutMs);
      pendingWaiters.push({ cmd: expectedCmd, resolve, reject, timer });
    });
    await client.transport.write(frame);
    const resp = await respPromise;
    if (resp.crcValid === false) {
      throw new Error(
        `Corrupted CRC-8 on Huilian OTA response 0x${expectedCmd.toString(16).toUpperCase().padStart(2, "0")}.`,
      );
    }
    return resp;
  };

  const sendWithRetry = async (
    buildFrame: () => Uint8Array,
    expectedCmd: number,
    validate?: (resp: HuilianOtaResponse) => string | null,
  ): Promise<HuilianOtaResponse> => {
    let lastError: Error | null = null;
    for (let attempt = 0; attempt <= maxRetries; attempt++) {
      throwIfAborted(signal);
      try {
        const resp = await sendOtaAndWait(buildFrame(), expectedCmd);
        if (validate) {
          const mismatch = validate(resp);
          if (mismatch) {
            lastError = new Error(mismatch);
            if (attempt < maxRetries) continue;
            throw lastError;
          }
        }
        return resp;
      } catch (e) {
        if (signal?.aborted || !client.transport.connected) throw e;
        lastError = e instanceof Error ? e : new Error(String(e));
        if (attempt >= maxRetries) throw lastError;
      }
    }
    throw lastError ?? new Error("Huilian OTA command failed.");
  };

  try {
    // Stage 1: Enter OTA mode (`55 AA 80`)
    let activeSide: number = HUILIAN_OTA_SIDE.LEFT;
    emit({
      stage: "enter-ota",
      percent: 4,
      message: "Entering Huilian OTA mode (55 AA 80)…",
    });

    const enterResp = await sendWithRetry(
      () => buildHuilianOtaControlFrame(HUILIAN_OTA_CMD.ENTER, activeSide),
      HUILIAN_OTA_CMD.ENTER,
    );
    activeSide = enterResp.side || activeSide;
    const label = sideLabel(activeSide);

    if (enterResp.status === 0x03) {
      throw new Error(
        "Earbuds rejected OTA entry (status 0x03: multipoint active). Disconnect the earbuds from any other phone or device, then retry.",
      );
    }
    if (enterResp.status !== 0x00) {
      throw new Error(
        `Earbuds refused Huilian OTA mode (55 AA 80 status 0x${enterResp.status.toString(16).toUpperCase().padStart(2, "0")}).`,
      );
    }

    // Stage 2: Prepare / erase OTA slot (`55 AA 81`)
    emit({
      stage: "prepare",
      percent: 8,
      activeSide,
      sideLabel: label,
      message: `Preparing ${label.toLowerCase()} OTA slot (55 AA 81)…`,
    });

    const prepResp = await sendWithRetry(
      () => buildHuilianOtaControlFrame(HUILIAN_OTA_CMD.PREPARE, activeSide),
      HUILIAN_OTA_CMD.PREPARE,
    );
    activeSide = prepResp.side || activeSide;
    if (prepResp.status !== 0x00) {
      throw new Error(
        `Failed to prepare ${sideLabel(activeSide).toLowerCase()} OTA slot (55 AA 81 status 0x${prepResp.status.toString(16).toUpperCase().padStart(2, "0")}).`,
      );
    }

    // Stage 3: Send CRC-16/CCITT + length metadata (`55 AA 82`)
    emit({
      stage: "metadata",
      percent: 12,
      activeSide,
      sideLabel: sideLabel(activeSide),
      message: `Sending image CRC-16 (0x${pkg.crc16Ccitt.toString(16).toUpperCase().padStart(4, "0")}) and size (${pkg.transferRegionLength} B)…`,
    });

    const metaResp = await sendWithRetry(
      () =>
        buildHuilianOtaMetadataFrame(
          pkg.crc16Ccitt,
          pkg.transferRegionLength,
          activeSide,
        ),
      HUILIAN_OTA_CMD.METADATA,
    );
    activeSide = metaResp.side || activeSide;
    if (metaResp.status !== 0x00) {
      throw new Error(
        `Earbuds rejected OTA metadata (55 AA 82 status 0x${metaResp.status.toString(16).toUpperCase().padStart(2, "0")}).`,
      );
    }

    // Stage 4: Chunked data transfer (`55 AA 83`, 512 B chunks + trailing index table)
    const totalBytes = chunks.reduce((sum, c) => sum + c.length, 0);
    let bytesSent = 0;

    for (let i = 0; i < chunks.length; i++) {
      throwIfAborted(signal);
      const chunk = chunks[i];
      const currentLabel = sideLabel(activeSide);

      const resp = await sendWithRetry(
        () => chunk.frame,
        HUILIAN_OTA_CMD.DATA,
        (r) => {
          if (r.status !== 0x00) {
            return `Chunk ${i + 1}/${chunks.length} rejected by earbuds (status 0x${r.status.toString(16).toUpperCase().padStart(2, "0")}).`;
          }
          if (
            r.echoedOffset !== chunk.offset ||
            r.echoedLength !== chunk.length
          ) {
            return `Chunk ${i + 1}/${chunks.length} ACK mismatch (expected offset 0x${chunk.offset.toString(16)} len ${chunk.length}, got offset 0x${(r.echoedOffset ?? 0).toString(16)} len ${r.echoedLength ?? 0}).`;
          }
          return null;
        },
      );

      activeSide = resp.side || activeSide;
      bytesSent += chunk.length;
      const pct = Math.min(
        92,
        Math.round(12 + ((i + 1) / chunks.length) * 80),
      );
      emit({
        stage: "transfer",
        percent: pct,
        activeSide,
        sideLabel: currentLabel,
        chunksSent: i + 1,
        chunksTotal: chunks.length,
        bytesSent,
        bytesTotal: totalBytes,
        message: chunk.isIndexChunk
          ? `Writing partition index table to ${currentLabel.toLowerCase()}…`
          : `Writing ${currentLabel.toLowerCase()} · chunk ${i + 1}/${chunks.length}`,
      });
    }

    // Stage 5: Verify CRC-16 on earbuds (`55 AA 84`)
    emit({
      stage: "verify",
      percent: 95,
      activeSide,
      sideLabel: sideLabel(activeSide),
      chunksSent: chunks.length,
      chunksTotal: chunks.length,
      bytesSent: totalBytes,
      bytesTotal: totalBytes,
      message: `Verifying CRC-16 integrity on ${sideLabel(activeSide).toLowerCase()} (55 AA 84)…`,
    });

    const verifyResp = await sendWithRetry(
      () => buildHuilianOtaControlFrame(HUILIAN_OTA_CMD.VERIFY, activeSide),
      HUILIAN_OTA_CMD.VERIFY,
    );
    activeSide = verifyResp.side || activeSide;
    if (verifyResp.status !== 0x00) {
      throw new Error(
        `On-earbud CRC-16 verification failed (55 AA 84 status 0x${verifyResp.status.toString(16).toUpperCase().padStart(2, "0")}). Do not force-reboot — retry with a verified .up file.`,
      );
    }

    // Stage 6: Reboot to apply (`55 AA 04`)
    let rebooted = false;
    if (!skipReboot) {
      emit({
        stage: "reboot",
        percent: 98,
        activeSide,
        sideLabel: sideLabel(activeSide),
        chunksSent: chunks.length,
        chunksTotal: chunks.length,
        bytesSent: totalBytes,
        bytesTotal: totalBytes,
        message: `Rebooting ${sideLabel(activeSide).toLowerCase()} to apply v${pkg.version} (55 AA 04)…`,
      });
      const rebootResp = await sendWithRetry(
        () => buildHuilianOtaControlFrame(HUILIAN_OTA_CMD.REBOOT, activeSide),
        HUILIAN_OTA_CMD.REBOOT,
      );
      if (rebootResp.status !== 0x00) {
        throw new Error(
          `Earbuds did not confirm reboot command (55 AA 04 status 0x${rebootResp.status.toString(16).toUpperCase().padStart(2, "0")}).`,
        );
      }
      rebooted = true;
    }

    const finalLabel = sideLabel(activeSide);
    const needsSecondBudPass = activeSide !== HUILIAN_OTA_SIDE.BOTH;
    emit({
      stage: "complete",
      percent: 100,
      activeSide,
      sideLabel: finalLabel,
      chunksSent: chunks.length,
      chunksTotal: chunks.length,
      bytesSent: totalBytes,
      bytesTotal: totalBytes,
      message: needsSecondBudPass
        ? `${finalLabel} updated to v${pkg.version}. Wait for it to reboot, then reconnect and flash the second bud with the same .up file.`
        : `Both buds updated to v${pkg.version}. Place both buds in the case and close the lid for 5 seconds.`,
    });

    return {
      activeSide,
      sideLabel: finalLabel,
      version: pkg.version,
      chunksSent: chunks.length,
      bytesTransferred: totalBytes,
      crc16Ccitt: pkg.crc16Ccitt,
      rebooted,
      needsSecondBudPass,
    };
  } finally {
    signal?.removeEventListener("abort", onAbort);
    unsubData();
    unsubDisc();
    rejectAll(new Error("Huilian OTA session ended."));
  }
}

/**
 * Build a synthetic, structurally valid Huilian `.up` firmware package for Demo Mode
 * and automated unit testing (exact `CONFIG` header + 256-byte prefix + index table
 * with `FIRM`, `TONE`, `EQ2P`, and `OTAP` partitions).
 */
export async function buildDemoHuilianUpPackage(
  opts: { version?: number; firmwareKb?: number } = {},
): Promise<File> {
  const version = opts.version ?? 261212;
  const firmwareLen = (opts.firmwareKb ?? 8) * 1024;
  const toneLen = 512;
  const eqLen = 512;
  const indexPosition = 0x3000; // 12288 — matches StarFun INDEX_START_ADDRESS
  const partitionCount = 4; // FIRM, TONE, EQ2P, OTAP
  const indexLength = (partitionCount + 1) * 16; // 80 bytes
  const firmOffset = indexPosition + indexLength;
  const toneOffset = firmOffset + firmwareLen;
  const eqOffset = toneOffset + toneLen;
  const otapOffset = eqOffset + eqLen;
  const bodyLength = otapOffset + 256;

  const full = new Uint8Array(HUILIAN_UP_HEADER_LENGTH + bodyLength);
  const enc = new TextEncoder();

  // 256-byte .up file header starting with "CONFIG"
  full.set(enc.encode(HUILIAN_UP_MAGIC), 0);

  const body = full.subarray(HUILIAN_UP_HEADER_LENGTH);
  const dv = new DataView(body.buffer, body.byteOffset, body.byteLength);

  // Sub-header offset 32: indexPosition (u32 LE)
  dv.setUint32(32, indexPosition, true);

  // Deterministic pseudo-random payload for FIRM, TONE, EQ2P
  let seed = 0x3770a1;
  for (let i = firmOffset; i < otapOffset; i++) {
    seed = (seed * 1103515245 + 12345) >>> 0;
    body[i] = (seed >>> 16) & 0xff;
  }

  // Partition index header (entry 0): [partitionCount u32 LE][version u32 LE][reserved 8 B]
  dv.setUint32(indexPosition, partitionCount, true);
  dv.setUint32(indexPosition + 4, version >>> 0, true);

  const writeEntry = (
    idx: number,
    tag: string,
    offset: number,
    length: number,
  ) => {
    const base = indexPosition + idx * 16;
    body.set(enc.encode(tag.slice(0, 4)), base);
    dv.setUint32(base + 4, offset, true);
    dv.setUint32(base + 8, length, true);
    const partCrc =
      length > 0 ? crc16Ccitt(0xffff, body.subarray(offset, offset + length)) : 0;
    dv.setUint32(base + 12, partCrc, true);
  };

  writeEntry(1, "FIRM", firmOffset, firmwareLen);
  writeEntry(2, "TONE", toneOffset, toneLen);
  writeEntry(3, "EQ2P", eqOffset, eqLen);
  writeEntry(4, "OTAP", otapOffset, 256);

  return new File([full], `Huilian_377H3_v${version}_demo.up`, {
    type: "application/octet-stream",
  });
}
