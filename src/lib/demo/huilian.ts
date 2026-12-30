import {
  HUILIAN_HEARING_TUNES,
  crc16Ccitt,
  crc8Maxim,
  encodeHuilianHearing,
  huilianLfsrEncrypt,
} from "../huilian";
import { buildHuilianEq } from "../huilianEq";
import { createDefaultBands } from "../peq";
import type { ByteTransport } from "../race";

/** Frequency, gain and width of a maker's sound. */
export type MakerBand = readonly [freq: number, gain: number, q: number];
const MAKER_SOUND: readonly MakerBand[] = [
  [25, 1.5, 0.7], [50, 3, 0.8], [75, 0, 0.75], [150, -1.5, 0.8], [300, -3, 0.7], [600, -1, 0.75], [1000, 0, 0.75],
  [2000, 2, 1], [3000, 4, 1.2], [6000, -2.5, 2], [8000, 1.5, 2], [10000, 0, 0.75], [12000, 2, 1.5], [16000, 0, 0.75],
];

/**
 * A maker's file with the built-in sounds, built like the one on a real pair (#141): seven lists,
 * the first with 21 values Studio does not know in front of the input volume.
 */
export function makerSoundFile({ bands = MAKER_SOUND, inputDb = -5, type = 1 } = {}): Uint8Array {
  const list = (gains: number): number[][] => [
    [221, 0, inputDb],
    ...bands.flatMap(([freq, gain, q], i) => [[0, i, freq], [2, i, gain * gains], [1, i, q], [3, i, type], [252, i, 1]]),
  ];
  const unknown = Array.from({ length: 21 }, (_, i) => [60 + (i % 6), i, 1]);
  const lists = [[...unknown, ...list(1)], ...[1, 0.5, -0.5, 0.2, -1, 0].map(list)];
  const start = 14 + 2 * lists.length;
  const file = new Uint8Array(start + 8 * lists.flat().length);
  const view = new DataView(file.buffer);
  file.set(new TextEncoder().encode("SLEQ"));
  file.set([2, lists.length], 4);
  view.setUint16(8, start, true);
  lists.forEach((values, i) => view.setUint16(10 + 2 * i, values.length, true));
  lists.flat().forEach(([kind, band, value], i) => {
    file.set([0, kind, band], start + 8 * i);
    view.setFloat32(start + 8 * i + 4, value, true);
  });
  view.setUint16(start - 4, crc16Ccitt(0xffff, file.subarray(0, start - 4)), true);
  view.setUint16(start - 2, crc16Ccitt(0xffff, file.subarray(start)), true);
  return file;
}

/**
 * Full binary-accurate Huilian virtual earbuds simulator for Demo Mode (Pro 3 V7 Huilian · 377H3).
 */
export class HuilianDemoTransport implements ByteTransport {
  readonly kind = "demo" as const;
  readonly name: string;
  private _connected = true;
  private dataListeners = new Set<(chunk: Uint8Array) => void>();
  private discListeners = new Set<() => void>();

  private state: Record<number, Uint8Array> = {};

  /**
   * `0xC0` commands this simulated firmware ignores (no reply at all, so the client times
   * out). A presets-only model is simulated by ignoring the custom-EQ commands.
   */
  silentCommands = new Set<number>();

  /** Simulated OTA state & test hooks for Huilian 55 AA OTA protocol. */
  otaSide = 0x11; // 0x11 = Left, 0x22 = Right, 0x33 = Both
  otaStatusOverride: Partial<Record<number, number>> = {};
  corruptNextChunkEchoCount = 0;
  dropNextOtaReplies = 0;
  rebootDisconnects = false;
  otaWrittenChunks: Array<{ offset: number; data: Uint8Array }> = [];
  /** When true, mimics StarFun hardware requiring both buds in-ear (`C00A === 01`) for ANC & Spatial writes. */
  enforceBothInEar = false;
  /** The stored `.eq2` file (read via `C093`/`C094`, written via `C0A4`). */
  customEqFlash: Uint8Array;
  /** The maker's sounds, in the partition EQ2P. */
  readonly makerFlash: Uint8Array;
  private customEqUploadChunks: Uint8Array[] = [];
  private otaExpectedCrc = 0;
  private otaExpectedLength = 0;
  private otaFlash = new Map<number, number>();
  private otaIndexOffset: number | null = null;
  /** Simulated SPI flash backing store for read-only `C0 83` flash reads. */
  private demoFlash = new Map<number, number>();
  /** When true, `C0 83` flash read commands are ignored (simulates timeout/unsupported). */
  failFlashRead = false;

  /**
   * @param opts.customEq `false` simulates a presets-only model: the firmware ignores the
   *   custom-EQ commands (`C0 92`/`93`/`94`/`A3`/`A4`) while built-in presets keep working.
   */
  constructor(opts: { customEq?: boolean; maker?: Uint8Array } = {}) {
    const presetsOnly = opts.customEq === false;
    this.name = presetsOnly
      ? "AirPods Pro 3 V7 Huilian (Demo · 377H3 · presets only)"
      : "AirPods Pro 3 V7 Huilian (Demo · 377H3)";
    if (presetsOnly) {
      for (const cmd of [0x92, 0x93, 0x94, 0xa3, 0xa4]) {
        this.silentCommands.add(cmd);
      }
    }
    const enc = (s: string) => new TextEncoder().encode(s + "\0");
    const u32le = (n: number) => {
      const b = new Uint8Array(4);
      new DataView(b.buffer).setUint32(0, n >>> 0, true);
      return b;
    };
    this.state[0x03] = enc("377H3");
    this.state[0x04] = enc("AirPods Pro 3 V7 HL");
    this.state[0x05] = enc("261118");
    this.state[0x06] = new Uint8Array([0x4c, 0x77, 0x37, 0xaa, 0xbb, 0xcc]);
    this.state[0x08] = new Uint8Array([0x03]); // Pro
    this.state[0x09] = new Uint8Array([92, 89, 78]); // R=92%, L=89%, Case=78%
    this.state[0x0c] = new Uint8Array([0xa1]); // ANC + Adaptive
    this.state[0x0d] = new Uint8Array([0x01]); // Spatial supported
    this.state[0x17] = new Uint8Array([0x01]); // EQ supported
    this.state[0x90] = new Uint8Array([6, 0, 0, 1, 2, 6, 17, 18]); // 6 presets, current Default
    this.state[0x92] = new Uint8Array([10, 6, 0, 1, 2, 3, 221, 252]); // 10 bands, all 6 param types
    this.customEqFlash = buildHuilianEq(
      { preGain: 0, bands: createDefaultBands() },
      { freqCount: 10, paramTypes: [0, 1, 2, 3, 221, 252], supportsPreGain: true, supportsFilterType: true },
      null,
    );
    this.state[0x16] = new Uint8Array([0x01]); // hearing assistance supported
    this.state[0x72] = encodeHuilianHearing({
      enable: false, aTune: HUILIAN_HEARING_TUNES["Balanced · Mid"], aGain: 0, aTone: 0, aConvBoost: false, aAmbientNr: 0.3,
      bTune: HUILIAN_HEARING_TUNES["Balanced · Mid"], bGain: 0, bTone: 0, bConvBoost: false, bAmbientNr: 0.3,
    }).slice(3);
    this.state[0x0a] = new Uint8Array([0x01]); // both in ear
    this.state[0x07] = new TextEncoder().encode("HL377-DEMO");
    this.state[0x11] = new Uint8Array([0x00]); // normal mode (0x01 = OTA mode)
    this.state[0x13] = new Uint8Array([0x01]);
    this.state[0x12] = new Uint8Array([0x00]);
    this.state[0x14] = u32le(0x00000377); // 4-byte LE product/channel ID
    this.state[0x15] = u32le(20261118); // 4-byte LE production date (SettingMoreActivity.java:1553)
    this.state[0x50] = new Uint8Array([0x01]); // Popup ON
    this.state[0x51] = new TextEncoder().encode("H2S377V7HL");
    this.state[0x52] = new Uint8Array([0x00]); // Voice wake
    this.state[0x54] = new TextEncoder().encode("AirPods Pro 3");
    this.state[0x55] = new Uint8Array([0x01]); // In-ear
    this.state[0x56] = new Uint8Array([0x01]); // Audio preset
    this.state[0x57] = new Uint8Array([0x00]); // Game mode
    this.state[0x58] = new Uint8Array([0x00]); // Spatial off
    this.state[0x59] = new Uint8Array([0x01]); // ANC on
    this.state[0x5a] = new Uint8Array([0x02]); // Long press L
    this.state[0x5b] = new Uint8Array([0x02]); // Long press R
    this.state[0x5c] = new Uint8Array([0x03]); // Double tap L
    this.state[0x5d] = new Uint8Array([0x04]); // Double tap R
    this.state[0x75] = new Uint8Array([0x01]); // Personalized vol
    this.state[0x76] = new Uint8Array([0x01]); // Conversation awareness
    this.state[0x77] = new Uint8Array([0x00]); // Loud sound reduction

    this.makerFlash = opts.maker ?? makerSoundFile();
    // Populate a realistic 2 MB SL6801 partition table at 0x3000 + live EQ2P bytes for C0 83 reads
    this.setDemoPartitionTable({
      version: 261118,
      partitions: [
        { tag: "FIRM", offset: 0x4000, length: 0x2000, crc: 0 },
        { tag: "TONE", offset: 0x6000, length: 0x200, crc: 0 },
        { tag: "EQ2P", offset: 0x7000, length: this.makerFlash.length, crc: crc16Ccitt(0xffff, this.makerFlash) },
        { tag: "OTAP", offset: 0x1d2000, length: 0x28d50, crc: 0 },
        { tag: "PSMP", offset: 0x1fc000, length: 0x4000, crc: 0 },
      ],
    });
    this.setDemoFlashBytes(0x7000, this.makerFlash);
  }

  /** Write raw bytes into the simulated SPI flash for `C0 83` read tests. */
  setDemoFlashBytes(offset: number, bytes: Uint8Array): void {
    for (let i = 0; i < bytes.length; i++) {
      this.demoFlash.set(offset + i, bytes[i]);
    }
  }

  /** Write a simulated partition index table at `indexPosition` (default `0x3000`) for `C0 83`. */
  setDemoPartitionTable(opts: {
    indexPosition?: number;
    version?: number;
    partitions: Array<{ tag: string; offset: number; length: number; crc: number }>;
  }): void {
    const indexPosition = opts.indexPosition ?? 0x3000;
    const enc = new TextEncoder();
    const buf = new Uint8Array(Math.max(200, (opts.partitions.length + 1) * 16));
    const dv = new DataView(buf.buffer);
    dv.setUint32(0, opts.partitions.length, true);
    dv.setUint32(4, (opts.version ?? 261118) >>> 0, true);
    opts.partitions.forEach((p, idx) => {
      const off = (idx + 1) * 16;
      buf.set(enc.encode(p.tag.slice(0, 4)), off);
      dv.setUint32(off + 4, p.offset >>> 0, true);
      dv.setUint32(off + 8, p.length >>> 0, true);
      dv.setUint32(off + 12, p.crc >>> 0, true);
    });
    this.setDemoFlashBytes(indexPosition, buf);
  }

  get connected(): boolean {
    return this._connected;
  }

  onData(cb: (chunk: Uint8Array) => void): () => void {
    this.dataListeners.add(cb);
    return () => this.dataListeners.delete(cb);
  }

  onDisconnect(cb: () => void): () => void {
    this.discListeners.add(cb);
    return () => this.discListeners.delete(cb);
  }

  /** Override a simulated 0xC0 register for unit tests (e.g. battery 0x09, OTA flag 0x13). */
  setState(cmdByte: number, payload: Uint8Array): void {
    this.state[cmdByte] = payload.slice();
  }

  /** Push an unsolicited `0xC0` event frame (simulating earbud stem ANC/spatial/battery updates). */
  emitUnsolicited(cmdByte: number, payload: Uint8Array): void {
    this.state[cmdByte] = payload.slice();
    const out = new Uint8Array(3 + payload.length);
    out[0] = 0xc0;
    out[1] = cmdByte & 0xff;
    out[2] = payload.length & 0xff;
    out.set(payload, 3);
    if (!this._connected) return;
    for (const cb of this.dataListeners) cb(out);
  }

  protected reply(cmdByte: number, payload: Uint8Array): void {
    const out = new Uint8Array(3 + payload.length);
    out[0] = 0xc0;
    out[1] = cmdByte;
    out[2] = payload.length & 0xff;
    out.set(payload, 3);
    setTimeout(() => {
      if (!this._connected) return;
      for (const cb of this.dataListeners) cb(out);
    }, 10);
  }

  private replyOta(cmdByte: number, payload: Uint8Array): void {
    if (this.dropNextOtaReplies > 0) {
      this.dropNextOtaReplies--;
      return;
    }
    const out = new Uint8Array(5 + payload.length + 1);
    out[0] = 0x55;
    out[1] = 0xaa;
    out[2] = cmdByte & 0xff;
    out[3] = this.otaSide & 0xff;
    out[4] = payload.length & 0xff;
    out.set(payload, 5);
    out[out.length - 1] = crc8Maxim(out.subarray(0, out.length - 1));
    setTimeout(() => {
      if (!this._connected) return;
      for (const cb of this.dataListeners) cb(out);
    }, 5);
  }

  private handleOtaFrame(data: Uint8Array): void {
    const cmd = data[2];
    const crcOk =
      data.length >= 6 &&
      crc8Maxim(data.subarray(0, data.length - 1)) === data[data.length - 1];
    if (!crcOk) {
      this.replyOta(cmd, new Uint8Array([0x01]));
      return;
    }

    const forcedStatus = this.otaStatusOverride[cmd];
    if (forcedStatus !== undefined) {
      this.replyOta(cmd, new Uint8Array([forcedStatus]));
      return;
    }

    if (cmd === 0x80) {
      // Enter OTA mode
      this.state[0x11] = new Uint8Array([0x01]);
      this.replyOta(0x80, new Uint8Array([0x00]));
      return;
    }

    if (cmd === 0x81) {
      // Prepare / erase OTA area
      this.otaFlash.clear();
      this.otaWrittenChunks = [];
      this.otaIndexOffset = null;
      this.replyOta(0x81, new Uint8Array([0x00]));
      return;
    }

    if (cmd === 0x82 && data.length >= 14) {
      // Metadata: [55, AA, 82, side, 08, crc16 LE32, totalLen LE32, crc8]
      const dv = new DataView(data.buffer, data.byteOffset, data.byteLength);
      this.otaExpectedCrc = dv.getUint32(5, true) & 0xffff;
      this.otaExpectedLength = dv.getUint32(9, true);
      this.replyOta(0x82, new Uint8Array([0x00]));
      return;
    }

    if (cmd === 0x83 && data.length >= 14) {
      // Data chunk: [55, AA, 83, payloadLen LE16, offset LE32, dataLen LE32, data..., crc8]
      const dv = new DataView(data.buffer, data.byteOffset, data.byteLength);
      const offset = dv.getUint32(5, true);
      const dataLen = dv.getUint32(9, true);
      if (data.length < 13 + dataLen + 1) {
        this.replyOta(0x83, new Uint8Array([0x01]));
        return;
      }
      const chunk = data.slice(13, 13 + dataLen);
      this.otaWrittenChunks.push({ offset, data: chunk });
      for (let i = 0; i < chunk.length; i++) {
        this.otaFlash.set(offset + i, chunk[i]);
      }
      // Track the lowest written offset as the index table start once written last
      if (this.otaIndexOffset === null || offset < this.otaIndexOffset) {
        this.otaIndexOffset = offset;
      }
      const echo = new Uint8Array(9);
      const edv = new DataView(echo.buffer);
      echo[0] = 0x00; // status OK
      if (this.corruptNextChunkEchoCount > 0) {
        this.corruptNextChunkEchoCount--;
        edv.setUint32(1, (offset + 4) >>> 0, true);
      } else {
        edv.setUint32(1, offset, true);
      }
      edv.setUint32(5, dataLen, true);
      this.replyOta(0x83, echo);
      return;
    }

    if (cmd === 0x84) {
      // Verify CRC-16/CCITT across [indexOffset .. indexOffset + expectedLength)
      if (this.otaIndexOffset === null || this.otaExpectedLength <= 0) {
        this.replyOta(0x84, new Uint8Array([0x02]));
        return;
      }
      const region = new Uint8Array(this.otaExpectedLength);
      for (let i = 0; i < this.otaExpectedLength; i++) {
        region[i] = this.otaFlash.get(this.otaIndexOffset + i) ?? 0xff;
      }
      const actualCrc = crc16Ccitt(0xffff, region);
      this.replyOta(
        0x84,
        new Uint8Array([actualCrc === this.otaExpectedCrc ? 0x00 : 0x02]),
      );
      return;
    }

    if (cmd === 0x04) {
      // Reboot / apply update
      this.state[0x11] = new Uint8Array([0x00]);
      if (this.otaIndexOffset !== null) {
        // Read updated version from written index table header bytes 4..8
        const vBytes = new Uint8Array(4);
        for (let i = 0; i < 4; i++) {
          vBytes[i] = this.otaFlash.get(this.otaIndexOffset + 4 + i) ?? 0;
        }
        const ver = new DataView(vBytes.buffer).getUint32(0, true);
        if (ver > 0) {
          this.state[0x05] = new TextEncoder().encode(`${ver}\0`);
        }
      }
      this.replyOta(0x04, new Uint8Array([0x00]));
      if (this.rebootDisconnects) {
        setTimeout(() => void this.close(), 30);
      }
      return;
    }

    this.replyOta(cmd, new Uint8Array([0x01]));
  }

  async write(data: Uint8Array): Promise<void> {
    if (!this._connected || data.length < 2) return;
    if (data[0] === 0x55 && data[1] === 0xaa) {
      this.handleOtaFrame(data);
      return;
    }
    const cmd = data[1];
    if (this.silentCommands.has(cmd)) return;

    if (cmd === 0x01) {
      this.reply(0x01, new Uint8Array([0x53, 0x4c])); // "SL"
      return;
    }

    if (cmd === 0x02 && data.length >= 64) {
      // Simulate authentic Huilian LFSR verification reply
      const seed = (data[14] << 8) | data[15];
      const enc32 = data.subarray(16, 48);
      const xor16 = data.subarray(48, 64);
      const plain32 = huilianLfsrEncrypt(seed, enc32);
      const xored = new Uint8Array(32);
      for (let i = 0; i < 16; i++) {
        xored[i] = plain32[i] ^ xor16[i];
        xored[16 + i] = plain32[16 + i] ^ xor16[i];
      }
      let acc = 0;
      for (let i = 0; i < enc32.length; i++) acc += enc32[i];
      const respBlock = huilianLfsrEncrypt(acc & 0xffff, xored);
      const full = new Uint8Array(13 + 32);
      full.set(respBlock, 13); // lands at index 16..48 of full packet
      this.reply(0x02, full);
      return;
    }

    // Write commands 0x60..0x6D map to read registers 0x50..0x5D
    if (cmd >= 0x60 && cmd <= 0x6d) {
      const readReg = cmd - 0x10;
      const bothInEar = (this.state[0x0a]?.[0] ?? 1) === 1;
      // Optional authentic both-in-ear enforcement for ANC (0x69 -> 0x01) and Spatial (0x68)
      if (
        this.enforceBothInEar &&
        !bothInEar &&
        ((cmd === 0x69 && data[3] === 0x01) || cmd === 0x68)
      ) {
        this.reply(cmd, new Uint8Array([0x00]));
        return;
      }
      this.state[readReg] = data.slice(3);
      this.reply(cmd, new Uint8Array([0x00]));
      return;
    }

    // Write commands 0x85..0x87 map to read registers 0x75..0x77
    if (cmd >= 0x85 && cmd <= 0x87) {
      const readReg = cmd - 0x10;
      this.state[readReg] = data.slice(3);
      this.reply(cmd, new Uint8Array([0x00]));
      return;
    }

    if (cmd === 0x93) {
      const lenBuf = new Uint8Array(4);
      new DataView(lenBuf.buffer).setUint32(0, this.customEqFlash.length, true);
      this.reply(0x93, lenBuf);
      return;
    }

    if (cmd === 0x94 && data.length >= 4) {
      const reqLen = data[2];
      const pktIdx = data[3];
      const offset = pktIdx * 200;
      const slice = this.customEqFlash.subarray(
        offset,
        Math.min(this.customEqFlash.length, offset + reqLen),
      );
      const out = new Uint8Array(1 + slice.length);
      out[0] = pktIdx;
      out.set(slice, 1);
      this.reply(0x94, out);
      return;
    }

    if (cmd === 0xa0 && data.length >= 4) {
      this.state[0x90][1] = data[3];
      this.reply(cmd, new Uint8Array([0x00]));
      return;
    }
    if (cmd === 0x82 && data.length >= 103) {
      this.state[0x72] = data.slice(3, 103);
      this.reply(cmd, new Uint8Array([0x00]));
      return;
    }
    if (cmd === 0x83 && data.length >= 10) {
      if (this.failFlashRead) return;
      const dv = new DataView(data.buffer, data.byteOffset, data.byteLength);
      const addr = dv.getUint32(2, true);
      const len = Math.min(4096, dv.getUint32(6, true));
      const out = new Uint8Array(10 + len);
      const odv = new DataView(out.buffer);
      out[0] = 0xc0;
      out[1] = 0x83;
      odv.setUint32(2, addr >>> 0, true);
      odv.setUint32(6, len >>> 0, true);
      for (let i = 0; i < len; i++) {
        out[10 + i] = this.demoFlash.get(addr + i) ?? 0xff;
      }
      setTimeout(() => {
        if (!this._connected) return;
        for (const cb of this.dataListeners) cb(out);
      }, 4);
      return;
    }
    if (cmd === 0xa3) {
      this.reply(cmd, new Uint8Array([0x00]));
      return;
    }
    if (cmd === 0xa4 && data.length >= 4) {
      const pktIdx = data[3];
      const chunk = data.slice(4);
      if (pktIdx === 0) this.customEqUploadChunks = [];
      this.customEqUploadChunks[pktIdx] = chunk;
      const total = this.customEqUploadChunks.reduce(
        (sum, c) => sum + (c ? c.length : 0),
        0,
      );
      const merged = new Uint8Array(total);
      let pos = 0;
      for (const c of this.customEqUploadChunks) {
        if (!c) continue;
        merged.set(c, pos);
        pos += c.length;
      }
      this.customEqFlash = merged;
      this.reply(cmd, new Uint8Array([0x00]));
      return;
    }

    const val = this.state[cmd] ?? new Uint8Array([0x00]);
    this.reply(cmd, val);
  }

  async close(): Promise<void> {
    if (!this._connected) return;
    this._connected = false;
    for (const cb of this.discListeners) cb();
  }
}
