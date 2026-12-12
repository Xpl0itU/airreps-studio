/**
 * Huilian (StarFun / SmartLinkCore) protocol driver & Web Serial SPP transport.
 *
 * Protocol, 16-bit LFSR handshake (`SmartLinkCore::CLFSR`, poly `0xD103`),
 * CRC-8/MAXIM (`0x8C`), CRC-16/CCITT (`0x1021`), and all `0xC0` commands verified
 * directly from StarFun (`com.sjbt.base.bt.CMDConfig`, `BtBusinessManager`,
 * `CustomEqActivity`, and `libuparser-lib.so`).
 *
 * Covers Huilian models: Pro 3 V7/V6 Huilian (377H3), Pro 2 V5.4/V5.3 Huilian (277/377),
 * AirPods 4 / Gen 5.1 Huilian, and AirPods 2/3 Huilian (247).
 */

import { checkWebSerialSupport } from "./transport";
import { type ByteTransport, toHex } from "./race";

/** Standard Bluetooth Classic SPP UUID used by StarFun (`BTConfig.SPP_UUID`). */
export const HUILIAN_SPP_UUID = "00001101-0000-1000-8000-00805f9b34fb";

/** Optional BLE GATT UUIDs declared in `BTConfig.java`. */
export const HUILIAN_BLE_SERVICE = "0000fff0-0000-1000-8000-00805f9b34fb";
export const HUILIAN_BLE_WRITE = "0000fff1-0000-1000-8000-00805f9b34fb";
export const HUILIAN_BLE_NOTIFY = "0000fff2-0000-1000-8000-00805f9b34fb";

export type HuilianNoiseMode = "wind" | "anc" | "transparency" | "adaptive";
export type HuilianSpatialMode = "off" | "fixed" | "head-tracked";

export interface HuilianDeviceInfo {
  chipset: "huilian";
  chipModel: string;
  productModel: string;
  firmwareVersion: string;
  productType: string;
  btAddress: string;
  serial: string;
  bluetoothName: string;
  batteryLeft: number | null;
  batteryRight: number | null;
  batteryCase: number | null;
  leftConnected: boolean;
  rightConnected: boolean;
  supportsAnc: boolean;
  supportsAdaptive: boolean;
  supportsSpatial: boolean;
  supportsEq: boolean;
}

export interface HuilianSettings {
  popupEnabled: boolean;
  voiceWake: boolean;
  inEarDetection: boolean;
  gameMode: boolean;
  noiseMode: HuilianNoiseMode;
  spatialMode: HuilianSpatialMode;
  audioPreset: number; // 1..4
  longPressLeft: string; // "01" | "02" | "03"
  longPressRight: string;
  doubleTapLeft: string; // "01".."05"
  doubleTapRight: string;
  personalizedVolume: boolean;
  conversationAwareness: boolean;
  loudSoundReduction: boolean;
}

export const HUILIAN_DOUBLE_TAP_OPTIONS = [
  { code: "01", label: "Off" },
  { code: "02", label: "Voice Assistant" },
  { code: "03", label: "Play / Pause" },
  { code: "04", label: "Next Track" },
  { code: "05", label: "Previous Track" },
] as const;

export const HUILIAN_LONG_PRESS_OPTIONS = [
  { code: "01", label: "Voice Assistant" },
  { code: "02", label: "Noise Control" },
  { code: "03", label: "Spatial Audio / Low Latency" },
] as const;

export const HUILIAN_AUDIO_PRESETS = [
  { code: 1, label: "Near Field Surround" },
  { code: 2, label: "Clear Melodies" },
  { code: 3, label: "Live Rhythm" },
  { code: 4, label: "Wide Surround" },
] as const;

/** StarFun EqPresetEffect.getNameByIndex (ids, not list positions). 170 = Custom. */
export const HUILIAN_EQ_PRESET_NAMES: Record<number, string> = {
  0: "Default", 1: "Rock", 2: "Pop", 3: "Classical", 4: "Country", 5: "Folk",
  6: "Jazz", 7: "Standard", 8: "Hip-Hop", 9: "Electronic", 10: "Dance", 11: "Blues",
  12: "Ballad", 13: "Reserved", 14: "Spatial", 15: "Heavy Metal", 16: "Standard Mode",
  17: "Vocal", 18: "Bass Boost", 19: "Treble Boost", 170: "Custom",
};
export const HUILIAN_EQ_CUSTOM_ID = 170;

export interface HuilianEqPresets {
  ids: number[]; // includes 170 (Custom) last, like the vendor app
  current: number;
}

/**
 * Hearing assistance / custom transparency (StarFun HearHelpActivity): 25 little-endian
 * floats. "a" and "b" are the two buds. Tune curves come from com/sjbt/base/Config.java.
 */
export interface HuilianHearing {
  enable: boolean;
  aTune: number[]; aGain: number; aTone: number; aConvBoost: boolean; aAmbientNr: number;
  bTune: number[]; bGain: number; bTone: number; bConvBoost: boolean; bAmbientNr: number;
}

export const HUILIAN_HEARING_TUNES: Record<string, number[]> = {
  "Balanced · Soft": [17.834, 17.976, 17.898, 19.536, 21.036, 26.119, 30.808, 30.808],
  "Balanced · Mid": [27.258, 30.005, 35.224, 39.653, 42.296, 44.859, 49.524, 49.524],
  "Balanced · Strong": [46.903, 47.584, 48.769, 56.048, 58.93, 58.918, 56.284, 56.284],
  "Volume · Soft": [9.211, 10.699, 13.294, 29.367, 39.53, 34.12, 27.246, 27.246],
  "Volume · Mid": [11.814, 16.786, 28.896, 52.948, 58.626, 60.108, 61.695, 61.695],
  "Volume · Strong": [25.765, 35.176, 54.828, 67.298, 70.391, 71.261, 76.058, 76.058],
  "Brightness · Soft": [9.294, 9.807, 11.696, 17.908, 22.625, 39.238, 53.263, 53.263],
  "Brightness · Mid": [21.981, 23.335, 26.366, 34.96, 43.961, 57.307, 69.521, 69.521],
  "Brightness · Strong": [41.461, 42.721, 45.38, 51.89, 57.866, 67.935, 74.058, 74.058],
};

export function encodeHuilianHearing(h: HuilianHearing): Uint8Array {
  const out = new Uint8Array(3 + 100);
  out[0] = 0xc0; out[1] = 0x82; out[2] = 100;
  const dv = new DataView(out.buffer);
  let o = 3;
  const f = (v: number) => { dv.setFloat32(o, v, true); o += 4; };
  const tune = (t: number[]) => { for (let i = 0; i < 8; i++) f(t[i] ?? 0); };
  f(h.enable ? 1 : 0);
  tune(h.aTune); f(h.aGain); f(h.aTone); f(h.aConvBoost ? 1 : 0); f(h.aAmbientNr);
  tune(h.bTune); f(h.bGain); f(h.bTone); f(h.bConvBoost ? 1 : 0); f(h.bAmbientNr);
  return out;
}

export function decodeHuilianHearing(data: Uint8Array): HuilianHearing | null {
  if (data.length < 100) return null;
  const dv = new DataView(data.buffer, data.byteOffset, data.byteLength);
  let o = 0;
  const f = () => { const v = dv.getFloat32(o, true); o += 4; return Number.isFinite(v) ? v : 0; };
  const tune = () => Array.from({ length: 8 }, f);
  const enable = f() === 1;
  const aTune = tune(), aGain = f(), aTone = f(), aConvBoost = f() === 1, aAmbientNr = f();
  const bTune = tune(), bGain = f(), bTone = f(), bConvBoost = f() === 1, bAmbientNr = f();
  return { enable, aTune, aGain, aTone, aConvBoost, aAmbientNr, bTune, bGain, bTone, bConvBoost, bAmbientNr };
}

/**
 * The vendor app's two sliders: amplification (−1..1) and balance (−1..1) combine into
 * per-bud gains (UserHearFragment.setGainValue / updateHearingHelpBean).
 */
export function hearingGains(amplify: number, balance: number) {
  return balance < 0
    ? { aGain: amplify - balance, bGain: amplify }
    : { aGain: amplify, bGain: amplify + balance };
}
export function hearingSliders(h: Pick<HuilianHearing, "aGain" | "bGain">) {
  return { amplify: Math.max(-1, Math.min(h.aGain, h.bGain)), balance: Math.max(-1, Math.min(1, h.bGain - h.aGain)) };
}

/**
 * Exact `SmartLinkCore::CLFSR::Encrypt_Data` from `libuparser-lib.so` (poly `0xD103`).
 */
export function huilianLfsrEncrypt(
  seed: number,
  input: Uint8Array,
): Uint8Array {
  let state = seed & 0xffff;
  const out = new Uint8Array(input.length);
  for (let i = 0; i < input.length; i++) {
    const b = input[i];
    let enc = 0;
    for (let bit = 7; bit >= 0; bit--) {
      const msb = (state >> 15) & 1;
      const inBit = (b >> bit) & 1;
      enc = (enc << 1) | (inBit ^ msb);
      state = (((state << 1) ^ (msb ? 0xd103 : 0)) | msb) & 0xffff;
    }
    out[i] = enc & 0xff;
  }
  return out;
}

/** Exact `SmartLinkCore::CLFSR::crc8_maxim` (poly `0x8C`, LSB-first, init `0x00`). */
export function crc8Maxim(data: Uint8Array): number {
  let crc = 0;
  for (let i = 0; i < data.length; i++) {
    let b = (data[i] ^ crc) & 0xff;
    for (let bit = 0; bit < 8; bit++) {
      b = (b & 1) !== 0 ? ((b >>> 1) ^ 0x8c) & 0xff : (b >>> 1) & 0xff;
    }
    crc = b;
  }
  return crc;
}

/** Exact `SmartLinkCore::CLFSR::get_crc` (CRC-16/CCITT poly `0x1021`, MSB-first). */
export function crc16Ccitt(init: number, data: Uint8Array): number {
  let crc = init & 0xffff;
  for (let i = 0; i < data.length; i++) {
    let b = data[i];
    for (let bit = 0; bit < 8; bit++) {
      const xor = (((crc >>> 8) ^ b) & 0x80) !== 0;
      crc = ((crc << 1) ^ (xor ? 0x1021 : 0)) & 0xffff;
      b = (b << 1) & 0xff;
    }
  }
  return crc;
}

function randomAsciiBytes(len: number): Uint8Array {
  const chars =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
  const out = new Uint8Array(len);
  for (let i = 0; i < len; i++) {
    out[i] = chars.charCodeAt(Math.floor(Math.random() * chars.length));
  }
  return out;
}

function hexBytes(hex: string): Uint8Array {
  const clean = hex.replace(/\s+/g, "");
  const out = new Uint8Array(clean.length / 2);
  for (let i = 0; i < out.length; i++) {
    out[i] = parseInt(clean.slice(i * 2, i * 2 + 2), 16);
  }
  return out;
}

function decodeText(bytes: Uint8Array): string {
  let end = bytes.length;
  while (end > 0 && bytes[end - 1] === 0) end--;
  return new TextDecoder().decode(bytes.subarray(0, end)).trim();
}

interface SerialPortLike {
  open(options: { baudRate: number }): Promise<void>;
  close(): Promise<void>;
  readable: ReadableStream<Uint8Array> | null;
  writable: WritableStream<Uint8Array> | null;
  addEventListener?: (event: string, cb: () => void) => void;
  removeEventListener?: (event: string, cb: () => void) => void;
}

interface NavigatorSerialLike {
  requestPort(options?: {
    allowedBluetoothServiceClassIds?: string[];
    filters?: Array<{ bluetoothServiceClassId?: string }>;
  }): Promise<SerialPortLike>;
}

/**
 * Web Serial Classic SPP transport (`0x1101`) for Huilian earbuds in desktop Chrome/Edge.
 */
export class HuilianSerialTransport implements ByteTransport {
  readonly kind = "webserial" as const;
  readonly name = "Huilian Bluetooth SPP (0x1101)";
  private port: SerialPortLike;
  private reader: ReadableStreamDefaultReader<Uint8Array> | null = null;
  private writeChain: Promise<void> = Promise.resolve();
  private dataListeners = new Set<(chunk: Uint8Array) => void>();
  private discListeners = new Set<() => void>();
  private _connected = false;
  private closing = false;

  private constructor(port: SerialPortLike) {
    this.port = port;
  }

  get connected(): boolean {
    return this._connected;
  }

  static async connect(): Promise<HuilianSerialTransport> {
    const support = checkWebSerialSupport();
    if (!support.supported) {
      throw new Error(support.reason);
    }
    const serial = (navigator as unknown as { serial: NavigatorSerialLike })
      .serial;
    const port = await serial.requestPort({
      allowedBluetoothServiceClassIds: [HUILIAN_SPP_UUID],
      filters: [{ bluetoothServiceClassId: HUILIAN_SPP_UUID }],
    });
    await port.open({ baudRate: 115200 });
    const t = new HuilianSerialTransport(port);
    t.startReading();
    return t;
  }

  private startReading(): void {
    this._connected = true;
    const onDisc = () => {
      if (!this.closing) this.handleDisconnect();
    };
    this.port.addEventListener?.("disconnect", onDisc);
    void (async () => {
      try {
        while (!this.closing && this.port.readable) {
          this.reader = this.port.readable.getReader();
          try {
            while (true) {
              const { value, done } = await this.reader.read();
              if (done) break;
              if (value && value.length > 0) {
                for (const cb of this.dataListeners) cb(value);
              }
            }
          } finally {
            this.reader.releaseLock();
            this.reader = null;
          }
        }
      } catch {
        // closed
      } finally {
        this.port.removeEventListener?.("disconnect", onDisc);
        this.handleDisconnect();
      }
    })();
  }

  private handleDisconnect(): void {
    if (!this._connected) return;
    this._connected = false;
    for (const cb of this.discListeners) cb();
  }

  onData(cb: (chunk: Uint8Array) => void): () => void {
    this.dataListeners.add(cb);
    return () => this.dataListeners.delete(cb);
  }

  onDisconnect(cb: () => void): () => void {
    this.discListeners.add(cb);
    return () => this.discListeners.delete(cb);
  }

  write(data: Uint8Array): Promise<void> {
    if (!this._connected || !this.port.writable) {
      return Promise.reject(new Error("Huilian SPP port is not open"));
    }
    const task = this.writeChain.then(async () => {
      if (!this.port.writable) throw new Error("Port closed");
      const writer = this.port.writable.getWriter();
      try {
        await writer.write(data);
      } finally {
        writer.releaseLock();
      }
    });
    this.writeChain = task.catch(() => {});
    return task;
  }

  async close(): Promise<void> {
    this.closing = true;
    try {
      await this.reader?.cancel();
    } catch {
      // ignore
    }
    try {
      await this.port.close();
    } catch {
      // ignore
    }
    this.handleDisconnect();
  }
}

export interface HuilianLogEntry {
  ts: number;
  dir: "TX" | "RX";
  cmd: string;
  hex: string;
}

/**
 * High-level Huilian `0xC0` protocol client.
 */
export class HuilianClient {
  private unsubData: () => void;
  private waiters: Array<{
    cmdByte: number;
    resolve: (data: Uint8Array) => void;
    reject: (err: Error) => void;
    timer: ReturnType<typeof setTimeout>;
  }> = [];
  private logListeners = new Set<(e: HuilianLogEntry) => void>();
  private verified = false;

  constructor(public readonly transport: ByteTransport) {
    this.unsubData = transport.onData((chunk) => this.handleChunk(chunk));
  }

  onLog(cb: (e: HuilianLogEntry) => void): () => void {
    this.logListeners.add(cb);
    return () => this.logListeners.delete(cb);
  }

  private emitLog(dir: "TX" | "RX", bytes: Uint8Array): void {
    const cmd =
      bytes.length >= 2 ? toHex(bytes.subarray(0, 2)).toUpperCase() : "";
    const entry: HuilianLogEntry = {
      ts: Date.now(),
      dir,
      cmd,
      hex: toHex(bytes),
    };
    for (const cb of this.logListeners) cb(entry);
  }

  private handleChunk(chunk: Uint8Array): void {
    this.emitLog("RX", chunk);
    if (chunk.length < 2) return;
    const cmdByte = chunk[1];
    const idx = this.waiters.findIndex((w) => w.cmdByte === cmdByte);
    if (idx !== -1) {
      const [w] = this.waiters.splice(idx, 1);
      clearTimeout(w.timer);
      w.resolve(chunk);
    }
  }

  async sendCommand(bytes: Uint8Array, timeoutMs = 2500): Promise<Uint8Array> {
    const cmdByte = bytes[1];
    const p = new Promise<Uint8Array>((resolve, reject) => {
      const timer = setTimeout(() => {
        const idx = this.waiters.findIndex((w) => w.timer === timer);
        if (idx !== -1) this.waiters.splice(idx, 1);
        reject(
          new Error(
            `Timeout waiting for Huilian response 0x${cmdByte.toString(16)}`,
          ),
        );
      }, timeoutMs);
      this.waiters.push({ cmdByte, resolve, reject, timer });
    });
    this.emitLog("TX", bytes);
    await this.transport.write(bytes);
    return p;
  }

  async sendHex(hex: string, timeoutMs = 2500): Promise<Uint8Array> {
    return this.sendCommand(hexBytes(hex), timeoutMs);
  }

  /**
   * Perform StarFun's two-step handshake (`C0013D` + LFSR verification `C0023D`)
   * and read complete Huilian device state.
   */
  async handshakeAndRead(): Promise<{
    info: HuilianDeviceInfo;
    settings: HuilianSettings;
  }> {
    // Step 1: Handshake C0 01 3D + 61 random bytes -> expect "534C" ("SL") at bytes 3..5
    const hs = new Uint8Array(3 + 61);
    hs[0] = 0xc0;
    hs[1] = 0x01;
    hs[2] = 0x3d;
    hs.set(randomAsciiBytes(61), 3);
    const hsResp = await this.sendCommand(hs, 3000);
    if (hsResp.length < 5 || hsResp[3] !== 0x53 || hsResp[4] !== 0x4c) {
      throw new Error(
        "Device did not answer the Huilian StarFun handshake (`534C`). Nothing was modified.",
      );
    }

    // Step 2: LFSR challenge-response C0 02 3D + 11 rnd + 2 seed + 32 enc + 16 xorKey
    const pad11 = randomAsciiBytes(11);
    const seedBytes = randomAsciiBytes(2);
    const seed = (seedBytes[0] << 8) | seedBytes[1];
    const plain32 = randomAsciiBytes(32);
    const xor16 = randomAsciiBytes(16);
    const enc32 = huilianLfsrEncrypt(seed, plain32);

    const verifyCmd = new Uint8Array(3 + 11 + 2 + 32 + 16);
    let o = 0;
    verifyCmd[o++] = 0xc0;
    verifyCmd[o++] = 0x02;
    verifyCmd[o++] = 0x3d;
    verifyCmd.set(pad11, o);
    o += 11;
    verifyCmd.set(seedBytes, o);
    o += 2;
    verifyCmd.set(enc32, o);
    o += 32;
    verifyCmd.set(xor16, o);

    const vResp = await this.sendCommand(verifyCmd, 3000);
    // Verify device's LFSR response using accumulated byte sum of enc32 as seed
    if (vResp.length >= 48) {
      let acc = 0;
      for (let i = 0; i < enc32.length; i++) acc += enc32[i];
      const devBlock = vResp.subarray(16, 48);
      const dec = huilianLfsrEncrypt(acc & 0xffff, devBlock);
      const recovered = new Uint8Array(32);
      for (let i = 0; i < 16; i++) {
        recovered[i] = dec[i] ^ xor16[i];
        recovered[16 + i] = dec[16 + i] ^ xor16[i];
      }
      const ok = recovered.every((b, i) => b === plain32[i]);
      if (!ok) {
        throw new Error("Huilian LFSR verification mismatch.");
      }
    }
    this.verified = true;

    const safeHex = async (cmd: string): Promise<Uint8Array | null> => {
      try {
        return await this.sendHex(cmd, 1500);
      } catch {
        return null;
      }
    };

    const chip = await safeHex("C003");
    const prod = await safeHex("C004");
    const ver = await safeHex("C005");
    const mac = await safeHex("C006");
    const ptype = await safeHex("C008");
    const batt = await safeHex("C009");
    const ancCap = await safeHex("C00C");
    const spaceCap = await safeHex("C00D");
    const eqCap = await safeHex("C017");

    const popup = await safeHex("C050");
    const sn = await safeHex("C051");
    const voice = await safeHex("C052");
    const btName = await safeHex("C054");
    const inEar = await safeHex("C055");
    const audio = await safeHex("C056");
    const game = await safeHex("C057");
    const space = await safeHex("C058");
    const noise = await safeHex("C059");
    const lpL = await safeHex("C05A");
    const lpR = await safeHex("C05B");
    const dtL = await safeHex("C05C");
    const dtR = await safeHex("C05D");
    const pVol = await safeHex("C075");
    const conv = await safeHex("C076");
    const loud = await safeHex("C077");

    const byteHex = (buf: Uint8Array | null, fallback: string) =>
      buf && buf.length >= 4
        ? buf[3].toString(16).padStart(2, "0").toUpperCase()
        : fallback;

    const rightRaw = batt && batt.length >= 6 ? batt[3] : 0xff;
    const leftRaw = batt && batt.length >= 6 ? batt[4] : 0xff;
    const caseRaw = batt && batt.length >= 6 ? batt[5] : 0xff;

    const ancCode = byteHex(ancCap, "01");
    const noiseCode = byteHex(noise, "01");
    const noiseMode: HuilianNoiseMode =
      noiseCode === "01"
        ? "anc"
        : noiseCode === "02"
          ? "transparency"
          : noiseCode === "03"
            ? "adaptive"
            : "wind";

    const spaceCode = byteHex(space, "00");
    const spatialMode: HuilianSpatialMode =
      spaceCode === "02"
        ? "head-tracked"
        : spaceCode === "01"
          ? "fixed"
          : "off";

    const macStr =
      mac && mac.length >= 9
        ? Array.from(mac.subarray(3, 9))
            .map((b) => b.toString(16).padStart(2, "0").toUpperCase())
            .join(":")
        : "";

    const info: HuilianDeviceInfo = {
      chipset: "huilian",
      chipModel:
        chip && chip.length > 4
          ? decodeText(chip.subarray(3, chip.length - 1))
          : "Huilian",
      productModel:
        prod && prod.length > 4
          ? decodeText(prod.subarray(3, prod.length - 1))
          : "Pro 3 Huilian",
      firmwareVersion:
        ver && ver.length > 4
          ? decodeText(ver.subarray(3, ver.length - 1))
          : "Unknown",
      productType: byteHex(ptype, "03"),
      btAddress: macStr,
      serial: sn && sn.length > 3 ? decodeText(sn.subarray(3)) : "",
      bluetoothName:
        btName && btName.length > 3
          ? decodeText(btName.subarray(3))
          : "AirPods Pro",
      batteryLeft: leftRaw === 0xff ? null : leftRaw,
      batteryRight: rightRaw === 0xff ? null : rightRaw,
      batteryCase: caseRaw === 0xff ? null : caseRaw,
      leftConnected: leftRaw !== 0xff,
      rightConnected: rightRaw !== 0xff,
      supportsAnc: ancCode !== "00",
      supportsAdaptive: ancCode === "A1",
      supportsSpatial: byteHex(spaceCap, "01") === "01",
      supportsEq: byteHex(eqCap, "01") === "01",
    };

    const settings: HuilianSettings = {
      popupEnabled: byteHex(popup, "01") === "01",
      voiceWake: byteHex(voice, "00") === "01",
      inEarDetection: byteHex(inEar, "01") === "01",
      gameMode: byteHex(game, "00") === "01",
      noiseMode,
      spatialMode,
      audioPreset: parseInt(byteHex(audio, "01"), 16) || 1,
      longPressLeft: byteHex(lpL, "02"),
      longPressRight: byteHex(lpR, "02"),
      doubleTapLeft: byteHex(dtL, "03"),
      doubleTapRight: byteHex(dtR, "04"),
      personalizedVolume: byteHex(pVol, "00") === "01",
      conversationAwareness: byteHex(conv, "00") === "01",
      loudSoundReduction: byteHex(loud, "00") === "01",
    };

    return { info, settings };
  }

  private assertVerified(): void {
    if (!this.verified) {
      throw new Error("Refusing to write before Huilian handshake completes.");
    }
  }

  async setPopup(enabled: boolean): Promise<void> {
    this.assertVerified();
    await this.sendHex(enabled ? "C0600101" : "C0600102");
  }

  async setVoiceWake(enabled: boolean): Promise<void> {
    this.assertVerified();
    await this.sendHex(enabled ? "C0620101" : "C0620100");
  }

  async setBluetoothName(name: string): Promise<void> {
    this.assertVerified();
    const clean = name.trim();
    if (!clean || clean.length > 32)
      throw new Error("Name must be 1–32 characters.");
    const encoded = new TextEncoder().encode(clean);
    const frame = new Uint8Array(3 + encoded.length);
    frame[0] = 0xc0;
    frame[1] = 0x64;
    frame[2] = encoded.length;
    frame.set(encoded, 3);
    await this.sendCommand(frame);
  }

  async setInEar(enabled: boolean): Promise<void> {
    this.assertVerified();
    await this.sendHex(enabled ? "C0650101" : "C0650100");
  }

  async setAudioPreset(code: number): Promise<void> {
    this.assertVerified();
    await this.sendHex(`C06601${(code & 0xff).toString(16).padStart(2, "0")}`);
  }

  async setGameMode(enabled: boolean): Promise<void> {
    this.assertVerified();
    await this.sendHex(enabled ? "C0670101" : "C0670100");
  }

  async setSpatialMode(mode: HuilianSpatialMode): Promise<void> {
    this.assertVerified();
    const code =
      mode === "head-tracked" ? "02" : mode === "fixed" ? "01" : "00";
    await this.sendHex(`C06801${code}`);
  }

  async setNoiseMode(mode: HuilianNoiseMode): Promise<void> {
    this.assertVerified();
    const code =
      mode === "anc"
        ? "01"
        : mode === "transparency"
          ? "02"
          : mode === "adaptive"
            ? "03"
            : "00";
    await this.sendHex(`C06901${code}`);
  }

  async setLongPress(side: "L" | "R", code: string): Promise<void> {
    this.assertVerified();
    await this.sendHex(`${side === "L" ? "C06A01" : "C06B01"}${code}`);
  }

  async setDoubleTap(side: "L" | "R", code: string): Promise<void> {
    this.assertVerified();
    await this.sendHex(`${side === "L" ? "C06C01" : "C06D01"}${code}`);
  }

  async setPersonalizedVolume(enabled: boolean): Promise<void> {
    this.assertVerified();
    await this.sendHex(enabled ? "C0850101" : "C0850100");
  }

  async setConversationAwareness(enabled: boolean): Promise<void> {
    this.assertVerified();
    await this.sendHex(enabled ? "C0860101" : "C0860100");
  }

  async setLoudSoundReduction(enabled: boolean): Promise<void> {
    this.assertVerified();
    await this.sendHex(enabled ? "C0870101" : "C0870100");
  }

  /** Apply Huilian custom EQ gains live via `C0 A3` (IEEE-754 LE floats, matching `CustomEqActivity.java`). */
  async applyCustomEqGains(
    bands: Array<{ freq: number; gain: number; q: number; enabled: boolean }>,
  ): Promise<void> {
    this.assertVerified();
    // Send 2 bands per packet (matches StarFun's CustomEqActivity.uploadAllEq)
    for (let i = 0; i < bands.length; i += 2) {
      const slice = bands.slice(i, i + 2);
      const body = new Uint8Array(slice.length * 32);
      const dv = new DataView(body.buffer);
      let pos = 0;
      slice.forEach((b, offsetIdx) => {
        const bandIdx = i + offsetIdx;
        const putParam = (paramType: number, val: number) => {
          body[pos++] = 0;
          body[pos++] = paramType & 0xff;
          body[pos++] = bandIdx & 0xff;
          body[pos++] = 0;
          dv.setFloat32(pos, val, true);
          pos += 4;
        };
        putParam(0, b.freq); // Fc
        putParam(1, b.q); // Q
        putParam(2, b.gain); // Gain dB
        putParam(0xfc, b.enabled ? 1 : 0); // Enable
      });
      const frame = new Uint8Array(3 + body.length);
      frame[0] = 0xc0;
      frame[1] = 0xa3;
      frame[2] = body.length;
      frame.set(body, 3);
      await this.sendCommand(frame);
    }
  }

  private data(r: Uint8Array | null): Uint8Array | null {
    return r && r.length >= 3 ? r.subarray(3, 3 + r[2]) : null;
  }

  private async tryHex(hex: string, timeoutMs = 1500): Promise<Uint8Array | null> {
    try {
      return this.data(await this.sendHex(hex, timeoutMs));
    } catch {
      return null;
    }
  }

  /** C017 (EQ supported) → C090 [count][current][ids…]. Null when unsupported. */
  async readEqPresets(): Promise<HuilianEqPresets | null> {
    this.assertVerified();
    const cap = await this.tryHex("C017");
    if (!cap || cap[0] !== 1) return null;
    const list = await this.tryHex("C090");
    if (!list || list.length < 2) return null;
    const ids = Array.from(list.subarray(2, 2 + list[0]));
    return { ids: [...ids.filter((i) => i !== HUILIAN_EQ_CUSTOM_ID), HUILIAN_EQ_CUSTOM_ID], current: list[1] };
  }

  /** C0 A0 01 <preset id>. 170 makes the custom EQ (C0 A3 bands) active. */
  async selectEqPreset(id: number): Promise<void> {
    this.assertVerified();
    await this.sendCommand(new Uint8Array([0xc0, 0xa0, 0x01, id & 0xff]));
  }

  /** C016 support check (01) then C072 → 25 floats. Null when unsupported. */
  async readHearing(): Promise<HuilianHearing | null> {
    this.assertVerified();
    const cap = await this.tryHex("C016");
    if (!cap || cap[0] !== 1) return null;
    const raw = await this.tryHex("C072", 2500);
    return raw ? decodeHuilianHearing(raw) : null;
  }

  async writeHearing(h: HuilianHearing): Promise<void> {
    this.assertVerified();
    // The vendor app fires this without waiting; accept a missing ack.
    await this.sendCommand(encodeHuilianHearing(h), 1500).catch(() => undefined);
  }

  /** C00A: 01 when both buds are in the ears (vendor app requires it for ANC/spatial tuning). */
  async readBothInEar(): Promise<boolean | null> {
    const d = await this.tryHex("C00A");
    return d && d.length ? d[0] === 1 : null;
  }

  /** Read-only extras: device id, product, production date, OTA support, L/R version mismatch. */
  async readExtraInfo(): Promise<{
    deviceId: string | null; product: string | null; productionDate: string | null;
    otaSupported: boolean | null; versionMismatch: boolean | null;
  }> {
    this.assertVerified();
    const text = (d: Uint8Array | null) => (d && d.length ? decodeText(d) || null : null);
    const flag = (d: Uint8Array | null) => (d && d.length ? d[0] === 1 : null);
    return {
      deviceId: text(await this.tryHex("C007")),
      product: text(await this.tryHex("C014")),
      productionDate: text(await this.tryHex("C015")),
      otaSupported: flag(await this.tryHex("C013")),
      versionMismatch: flag(await this.tryHex("C012")),
    };
  }

  async close(): Promise<void> {
    this.unsubData();
    for (const w of this.waiters) {
      clearTimeout(w.timer);
      w.reject(new Error("Huilian connection closed"));
    }
    this.waiters = [];
    await this.transport.close();
  }
}

/**
 * Full binary-accurate Huilian virtual earbuds simulator for Demo Mode (Pro 3 V7 Huilian · 377H3).
 */
export class HuilianDemoTransport implements ByteTransport {
  readonly kind = "demo" as const;
  readonly name = "AirPods Pro 3 V7 Huilian (Demo · 377H3)";
  private _connected = true;
  private dataListeners = new Set<(chunk: Uint8Array) => void>();
  private discListeners = new Set<() => void>();

  private state: Record<number, Uint8Array> = {};

  /** Simulated OTA state & test hooks for Huilian 55 AA OTA protocol. */
  otaSide = 0x11; // 0x11 = Left, 0x22 = Right, 0x33 = Both
  otaStatusOverride: Partial<Record<number, number>> = {};
  corruptNextChunkEchoCount = 0;
  dropNextOtaReplies = 0;
  rebootDisconnects = false;
  otaWrittenChunks: Array<{ offset: number; data: Uint8Array }> = [];
  private otaExpectedCrc = 0;
  private otaExpectedLength = 0;
  private otaFlash = new Map<number, number>();
  private otaIndexOffset: number | null = null;

  constructor() {
    const enc = (s: string) => new TextEncoder().encode(s + "\0");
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
    this.state[0x15] = new TextEncoder().encode("20261118");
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

  private reply(cmdByte: number, payload: Uint8Array): void {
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
    if (cmd === 0xa3 || cmd === 0xa4) {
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
