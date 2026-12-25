/**
 * HR (BullSuper) Airoha-based AT-over-SPP protocol driver.
 *
 * Verified line-by-line from BullSuper (`EarPhoneWrite`, `EarPhone`, `DevFragment`,
 * `DevFragmentPresenter`, `EarKeyActivity`, `EarKey02Activity`, `EarKeyPresenter`,
 * `SoundEffectActivity`, `HeadMovementsActivity`, `DevInfoActivity`, `OtaUpgradePresenter`):
 *
 *   - Transport: Bluetooth Classic SPP (`00001101-0000-1000-8000-00805f9b34fb`)
 *   - Framing: ASCII `AT+<CMD>\r\n` requests, `<KEY>=<VALUE>\r\n` responses
 *   - Handshake / Version / Info: `AT+CB` -> `CB=<ic>,<macTag>`, plus initial burst:
 *       `VER=`, `PRO=`, `MANU=`, `HD=`, `CHGHD=`, `CHGSF=`, `CM=`, `CN=`,
 *       `VAD=`, `HEADSHOW=`, `HEAD=`, `YES=`, `NO=` (and standard state keys)
 *   - Bluetooth name: `AT+CA` / `AT+CA=<name>` -> `CA=<name>`
 *   - Battery: `AT+CC` -> `CC=<L>,<R>,<Case>` (bit 7 / >=128 = charging; 127/255 = absent)
 *   - In-Ear Detection: `AT+CD` / `AT+CD=<0|1>` -> `CD=<0|1>`
 *   - Noise Control: `AT+CE` / `AT+CE=<0..3>` -> `CE=<0..3>`
 *       0 = ANC (降噪), 1 = Off (关闭), 2 = Transparency (通透), 3 = Adaptive (自适应)
 *   - ANC Strength (0–100): `AT+CF` / `AT+CF=<0..100>` -> `CF=<n>`
 *   - Transparency Level (0–100): `AT+CG` / `AT+CG=<0..100>` -> `CG=<n>`
 *   - EQ Preset: read `AT+CH` -> `CH=<1..7>` (1-based; subtract 1 -> 0..6, 6=Custom);
 *       write `AT+CH=<0..5>` (0-based: Balanced, Bass Boost, Soft Treble, Vocal Boost,
 *       Light Music, Treble & Bass)
 *   - Stem Gestures & ANC Cycle Mask: `AT+CI` / `AT+CI=<L>,<R>,<mask>` -> `CI=<L>,<R>,<mask>`
 *       Pro models: L/R = 5 (Noise Control) or 1 (Voice Assistant);
 *       mask bits: bit0=Off (1), bit1=ANC (2), bit2=Transparency (4), bit3=Adaptive (8)
 *       02 models: L/R = 1 (Voice Assistant), 2 (Play/Pause), 3 (Next), 4 (Previous)
 *   - Stem Press Sensitivity (0–100): `AT+CJ` / `AT+CJ=<L>,<R>` -> `CJ=<L>,<R>`
 *   - Voice Wake ("Hey Siri"): `AT+CK` / `AT+CK=<0|1>` -> `CK=<0|1>`
 *   - Game Mode (Low Latency): `AT+CL` / `AT+CL=<0|1>` -> `CL=<0|1>`
 *   - iOS Connect Popup: `AT+CO` / `AT+CO=<0|1>` -> `CO=<0|1>`
 *   - Conversation Awareness: `AT+VAD=<0|1>` -> `VAD=<0|1>`
 *   - Head Gestures: `AT+HEAD=<0|1>`, `AT+YES=<0|1>`, `AT+NO=<0|1>`
 *       1 = Nod, 0 = Shake (Accept & Reject always written as complementary pair)
 *   - Serial numbers (READ & WRITE):
 *       Case SN:  `AT+SN`  / `AT+SN=<value>`   -> `SN=<value>`
 *       Left SN:  `AT+SNL` / `AT+SNL=<value>`  -> `SNL=<value>`
 *       Right SN: `AT+SNR` / `AT+SNR=<value>`  -> `SNR=<value>`
 *   - OTA Recovery metadata: `AT+ICON=<n>` (`CM=`), `AT+EQE=<n>` (`CN=`)
 */

import { type ByteTransport, toHex } from "./race";

export const HR_SPP_UUID = "00001101-0000-1000-8000-00805f9b34fb";
export const HR_SERIAL_MAX_LEN = 20;
export const HR_NAME_MAX_LEN = 32;

export type HrAncMode = "off" | "anc" | "transparency" | "adaptive";
export type HrHeadGestureAction = "nod" | "shake";

/** Bit positions inside the 4-bit `AT+CI` noise-control cycle mask (`EarKeyPresenter.java`). */
export const HR_ANC_CYCLE_BIT = {
  OFF: 1 << 0, // 1 (0001) - 关闭
  ANC: 1 << 1, // 2 (0010) - 降噪
  TRANSPARENCY: 1 << 2, // 4 (0100) - 通透
  ADAPTIVE: 1 << 3, // 8 (1000) - 自适应
} as const;

export interface HrAncCycleModes {
  off: boolean;
  anc: boolean;
  transparency: boolean;
  adaptive: boolean;
}

/** Built-in BullSuper EQ presets (`arrays.xml` `sound_EQ_title`, indices 0..5). */
export const HR_EQ_PRESETS = [
  { id: 0, label: "Balanced" },
  { id: 1, label: "Bass Boost" },
  { id: 2, label: "Soft Treble" },
  { id: 3, label: "Vocal Boost" },
  { id: 4, label: "Light Music" },
  { id: 5, label: "Treble & Bass" },
] as const;

/** Index 6 is reported when custom Airoha SDK EQ is active (`CH=7` -> `7 - 1 = 6`). */
export const HR_EQ_CUSTOM_ID = 6;

export interface HrBatteryState {
  left: number | null;
  right: number | null;
  case: number | null;
  charging: {
    left: boolean | null;
    right: boolean | null;
    case: boolean | null;
  };
}

export interface HrDeviceInfo {
  chipset: "hr";
  chipCode: string;
  chipModel: string;
  firmwareVersion: string;
  otaVersion: string | null;
  bluetoothName: string;
  serial: string;
  serialLeft: string;
  serialRight: string;
  batteryLeft: number | null;
  batteryRight: number | null;
  batteryCase: number | null;
  batteryCharging: {
    left: boolean | null;
    right: boolean | null;
    case: boolean | null;
  };
  /** When the levels arrived. Unset or 0 while none have. */
  batteryUpdatedAt?: number;
  leftConnected: boolean;
  rightConnected: boolean;
  productModel: string | null;
  manufacturer: string | null;
  hardwareVersion: string | null;
  caseHardwareVersion: string | null;
  caseSoftwareVersion: string | null;
  /** True on `02` chips that use double-tap remapping (`EarKey02Activity`). */
  isTapLayout: boolean;
  /** False on `02` / `04` / `14` non-ANC builds. */
  supportsAnc: boolean;
  supportsHeadGestures: boolean;
  supportsConversationAwareness: boolean;
}

/** `null`: the earbuds have not said. Never replaced by a default that would look like a reading. */
export interface HrSettings {
  ancMode: HrAncMode | null;
  ancStrength: number | null;
  transparencyStrength: number | null;
  inEarDetection: boolean | null;
  conversationAwareness: boolean | null;
  headGestures: boolean | null;
  headGestureAccept: HrHeadGestureAction | null;
  eqPreset: number | null;
  voiceWake: boolean | null;
  gameMode: boolean | null;
  popupEnabled: boolean | null;
  keyLeft: number | null;
  keyRight: number | null;
  ancCycleMask: number | null;
  pressSensitivityLeft: number | null;
  pressSensitivityRight: number | null;
  iconId: number;
  eqEnable: number;
}

const UNREAD_SETTINGS: HrSettings = {
  ancMode: null,
  ancStrength: null,
  transparencyStrength: null,
  inEarDetection: null,
  conversationAwareness: null,
  headGestures: null,
  headGestureAccept: null,
  eqPreset: null,
  voiceWake: null,
  gameMode: null,
  popupEnabled: null,
  keyLeft: null,
  keyRight: null,
  ancCycleMask: null,
  pressSensitivityLeft: null,
  pressSensitivityRight: null,
  iconId: 0,
  eqEnable: 0,
};

/** Something the earbuds said on their own, e.g. after a press on the stem. */
export type HrEvent =
  | { type: "battery"; battery: HrBatteryState }
  | { type: "settings"; patch: Partial<HrSettings> };

export interface HrLogEntry {
  ts: number;
  dir: "TX" | "RX";
  text: string;
  hex: string;
}

const IC_MAP: Record<string, string> = {
  "02": "AB1562",
  "02E": "AB1562E",
  "03": "AB1562A",
  "03E": "AB1562AE",
  "03M": "AB1562AM",
  "04": "AB1562",
  "04E": "AB1562E",
  "05E": "AB1562AE",
  "06E": "AB1562AE",
  "14E": "AB1563E",
  "15E": "AB1563E",
};

/** The Airoha IC for a BullSuper `AT+CB` chip code (e.g. `15E` → `AB1563E`), as the BullSuper app maps it. */
export function hrIcForChipCode(code: string | null | undefined): string | null {
  return IC_MAP[(code ?? "").trim().toUpperCase()] ?? null;
}

function extractChipCode(ver: string): string {
  const parts = ver.split("_");
  for (const p of parts) {
    const up = p.trim().toUpperCase();
    if (IC_MAP[up]) return up;
  }
  return parts[0]?.trim().toUpperCase() || "";
}

export function decodeChipFromVersion(ver: string): string {
  const code = extractChipCode(ver);
  if (code && IC_MAP[code]) return `Airoha ${IC_MAP[code]} · BullSuper`;
  return "Airoha · BullSuper (HR)";
}

/** Parse `CC=<L>,<R>,<Case>` with bit-7 charging flags (`>= 128`). */
export function parseHrBattery(raw: string): HrBatteryState {
  const parts = raw.split(",").map((s) => parseInt(s.trim(), 10));
  const clean = (
    n: number | undefined,
  ): { pct: number | null; charging: boolean | null } => {
    if (n === undefined || Number.isNaN(n) || n === 255 || n === 127 || n < 0) {
      return { pct: null, charging: null };
    }
    const charging = n >= 128;
    const pct = charging ? n - 128 : n;
    if (pct < 0 || pct > 100) return { pct: null, charging: null };
    return { pct, charging };
  };
  const left = clean(parts[0]);
  const right = clean(parts[1]);
  const c = clean(parts[2]);
  return {
    left: left.pct,
    right: right.pct,
    case: c.pct,
    charging: {
      left: left.charging,
      right: right.charging,
      case: c.charging,
    },
  };
}

/**
 * Verified from BullSuper `DevFragment.java` (`initTab` + `getATCEKeyByTabIndex` / `getTabIndexByATCEKey`):
 *   0 = ANC (降噪), 1 = Off (关闭), 2 = Transparency (通透), 3 = Adaptive (自适应)
 */
export function ancModeFromCode(code: number): HrAncMode {
  if (code === 0) return "anc";
  if (code === 1) return "off";
  if (code === 2) return "transparency";
  if (code === 3) return "adaptive";
  return "off";
}

export function ancCodeFromMode(mode: HrAncMode): number {
  if (mode === "anc") return 0;
  if (mode === "off") return 1;
  if (mode === "transparency") return 2;
  return 3;
}

/** BullSuper `DevFragmentPresenter.java:136`: `CH=` reports 1-based (`1..7`), subtract 1 -> `0..6`. */
export function parseHrEqRead(raw: string): number | null {
  const n = parseInt(raw.trim(), 10);
  if (Number.isNaN(n)) return null;
  const zeroBased = n - 1;
  if (zeroBased <= 0) return 0;
  if (zeroBased >= HR_EQ_CUSTOM_ID) return HR_EQ_CUSTOM_ID;
  return zeroBased;
}

export function decodeAncCycleMask(mask: number): HrAncCycleModes {
  const m = Number.isFinite(mask) ? mask & 0x0f : 1;
  return {
    off: (m & HR_ANC_CYCLE_BIT.OFF) !== 0,
    anc: (m & HR_ANC_CYCLE_BIT.ANC) !== 0,
    transparency: (m & HR_ANC_CYCLE_BIT.TRANSPARENCY) !== 0,
    adaptive: (m & HR_ANC_CYCLE_BIT.ADAPTIVE) !== 0,
  };
}

export function encodeAncCycleMask(modes: HrAncCycleModes): number {
  let mask = 0;
  if (modes.off) mask |= HR_ANC_CYCLE_BIT.OFF;
  if (modes.anc) mask |= HR_ANC_CYCLE_BIT.ANC;
  if (modes.transparency) mask |= HR_ANC_CYCLE_BIT.TRANSPARENCY;
  if (modes.adaptive) mask |= HR_ANC_CYCLE_BIT.ADAPTIVE;
  if (mask === 0) {
    throw new Error("Select at least one Noise Control mode for the stem cycle.");
  }
  return mask;
}

function clampPct(value: number): number {
  if (!Number.isFinite(value)) return 0;
  return Math.max(0, Math.min(100, Math.round(value)));
}

function parseIntOr(raw: string | undefined | null, fallback: number): number {
  if (raw == null) return fallback;
  const n = parseInt(raw.trim(), 10);
  return Number.isNaN(n) ? fallback : n;
}

/** Settings the earbuds answer a query for (`AT+<key>`). The others only arrive after `AT+CB`. */
const READABLE_SETTING_KEYS = ["CE", "CD", "CF", "CG", "CH", "CI", "CJ", "CK", "CL", "CO"] as const;

/**
 * The setting a `<KEY>=<VALUE>` line states. Null for keys that are no setting, and for a
 * value that can't be read as one.
 */
export function hrSettingFromLine(key: string, raw: string): Partial<HrSettings> | null {
  const numbers = raw.split(",").map((s) => parseInt(s.trim(), 10));
  const [n] = numbers;
  const known = !Number.isNaN(n);
  const flag = raw.trim() === "1";
  switch (key) {
    case "CE":
      return n >= 0 && n <= 3 ? { ancMode: ancModeFromCode(n) } : null;
    case "CF":
      return known ? { ancStrength: clampPct(n) } : null;
    case "CG":
      return known ? { transparencyStrength: clampPct(n) } : null;
    case "CH":
      return known ? { eqPreset: parseHrEqRead(raw) } : null;
    case "CI": {
      const [left, right, mask] = numbers;
      const patch: Partial<HrSettings> = {};
      if (known) patch.keyLeft = left;
      if (right !== undefined && !Number.isNaN(right)) patch.keyRight = right;
      // At least one mode is always in the cycle; BullSuper treats an empty mask as Off only.
      if (mask !== undefined && !Number.isNaN(mask)) patch.ancCycleMask = mask & 0x0f || 1;
      return Object.keys(patch).length > 0 ? patch : null;
    }
    case "CJ": {
      const right = numbers[1];
      return known && right !== undefined && !Number.isNaN(right)
        ? { pressSensitivityLeft: clampPct(n), pressSensitivityRight: clampPct(right) }
        : null;
    }
    case "CD":
      return known ? { inEarDetection: flag } : null;
    case "CK":
      return known ? { voiceWake: flag } : null;
    case "CL":
      return known ? { gameMode: flag } : null;
    case "CO":
      return known ? { popupEnabled: flag } : null;
    case "VAD":
      return known ? { conversationAwareness: flag } : null;
    case "HEAD":
      return known ? { headGestures: flag } : null;
    // BullSuper HeadMovementsActivity: YES=1 -> nod accepts, YES=0 (NO=1) -> shake accepts.
    case "YES":
      return known ? { headGestureAccept: flag ? "nod" : "shake" } : null;
    case "NO":
      return known ? { headGestureAccept: flag ? "shake" : "nod" } : null;
    default:
      return null;
  }
}

function parseKeyValueLine(line: string): [string, string] | null {
  const eq = line.indexOf("=");
  if (eq <= 0) return null;
  let key = line.slice(0, eq).trim().toUpperCase();
  if (key.startsWith("AT+")) key = key.slice(3);
  if (!/^[A-Z0-9]+$/.test(key)) return null;
  return [key, line.slice(eq + 1).trim()];
}

const HR_SERIAL_RE = /^[\x20-\x7e]{1,20}$/;
// eslint-disable-next-line no-control-regex
const HR_CONTROL_CHAR_RE = /[\x00-\x1f\x7f]/;

export class HrClient {
  private readonly decoder = new TextDecoder();
  private readonly encoder = new TextEncoder();
  private lineBuf = "";
  private kvCache = new Map<string, string>();
  private lastRxAt = 0;
  private waiters: Array<{
    match: (line: string) => boolean;
    resolve: (line: string) => void;
    reject: (err: Error) => void;
    timer: ReturnType<typeof setTimeout>;
  }> = [];
  private logListeners = new Set<(e: HrLogEntry) => void>();
  private eventListeners = new Set<(e: HrEvent) => void>();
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
        this.lastRxAt = Date.now();
        const kv = parseKeyValueLine(line);
        if (kv) {
          this.kvCache.set(kv[0], kv[1]);
          this.emitEvent(kv[0], kv[1]);
        }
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

  /** Everything the earbuds state about their battery and settings, asked for or not. */
  onEvent(cb: (e: HrEvent) => void): () => void {
    this.eventListeners.add(cb);
    return () => this.eventListeners.delete(cb);
  }

  private emitEvent(key: string, raw: string): void {
    if (this.eventListeners.size === 0) return;
    const patch = hrSettingFromLine(key, raw);
    const event: HrEvent | null = patch
      ? { type: "settings", patch }
      : key === "CC" && raw
        ? { type: "battery", battery: parseHrBattery(raw) }
        : null;
    if (event) for (const cb of this.eventListeners) cb(event);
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
        await new Promise((r) => setTimeout(r, 80));
        return null;
      }
      let entry: {
        match: (line: string) => boolean;
        resolve: (line: string) => void;
        reject: (err: Error) => void;
        timer: ReturnType<typeof setTimeout>;
      };
      const p = new Promise<string>((resolve, reject) => {
        const timer = setTimeout(() => {
          const idx = this.waiters.indexOf(entry);
          if (idx >= 0) this.waiters.splice(idx, 1);
          reject(new Error(`HR AT command "${cmd}" timed out`));
        }, timeoutMs);
        entry = {
          match: (line) => line.includes(expectedPrefix),
          resolve,
          reject,
          timer,
        };
        this.waiters.push(entry);
      });
      // See HuilianClient.sendCommand: a stalled write must not leave this unobserved.
      void p.catch(() => {});
      try {
        await this.sendLine(cmd);
      } catch (err) {
        clearTimeout(entry!.timer);
        const idx = this.waiters.indexOf(entry!);
        if (idx >= 0) this.waiters.splice(idx, 1);
        throw err;
      }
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

  private async cachedOrQuery(
    key: string,
    cmd: string,
    timeoutMs = 500,
  ): Promise<string | null> {
    if (this.kvCache.has(key)) return this.kvCache.get(key)!;
    return this.safeQuery(cmd, `${key}=`, timeoutMs);
  }

  /** Wait briefly for the post-`AT+CB` state burst to settle without delaying tests. */
  private async settleBurst(idleMs = 35, maxWaitMs = 200): Promise<void> {
    const start = Date.now();
    while (Date.now() - start < maxWaitMs) {
      await new Promise((r) => setTimeout(r, 20));
      if (Date.now() - this.lastRxAt >= idleMs) break;
    }
  }

  /**
   * Perform BullSuper HR handshake (`AT+CB`) and read full device identity, battery & settings.
   * Captures the initial `AT+CB` state burst and queries any missing readable keys.
   */
  async handshakeAndRead(): Promise<{
    info: HrDeviceInfo;
    settings: HrSettings;
  }> {
    this.kvCache.clear();
    const cbLine = await this.sendAt("AT+CB", "CB=", 1800).catch(async () =>
      this.sendAt("AT+CB", "VER=", 1200),
    );
    if (!cbLine) {
      throw new Error(
        "Device did not answer the HR BullSuper AT+CB handshake.",
      );
    }
    await this.settleBurst();

    const cbRaw =
      this.kvCache.get("CB") ??
      (cbLine.includes("CB=")
        ? cbLine.slice(cbLine.indexOf("CB=") + 3).trim()
        : cbLine.slice(cbLine.indexOf("VER=") + 4).trim());
    const cbVal = cbRaw.split(",")[0].trim();
    const chipCode = extractChipCode(cbVal);

    const btName = (await this.cachedOrQuery("CA", "AT+CA", 1000)) ?? "";
    const ccRaw = await this.cachedOrQuery("CC", "AT+CC", 1000);
    const bat: HrBatteryState = ccRaw
      ? parseHrBattery(ccRaw)
      : {
          left: null,
          right: null,
          case: null,
          charging: { left: null, right: null, case: null },
        };
    const serial = (await this.cachedOrQuery("SN", "AT+SN", 1000)) ?? "";
    const serialLeft = (await this.cachedOrQuery("SNL", "AT+SNL", 1000)) ?? "";
    const serialRight =
      (await this.cachedOrQuery("SNR", "AT+SNR", 1000)) ?? "";

    const settings: HrSettings = {
      ...UNREAD_SETTINGS,
      iconId: parseIntOr(this.kvCache.get("CM"), 0),
      eqEnable: parseIntOr(this.kvCache.get("CN"), 0),
    };
    const take = (key: string, raw: string | null | undefined) =>
      raw != null && Object.assign(settings, hrSettingFromLine(key, raw));
    for (const key of READABLE_SETTING_KEYS) {
      take(key, await this.cachedOrQuery(key, `AT+${key}`, key === "CE" || key === "CD" ? 600 : 450));
    }
    // YES last: it decides when the two disagree.
    for (const key of ["VAD", "HEAD", "NO", "YES"]) take(key, this.kvCache.get(key));

    const vadRaw = this.kvCache.get("VAD");
    const headShowRaw = this.kvCache.get("HEADSHOW");
    const headRaw = this.kvCache.get("HEAD");

    const isTapLayout = chipCode.includes("02");
    const supportsAnc =
      !chipCode.includes("02") &&
      !chipCode.includes("04") &&
      !chipCode.includes("14");
    const supportsConversationAwareness =
      vadRaw !== undefined ||
      chipCode === "05E" ||
      chipCode === "03M" ||
      chipCode === "06E";
    const supportsHeadGestures =
      headShowRaw === "1" || headRaw !== undefined;

    const info: HrDeviceInfo = {
      chipset: "hr",
      chipCode,
      chipModel: decodeChipFromVersion(cbVal),
      firmwareVersion: cbVal || "HR",
      otaVersion: this.kvCache.get("VER") || null,
      bluetoothName: btName,
      serial,
      serialLeft,
      serialRight,
      batteryLeft: bat.left,
      batteryRight: bat.right,
      batteryCase: bat.case,
      batteryCharging: bat.charging,
      batteryUpdatedAt: ccRaw ? Date.now() : 0,
      leftConnected: bat.left !== null,
      rightConnected: bat.right !== null,
      productModel: this.kvCache.get("PRO") || null,
      manufacturer: this.kvCache.get("MANU") || null,
      hardwareVersion: this.kvCache.get("HD") || null,
      caseHardwareVersion: this.kvCache.get("CHGHD") || null,
      caseSoftwareVersion: this.kvCache.get("CHGSF") || null,
      isTapLayout,
      supportsAnc,
      supportsHeadGestures,
      supportsConversationAwareness,
    };

    return { info, settings };
  }

  /**
   * Ask for the settings again. Only what was answered is in the result. `answeredBefore`
   * skips the ones this firmware never answered: each would hold up the next command.
   */
  async readSettings({ answeredBefore = false } = {}): Promise<Partial<HrSettings>> {
    const patch: Partial<HrSettings> = {};
    for (const key of READABLE_SETTING_KEYS) {
      if (answeredBefore && !this.kvCache.has(key)) continue;
      const raw = await this.safeQuery(`AT+${key}`, `${key}=`, 600);
      if (raw !== null) Object.assign(patch, hrSettingFromLine(key, raw));
    }
    return patch;
  }

  /**
   * Send a setting and return what the earbuds then say it is: their echo, else one read of
   * it. Null when neither was answered, so the caller can say that nothing was confirmed.
   */
  private async writeSetting(
    key: string,
    value: string | number,
    readable = true,
  ): Promise<Partial<HrSettings> | null> {
    let raw = await this.safeQuery(`AT+${key}=${value}`, `${key}=`, 500);
    if (raw === null && readable) raw = await this.safeQuery(`AT+${key}`, `${key}=`, 800);
    if (raw === null && !this.transport.connected) throw new Error("Bluetooth SPP disconnected");
    return raw === null ? null : hrSettingFromLine(key, raw);
  }

  /**
   * Query battery via `AT+CC`. Throws on timeout or unparseable reply so callers
   * can surface an error toast instead of wiping valid battery rings to null.
   */
  async refreshBattery(): Promise<HrBatteryState> {
    const line = await this.sendAt("AT+CC", "CC=", 1500);
    if (!line) {
      throw new Error("Earbuds did not answer battery check (AT+CC).");
    }
    const idx = line.indexOf("CC=");
    const raw = idx >= 0 ? line.slice(idx + 3).trim() : "";
    if (!raw) {
      throw new Error("Earbuds returned an empty battery reading (AT+CC).");
    }
    return parseHrBattery(raw);
  }

  async setSerial(value: string): Promise<string> {
    const clean = value.trim();
    if (!HR_SERIAL_RE.test(clean)) {
      throw new Error(
        `Serial must be 1–${HR_SERIAL_MAX_LEN} printable ASCII characters.`,
      );
    }
    await this.sendAt(`AT+SN=${clean}`);
    const readback = await this.safeQuery("AT+SN", "SN=", 1200);
    return readback || clean;
  }

  async setSerialLeft(value: string): Promise<string> {
    const clean = value.trim();
    if (!HR_SERIAL_RE.test(clean)) {
      throw new Error(
        `Left serial must be 1–${HR_SERIAL_MAX_LEN} printable ASCII characters.`,
      );
    }
    await this.sendAt(`AT+SNL=${clean}`);
    const readback = await this.safeQuery("AT+SNL", "SNL=", 1200);
    return readback || clean;
  }

  async setSerialRight(value: string): Promise<string> {
    const clean = value.trim();
    if (!HR_SERIAL_RE.test(clean)) {
      throw new Error(
        `Right serial must be 1–${HR_SERIAL_MAX_LEN} printable ASCII characters.`,
      );
    }
    await this.sendAt(`AT+SNR=${clean}`);
    const readback = await this.safeQuery("AT+SNR", "SNR=", 1200);
    return readback || clean;
  }

  /**
   * Write Bluetooth name via `AT+CA=<name>` and read back `CA=` when supported.
   * Returns the confirmed name from the earbuds (or `clean` if the firmware does not echo).
   */
  async setBluetoothName(name: string): Promise<string> {
    const clean = name.trim();
    if (!clean || clean.length > HR_NAME_MAX_LEN) {
      throw new Error(`Bluetooth name must be 1–${HR_NAME_MAX_LEN} characters.`);
    }
    if (HR_CONTROL_CHAR_RE.test(clean)) {
      throw new Error("Bluetooth name cannot contain control characters or line breaks.");
    }
    const echoed = await this.safeQuery(`AT+CA=${clean}`, "CA=", 500);
    if (echoed) return echoed;
    const readback = await this.safeQuery("AT+CA", "CA=", 1000);
    return readback || clean;
  }

  /**
   * Set Noise Control mode via `AT+CE=<0..3>` and return the mode the earbuds then report,
   * which can be another one when they refuse. Null when they reported none.
   */
  async setAncModeChecked(mode: HrAncMode): Promise<HrAncMode | null> {
    return (await this.writeSetting("CE", ancCodeFromMode(mode)))?.ancMode ?? null;
  }

  /** Set ANC cancellation strength (0–100%) via `AT+CF=<n>`. */
  setAncStrength(percent: number) {
    return this.writeSetting("CF", clampPct(percent));
  }

  /** Set Transparency pass-through level (0–100%) via `AT+CG=<n>`. */
  setTransparencyStrength(percent: number) {
    return this.writeSetting("CG", clampPct(percent));
  }

  /** Select built-in BullSuper EQ preset `0..5` via `AT+CH=<0..5>`. */
  async setEqPreset(preset: number) {
    const idx = Math.trunc(preset);
    if (!Number.isInteger(idx) || idx < 0 || idx > 5) {
      throw new Error("HR EQ preset must be an integer from 0 to 5.");
    }
    return this.writeSetting("CH", idx);
  }

  /** Configure left/right stem actions and 4-bit ANC cycle mask via `AT+CI=<L>,<R>,<mask>`. */
  async setKeyMapping(left: number, right: number, ancCycleMask: number) {
    const mask = ancCycleMask & 0x0f;
    if (mask === 0) {
      throw new Error("Select at least one Noise Control mode for the stem cycle.");
    }
    return this.writeSetting("CI", `${Math.trunc(left)},${Math.trunc(right)},${mask}`);
  }

  /** Configure left/right stem press sensitivity (0–100, higher = more sensitive) via `AT+CJ=<L>,<R>`. */
  setPressSensitivity(left: number, right: number) {
    return this.writeSetting("CJ", `${clampPct(left)},${clampPct(right)}`);
  }

  setInEarDetection(enabled: boolean) {
    return this.writeSetting("CD", enabled ? 1 : 0);
  }

  /** Toggle Voice Wake ("Hey Siri") via `AT+CK=<0|1>`. */
  setVoiceWake(enabled: boolean) {
    return this.writeSetting("CK", enabled ? 1 : 0);
  }

  /** Toggle low-latency Game Mode via `AT+CL=<0|1>`. */
  setGameMode(enabled: boolean) {
    return this.writeSetting("CL", enabled ? 1 : 0);
  }

  /**
   * Toggle iOS Connect Popup via `AT+CO=<0|1>`. BullSuper warns that the earbuds may restart
   * after it. A link that drops here is therefore "not confirmed" and not a failed change.
   */
  async setPopup(enabled: boolean) {
    const linked = this.transport.connected;
    try {
      return await this.writeSetting("CO", enabled ? 1 : 0);
    } catch (e) {
      if (linked && !this.transport.connected) return null;
      throw e;
    }
  }

  // The firmware has no query for the next three; only an echo can confirm them.
  setConversationAwareness(enabled: boolean) {
    return this.writeSetting("VAD", enabled ? 1 : 0, false);
  }

  setHeadGestures(enabled: boolean) {
    return this.writeSetting("HEAD", enabled ? 1 : 0, false);
  }

  /**
   * Configure which head motion accepts vs declines calls (`HeadMovementsActivity.java`):
   *   - `"nod"`   -> `AT+YES=1` (Nod accepts) + `AT+NO=0` (Shake declines)
   *   - `"shake"` -> `AT+YES=0` (Shake accepts) + `AT+NO=1` (Nod declines)
   */
  async setHeadGestureAccept(action: HrHeadGestureAction) {
    const yes = await this.writeSetting("YES", action === "nod" ? 1 : 0, false);
    const no = await this.writeSetting("NO", action === "nod" ? 0 : 1, false);
    return yes ?? no;
  }

  /** Write OTA-preserved icon ID (`CM=`) via `AT+ICON=<n>`. */
  async setIconId(iconId: number): Promise<void> {
    await this.sendAt(`AT+ICON=${Math.max(0, Math.trunc(iconId))}`);
  }

  /** Write OTA-preserved EQ enable flag (`CN=`) via `AT+EQE=<n>`. */
  async setEqEnable(eqEnable: number): Promise<void> {
    await this.sendAt(`AT+EQE=${Math.max(0, Math.trunc(eqEnable))}`);
  }

  async close(): Promise<void> {
    this.unsubData?.();
    this.unsubDisc?.();
    await this.transport.close();
  }
}

/** In-memory BullSuper HR simulator used by automated unit tests and `?demo=hr`. */
export class HrDemoTransport implements ByteTransport {
  readonly kind = "demo" as const;
  readonly name = "AirPods Pro 2 V5.3 HR (Test)";
  private _connected = true;
  private dataListeners = new Set<(chunk: Uint8Array) => void>();
  private discListeners = new Set<() => void>();
  private decoder = new TextDecoder();
  private encoder = new TextEncoder();
  private buf = "";

  /** Optional test hook: drop replies matching a command prefix (e.g. "AT+CC"). */
  dropReplyFor: string | null = null;
  /** Optional test hook: when true, `AT+CE=` replies `OK` instead of echoing `CE=`. */
  replyOkOnCeWrite = false;
  /** Recorded TX commands for assertions in tests. */
  readonly sentCommands: string[] = [];

  state = {
    cb: "03E_HR_V53_20250901,1",
    ver: "03E_HR_V53_1_1_100503_20250901_L",
    pro: "AirPods Pro 2 HR",
    manu: "HR",
    hd: "V5.3",
    chghd: "C1.2",
    chgsf: "S2.1",
    ca: "AirPods Pro HR",
    cc: "90,86,78",
    sn: "TH54W71MW1",
    snl: "H6NDJ2HGJQH4",
    snr: "H6NDJ2HGJQH5",
    /** BullSuper AT+CE: 0=ANC, 1=Off, 2=Transparency, 3=Adaptive. */
    ce: "0",
    cd: "1",
    cf: "80",
    cg: "65",
    /** Zero-based preset index (0..5); AT+CH reads back 1-based (`ch + 1`). */
    ch: 0,
    /** Left,Right,AncCycleMask (5=Noise Control, 7=Off|ANC|Transparency). */
    ci: "5,5,7",
    /** Left,Right press sensitivity (0..100). */
    cj: "50,50",
    ck: "0",
    cl: "0",
    cm: "0",
    cn: "0",
    co: "1",
    vad: "0",
    headShow: "1",
    head: "0",
    yes: "1",
    no: "0",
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

  private reply(line: string, delayMs = 6): void {
    const bytes = this.encoder.encode(`${line}\r\n`);
    setTimeout(() => {
      if (!this._connected) return;
      for (const cb of this.dataListeners) cb(bytes);
    }, delayMs);
  }

  /** Test hook: the earbuds say something on their own. */
  push(line: string): void {
    this.reply(line);
  }

  private replyBurst(lines: string[]): void {
    const payload = this.encoder.encode(`${lines.join("\r\n")}\r\n`);
    setTimeout(() => {
      if (!this._connected) return;
      for (const cb of this.dataListeners) cb(payload);
    }, 6);
  }

  async write(data: Uint8Array): Promise<void> {
    if (!this._connected) throw new Error("Disconnected");
    this.buf += this.decoder.decode(data, { stream: true });
    const lines = this.buf.split(/\r\n|\r|\n/);
    this.buf = lines.pop() ?? "";
    for (const raw of lines) {
      const cmd = raw.trim();
      if (!cmd) continue;
      this.sentCommands.push(cmd);
      if (this.dropReplyFor && cmd.startsWith(this.dropReplyFor)) {
        continue;
      }
      if (cmd === "AT+CB") {
        // Real HR firmware bursts non-queryable metadata right after CB=.
        this.replyBurst([
          `CB=${this.state.cb}`,
          `VER=${this.state.ver}`,
          `PRO=${this.state.pro}`,
          `MANU=${this.state.manu}`,
          `HD=${this.state.hd}`,
          `CHGHD=${this.state.chghd}`,
          `CHGSF=${this.state.chgsf}`,
          `CM=${this.state.cm}`,
          `CN=${this.state.cn}`,
          `VAD=${this.state.vad}`,
          `HEADSHOW=${this.state.headShow}`,
          `HEAD=${this.state.head}`,
          `YES=${this.state.yes}`,
          `NO=${this.state.no}`,
        ]);
      } else if (cmd === "AT+CA") this.reply(`CA=${this.state.ca}`);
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
        this.reply(this.replyOkOnCeWrite ? "OK" : `CE=${this.state.ce}`);
      } else if (cmd === "AT+CD") this.reply(`CD=${this.state.cd}`);
      else if (cmd.startsWith("AT+CD=")) {
        this.state.cd = cmd.slice(6);
        this.reply(`CD=${this.state.cd}`);
      } else if (cmd === "AT+CF") this.reply(`CF=${this.state.cf}`);
      else if (cmd.startsWith("AT+CF=")) {
        this.state.cf = cmd.slice(6);
        this.reply(`CF=${this.state.cf}`);
      } else if (cmd === "AT+CG") this.reply(`CG=${this.state.cg}`);
      else if (cmd.startsWith("AT+CG=")) {
        this.state.cg = cmd.slice(6);
        this.reply(`CG=${this.state.cg}`);
      } else if (cmd === "AT+CH") {
        this.reply(`CH=${this.state.ch + 1}`);
      } else if (cmd.startsWith("AT+CH=")) {
        this.state.ch = parseInt(cmd.slice(6), 10) || 0;
        this.reply(`CH=${this.state.ch + 1}`);
      } else if (cmd === "AT+CI") this.reply(`CI=${this.state.ci}`);
      else if (cmd.startsWith("AT+CI=")) {
        this.state.ci = cmd.slice(6);
        this.reply(`CI=${this.state.ci}`);
      } else if (cmd === "AT+CJ") this.reply(`CJ=${this.state.cj}`);
      else if (cmd.startsWith("AT+CJ=")) {
        this.state.cj = cmd.slice(6);
        this.reply(`CJ=${this.state.cj}`);
      } else if (cmd === "AT+CK") this.reply(`CK=${this.state.ck}`);
      else if (cmd.startsWith("AT+CK=")) {
        this.state.ck = cmd.slice(6);
        this.reply(`CK=${this.state.ck}`);
      } else if (cmd === "AT+CL") this.reply(`CL=${this.state.cl}`);
      else if (cmd.startsWith("AT+CL=")) {
        this.state.cl = cmd.slice(6);
        this.reply(`CL=${this.state.cl}`);
      } else if (cmd === "AT+CO") this.reply(`CO=${this.state.co}`);
      else if (cmd.startsWith("AT+CO=")) {
        this.state.co = cmd.slice(6);
        this.reply(`CO=${this.state.co}`);
      } else if (cmd.startsWith("AT+VAD=")) {
        this.state.vad = cmd.slice(7);
        this.reply(`VAD=${this.state.vad}`);
      } else if (cmd.startsWith("AT+HEAD=")) {
        this.state.head = cmd.slice(8);
        this.reply(`HEAD=${this.state.head}`);
      } else if (cmd.startsWith("AT+YES=")) {
        this.state.yes = cmd.slice(7);
        this.reply(`YES=${this.state.yes}`);
      } else if (cmd.startsWith("AT+NO=")) {
        this.state.no = cmd.slice(6);
        this.reply(`NO=${this.state.no}`);
      } else if (cmd.startsWith("AT+ICON=")) {
        this.state.cm = cmd.slice(8);
        this.reply(`CM=${this.state.cm}`);
      } else if (cmd.startsWith("AT+EQE=")) {
        this.state.cn = cmd.slice(7);
        this.reply(`CN=${this.state.cn}`);
      }
    }
  }

  async close(): Promise<void> {
    if (!this._connected) return;
    this._connected = false;
    for (const cb of this.discListeners) cb();
  }
}

/**
 * HR board line: the first three `VER=` / `deviceType` segments, e.g. `A5G_BY_G23` from
 * `A5G_BY_G23_M03_EQ2_012_20250715_L` or `A6E_BY_G02` from `A6E_BY_G02_A6F_ST`. Boards of
 * one line share a chip; different lines can use different silicon (A5G is AB1562AE, A6E is
 * AB1563E). `null` when there is no profile, or the string starts with a chip code
 * (`03E_HR_V53_…`) instead.
 */
export function hrProfileFamily(profile: string | null | undefined): string | null {
  const parts = (profile ?? "")
    .trim()
    .toUpperCase()
    .split("_")
    .filter((p) => p.length > 0);
  if (parts.length < 3 || hrIcForChipCode(parts[0])) return null;
  return parts.slice(0, 3).join("_");
}
