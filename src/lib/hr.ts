/**
 * HR (BullSuper) Airoha-based AT-over-SPP protocol driver.
 *
 * Verified directly from BullSuper (`BtSppManager`, `EarPhoneWrite`, `EarPhone`,
 * `DevFragmentPresenter`, and `OtaUpgradePresenter`):
 *   - Transport: Bluetooth Classic SPP (`00001101-0000-1000-8000-00805f9b34fb`)
 *   - Framing: ASCII `AT+<CMD>\r\n` requests, `<KEY>=<VALUE>\r\n` responses
 *   - Serial numbers (READ & WRITE):
 *       Case SN:  `AT+SN`  / `AT+SN=<value>`   -> `SN=<value>`
 *       Left SN:  `AT+SNL` / `AT+SNL=<value>`  -> `SNL=<value>`
 *       Right SN: `AT+SNR` / `AT+SNR=<value>`  -> `SNR=<value>`
 *   - Bluetooth name: `AT+CA` / `AT+CA=<name>` -> `CA=<name>`
 *   - Battery: `AT+CC` -> `CC=<L>,<R>,<Case>` (bit 7 = charging flag)
 *   - Version / Chip: `AT+CB` -> `CB=<ver>,<self>` / `VER=<ver>`
 *   - Noise Control: `AT+CE` / `AT+CE=<0..3>` -> `CE=<val>`
 *   - In-Ear: `AT+CD` / `AT+CD=<0|1>` -> `CD=<0|1>`
 *   - Conversation Awareness: `AT+VAD=<0|1>` -> `VAD=<0|1>`
 *   - Head Gestures: `AT+HEAD=<0|1>` -> `HEAD=<0|1>`
 */

import { type ByteTransport, toHex } from "./race";

export const HR_SPP_UUID = "00001101-0000-1000-8000-00805f9b34fb";

export type HrAncMode = "off" | "anc" | "transparency" | "adaptive";

export interface HrDeviceInfo {
  chipset: "hr";
  chipModel: string;
  firmwareVersion: string;
  bluetoothName: string;
  serial: string;
  serialLeft: string;
  serialRight: string;
  batteryLeft: number | null;
  batteryRight: number | null;
  batteryCase: number | null;
  leftConnected: boolean;
  rightConnected: boolean;
}

export interface HrSettings {
  ancMode: HrAncMode;
  inEarDetection: boolean;
  conversationAwareness: boolean;
  headGestures: boolean;
  eqPreset: number;
}

export interface HrLogEntry {
  ts: number;
  dir: "TX" | "RX";
  text: string;
  hex: string;
}

const IC_MAP: Record<string, string> = {
  "03": "AB1562A",
  "03E": "AB1562AE",
  "04": "AB1562",
  "04E": "AB1562E",
  "02": "AB1562",
  "02E": "AB1562E",
  "05E": "AB1562AE",
  "15E": "AB1563E",
};

function decodeChipFromVersion(ver: string): string {
  const parts = ver.split("_");
  for (const p of parts) {
    const up = p.toUpperCase();
    if (IC_MAP[up]) return `Airoha ${IC_MAP[up]} · BullSuper`;
  }
  return "Airoha · BullSuper (HR)";
}

function parseHrBattery(raw: string): {
  left: number | null;
  right: number | null;
  case: number | null;
} {
  const parts = raw.split(",").map((s) => parseInt(s.trim(), 10));
  const clean = (n: number | undefined): number | null => {
    if (n === undefined || Number.isNaN(n) || n === 255 || n === 127)
      return null;
    const v = n >= 128 ? n - 128 : n;
    return v >= 0 && v <= 100 ? v : null;
  };
  return {
    left: clean(parts[0]),
    right: clean(parts[1]),
    case: clean(parts[2]),
  };
}

function ancModeFromCode(code: number): HrAncMode {
  if (code === 1) return "anc";
  if (code === 2) return "transparency";
  if (code === 3) return "adaptive";
  return "off";
}

function ancCodeFromMode(mode: HrAncMode): number {
  if (mode === "anc") return 1;
  if (mode === "transparency") return 2;
  if (mode === "adaptive") return 3;
  return 0;
}

const HR_SERIAL_RE = /^[\x20-\x7e]{1,20}$/;

export class HrClient {
  private readonly decoder = new TextDecoder();
  private readonly encoder = new TextEncoder();
  private lineBuf = "";
  private waiters: Array<{
    match: (line: string) => boolean;
    resolve: (line: string) => void;
    reject: (err: Error) => void;
    timer: ReturnType<typeof setTimeout>;
  }> = [];
  private logListeners = new Set<(e: HrLogEntry) => void>();
  private unsubData: (() => void) | null = null;
  private unsubDisc: (() => void) | null = null;
  private reqChain: Promise<unknown> = Promise.resolve();

  constructor(public readonly transport: ByteTransport) {
    this.unsubData = transport.onData((chunk) => {
      this.lineBuf += this.decoder.decode(chunk, { stream: true });
      const lines = this.lineBuf.split(/\r\n|\r|\n/);
      this.lineBuf = lines.pop() ?? "";
      for (const rawLine of lines) {
        const line = rawLine.trim();
        if (!line) continue;
        this.emitLog("RX", line, toHex(this.encoder.encode(line)));
        for (let i = 0; i < this.waiters.length; i++) {
          const w = this.waiters[i];
          if (w.match(line)) {
            this.waiters.splice(i, 1);
            clearTimeout(w.timer);
            w.resolve(line);
            break;
          }
        }
      }
    });
    this.unsubDisc = transport.onDisconnect(() => {
      while (this.waiters.length > 0) {
        const w = this.waiters.pop()!;
        clearTimeout(w.timer);
        w.reject(new Error("Bluetooth SPP disconnected"));
      }
    });
  }

  onLog(cb: (e: HrLogEntry) => void): () => void {
    this.logListeners.add(cb);
    return () => this.logListeners.delete(cb);
  }

  private emitLog(dir: "TX" | "RX", text: string, hex: string): void {
    const entry: HrLogEntry = { ts: Date.now(), dir, text, hex };
    for (const cb of this.logListeners) cb(entry);
  }

  private sendLine(cmd: string): Promise<void> {
    const bytes = this.encoder.encode(`${cmd}\r\n`);
    this.emitLog("TX", cmd, toHex(bytes));
    return this.transport.write(bytes);
  }

  sendAt(
    cmd: string,
    expectedPrefix?: string,
    timeoutMs = 1500,
  ): Promise<string | null> {
    const run = async (): Promise<string | null> => {
      if (!expectedPrefix) {
        await this.sendLine(cmd);
        await new Promise((r) => setTimeout(r, 120));
        return null;
      }
      const p = new Promise<string>((resolve, reject) => {
        const timer = setTimeout(() => {
          const idx = this.waiters.findIndex((w) => w.resolve === resolve);
          if (idx >= 0) this.waiters.splice(idx, 1);
          reject(new Error(`HR AT command "${cmd}" timed out`));
        }, timeoutMs);
        this.waiters.push({
          match: (line) => line.includes(expectedPrefix),
          resolve,
          reject,
          timer,
        });
      });
      await this.sendLine(cmd);
      return p;
    };
    const next = this.reqChain.then(run, run);
    this.reqChain = next.catch(() => {});
    return next;
  }

  private async safeQuery(
    cmd: string,
    prefix: string,
    timeoutMs = 1000,
  ): Promise<string | null> {
    try {
      const line = await this.sendAt(cmd, prefix, timeoutMs);
      if (!line) return null;
      const idx = line.indexOf(prefix);
      return idx >= 0 ? line.slice(idx + prefix.length).trim() : null;
    } catch {
      return null;
    }
  }

  /**
   * Perform BullSuper HR handshake (`AT+CB`) and read full device identity, battery & settings.
   */
  async handshakeAndRead(): Promise<{
    info: HrDeviceInfo;
    settings: HrSettings;
  }> {
    const cbLine = await this.sendAt("AT+CB", "CB=", 1800).catch(async () =>
      this.sendAt("AT+CB", "VER=", 1200),
    );
    if (!cbLine) {
      throw new Error(
        "Device did not answer the HR BullSuper AT+CB handshake.",
      );
    }
    const cbVal = cbLine.includes("CB=")
      ? cbLine
          .slice(cbLine.indexOf("CB=") + 3)
          .split(",")[0]
          .trim()
      : cbLine.slice(cbLine.indexOf("VER=") + 4).trim();

    const btName = (await this.safeQuery("AT+CA", "CA=")) ?? "AirPods Pro";
    const ccRaw = await this.safeQuery("AT+CC", "CC=");
    const bat = ccRaw
      ? parseHrBattery(ccRaw)
      : { left: null, right: null, case: null };
    const serial = (await this.safeQuery("AT+SN", "SN=")) ?? "";
    const serialLeft = (await this.safeQuery("AT+SNL", "SNL=")) ?? "";
    const serialRight = (await this.safeQuery("AT+SNR", "SNR=")) ?? "";
    const ceRaw = await this.safeQuery("AT+CE", "CE=");
    const cdRaw = await this.safeQuery("AT+CD", "CD=");

    const info: HrDeviceInfo = {
      chipset: "hr",
      chipModel: decodeChipFromVersion(cbVal),
      firmwareVersion: cbVal || "HR",
      bluetoothName: btName,
      serial,
      serialLeft,
      serialRight,
      batteryLeft: bat.left,
      batteryRight: bat.right,
      batteryCase: bat.case,
      leftConnected: bat.left !== null,
      rightConnected: bat.right !== null,
    };

    const settings: HrSettings = {
      ancMode: ancModeFromCode(ceRaw ? parseInt(ceRaw, 10) : 0),
      inEarDetection: cdRaw === "1",
      conversationAwareness: false,
      headGestures: false,
      eqPreset: 0,
    };

    return { info, settings };
  }

  async refreshBattery(): Promise<{
    left: number | null;
    right: number | null;
    case: number | null;
  }> {
    const ccRaw = await this.safeQuery("AT+CC", "CC=", 1500);
    return ccRaw
      ? parseHrBattery(ccRaw)
      : { left: null, right: null, case: null };
  }

  async setSerial(value: string): Promise<string> {
    const clean = value.trim();
    if (!HR_SERIAL_RE.test(clean)) {
      throw new Error("Serial must be 1–20 printable ASCII characters.");
    }
    await this.sendAt(`AT+SN=${clean}`);
    const readback = await this.safeQuery("AT+SN", "SN=", 1200);
    return readback || clean;
  }

  async setSerialLeft(value: string): Promise<string> {
    const clean = value.trim();
    if (!HR_SERIAL_RE.test(clean)) {
      throw new Error("Left serial must be 1–20 printable ASCII characters.");
    }
    await this.sendAt(`AT+SNL=${clean}`);
    const readback = await this.safeQuery("AT+SNL", "SNL=", 1200);
    return readback || clean;
  }

  async setSerialRight(value: string): Promise<string> {
    const clean = value.trim();
    if (!HR_SERIAL_RE.test(clean)) {
      throw new Error("Right serial must be 1–20 printable ASCII characters.");
    }
    await this.sendAt(`AT+SNR=${clean}`);
    const readback = await this.safeQuery("AT+SNR", "SNR=", 1200);
    return readback || clean;
  }

  async setBluetoothName(name: string): Promise<void> {
    const clean = name.trim();
    if (!clean || clean.length > 32) {
      throw new Error("Bluetooth name must be 1–32 characters.");
    }
    await this.sendAt(`AT+CA=${clean}`);
  }

  async setAncMode(mode: HrAncMode): Promise<void> {
    await this.sendAt(`AT+CE=${ancCodeFromMode(mode)}`);
  }

  async setInEarDetection(enabled: boolean): Promise<void> {
    await this.sendAt(`AT+CD=${enabled ? 1 : 0}`);
  }

  async setConversationAwareness(enabled: boolean): Promise<void> {
    await this.sendAt(`AT+VAD=${enabled ? 1 : 0}`);
  }

  async setHeadGestures(enabled: boolean): Promise<void> {
    await this.sendAt(`AT+HEAD=${enabled ? 1 : 0}`);
  }

  async close(): Promise<void> {
    this.unsubData?.();
    this.unsubDisc?.();
    await this.transport.close();
  }
}

/** In-memory BullSuper HR simulator used by automated unit tests. */
export class HrDemoTransport implements ByteTransport {
  readonly kind = "demo" as const;
  readonly name = "AirPods Pro 2 V5.3 HR (Test)";
  private _connected = true;
  private dataListeners = new Set<(chunk: Uint8Array) => void>();
  private discListeners = new Set<() => void>();
  private decoder = new TextDecoder();
  private encoder = new TextEncoder();
  private buf = "";

  private state = {
    cb: "03E_HR_V53_20250901,1",
    ca: "AirPods Pro HR",
    cc: "90,86,78",
    sn: "TH54W71MW1",
    snl: "H6NDJ2HGJQH4",
    snr: "H6NDJ2HGJQH5",
    ce: "1",
    cd: "1",
    vad: "0",
    head: "0",
  };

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

  private reply(line: string): void {
    const bytes = this.encoder.encode(`${line}\r\n`);
    setTimeout(() => {
      if (!this._connected) return;
      for (const cb of this.dataListeners) cb(bytes);
    }, 8);
  }

  async write(data: Uint8Array): Promise<void> {
    if (!this._connected) throw new Error("Disconnected");
    this.buf += this.decoder.decode(data, { stream: true });
    const lines = this.buf.split(/\r\n|\r|\n/);
    this.buf = lines.pop() ?? "";
    for (const raw of lines) {
      const cmd = raw.trim();
      if (!cmd) continue;
      if (cmd === "AT+CB") this.reply(`CB=${this.state.cb}`);
      else if (cmd === "AT+CA") this.reply(`CA=${this.state.ca}`);
      else if (cmd.startsWith("AT+CA=")) {
        this.state.ca = cmd.slice(6);
        this.reply(`CA=${this.state.ca}`);
      } else if (cmd === "AT+CC") this.reply(`CC=${this.state.cc}`);
      else if (cmd === "AT+SN") this.reply(`SN=${this.state.sn}`);
      else if (cmd.startsWith("AT+SN=")) {
        this.state.sn = cmd.slice(6);
        this.reply(`SN=${this.state.sn}`);
      } else if (cmd === "AT+SNL") this.reply(`SNL=${this.state.snl}`);
      else if (cmd.startsWith("AT+SNL=")) {
        this.state.snl = cmd.slice(7);
        this.reply(`SNL=${this.state.snl}`);
      } else if (cmd === "AT+SNR") this.reply(`SNR=${this.state.snr}`);
      else if (cmd.startsWith("AT+SNR=")) {
        this.state.snr = cmd.slice(7);
        this.reply(`SNR=${this.state.snr}`);
      } else if (cmd === "AT+CE") this.reply(`CE=${this.state.ce}`);
      else if (cmd.startsWith("AT+CE=")) {
        this.state.ce = cmd.slice(6);
        this.reply(`CE=${this.state.ce}`);
      } else if (cmd === "AT+CD") this.reply(`CD=${this.state.cd}`);
      else if (cmd.startsWith("AT+CD=")) {
        this.state.cd = cmd.slice(6);
        this.reply(`CD=${this.state.cd}`);
      } else if (cmd.startsWith("AT+VAD=")) {
        this.state.vad = cmd.slice(7);
        this.reply(`VAD=${this.state.vad}`);
      } else if (cmd.startsWith("AT+HEAD=")) {
        this.state.head = cmd.slice(8);
        this.reply(`HEAD=${this.state.head}`);
      }
    }
  }

  async close(): Promise<void> {
    if (!this._connected) return;
    this._connected = false;
    for (const cb of this.discListeners) cb();
  }
}
