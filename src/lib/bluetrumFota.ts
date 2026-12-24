/**
 * Bluetrum `.fot` firmware container parser, cryptographic/CRC validator, and
 * dual-bud `FOT_SUPER_TWS` OTA flasher over Classic SPP (`0x1101`).
 *
 * Container & state machine verified directly against `libplatform.a(fot_update.o)`
 * (`fot_analize`, `mac_init`, `fot_pkt_process_do`, `fot_down_first4k`, `fot_tws_done`),
 * `bsp_fot.c` (BT8922B), and `app_fota.c` (BT893x).
 */

import {
  FlashError,
  hexAddress,
  hexStatus,
  noAnswer,
  refusal,
  refusalError,
  whyOf,
  type Refusal,
} from "./flashText";
import { say, type Said } from "./say";
import {
  BLUETRUM_FOT_CMD,
  BluetrumClient,
  bluetrumCrc16,
} from "./bluetrum";

export const BLUETRUM_FOT_HEADER_BYTES = 512;
export const BLUETRUM_FOT_MAX_FILE_BYTES = 8 * 1024 * 1024;
export const BLUETRUM_FOT_BLOCK_LEN = 512;

type FotErrorKey =
  | "flash.bt.sameVersion"
  | "flash.bt.wrongFile"
  | "flash.bt.badFile"
  | "flash.bt.damaged"
  | "flash.bt.partnerLost"
  | "flash.bt.paused"
  | "flash.bt.stopped";

/** The status the earbuds send after a block: what to tell the owner, and the name for the log. */
const FOT_ERRORS: Record<number, [FotErrorKey, string]> = {
  0x01: ["flash.bt.sameVersion", "same firmware"],
  0x02: ["flash.bt.wrongFile", "user key"],
  0x03: ["flash.bt.badFile", "file format or header CRC"],
  0x04: ["flash.bt.wrongFile", "chip tag"],
  0x05: ["flash.bt.badFile", "DATA header"],
  0x06: ["flash.bt.badFile", "MAC table size"],
  0x07: ["flash.bt.badFile", "payload start"],
  0x08: ["flash.bt.badFile", "firmware size"],
  0x09: ["flash.bt.badFile", "head2 offset"],
  0x0a: ["flash.bt.badFile", "boot block offset"],
  0x0b: ["flash.bt.damaged", "CRC on the chip"],
  0x0c: ["flash.bt.badFile", "partition size"],
  0x40: ["flash.bt.damaged", "packet sequence"],
  0x41: ["flash.bt.damaged", "block length"],
  0x80: ["flash.bt.partnerLost", "partner disconnected"],
  0xfd: ["flash.bt.paused", "paused"],
  0xfe: ["flash.bt.stopped", "resumed"],
};

export interface BluetrumFotTlv {
  rawTag: number;
  name: string;
  length: number;
  offset: number;
}

export interface BluetrumFotPackage {
  fileSize: number;
  sha256: string;
  /** 4-byte ASCII chip magic from `INFO` TLV (e.g. `"ZOOM"` BT893x, `"SMAT"` BT8922B, `"QUEN"`). */
  chipMagic: string | null;
  /** User key from `INFO[16..19]` (0 means SDK default `0x09D4C0CC`). */
  userKey: number | null;
  /** Payload offset from `DATA[0..3]` (must be 512). */
  dataOffset: number | null;
  /** Main firmware payload length from `DATA[4..7]`. */
  dataLength: number | null;
  /** Final 4 KB boot-block offset from `DATA[12..15]`. */
  first4kOffset: number | null;
  /** Whether the 256-byte MAC preserve table at `[256..511]` is enabled. */
  macTableEnabled: boolean;
  /** Number of MAC preserve entries when enabled (`<= 2`). */
  macCount: number;
  /** True when bytes `[0..253]` match `CRC-16/CCITT-FALSE` at `[254..255]`. */
  headerCrcValid: boolean;
  /** True when MAC preserve checksum passes (or `macTableEnabled` is false). */
  macChecksumValid: boolean;
  /** Parsed TLV entries from header `[8..253]`. */
  tlvs: BluetrumFotTlv[];
  /** True when all structural and CRC checks pass. */
  valid: boolean;
  /** Every check that failed, in English for the log. Empty when `valid === true`. */
  errors: string[];
  /** What to tell the owner about it, or `null` when `valid === true`. */
  refusal: Refusal | null;
}

export interface BluetrumFotProgress {
  phase: "auth" | "preflight" | "writing" | "done";
  bytesSent: number;
  totalBytes: number;
  percent: number;
  /** English, for the log. The screen shows `text`: spread `say(...)` to fill both. */
  message: string;
  text?: Said["text"];
}

function decodeXor80Tag(rawTag: number): string {
  const chars: string[] = [];
  for (let shift = 0; shift < 32; shift += 8) {
    const b = (rawTag >>> shift) & 0xff;
    if (b === 0) continue;
    const dec = b ^ 0x80;
    chars.push(dec >= 0x20 && dec <= 0x7e ? String.fromCharCode(dec) : "?");
  }
  return chars.join("");
}

async function sha256Hex(data: Uint8Array): Promise<string> {
  const copy = new Uint8Array(data.byteLength);
  copy.set(data);
  const digest = await crypto.subtle.digest("SHA-256", copy);
  return Array.from(new Uint8Array(digest), (b) => b.toString(16).padStart(2, "0")).join("");
}

/**
 * Parse and strictly validate a Bluetrum `.fot` OTA package against `fot_analize()`
 * and `mac_init()` invariants.
 */
export async function parseBluetrumFotPackage(
  bytes: Uint8Array,
): Promise<BluetrumFotPackage> {
  const errors: string[] = [];
  const tlvs: BluetrumFotTlv[] = [];
  const sha256 = await sha256Hex(bytes);

  if (bytes.length < BLUETRUM_FOT_HEADER_BYTES) {
    const tooSmall = `only ${bytes.length} bytes`;
    return {
      fileSize: bytes.length,
      sha256,
      chipMagic: null,
      userKey: null,
      dataOffset: null,
      dataLength: null,
      first4kOffset: null,
      macTableEnabled: false,
      macCount: 0,
      headerCrcValid: false,
      macChecksumValid: false,
      tlvs,
      valid: false,
      errors: [tooSmall],
      refusal: refusal("flash.bt.notAFotFile", {}, tooSmall),
    };
  }
  if (bytes.length > BLUETRUM_FOT_MAX_FILE_BYTES) {
    errors.push(`File exceeds 8 MB Bluetrum .fot limit (${bytes.length} bytes).`);
  }

  // Magic "FOT\0"
  const isFot =
    bytes[0] === 0x46 && bytes[1] === 0x4f && bytes[2] === 0x54 && bytes[3] === 0x00;
  if (!isFot) {
    errors.push('Missing "FOT\\0" magic header.');
  }

  // Header CRC-16 over bytes 0..253 stored LE at 254..255
  const calcHdrCrc = bluetrumCrc16(bytes.subarray(0, 254), 0xffff);
  const storedHdrCrc = bytes[254] | (bytes[255] << 8);
  const headerCrcValid = calcHdrCrc === storedHdrCrc;
  if (!headerCrcValid) {
    errors.push(
      `Header CRC-16 mismatch (expected 0x${calcHdrCrc.toString(16).padStart(4, "0")}, got 0x${storedHdrCrc.toString(16).padStart(4, "0")}).`,
    );
  }

  const view = new DataView(bytes.buffer, bytes.byteOffset, bytes.byteLength);
  let chipMagic: string | null = null;
  let userKey: number | null = null;
  let dataOffset: number | null = null;
  let dataLength: number | null = null;
  let first4kOffset: number | null = null;
  let macTableEnabled = false;

  let off = 8;
  while (off + 8 <= 254) {
    const rawTag = view.getUint32(off, true);
    const valLen = view.getUint32(off + 4, true);
    if (rawTag === 0 || rawTag === 0xffffffff) break;
    if (off + 8 + valLen > 254) {
      errors.push(`TLV at 0x${off.toString(16)} overflows 254-byte header.`);
      break;
    }
    const name = decodeXor80Tag(rawTag);
    const valOff = off + 8;
    tlvs.push({ rawTag, name, length: valLen, offset: valOff });

    if (rawTag === 0xcfc6cec9) {
      // "INFO"
      if (valLen < 48) {
        errors.push(`INFO TLV too short (${valLen} < 48 bytes).`);
      } else {
        chipMagic = String.fromCharCode(
          bytes[valOff],
          bytes[valOff + 1],
          bytes[valOff + 2],
          bytes[valOff + 3],
        );
        userKey = view.getUint32(valOff + 16, true);
      }
    } else if (rawTag === 0xc1d4c1c4) {
      // "DATA"
      if (valLen < 24) {
        errors.push(`DATA TLV too short (${valLen} < 24 bytes).`);
      } else {
        dataOffset = view.getUint32(valOff, true);
        dataLength = view.getUint32(valOff + 4, true);
        first4kOffset = view.getUint32(valOff + 12, true);
        macTableEnabled = view.getUint32(valOff + 20, true) !== 0;
        if (dataOffset !== BLUETRUM_FOT_HEADER_BYTES) {
          errors.push(`Unexpected DATA start offset ${dataOffset} (expected 512).`);
        }
        if (dataLength === 0 || dataOffset + dataLength > bytes.length) {
          errors.push(
            `Declared DATA payload (${dataOffset} + ${dataLength} B) exceeds file size (${bytes.length} B).`,
          );
        }
        if (first4kOffset !== null && first4kOffset > bytes.length) {
          errors.push(
            `Declared first4k offset (${first4kOffset} B) exceeds file size (${bytes.length} B).`,
          );
        }
      }
    }
    off += 8 + valLen;
  }

  if (chipMagic === null) errors.push("Missing INFO TLV in .fot header.");
  if (dataOffset === null) errors.push("Missing DATA TLV in .fot header.");

  let macCount = 0;
  let macChecksumValid = true;
  if (macTableEnabled) {
    const macBuf = bytes.subarray(256, 512);
    macCount = macBuf[0];
    if (macCount > 2) {
      macChecksumValid = false;
      errors.push(`MAC preserve table count ${macCount} exceeds maximum (2).`);
    } else {
      const end = 2 + macCount * 80;
      let sum = 0;
      for (let i = 0; i < end; i++) sum = (sum + macBuf[i]) & 0xff;
      macChecksumValid = sum === 0;
      if (!macChecksumValid) {
        errors.push("MAC preserve table checksum failed.");
      }
    }
  }

  return {
    fileSize: bytes.length,
    sha256,
    chipMagic,
    userKey,
    dataOffset,
    dataLength,
    first4kOffset,
    macTableEnabled,
    macCount,
    headerCrcValid,
    macChecksumValid,
    tlvs,
    valid: errors.length === 0,
    errors,
    refusal:
      errors.length === 0
        ? null
        : refusal(isFot ? "flash.file.damaged" : "flash.bt.notAFotFile", {}, errors.join(" ")),
  };
}

/**
 * Flash a validated Bluetrum `.fot` package over Classic SPP (`FOT_SUPER_TWS`).
 *
 * Strictly enforces:
 *   1. Valid `.fot` package (`parseBluetrumFotPackage().valid === true`).
 *   2. Fresh FOT auth (`CC AA 55 EE 12 19 E4`) + both earbuds TWS-linked (`connectState & 1`).
 *   3. `FOT_GET_INFO (0x91, 0x02)` update request handshake confirming `need_update === 1`.
 *   4. Sequential 512-byte blocks (`0xA0` + `0x20` continuations within `packetLen`),
 *      waiting for `[0x90, seq, status]` commit confirmation on every block.
 */
export async function flashBluetrumFot(
  client: BluetrumClient,
  fotBytes: Uint8Array,
  opts: {
    remoteVersion?: number;
    onProgress?: (p: BluetrumFotProgress) => void;
    signal?: AbortSignal;
  } = {},
): Promise<{ rebooting: boolean; bytesWritten: number }> {
  const pkg = await parseBluetrumFotPackage(fotBytes);
  if (pkg.refusal) throw refusalError(pkg.refusal);

  const report = (
    phase: BluetrumFotProgress["phase"],
    bytesSent: number,
    line: Said,
  ) => {
    opts.onProgress?.({
      phase,
      bytesSent,
      totalBytes: fotBytes.length,
      percent: Math.min(100, Math.round((bytesSent / fotBytes.length) * 100)),
      ...line,
    });
  };
  /** A question asked before the first block: when it fails, nothing has been written. */
  const ask = async <T>(step: string, answer: Promise<T>): Promise<T> => {
    try {
      return await answer;
    } catch (e) {
      throw noAnswer(client.transport, "both", step, e);
    }
  };

  report("auth", 0, say("flash.prepare.both"));
  await ask("FOT auth", client.unlockFot());

  // Check TWS connection state before starting dual-bud transfer
  report("preflight", 0, say("flash.bt.checkingLink"));
  const tlvSeq = client.nextFotSeq();
  const tlvAnswer = client.request(
    new Uint8Array([BLUETRUM_FOT_CMD.GET_INFO_TLV, tlvSeq, 0x03, 0x00, 0x04, 0x00]),
    "FOT preflight TLV",
    (b) => {
      if (b.length < 6 || b[0] !== 0x92 || b[1] !== tlvSeq) return null;
      let off = 2;
      let hasConn = false;
      while (off + 2 <= b.length) {
        const tag = b[off];
        const len = b[off + 1];
        if (off + 2 + len > b.length) return null;
        if (tag === 0x04 && len >= 2) hasConn = true;
        off += 2 + len;
      }
      if (off !== b.length) return null;
      return hasConn ? off : null;
    },
    2000,
  );
  const tlvRsp = await ask("FOT 0x92", tlvAnswer);
  // Require explicit TWS connect flag (TLV 0x04, bit 0 == 1)
  let twsLinked = false;
  for (let i = 2; i + 2 <= tlvRsp.length; ) {
    const tag = tlvRsp[i];
    const len = tlvRsp[i + 1];
    if (tag === 0x04 && len >= 2) {
      twsLinked = (tlvRsp[i + 2] & 0x01) !== 0;
    }
    i += 2 + len;
  }
  if (!twsLinked) {
    throw new FlashError("flash.needBoth", {}, "FOT 0x92: not linked");
  }

  // Send 0x91 type 0x02 update request
  const reqSeq = client.nextFotSeq();
  const req = new Uint8Array(9);
  const reqView = new DataView(req.buffer);
  req[0] = BLUETRUM_FOT_CMD.GET_INFO;
  req[1] = reqSeq;
  req[2] = 0x02;
  reqView.setUint16(3, opts.remoteVersion ?? 0xffff, true);
  // 32-bit hash from first 4 bytes of package SHA-256
  reqView.setUint32(5, parseInt(pkg.sha256.slice(0, 8), 16) >>> 0, true);

  const reqAnswer = client.request(
    req,
    "FOT 0x91 update req",
    (b) => (b.length >= 14 && b[0] === 0x91 && b[1] === reqSeq && b[2] === 0x02 ? 14 : null),
    3000,
  );
  const reqRsp = await ask("FOT 0x91", reqAnswer);
  const rspView = new DataView(reqRsp.buffer, reqRsp.byteOffset, reqRsp.byteLength);
  const startAddr = rspView.getUint32(3, true);
  const blockLen = rspView.getUint32(7, true) || BLUETRUM_FOT_BLOCK_LEN;
  const packetLen = Math.max(32, Math.min(522, rspView.getUint16(11, true) || 256));
  const needUpdate = reqRsp[13];

  if (needUpdate === 0) {
    throw new FlashError("flash.bt.sameVersion", {}, "FOT 0x91: need_update 0");
  }
  if (startAddr >= fotBytes.length) {
    throw new FlashError("flash.badReply.both", {}, `FOT 0x91: start at ${hexAddress(startAddr)}`);
  }

  /** Send one block and wait for the status the earbuds answer with. */
  const sendBlock = async (start: number, end: number): Promise<number> => {
    let answer: Promise<Uint8Array> | null = null;
    const send = async (packet: Uint8Array, upTo: number, label: string) => {
      if (upTo >= end) {
        // Listen for the 3-byte 0x90 status before the last packet of the block is out.
        answer = client.waitFor(
          `FOT block @${hexAddress(start)}`,
          (b) => (b.length >= 3 && b[0] === BLUETRUM_FOT_CMD.NOTIFY_STA ? 3 : null),
          8000,
        );
        // The link can close while the packet is still being written; that error comes first.
        answer.catch(() => {});
      }
      await client.sendRaw(packet, label);
    };

    // First packet: 0xA0 [seq] [addr u32 LE] [block_len u32 LE] [chunk0...]
    let pos = start;
    const chunk0Len = Math.min(packetLen - 10, end - pos);
    const pkt0 = new Uint8Array(10 + chunk0Len);
    const p0v = new DataView(pkt0.buffer);
    pkt0[0] = BLUETRUM_FOT_CMD.OUT_DATA_START;
    pkt0[1] = client.nextFotSeq();
    p0v.setUint32(2, start, true);
    p0v.setUint32(6, end - start, true);
    pkt0.set(fotBytes.subarray(pos, pos + chunk0Len), 10);
    pos += chunk0Len;
    await send(pkt0, pos, `FOT 0xA0 @${hexAddress(start)}`);

    // Continuation packets: 0x20 [seq] [chunk...]
    while (pos < end) {
      const cLen = Math.min(packetLen - 2, end - pos);
      const cont = new Uint8Array(2 + cLen);
      cont[0] = BLUETRUM_FOT_CMD.OUT_DATA_CONTINUE;
      cont[1] = client.nextFotSeq();
      cont.set(fotBytes.subarray(pos, pos + cLen), 2);
      pos += cLen;
      await send(cont, pos, `FOT 0x20 @${hexAddress(pos)}`);
    }
    return (await answer!)[2];
  };

  let offset = startAddr;
  let rebooting = false;

  while (offset < fotBytes.length) {
    if (opts.signal?.aborted) {
      throw new FlashError(
        offset === startAddr ? "flash.cancelledEarly" : "flash.bt.cancelled",
        {},
        `block at ${hexAddress(offset)}`,
      );
    }
    const blockEnd = Math.min(offset + blockLen, fotBytes.length);
    let status: number;
    try {
      status = await sendBlock(offset, blockEnd);
    } catch (e) {
      const why = client.transport.connected ? "noAnswer" : "linkDropped";
      // After the last block the earbuds finish on their own: silence does not mean failure.
      throw new FlashError(
        blockEnd === fotBytes.length ? "flash.bt.unsure" : `flash.bt.${why}`,
        {},
        `block at ${hexAddress(offset)}: ${whyOf(e)}`,
      );
    }

    if (status !== 0x00 && status !== 0xff) {
      const [key, name] = FOT_ERRORS[status] ?? ["flash.bt.stopped", "unknown"];
      const where = `block at ${hexAddress(offset)}`;
      throw new FlashError(key, {}, `${where}: ${hexStatus(status)}, ${name}`);
    }
    offset = blockEnd;
    if (status === 0xff) {
      rebooting = true;
      report("done", fotBytes.length, say("flash.bt.done"));
      break;
    }
    const percent = Math.round((offset / fotBytes.length) * 100);
    report("writing", offset, say("flash.bt.writing", { percent }));
  }

  return { rebooting, bytesWritten: offset };
}
