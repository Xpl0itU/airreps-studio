/**
 * Bluetooth Classic RFCOMM transport via Chrome/Edge Web Serial API,
 * plus a full RACE-speaking Demo simulator for testing without hardware.
 */

import {
  AWS_PEER_TYPE,
  type ByteTransport,
  RACE_CMD,
  RACE_TYPE_INDICATION,
  RACE_TYPE_RESPONSE,
  RaceStreamParser,
  buildRaceFrame,
  fromHex,
} from "./race";
import { crc8Airoha } from "./fota";
import {
  DEFAULT_ANC_STATUS_RAW,
  ENV_DETECT_TYPE_WIND,
  NVKEY_A2DP_LATENCY,
  NVKEY_ANC_STATUS,
  NVKEY_CHIME_VOLUME,
  STOCK_A2DP_LATENCY_RAW,
  STOCK_CHIME_VOLUME_RAW,
} from "./dspControls";
import { COMMUNITY_FIRMWARES } from "./models";
import { demoSoundRecords } from "./demoSounds";
import { getPeqNvkeyMap, groupToPresetIndex, parsePeqGroups, presetIndexToGroup } from "./peq";
import {
  BRAVE_WEB_BLUETOOTH_FLAG,
  ConnectError,
  bareNumericRejectionCode,
  desktopFirefoxVersion,
  detectHostOs,
  firefoxCanListEarbuds,
  type HostOs,
  type SerialEntry,
} from "./connectGuidance";
import { StudioError, type Said } from "./say";

/** Verified Airoha RACE SPP 128-bit UUID (custom UUID — allowed by Chrome 117+ Web Serial). */
export const AIROHA_RACE_SPP_UUID = "00000000-0000-0000-0099-aabbccddeeff";

/** Verified Airoha BLE GATT RACE UUIDs (FlyCC UuidTable.java + live AB1571AM/AB1562AE). */
export const AIROHA_GATT_SERVICE_UUID = "5052494d-2dab-0341-6972-6f6861424c45";
export const AIROHA_GATT_TX_UUID = "43484152-2dab-3241-6972-6f6861424c45";
export const AIROHA_GATT_RX_UUID = "43484152-2dab-3141-6972-6f6861424c45";

/** Optional Huilian StarFun BLE GATT UUIDs (`BTConfig.java`). */
export const HUILIAN_GATT_SERVICE_UUID = "0000fff0-0000-1000-8000-00805f9b34fb";
export const HUILIAN_GATT_TX_UUID = "0000fff1-0000-1000-8000-00805f9b34fb";
export const HUILIAN_GATT_RX_UUID = "0000fff2-0000-1000-8000-00805f9b34fb";

export type BleGattProtocol = "airoha" | "huilian";

const STANDARD_SPP_UUID = "00001101-0000-1000-8000-00805f9b34fb";

/**
 * Raw facts for a failed Web Serial `port.open()`. The localized next steps come from
 * `connectGuidance()`; only macOS gets the IOBluetooth cause, and it points at the Bridge.
 */
export function formatWebSerialOpenError(
  base: string,
  serviceUuid: string,
  os: HostOs = detectHostOs(),
): string {
  const facts = `${base} (service: ${serviceUuid})`;
  if (os !== "macos") return facts;
  const isSpp = serviceUuid.toLowerCase() === STANDARD_SPP_UUID;
  const cause = isSpp
    ? "IOBluetooth misreads Huilian’s SL_SPP RFCOMM channel (channel 3 as channel 1 / Handsfree), which macOS locks."
    : "some older AB1562AE models (like Pro 2 V5.2 TB) share RFCOMM channel 1 with Headset_HS, which macOS locks.";
  return `${facts}\nOn macOS, ${cause} Connect via macOS Bridge avoids this. If Bluetooth was restarted or a tab dropped, fully quit (⌘Q) and reopen your browser first.`;
}

export interface WebSerialSupport {
  supported: boolean;
  /** Why not, for the owner. */
  reason?: Said["text"];
}

const NOT_SECURE: WebSerialSupport = { supported: false, reason: { key: "connect2.errNotSecure" } };
const NO_SERIAL: WebSerialSupport = { supported: false, reason: { key: "connect2.errNoSerial" } };
const NO_BLUETOOTH: WebSerialSupport = {
  supported: false,
  reason: { key: "connect2.errNoBluetooth", params: { flag: BRAVE_WEB_BLUETOOTH_FLAG } },
};

export function checkWebSerialSupport(): WebSerialSupport {
  if (typeof navigator === "undefined") return NO_SERIAL;
  if (typeof window !== "undefined" && !window.isSecureContext) return NOT_SECURE;
  const serial = "serial" in navigator;
  const firefox = desktopFirefoxVersion();
  if (firefox !== null && !(serial && firefoxCanListEarbuds(firefox, detectHostOs()))) {
    return { supported: false, reason: { key: "connect2.firefoxTooOld" } };
  }
  return serial ? { supported: true } : NO_SERIAL;
}

export function checkWebBluetoothSupport(): WebSerialSupport {
  if (typeof navigator === "undefined") return NO_BLUETOOTH;
  if (typeof window !== "undefined" && !window.isSecureContext) return NOT_SECURE;
  return "bluetooth" in navigator ? { supported: true } : NO_BLUETOOTH;
}

function unsupported(support: WebSerialSupport): ConnectError {
  const why = support.reason ?? { key: "guide.unsupportedSummary" };
  return new ConnectError("unsupported", why.key, why.params);
}

interface SerialPortLike {
  open(options: { baudRate: number }): Promise<void>;
  close(): Promise<void>;
  readable: ReadableStream<Uint8Array> | null;
  writable: WritableStream<Uint8Array> | null;
  getInfo?: () => { bluetoothServiceClassId?: string };
  /** Chromium 130 and later: whether the earbuds are connected to this computer right now. */
  readonly connected?: boolean;
  addEventListener?: (event: string, cb: () => void) => void;
  removeEventListener?: (event: string, cb: () => void) => void;
}

interface NavigatorSerialLike {
  getPorts?: () => Promise<SerialPortLike[]>;
  requestPort(options?: {
    allowedBluetoothServiceClassIds?: string[];
    filters?: Array<{ bluetoothServiceClassId?: string }>;
  }): Promise<SerialPortLike>;
}

interface GattCharacteristicLike {
  value?: DataView | null;
  properties?: {
    write?: boolean;
    writeWithoutResponse?: boolean;
    notify?: boolean;
  };
  startNotifications(): Promise<GattCharacteristicLike>;
  writeValueWithResponse?(value: BufferSource): Promise<void>;
  writeValueWithoutResponse?(value: BufferSource): Promise<void>;
  writeValue?(value: BufferSource): Promise<void>;
  addEventListener(event: string, cb: (ev: Event) => void): void;
  removeEventListener(event: string, cb: (ev: Event) => void): void;
}

interface GattServiceLike {
  getCharacteristic(uuid: string): Promise<GattCharacteristicLike>;
}

interface GattServerLike {
  connected: boolean;
  connect(): Promise<GattServerLike>;
  disconnect(): void;
  getPrimaryService(uuid: string): Promise<GattServiceLike>;
}

interface BluetoothDeviceLike {
  name?: string;
  gatt?: GattServerLike;
  addEventListener(event: string, cb: () => void): void;
  removeEventListener(event: string, cb: () => void): void;
}

interface NavigatorBluetoothLike {
  requestDevice(options: {
    acceptAllDevices?: boolean;
    filters?: Array<{ services?: string[]; namePrefix?: string }>;
    optionalServices?: string[];
  }): Promise<BluetoothDeviceLike>;
}

/** Keep a module-global handle so page unload or HMR never orphans an exclusive Bluetooth link. */
let activeGlobalTransport: ByteTransport | null = null;
/** Secondary channels (e.g. HR Airoha RACE OTA opened alongside HR AT SPP) that must NOT kill the primary session. */
const activeSecondaryTransports = new Set<ByteTransport>();

function closeAllTransports(): void {
  void activeGlobalTransport?.close();
  activeGlobalTransport = null;
  for (const t of activeSecondaryTransports) {
    void t.close();
  }
  activeSecondaryTransports.clear();
}

if (typeof window !== "undefined") {
  window.addEventListener("pagehide", closeAllTransports);
}

// Dev server only: release the RFCOMM port before Vite reloads the page or swaps this
// module, otherwise Chromium keeps it locked until the browser is restarted.
if (import.meta.hot) {
  import.meta.hot.on("vite:beforeFullReload", closeAllTransports);
  import.meta.hot.dispose(closeAllTransports);
}

/** Serial ports being closed right now, so a quick reconnect waits for the close to finish. */
const closingPorts = new WeakMap<SerialPortLike, Promise<boolean>>();

/**
 * Close a serial port. Resolves to whether there was an open port to close; never throws.
 *
 * Chromium keeps a port open after the Bluetooth link drops: `readable` and `writable`
 * both turn null, yet `open()` answers "The port is already open." until `close()` ran.
 */
function closeSerialPort(port: SerialPortLike): Promise<boolean> {
  const running = closingPorts.get(port);
  if (running) return running;
  // Started from a promise callback, so the entry below is always set before it is removed.
  const task = Promise.resolve()
    .then(() => port.close())
    .then(
      () => true,
      () => false, // Never opened, or already closed.
    )
    .finally(() => closingPorts.delete(port));
  closingPorts.set(port, task);
  return task;
}

function browserSerial(): NavigatorSerialLike {
  return (navigator as unknown as { serial: NavigatorSerialLike }).serial;
}

function serviceOf(port: SerialPortLike): string | null {
  return port.getInfo?.().bluetoothServiceClassId?.toLowerCase() ?? null;
}

/** A port the browser already lets Studio use, so opening it needs no device list. */
export interface SerialWay {
  open(): Promise<{ transport: WebSerialTransport; hint: SerialEntry }>;
  /**
   * False when the earbuds are not connected to this computer. Opening the port then would call
   * them back from wherever they went, so only the owner may do that. `null`: the browser can't tell.
   */
  here(): boolean | null;
  /** Calls back when the earbuds connect to this computer again. */
  onHere(cb: () => void): () => void;
}

function serialWay(port: SerialPortLike): SerialWay {
  return {
    open: async () => {
      const hint: SerialEntry = serviceOf(port) === STANDARD_SPP_UUID ? "spp" : "airoha";
      const transport = await WebSerialTransport.reopen(
        port,
        hint === "spp" ? "Bluetooth SPP (0x1101)" : "Airoha Bluetooth RFCOMM",
      );
      return { transport, hint };
    },
    here: () => port.connected ?? null,
    onHere: (cb) => {
      port.addEventListener?.("connect", cb);
      return () => port.removeEventListener?.("connect", cb);
    },
  };
}

/**
 * The way back to earbuds from an earlier visit: the one allowed port with their service id, or of
 * several the one that is connected. `null` when that is not clear, because opening the wrong
 * earbuds would be worse than showing the list.
 */
export async function findSerialWay(serviceId: string): Promise<SerialWay | null> {
  if (!checkWebSerialSupport().supported) return null;
  try {
    const ports = ((await browserSerial().getPorts?.()) ?? []).filter((p) => serviceOf(p) === serviceId);
    const here = ports.length > 1 ? ports.filter((p) => p.connected === true) : ports;
    return here.length === 1 ? serialWay(here[0]) : null;
  } catch {
    return null;
  }
}

/**
 * Opens a Bluetooth Classic RFCOMM channel directly from Chrome/Edge desktop
 * using the Web Serial Bluetooth RFCOMM API (Chrome 117+).
 */
export class WebSerialTransport implements ByteTransport {
  readonly kind = "webserial" as const;
  readonly name: string;
  private port: SerialPortLike;
  private reader: ReadableStreamDefaultReader<Uint8Array> | null = null;
  private writeChain: Promise<void> = Promise.resolve();
  private dataListeners = new Set<(chunk: Uint8Array) => void>();
  private discListeners = new Set<() => void>();
  private _connected = false;
  private closing = false;
  /** This transport let go of its port. A later session may have reopened the same port object. */
  private portReleased = false;

  private constructor(port: SerialPortLike, name: string) {
    this.port = port;
    this.name = name;
  }

  get connected(): boolean {
    return this._connected;
  }

  /** The Bluetooth service behind this port: the same earbuds keep it, so a later visit finds them. */
  get serviceId(): string | null {
    return serviceOf(this.port);
  }

  /** Back to the same earbuds without the device list. */
  get way(): SerialWay {
    return serialWay(this.port);
  }

  private static async openPort(
    port: SerialPortLike,
    secondary = false,
  ): Promise<void> {
    if (!secondary && activeGlobalTransport) {
      try {
        await activeGlobalTransport.close();
      } catch {
        // ignore
      }
      activeGlobalTransport = null;
    }
    if (port.readable || port.writable || closingPorts.has(port)) {
      if (await closeSerialPort(port)) await new Promise((r) => setTimeout(r, 250));
    }
    let lastErr: unknown;
    for (let attempt = 0; attempt < 2; attempt++) {
      try {
        await port.open({ baudRate: 115200 });
        return;
      } catch (e) {
        lastErr = e;
        if (attempt === 0) {
          // A dropped port looks closed (no streams) but the browser can still hold it open.
          if (e instanceof Error && e.name === "InvalidStateError") await closeSerialPort(port);
          await new Promise((r) => setTimeout(r, 350));
        }
      }
    }
    const error = lastErr instanceof Error ? lastErr.message : String(lastErr);
    const service = serviceOf(port) ?? "none";
    // Allowed earlier, and now on another phone or in the case: nothing is wrong with the port.
    const away = port.connected === false;
    throw new ConnectError(
      away ? "earbuds-away" : "port-open",
      "connect2.errPortOpen",
      { error, service },
      away ? `${error} (service: ${service}, not connected to this computer)` : formatWebSerialOpenError(error, service),
    );
  }

  /** Open a port the browser already allows, take it over and start reading. */
  static async reopen(port: SerialPortLike, name: string, secondary = false): Promise<WebSerialTransport> {
    await WebSerialTransport.openPort(port, secondary);
    const transport = new WebSerialTransport(port, name);
    if (secondary) activeSecondaryTransports.add(transport);
    else activeGlobalTransport = transport;
    transport.startReading();
    await new Promise((r) => setTimeout(r, 150));
    return transport;
  }

  /** The list with TigerBuilder control channels only. `onPicked` can hold up the opening. */
  static async connect(
    opts: { secondary?: boolean; onPicked?: () => unknown } = {},
  ): Promise<WebSerialTransport> {
    const support = checkWebSerialSupport();
    if (!support.supported) throw unsupported(support);
    // Call requestPort synchronously as the first await to preserve Chrome's user gesture.
    const port = await browserSerial().requestPort({
      allowedBluetoothServiceClassIds: [AIROHA_RACE_SPP_UUID],
      filters: [{ bluetoothServiceClassId: AIROHA_RACE_SPP_UUID }],
    });
    await opts.onPicked?.();
    return WebSerialTransport.reopen(port, "Bluetooth RFCOMM (RACE)", opts.secondary);
  }

  /**
   * Universal single-button connect: offers Airoha RACE (TigerBuilder) and Standard SPP
   * (Huilian / HR) in one device picker and hints the chipset from the selected port's UUID.
   */
  static async connectAuto(
    opts: { onPicked?: () => unknown } = {},
  ): Promise<{ transport: WebSerialTransport; hint: SerialEntry }> {
    const support = checkWebSerialSupport();
    if (!support.supported) throw unsupported(support);
    const serial = browserSerial();
    let port: SerialPortLike;
    try {
      port = await serial.requestPort({
        allowedBluetoothServiceClassIds: [AIROHA_RACE_SPP_UUID],
        filters: [
          { bluetoothServiceClassId: AIROHA_RACE_SPP_UUID },
          { bluetoothServiceClassId: STANDARD_SPP_UUID },
        ],
      });
    } catch (err) {
      if (
        err instanceof DOMException &&
        (err.name === "NotFoundError" || err.name === "AbortError")
      ) {
        throw err;
      }
      port = await serial.requestPort({
        allowedBluetoothServiceClassIds: [AIROHA_RACE_SPP_UUID],
        filters: [{ bluetoothServiceClassId: AIROHA_RACE_SPP_UUID }],
      });
    }
    await opts.onPicked?.();
    return serialWay(port).open();
  }

  private startReading(): void {
    this._connected = true;
    const onPortDisconnect = () => {
      if (!this.closing) this.handleDisconnect();
    };
    this.port.addEventListener?.("disconnect", onPortDisconnect);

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
        // Expected on close or link drop.
      } finally {
        this.port.removeEventListener?.("disconnect", onPortDisconnect);
        // After a link drop nobody calls close(), and the browser would keep the Bluetooth
        // channel busy for this page, other tabs and the macOS Bridge.
        if (!this.closing) void this.releasePort();
        this.handleDisconnect();
      }
    })();
  }

  private async releasePort(): Promise<void> {
    if (this.portReleased) return;
    await closeSerialPort(this.port);
    this.portReleased = true;
  }

  private handleDisconnect(): void {
    if (!this._connected) return;
    this._connected = false;
    if (activeGlobalTransport === this) activeGlobalTransport = null;
    activeSecondaryTransports.delete(this);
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
      return Promise.reject(new StudioError("connect2.errLinkLost"));
    }
    const task = this.writeChain.then(async () => {
      if (!this.port.writable) throw new StudioError("connect2.errLinkLost");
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
    await this.releasePort();
    this.handleDisconnect();
  }
}

/** Default stage timeouts for Web Bluetooth GATT connect and service discovery. */
export const BLE_GATT_CONNECT_TIMEOUT_MS = 15_000;
/**
 * iOS keeps a connection request open until the earbuds answer. Ending it after 15 s is what 47 of
 * 49 instant refusals in the reports came after, so Studio waits longer there and offers Cancel.
 */
export const IOS_GATT_CONNECT_TIMEOUT_MS = 60_000;
export const BLE_GATT_DISCOVERY_TIMEOUT_MS = 10_000;

export interface WebBluetoothConnectOptions {
  /** Cancel pending setup when its owner goes away. */
  signal?: AbortSignal;
  connectTimeoutMs?: number;
  discoveryTimeoutMs?: number;
  /** When true (e.g. HR RACE OTA opened alongside HR AT SPP), do not close the primary session transport. */
  secondary?: boolean;
  /**
   * `filtered` asks the browser to list only devices that advertise one of Studio's
   * control services or an AirPods-style name (see `BLE_SCAN_FILTERS`). `all` (the
   * default) lists every nearby device.
   */
  scan?: BleScanMode;
  /** A device picked earlier on this page: connects without opening the list again. */
  device?: BleDevice;
  /** Called with the device to connect to, before anything is opened. A promise holds that up. */
  onPicked?: (device: BleDevice) => unknown;
}

/** A picked device. The browser forgets it when the page closes. */
export type BleDevice = BluetoothDeviceLike;

/** Which devices the Bluetooth device list shows. */
export type BleScanMode = "filtered" | "all";

/**
 * The filtered device list: earbuds that advertise the Airoha RACE or the Huilian
 * (StarFun) GATT service, or whose name starts with "AirPods". Untested on real hardware:
 * nothing guarantees these earbuds put either service UUID in their advertisement, and
 * the 128-bit Airoha UUID alone takes 18 of the 31 advertising bytes. That is why the
 * UI always keeps "Show all devices" one tap away. Genuine AirPods can match the name
 * prefix; picking one ends in the "no control service" guidance, not a hang.
 * Not used on iPhone and iPad: in Bluefy this list never led to a picked device.
 */
export const BLE_SCAN_FILTERS: ReadonlyArray<{
  services?: string[];
  namePrefix?: string;
}> = [
  { services: [AIROHA_GATT_SERVICE_UUID] },
  { services: [HUILIAN_GATT_SERVICE_UUID] },
  { namePrefix: "AirPods" },
];

/** Studio's own limit ran out, as opposed to the browser reporting a failure. */
export class BleTimeoutError extends ConnectError {}

/**
 * How to make earbuds reachable over BLE on this host. macOS is pointed at the Bridge:
 * some AB1562AE units stall inside Chrome's `gatt.connect()` there.
 */
function bleRetryHint(os: HostOs): string {
  return os === "macos"
    ? "On macOS, some AB1562AE units (like Pro 2 V5.2 TB) stall inside Web Bluetooth gatt.connect(); Connect via macOS Bridge avoids this. To retry BLE, first disconnect the earbuds in macOS Bluetooth settings or open the case in pairing mode."
    : os === "ios"
      ? "Put both earbuds in the case with the lid open, then retry. Still nothing? Take them out and retry right away."
      : os === "android" && checkWebSerialSupport().supported
        ? "On Android, connect the earbuds in the phone’s Bluetooth settings and use Connect earbuds instead of BLE."
        : "Put the earbuds in pairing mode (both buds in the case, lid open) or disconnect them in this device’s Bluetooth settings, then retry.";
}

/**
 * What kind of row was picked, without the name itself: it tells a wrong pick from earbuds
 * that would not connect, and goes into problem reports.
 */
function pickedDeviceNote(name: string | null | undefined): string {
  if (!name?.trim()) return "The picked device has no name.";
  return /^airpods/i.test(name.trim())
    ? "The picked device is named like AirPods."
    : "The picked device is not named like AirPods.";
}

function cancelledSetup(): ConnectError {
  return new ConnectError("ble-connect", "connect2.errCancelled", {}, "BLE setup cancelled.");
}

function droppedInSetup(): ConnectError {
  return new ConnectError("ble-connect", "connect2.errBleDropped", {}, "BLE disconnected during setup.");
}

function withStageTimeout<T>(
  promise: Promise<T>,
  timeoutMs: number,
  onCancel: () => void,
  timeoutLog: string,
  signal?: AbortSignal,
  onLateResolve?: (value: T) => void,
): Promise<T> {
  return new Promise<T>((resolve, reject) => {
    let cancelled = false;
    const cleanup = () => {
      clearTimeout(timer);
      signal?.removeEventListener("abort", onAbort);
    };
    const cancel = (error: ConnectError) => {
      cancelled = true;
      cleanup();
      try {
        onCancel();
      } catch {
        // Preserve the original cancellation reason.
      }
      reject(error);
    };
    const onAbort = () => cancel(cancelledSetup());
    const timer = setTimeout(() => {
      const seconds = Math.max(1, Math.round(timeoutMs / 1000));
      // A stalled stage says nothing about which services the device has.
      cancel(new BleTimeoutError("ble-connect", "connect2.errBleTimeout", { seconds }, timeoutLog));
    }, timeoutMs);
    if (signal?.aborted) onAbort();
    else signal?.addEventListener("abort", onAbort);

    promise.then(
      (value) => {
        cleanup();
        if (cancelled) {
          try {
            onLateResolve?.(value);
          } catch {
            // ignore late cleanup errors
          }
          return;
        }
        resolve(value);
      },
      (err) => {
        cleanup();
        reject(err);
      },
    );
  });
}

// A retry can reuse the same browser GATT server while an earlier connect is
// still settling. Only disconnect a late result if no attempt is using it.
const busyGattServers = new WeakMap<GattServerLike, { lateConnect: boolean }>();

/**
 * Opens an Airoha BLE GATT RACE channel via Web Bluetooth (Beta fallback for macOS
 * AB1562AE units whose RFCOMM channel 1 collides with macOS Headset_HS).
 *
 * Uses FlyCC's exact Airoha GATT UUIDs with raw RACE framing (no wrapper header),
 * serialized chunked writes (240 B default matching GattLinkParam.DEFAULT_MTU, with
 * automatic 20 B fallback), and notification streaming into RaceStreamParser.
 */
export class WebBluetoothRaceTransport implements ByteTransport {
  readonly kind = "webbluetooth" as const;
  readonly name: string;
  readonly protocol: BleGattProtocol;
  private device: BluetoothDeviceLike;
  private tx: GattCharacteristicLike;
  private rx: GattCharacteristicLike;
  private writeChain: Promise<void> = Promise.resolve();
  private dataListeners = new Set<(chunk: Uint8Array) => void>();
  private discListeners = new Set<() => void>();
  private _connected = true;
  private closing = false;
  private maxChunkBytes: number;
  private useWriteWithResponse: boolean;
  private onNotify: (ev: Event) => void;
  private onGattDisconnect: () => void;

  private constructor(
    device: BluetoothDeviceLike,
    tx: GattCharacteristicLike,
    rx: GattCharacteristicLike,
    name: string,
    protocol: BleGattProtocol = "airoha",
  ) {
    this.device = device;
    this.tx = tx;
    this.rx = rx;
    this.name = name;
    this.protocol = protocol;
    this.useWriteWithResponse =
      tx.properties?.write !== false &&
      typeof tx.writeValueWithResponse === "function";
    this.maxChunkBytes = this.useWriteWithResponse ? 240 : 20;

    this.onNotify = (ev: Event) => {
      const target = ev.target as GattCharacteristicLike | null;
      const dv = target?.value;
      if (!dv || dv.byteLength === 0) return;
      const bytes = new Uint8Array(
        dv.buffer,
        dv.byteOffset,
        dv.byteLength,
      ).slice();
      for (const cb of this.dataListeners) cb(bytes);
    };
    this.onGattDisconnect = () => {
      if (!this.closing) this.handleDisconnect();
    };
    this.rx.addEventListener("characteristicvaluechanged", this.onNotify);
    this.device.addEventListener("gattserverdisconnected", this.onGattDisconnect);
  }

  get connected(): boolean {
    return this._connected && Boolean(this.device.gatt?.connected);
  }

  static async connect(
    opts: WebBluetoothConnectOptions = {},
  ): Promise<WebBluetoothRaceTransport> {
    if (opts.signal?.aborted) throw cancelledSetup();
    const support = checkWebBluetoothSupport();
    if (!support.supported) throw unsupported(support);
    const os = detectHostOs();
    const connectTimeoutMs =
      opts.connectTimeoutMs ?? (os === "ios" ? IOS_GATT_CONNECT_TIMEOUT_MS : BLE_GATT_CONNECT_TIMEOUT_MS);
    const discoveryTimeoutMs =
      opts.discoveryTimeoutMs ?? BLE_GATT_DISCOVERY_TIMEOUT_MS;
    const bt = (
      navigator as unknown as { bluetooth: NavigatorBluetoothLike }
    ).bluetooth;
    const secondary = Boolean(opts.secondary);
    // Call requestDevice synchronously as the first await to preserve Chrome's user gesture.
    //
    // `all` (the default) uses `acceptAllDevices`: a filter only matches what a device
    // puts in its advertisement, and nothing guarantees these earbuds advertise either
    // field Studio could filter on: the 128-bit Airoha service UUID alone takes 18 of the
    // 31 advertising bytes, the Bluetooth name is user-editable (Studio renames it), and a
    // connected pair may advertise no name at all. `filtered` is offered first on Android,
    // where the unfiltered list is full of speakers, phones and genuine AirPods; the UI
    // keeps "Show all devices" one tap away for earbuds the filter misses.
    let device: BleDevice;
    try {
      device = opts.device ?? await bt.requestDevice(
        opts.scan === "filtered"
          ? {
              filters: BLE_SCAN_FILTERS.map((f) => ({ ...f })),
              optionalServices: [
                AIROHA_GATT_SERVICE_UUID,
                HUILIAN_GATT_SERVICE_UUID,
                "0000180a-0000-1000-8000-00805f9b34fb",
              ],
            }
          : {
              acceptAllDevices: true,
              optionalServices: [
                AIROHA_GATT_SERVICE_UUID,
                HUILIAN_GATT_SERVICE_UUID,
                "0000180a-0000-1000-8000-00805f9b34fb",
              ],
            },
      );
    } catch (e) {
      // Bluefy (iOS) rejects with a bare number, not a NotFoundError, when its list closes
      // without a usable device. Keep the raw code for the report.
      const code = os === "ios" ? bareNumericRejectionCode(e) : null;
      if (code !== null) {
        throw new ConnectError(
          "ble-nothing-found",
          "connect2.errBleListClosed",
          { code },
          `The Bluetooth device list${opts.scan === "filtered" ? " (filtered to earbuds)" : ""} closed without a usable device (Bluefy code ${code}).`,
        );
      }
      throw e;
    }
    await opts.onPicked?.(device);
    if (opts.signal?.aborted) throw cancelledSetup();
    if (!secondary && activeGlobalTransport) {
      try {
        await activeGlobalTransport.close();
      } catch {
        // ignore
      }
      activeGlobalTransport = null;
      if (opts.signal?.aborted) throw cancelledSetup();
    }
    const gatt = device.gatt;
    if (!gatt) {
      throw new ConnectError("ble-no-service", "connect2.errNoGatt");
    }
    if (busyGattServers.has(gatt)) {
      throw new ConnectError("ble-connect", "connect2.errBleInUse");
    }
    const wasConnected = gatt.connected;
    const owner = { lateConnect: false };
    busyGattServers.set(gatt, owner);
    let server: GattServerLike;
    try {
      const timeoutSec = Math.max(1, Math.round(connectTimeoutMs / 1000));
      server = await withStageTimeout(
        gatt.connect(),
        connectTimeoutMs,
        () => gatt.disconnect(),
        `BLE GATT connection timed out after ${timeoutSec}s while waiting for the browser to connect (before Airoha service discovery). ` +
          `${pickedDeviceNote(device.name)} ${bleRetryHint(os)}`,
        opts.signal,
        () => {
          const current = busyGattServers.get(gatt);
          if (current) current.lateConnect = true;
          else gatt.disconnect();
        },
      );
    } catch (e) {
      busyGattServers.delete(gatt);
      if (e instanceof BleTimeoutError || opts.signal?.aborted) throw e;
      // An older connect may have succeeded while this retry was pending.
      if ((!wasConnected || owner.lateConnect) && gatt.connected) {
        try {
          gatt.disconnect();
        } catch {
          // Preserve the original connection error.
        }
      }
      const code = os === "ios" ? bareNumericRejectionCode(e) : null;
      if (code !== null) {
        throw new ConnectError(
          "ble-connect",
          "connect2.errBleConnect",
          { error: `Bluefy code ${code}` },
          `Could not open a Bluetooth LE connection to that device (Bluefy code ${code}). ${pickedDeviceNote(device.name)} ${bleRetryHint(os)}`,
        );
      }
      const msg = e instanceof Error ? e.message : String(e);
      throw new ConnectError(
        "ble-connect",
        "connect2.errBleConnect",
        { error: msg },
        `BLE GATT connection failed: ${msg}. ${pickedDeviceNote(device.name)} ${bleRetryHint(os)}`,
      );
    }
    // Web Bluetooth discovery cannot be cancelled. Stop before issuing the
    // next request or installing listeners if this attempt already timed out.
    const discovery = new AbortController();
    const discover = async (serviceId: string, txId: string, rxId: string) => {
      discovery.signal.throwIfAborted();
      const service = await server.getPrimaryService(serviceId);
      discovery.signal.throwIfAborted();
      const tx = await service.getCharacteristic(txId);
      discovery.signal.throwIfAborted();
      const rx = await service.getCharacteristic(rxId);
      return { tx, rx };
    };
    let transport: WebBluetoothRaceTransport;
    try {
      if (opts.signal?.aborted) throw cancelledSetup();
      const discoverySec = Math.max(1, Math.round(discoveryTimeoutMs / 1000));
      transport = await withStageTimeout(
        (async () => {
          let tx: GattCharacteristicLike;
          let rx: GattCharacteristicLike;
          let protocol: BleGattProtocol = "airoha";
          let label: string;
          try {
            ({ tx, rx } = await discover(
              AIROHA_GATT_SERVICE_UUID,
              AIROHA_GATT_TX_UUID,
              AIROHA_GATT_RX_UUID,
            ));
            label = device.name
              ? `${device.name} · BLE GATT (RACE)`
              : "Bluetooth LE GATT (RACE)";
          } catch (airohaErr) {
            try {
              ({ tx, rx } = await discover(
                HUILIAN_GATT_SERVICE_UUID,
                HUILIAN_GATT_TX_UUID,
                HUILIAN_GATT_RX_UUID,
              ));
              protocol = "huilian";
              label = device.name
                ? `${device.name} · BLE GATT (StarFun)`
                : "Bluetooth LE GATT (StarFun)";
            } catch {
              throw airohaErr;
            }
          }
          discovery.signal.throwIfAborted();
          await rx.startNotifications();
          discovery.signal.throwIfAborted();
          // Read from the device's own GATT object, like `connected` below: a browser may resolve
          // `connect()` with another object (Bluefy is not tested here).
          if (!gatt.connected) throw droppedInSetup();
          return new WebBluetoothRaceTransport(
            device,
            tx,
            rx,
            label,
            protocol,
          );
        })(),
        discoveryTimeoutMs,
        () => discovery.abort(),
        `BLE GATT service discovery timed out after ${discoverySec}s. ` +
          "Make sure both earbuds are awake and advertising BLE, then retry.",
        opts.signal,
      );
      if (secondary) {
        activeSecondaryTransports.add(transport);
      } else {
        activeGlobalTransport = transport;
      }
    } catch (e) {
      // "Not found" is the device's own answer. Anything else from a device that is gone only
      // means that it went away before it could say what it offers.
      const dropped = !gatt.connected && (e as Partial<DOMException> | null)?.name !== "NotFoundError";
      busyGattServers.delete(gatt);
      try {
        server.disconnect();
      } catch {
        // ignore
      }
      if (e instanceof ConnectError) {
        throw e;
      }
      if (dropped) throw droppedInSetup();
      const msg = e instanceof Error ? e.message : String(e);
      throw new ConnectError(
        "ble-no-service",
        "connect2.errBleNoService",
        { error: msg },
        `Neither Airoha RACE nor Huilian StarFun BLE GATT service was found on this device (${msg}). ` +
          "Make sure you selected your earbuds and not another Bluetooth device.",
      );
    }
    const abandon = () => void transport.close();
    if (opts.signal?.aborted) abandon();
    else opts.signal?.addEventListener("abort", abandon);
    await new Promise((r) => setTimeout(r, 120));
    opts.signal?.removeEventListener("abort", abandon);
    if (opts.signal?.aborted) throw cancelledSetup();
    if (!transport.connected) {
      // A disconnect event may already have released this server for a retry.
      // Only clean up this transport's listeners and ownership.
      transport.handleDisconnect();
      throw droppedInSetup();
    }
    return transport;
  }

  private handleDisconnect(): void {
    if (!this._connected) return;
    this._connected = false;
    if (this.device.gatt) busyGattServers.delete(this.device.gatt);
    this.rx.removeEventListener("characteristicvaluechanged", this.onNotify);
    this.device.removeEventListener(
      "gattserverdisconnected",
      this.onGattDisconnect,
    );
    if (activeGlobalTransport === this) activeGlobalTransport = null;
    activeSecondaryTransports.delete(this);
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

  private async writeChunk(chunk: Uint8Array): Promise<void> {
    const buf = new Uint8Array(chunk);
    if (this.useWriteWithResponse && this.tx.writeValueWithResponse) {
      await this.tx.writeValueWithResponse(buf);
      return;
    }
    if (this.tx.writeValueWithoutResponse) {
      await this.tx.writeValueWithoutResponse(buf);
      return;
    }
    if (this.tx.writeValue) {
      await this.tx.writeValue(buf);
      return;
    }
    throw new Error("Airoha GATT TX characteristic is not writable.");
  }

  write(data: Uint8Array): Promise<void> {
    if (!this.connected) {
      return Promise.reject(new StudioError("connect2.errLinkLost"));
    }
    const copy = data.slice();
    const task = this.writeChain.then(async () => {
      if (!this.connected) throw new StudioError("connect2.errLinkLost");
      let offset = 0;
      while (offset < copy.length) {
        const len = Math.min(this.maxChunkBytes, copy.length - offset);
        const chunk = copy.subarray(offset, offset + len);
        try {
          await this.writeChunk(chunk);
          offset += len;
        } catch (err) {
          // On iOS Bluefy, some GATT TX characteristics (e.g. Huilian 0xFFF1) reject
          // writeValueWithResponse with bare numeric code 2 even when writeWithoutResponse works.
          if (this.useWriteWithResponse && this.tx.writeValueWithoutResponse) {
            this.useWriteWithResponse = false;
            continue;
          }
          if (this.maxChunkBytes > 20) {
            this.maxChunkBytes = 20;
            continue;
          }
          if (typeof err === "number" || (typeof err === "string" && /^\d+$/.test(err.trim()))) {
            throw new StudioError("connect2.errBleWrite", { code: String(err).trim() });
          }
          throw err;
        }
      }
    });
    this.writeChain = task.catch(() => {});
    return task;
  }

  async close(): Promise<void> {
    if (!this._connected || this.closing) return;
    this.closing = true;
    // Disconnect ends the subscription. Waiting for stopNotifications can
    // stall indefinitely and prevent a new session from taking this device.
    try {
      this.device.gatt?.disconnect();
    } catch {
      // ignore
    }
    this.handleDisconnect();
  }
}

export type DemoFirmwareProfile =
  | "865.8"
  | "865.10"
  | "865.10-patched"
  | "865.10-ultra"
  | "865.10-arcade"
  | "705.59"
  | "705.59-ultra"
  | "505.190";

/**
 * Full binary-accurate virtual V7 TB earbuds simulator.
 * Speaks genuine Airoha RACE + YFY 0x2100 + PEQ + FOTA frames over ByteTransport.
 */
export class DemoTransport implements ByteTransport {
  readonly kind = "demo" as const;
  readonly name: string;
  private _connected = true;
  private dataListeners = new Set<(chunk: Uint8Array) => void>();
  private discListeners = new Set<() => void>();
  private parser = new RaceStreamParser();

  // Simulated 44-byte YFY settings array (index matches payload offset, payload[0] = 0x0A).
  private settings = new Uint8Array([
    0x0a, // 0: subcommand
    0x01, // 1: in-ear detection ON
    0x00, // 2: hey siri OFF
    0x00, // 3: popup OFF flag (0 = popup ON)
    0x02, // 4: g-sensor L
    0x01, // 5: g-sensor R
    0x02, // 6: press L
    0x02, // 7: press R
    0x01, // 8: anc filter 1
    0x02, // 9: anc mode = ANC ON
    0x00, // 10: eq preset, idx=0; the count comes from the list of sounds (see countSounds)
    0x00, // 11: game mode OFF
    0x01, // 12: triple tap L
    0x01, // 13: triple tap R
    0x01, // 14: five tap L
    0x01, // 15: five tap R
    0x01, // 16: wind noise ON
    0x4b, // 17: press sensitivity L (75%)
    0x4b, // 18: press sensitivity R (75%)
    0x20, // 19: press speed / long press
    0x01, // 20: head tracking OFF
    0x00, // 21: EMP mode (0 = Smart)
    0x01, // 22: wind noise sensitivity
    0x01, // 23: case chime ON
    0x00, // 24: crown
    0x00, // 25: anc button
    0x00, // 26: call control
    0xff, // 27: max color (n/a)
    0x01, // 28: adaptive anc ON
    0x01, // 29: vivid transparency ON
    0x00, // 30: sensor in-ear control
    0x28, // 31: in-ear sens L (40%)
    0x28, // 32: in-ear sens R (40%)
    0x01, // 33: conversation awareness ON
    0x10, // 34: head gestures ON (bit 4)
    0x00, // 35: left/right adapt OFF
    0x01, // 36: EMP multipoint ON (1=on, 2=off)
    0x00, // 37: reserved / live translation experimental
  ]);

  /** Partner bud NVKEY records (test hook). A key that is not in the map does not exist. */
  readonly peerNvkeys = new Map<number, Uint8Array>();
  /** Connected bud NVKEY records (test hook). A key that is not in the map does not exist. */
  readonly nvkeys = new Map<number, Uint8Array>();
  /** Test hook: NVKEY ids whose read gets no reply from either bud (a lost frame). */
  readonly silentNvkeyReads = new Set<number>();
  private profile: DemoFirmwareProfile;
  /** Test hook: what a live preview is playing, until another sound is picked. */
  livePeq: Uint8Array | null = null;
  /** Test hook: refuse live previews (0x0E03, status 1) as a Pro 3 V7 TB did in two reports. */
  liveEqRefused = false;
  /** Test hook: milliseconds a live preview takes to be answered. */
  liveEqDelayMs = 0;
  /** Test hook: answer this many dual-erase commands with status 0x2 (busy) first. */
  eraseBusyReplies = 0;
  /** Simulated blank 4 KB sectors per role (0 agent, 1 partner), for 0x0433. */
  erased: [Set<number>, Set<number>] = [new Set(), new Set()];
  /**
   * Simulated FOTA flash per bud (4 KB sector address → bytes). A sector never touched holds
   * old data (0x00) unless it is in `erased`, like a real partition left over from an earlier
   * update.
   */
  flash: [Map<number, Uint8Array>, Map<number, Uint8Array>] = [
    new Map(),
    new Map(),
  ];
  /** Partner page writes received through 0x0D01 relay (test hook). */
  relayedWrites = 0;
  /** Test hook: page addresses whose next program is acknowledged but silently lost. */
  dropWrites = new Set<number>();
  /** Test hook: simulate AWS partner connected (true) or disconnected/in-case (false). */
  peerConnected = true;
  /**
   * Test hooks for RACE_FIND_ME (0x2C01), modelled on the S865 handler at 0x081F7834
   * (checked by emulating stock and ULTRA v1.7.0):
   * - the connected bud's own side (`findMeSide`: 0 left, 1 right) rings locally, always;
   * - any other target needs `findMeLinkReady`, else the reply is status 1 and nothing rings;
   * - `findMeSilent` drops the request without a reply (a build that never answers).
   */
  findMeSide = 0;
  findMeLinkReady = true;
  findMeSilent = false;
  /** Every accepted RACE_FIND_ME request: [blink, ring, target] and who rang. */
  readonly findMeRequests: Array<{
    blink: number;
    ring: number;
    target: number;
    status: number;
    rang: Array<"agent" | "partner">;
  }> = [];
  /**
   * Test hook for RACE 0x0431 behavior:
   * - `"ok"`: normal SHA-256 responses
   * - `"error"`: return non-zero 0x5B status without an indication
   * - `"timeout"`: drop 0x0431 silently (simulates firmware lacking 0x0431)
   */
  sha256Mode: "ok" | "error" | "timeout" = "ok";
  /**
   * Simulated active-partition SHA-256 digests per role (`${addr}:${length}` → 64-char hex).
   * Used by `0x0431` for active CM4/ROFS regions without allocating 2 MB of virtual sectors.
   */
  activePartitionHashes: [Map<string, string>, Map<string, string>] = [
    new Map(),
    new Map(),
  ];

  setActivePartitionSha256(
    role: 0 | 1,
    addr: number,
    length: number,
    sha256Hex: string,
  ): void {
    this.activePartitionHashes[role].set(
      `${addr >>> 0}:${length >>> 0}`,
      sha256Hex.toLowerCase(),
    );
  }

  setActiveFirmwareEntry(role: 0 | 1, entryId: string): void {
    const entry = COMMUNITY_FIRMWARES.find((f) => f.id === entryId);
    if (!entry?.activePartitions) {
      throw new Error(`Unknown firmware catalog entry: ${entryId}`);
    }
    const { cm4, rofs } = entry.activePartitions;
    this.setActivePartitionSha256(role, cm4.addr, cm4.length, cm4.sha256);
    this.setActivePartitionSha256(role, rofs.addr, rofs.length, rofs.sha256);
  }

  /** The list of sounds this pair keeps, by the chip's NVKEY map. */
  private get peqKeys() {
    return getPeqNvkeyMap(this.profile === "505.190" ? "ab1562" : "ab157x");
  }

  /** The key of the coefficients that play, or null while a live preview covers them. */
  get playingPeqKey(): number | null {
    if (this.livePeq) return null;
    return parsePeqGroups(this.nvkeys.get(this.peqKeys.groupBase)!)[this.presetIndex]?.coefKeys[0] ?? null;
  }

  /** 0-based entry of the list that plays; `livePeq` covers it while a preview runs. */
  private get presetIndex(): number {
    return this.settings[10] & 0x0f;
  }

  /** Setting 10 as the earbuds report it: how many sounds there are, and which one plays. */
  private countSounds(): number {
    const count = this.nvkeys.get(this.peqKeys.groupBase)?.[0] ?? 0;
    this.settings[10] = (Math.min(15, count) << 4) | (this.presetIndex < count ? this.presetIndex : 0);
    return count;
  }

  /** Real earbuds ignore a number that isn't on the list. */
  private playPreset(index: number): boolean {
    const count = this.countSounds();
    if (index < count) {
      this.settings[10] = (count << 4) | index;
      this.livePeq = null;
    }
    return index < count;
  }

  private sector(role: 0 | 1, addr: number): Uint8Array {
    const base = addr - (addr % 4096);
    let sec = this.flash[role].get(base);
    if (!sec) {
      sec = new Uint8Array(4096).fill(
        this.erased[role].has(base) ? 0xff : 0x00,
      );
      this.flash[role].set(base, sec);
    }
    return sec;
  }

  constructor(profile: DemoFirmwareProfile = "865.8") {
    this.profile = profile;
    const isS505 = profile === "505.190";
    const isS705 = profile === "705.59" || profile === "705.59-ultra";
    const model = isS505 ? "AirPods Pro 2 V5.2 TB" : isS705 ? "AirPods Pro 2 V5.3 TB" : "AirPods Pro 3 V7 TB";
    this.name = `${model} (Demo · ${profile})`;
    if (isS505) this.nvkeys.set(0x1002, new TextEncoder().encode("AB1562AE\0"));
    for (const [key, value] of demoSoundRecords(isS505 ? "ab1562" : "ab157x")) this.nvkeys.set(key, value);
    const enc = new TextEncoder();
    this.nvkeys.set(0xfb01, enc.encode("D499MQFGQ1"));
    this.nvkeys.set(0xfb02, enc.encode(isS705 || isS505 ? "A3047" : "A3065"));
    // The S705 has room for 12 characters in its left and right serial, the S865 for 18.
    this.nvkeys.set(0xfb17, enc.encode("GMPHK302SKG0000UHZ".slice(0, isS705 ? 12 : 18)));
    this.nvkeys.set(0xfb18, enc.encode("GFGHKW0B5A30000UHY".slice(0, isS705 ? 12 : 18)));
    // The rest of the identity set a fully provisioned pair stores (1, 10, 8 and 2 bytes).
    // Synthetic values: only their presence and length matter to the iPhone identity check.
    this.nvkeys.set(0xfb00, new Uint8Array([0x01]));
    this.nvkeys.set(0xfb07, enc.encode("DEMO BUDS "));
    this.nvkeys.set(0xfb19, enc.encode("DEMO001\0"));
    this.nvkeys.set(0xfb24, new Uint8Array([0x00, 0x00]));
    const fwTag = isS505
      ? "V310.6.505.190"
      : profile === "865.8"
        ? "V310.1.865.8"
        : profile === "865.10-ultra"
          ? "V310.1.865.10.ULTRA"
          : profile === "865.10-arcade"
            ? "V310.1.865.10.ARCADE"
            : profile === "705.59"
              ? "V310.1.705.59"
              : profile === "705.59-ultra"
                ? "V310.1.705.59.ULTRA"
                : "V310.1.865.10";
    this.nvkeys.set(0xfc06, enc.encode(fwTag));
    const defaultName = isS705 || isS505 ? "AirPods Pro" : "AirPods Pro 3";
    this.nvkeys.set(0xf203, enc.encode(defaultName));
    this.nvkeys.set(0xf204, new Uint8Array([0x01]));
    this.nvkeys.set(0xf202, enc.encode(defaultName));
    if (profile !== "865.8") {
      this.nvkeys.set(0x3901, enc.encode(defaultName));
      this.settings[36] = 0xff;
    }
    this.nvkeys.set(NVKEY_A2DP_LATENCY, STOCK_A2DP_LATENCY_RAW.slice());
    this.nvkeys.set(NVKEY_ANC_STATUS, DEFAULT_ANC_STATUS_RAW.slice());
    this.nvkeys.set(NVKEY_CHIME_VOLUME, STOCK_CHIME_VOLUME_RAW.slice());
    for (const [k, v] of this.nvkeys) this.peerNvkeys.set(k, v.slice());

    const catalogIdByProfile: Partial<Record<DemoFirmwareProfile, string>> = {
      "865.10": "s865-865.10-official",
      "865.10-patched": "s865-865.10-patched",
      "865.10-ultra": "s865-865.10-ultra",
      "865.10-arcade": "s865-865.10-arcade",
      "705.59": "s705-705.59-official",
      "705.59-ultra": "s705-705.59-ultra",
    };
    const entryId = catalogIdByProfile[profile];
    if (entryId) {
      this.setActiveFirmwareEntry(0, entryId);
      this.setActiveFirmwareEntry(1, entryId);
    } else {
      // Older stock 865.8 is not in the bundled community catalog (unrecognized SHA-256).
      for (const role of [0, 1] as const) {
        this.setActivePartitionSha256(
          role,
          0x001ca000,
          0x0019d000,
          "8658000000000000000000000000000000000000000000000000000000000865",
        );
        this.setActivePartitionSha256(
          role,
          0x0046f000,
          0x00032000,
          "865800000000000000000000000000000000000000000000000000000000f000",
        );
      }
    }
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

  private emit(frame: Uint8Array): void {
    setTimeout(() => {
      if (!this._connected) return;
      for (const cb of this.dataListeners) cb(frame);
    }, 12);
  }

  async write(data: Uint8Array): Promise<void> {
    if (!this._connected) throw new Error("Demo device disconnected");
    const frames = this.parser.feed(data);
    for (const f of frames) {
      this.handleFrame(f.cmd, f.payload);
    }
  }

  private handleFrame(cmd: number, payload: Uint8Array): void {
    const enc = new TextEncoder();

    if (cmd === RACE_CMD.YFY_VENDOR) {
      const sub = payload[0];
      if (sub === 0x09) {
        // Check device handshake with FlyCC flags & battery bytes:
        // payload[2] bit7=USE_NEW_PROTOCAL (0x0F writes), bit2=battery support, payload[5]=34 (AB1571), payload[9]=R(84), payload[10]=L(88), payload[11]=Case(76)
        const resp = new Uint8Array([
          0x09, 0x00, 0xbd, 0x00, 0x00, 34, 0x00, 0x00, 0x00, 84, 88, 76, 0x85,
        ]);
        this.emit(buildRaceFrame(cmd, resp, RACE_TYPE_RESPONSE));
      } else if (sub === 0x0a) {
        this.countSounds();
        this.emit(
          buildRaceFrame(cmd, this.settings.slice(), RACE_TYPE_RESPONSE),
        );
      } else if (sub === 0x0b && payload.length >= 10) {
        for (let i = 1; i < Math.min(payload.length, this.settings.length); i++) {
          if (i === 10 || (this.profile === "865.10" && i === 3)) continue;
          this.settings[i] = payload[i];
        }
        if ((payload[10] & 0x0f) !== this.presetIndex) this.playPreset(payload[10] & 0x0f);
        const ack = this.settings.slice();
        ack[0] = 0x0b;
        this.emit(buildRaceFrame(cmd, ack, RACE_TYPE_RESPONSE));
      } else if (sub === 0x0f && payload.length >= 6) {
        const id = payload[1];
        const val = payload[4];
        // Simulate unpatched 865.10 ignoring popup flag writes!
        const ignored = this.profile === "865.10" && id === 3;
        if (!ignored && id > 0 && id < this.settings.length) {
          if (id === 10) {
            this.playPreset(val & 0x0f);
          } else {
            this.settings[id] = val;
          }
        }
        this.emit(
          buildRaceFrame(
            cmd,
            new Uint8Array([0x0f, id, 0x00, 0x00, 0x00]),
            RACE_TYPE_RESPONSE,
          ),
        );
      }
      return;
    }

    if (cmd === 0x2c01 && payload.length >= 3) {
      if (this.findMeSilent) return;
      const [blink, ring, target] = payload;
      const rang: Array<"agent" | "partner"> = [];
      let status = 0;
      if (target === this.findMeSide) {
        rang.push("agent");
      } else if (!this.findMeLinkReady) {
        status = 1;
      } else {
        if (target === 2) rang.push("agent");
        rang.push("partner");
      }
      this.findMeRequests.push({ blink, ring, target, status, rang });
      this.emit(
        buildRaceFrame(cmd, new Uint8Array([status]), RACE_TYPE_RESPONSE),
      );
      return;
    }

    if (cmd === RACE_CMD.NVKEY_READ && payload.length >= 2) {
      const key = payload[0] | (payload[1] << 8);
      if (this.silentNvkeyReads.has(key)) return;
      // A record that does not exist is answered with a zero length: the reply the app
      // reads as "nothing stored", as opposed to no reply at all.
      const val = this.nvkeys.get(key) ?? new Uint8Array(0);
      const out = new Uint8Array(2 + val.length);
      out[0] = val.length & 0xff;
      out[1] = (val.length >> 8) & 0xff;
      out.set(val, 2);
      this.emit(buildRaceFrame(cmd, out, RACE_TYPE_RESPONSE));
      return;
    }

    if (cmd === RACE_CMD.NVKEY_WRITE && payload.length >= 2) {
      const key = payload[0] | (payload[1] << 8);
      this.nvkeys.set(key, payload.slice(2));
      this.emit(
        buildRaceFrame(cmd, new Uint8Array([0x00]), RACE_TYPE_RESPONSE),
      );
      return;
    }

    if (cmd === RACE_CMD.RELAY_GET_AVA_DST) {
      this.emit(
        buildRaceFrame(
          cmd,
          this.peerConnected
            ? new Uint8Array([AWS_PEER_TYPE, 0x06])
            : new Uint8Array(0),
          RACE_TYPE_RESPONSE,
        ),
      );
      return;
    }

    if (cmd === RACE_CMD.RELAY_PASS_TO_DST && payload.length >= 8) {
      const dstType = payload[0];
      const dstId = payload[1];
      const innerCmd = payload[6] | (payload[7] << 8);
      if (dstType !== AWS_PEER_TYPE) {
        // Real 865.x buds refuse any destination other than the AWS peer.
        this.emit(buildRaceFrame(cmd, new Uint8Array([0x01]), RACE_TYPE_RESPONSE));
        return;
      }
      // Inner frame payload starts at outer payload offset 8 (2 dst bytes + 6 header).
      const innerPayload = payload.slice(8);
      let result: Uint8Array = new Uint8Array([0]);
      const key = innerPayload[0] | (innerPayload[1] << 8);
      if (innerCmd === RACE_CMD.STORAGE_PAGE_PROGRAM) {
        result = this.programPages(1, innerPayload);
      } else if (innerCmd === RACE_CMD.NVKEY_WRITE) {
        this.peerNvkeys.set(key, innerPayload.slice(2));
      } else if (innerCmd === RACE_CMD.NVKEY_READ) {
        if (this.silentNvkeyReads.has(key)) return;
        const value = this.peerNvkeys.get(key) ?? new Uint8Array();
        result = new Uint8Array([value.length & 255, value.length >> 8, ...value]);
      }
      const innerResp = buildRaceFrame(innerCmd, result, RACE_TYPE_RESPONSE);
      const wrapped = new Uint8Array(2 + innerResp.length);
      wrapped[0] = dstType;
      wrapped[1] = dstId;
      wrapped.set(innerResp, 2);
      this.emit(buildRaceFrame(cmd, wrapped, RACE_TYPE_INDICATION));
      return;
    }

    if (cmd === RACE_CMD.GET_BUILD_INFO) {
      const txt =
        (this.profile === "505.190" ? "ab1562_evk" : "ab157x_evk") +
        "\0IoT_SDK_for_BT_Audio_V3.10.0.c43sp_YFY_1\0" +
        (this.profile === "865.8"
          ? "2026/09/14 15:40:24 GMT +08:00\0"
          : "2026/11/28 11:15:02 GMT +08:00\0");
      this.emit(buildRaceFrame(cmd, enc.encode(txt), RACE_TYPE_RESPONSE));
      return;
    }

    if (cmd === RACE_CMD.GET_SDK_VERSION) {
      const sdk = enc.encode("IoT_SDK_for_BT_Audio_V3.10.0.c43sp_YFY_1\0");
      const out = new Uint8Array(1 + sdk.length);
      out[0] = sdk.length;
      out.set(sdk, 1);
      this.emit(buildRaceFrame(cmd, out, RACE_TYPE_RESPONSE));
      return;
    }

    if (cmd === RACE_CMD.TWS_GET_BATTERY) {
      const role = payload[0];
      this.emit(buildRaceFrame(cmd, new Uint8Array([0]), RACE_TYPE_RESPONSE));
      this.emit(buildRaceFrame(cmd, new Uint8Array([0, role, role === 0 ? 88 : 84]), RACE_TYPE_INDICATION));
      return;
    }
    if (cmd === RACE_CMD.GET_BATTERY) {
      this.emit(buildRaceFrame(cmd, new Uint8Array([0, 0, 88]), RACE_TYPE_RESPONSE));
      return;
    }

    if (cmd === RACE_CMD.DSP_REALTIME_PEQ) {
      const refused = this.liveEqRefused;
      if (!refused) this.livePeq = payload.slice(1);
      setTimeout(
        () => this.emit(buildRaceFrame(cmd, new Uint8Array([refused ? 1 : 0]), RACE_TYPE_RESPONSE)),
        this.liveEqDelayMs,
      );
      return;
    }

    if (cmd === RACE_CMD.DSP_REALTIME_ANC) {
      this.emit(
        buildRaceFrame(
          cmd,
          new Uint8Array([0x00, payload[1] ?? 0x0f, payload[2] ?? 0, payload[3] ?? 0]),
          RACE_TYPE_RESPONSE,
        ),
      );
      return;
    }

    if (cmd === RACE_CMD.DSP_REALTIME_LEAKAGE) {
      this.emit(buildRaceFrame(cmd, new Uint8Array([0x00]), RACE_TYPE_RESPONSE));
      if (payload.length >= 2 && payload[1] === 0x01) {
        setTimeout(() => {
          if (!this.connected) return;
          // 15-byte indication: payload[13]=0 (good), payload[14]=0 (good)
          const ind = new Uint8Array(15);
          this.emit(buildRaceFrame(cmd, ind, RACE_TYPE_INDICATION));
        }, 400);
      }
      return;
    }

    if (cmd === RACE_CMD.DSP_REALTIME_ENV_DETECT) {
      if (payload[0] === ENV_DETECT_TYPE_WIND) {
        // [status=0, type=2, gainLo=0, gainHi=0]
        this.emit(
          buildRaceFrame(
            cmd,
            new Uint8Array([0x00, ENV_DETECT_TYPE_WIND, 0x00, 0x00]),
            RACE_TYPE_RESPONSE,
          ),
        );
      } else {
        // [status=0, type=3, level=1, ffLo, ffHi (-42.0 dB), fbLo, fbHi (-48.0 dB)]
        const p = new Uint8Array(7);
        const dv = new DataView(p.buffer);
        p[0] = 0x00;
        p[1] = 0x03;
        p[2] = 0x01;
        dv.setInt16(3, -4200, true);
        dv.setInt16(5, -4800, true);
        this.emit(buildRaceFrame(cmd, p, RACE_TYPE_RESPONSE));
      }
      return;
    }

    if (cmd === RACE_CMD.HOSTAUDIO_MMI_SET_ENUM && payload.length >= 3) {
      const ok = this.playPreset(groupToPresetIndex(payload[2]));
      this.emit(buildRaceFrame(cmd, new Uint8Array([0, 0, ok ? 0 : 1]), RACE_TYPE_RESPONSE));
      return;
    }

    if (cmd === RACE_CMD.HOSTAUDIO_MMI_GET_ENUM) {
      const group = presetIndexToGroup(this.presetIndex);
      this.emit(buildRaceFrame(cmd, new Uint8Array([0, 0, 0, group]), RACE_TYPE_RESPONSE));
      return;
    }

    // FOTA simulation
    if (cmd === RACE_CMD.STORAGE_ERASE_STATUS && payload.length >= 10) {
      const dv = new DataView(
        payload.buffer,
        payload.byteOffset,
        payload.byteLength,
      );
      const role = payload[1] as 0 | 1;
      const addr = dv.getUint32(2, true);
      const len = dv.getUint32(6, true);
      const n = Math.ceil(len / 4096);
      const bitmap = new Uint8Array(Math.ceil(n / 8));
      for (let i = 0; i < n; i++) {
        if (this.erased[role].has(addr + i * 4096))
          bitmap[i >> 3] |= 0x80 >> (i & 7);
      }
      const out = new Uint8Array(13 + bitmap.length);
      const odv = new DataView(out.buffer);
      out[1] = payload[0];
      out[2] = role;
      odv.setUint32(3, addr, true);
      odv.setUint32(7, len, true);
      odv.setUint16(11, bitmap.length, true);
      out.set(bitmap, 13);
      this.emit(buildRaceFrame(cmd, out, RACE_TYPE_INDICATION));
      return;
    }
    if (
      cmd === RACE_CMD.STORAGE_DUAL_ERASE &&
      payload.length >= 18 &&
      this.eraseBusyReplies === 0
    ) {
      const dv = new DataView(
        payload.buffer,
        payload.byteOffset,
        payload.byteLength,
      );
      if (dv.getUint32(1, true) > 0) {
        this.erased[0].add(dv.getUint32(5, true));
        this.sector(0, dv.getUint32(5, true)).fill(0xff);
      }
      if (dv.getUint32(10, true) > 0) {
        this.erased[1].add(dv.getUint32(14, true));
        this.sector(1, dv.getUint32(14, true)).fill(0xff);
      }
    }
    if (cmd === RACE_CMD.STORAGE_DUAL_ERASE && this.eraseBusyReplies > 0) {
      this.eraseBusyReplies--;
      const out = new Uint8Array(19);
      out[0] = 0x02;
      out.set(payload.slice(1, 9), 2);
      this.emit(buildRaceFrame(cmd, out, RACE_TYPE_INDICATION));
      return;
    }
    if (cmd === RACE_CMD.STORAGE_PARTITION_SHA256 && payload.length >= 10) {
      if (this.sha256Mode === "timeout") return;
      if (this.sha256Mode === "error") {
        this.emit(
          buildRaceFrame(cmd, new Uint8Array([0x01]), RACE_TYPE_RESPONSE),
        );
        return;
      }
      const dv = new DataView(
        payload.buffer,
        payload.byteOffset,
        payload.byteLength,
      );
      const role = payload[1] as 0 | 1;
      const addr = dv.getUint32(2, true);
      const len = dv.getUint32(6, true);
      if (role === 1 && !this.peerConnected) {
        this.emit(
          buildRaceFrame(cmd, new Uint8Array([0x01]), RACE_TYPE_RESPONSE),
        );
        return;
      }
      const activeDigest = this.activePartitionHashes[role].get(
        `${addr >>> 0}:${len >>> 0}`,
      );
      if (activeDigest) {
        // Match real AB1571AM behavior: 1-byte 0x5B status=0 ack, then 43-byte 0x5D indication.
        this.emit(
          buildRaceFrame(cmd, new Uint8Array([0x00]), RACE_TYPE_RESPONSE),
        );
        const out = new Uint8Array(43);
        out[0] = 0;
        out[1] = payload[0];
        out[2] = role;
        out.set(payload.slice(2, 10), 3);
        out.set(fromHex(activeDigest), 11);
        this.emit(buildRaceFrame(cmd, out, RACE_TYPE_INDICATION));
        return;
      }
      const data = new Uint8Array(len);
      for (let o = 0; o < len; o += 4096 - ((addr + o) % 4096)) {
        const at = (addr + o) % 4096;
        const n = Math.min(4096 - at, len - o);
        data.set(this.sector(role, addr + o).subarray(at, at + n), o);
      }
      void crypto.subtle.digest("SHA-256", data).then((d) => {
        const out = new Uint8Array(43);
        out[1] = payload[0];
        out[2] = role;
        out.set(payload.slice(2, 10), 3);
        out.set(new Uint8Array(d), 11);
        this.emit(buildRaceFrame(cmd, out, RACE_TYPE_INDICATION));
      });
      return;
    }
    if (cmd === RACE_CMD.FOTA_TWS_COMMIT) {
      // Ack, then the buds reboot into the new image (link drops).
      this.emit(
        buildRaceFrame(cmd, new Uint8Array([0x00]), RACE_TYPE_RESPONSE),
      );
      setTimeout(() => void this.close(), 50);
      return;
    }
    if (cmd === RACE_CMD.FOTA_TWS_QUERY_PARTITION) {
      // status=0, partitionId=0, storageType=0, agentStart=0x4a0000, agentLen=0x260000,
      // partnerStorage=0, partnerStart=0x4a0000, partnerLen=0x260000
      const out = new Uint8Array(20);
      const dv = new DataView(out.buffer);
      out[0] = 0; // status
      out[1] = 0; // id
      out[2] = 0; // agent storage type (internal flash)
      dv.setUint32(3, 0x004a0000, true);
      dv.setUint32(7, 0x00260000, true);
      out[11] = 0; // partner storage type
      dv.setUint32(12, 0x004a0000, true);
      dv.setUint32(16, 0x00260000, true);
      this.emit(buildRaceFrame(cmd, out, RACE_TYPE_INDICATION));
      return;
    }

    if (
      cmd === RACE_CMD.FOTA_START_TRANSACTION ||
      cmd === RACE_CMD.FOTA_WRITE_STATE
    ) {
      this.emit(
        buildRaceFrame(cmd, new Uint8Array([0x00]), RACE_TYPE_RESPONSE),
      );
      return;
    }

    if (cmd === RACE_CMD.FOTA_TWS_QUERY_STATE) {
      this.emit(
        buildRaceFrame(
          cmd,
          new Uint8Array([0x00, 0x11, 0x03, 0x11, 0x03]),
          RACE_TYPE_INDICATION,
        ),
      );
      return;
    }

    if (
      cmd === RACE_CMD.FOTA_QUERY_TRANSMIT_INTERVAL ||
      cmd === RACE_CMD.FOTA_START ||
      cmd === RACE_CMD.FOTA_TWS_START_TRANSACTION ||
      cmd === RACE_CMD.FOTA_TWS_WRITE_STATE ||
      cmd === RACE_CMD.STORAGE_DUAL_ERASE ||
      cmd === RACE_CMD.FOTA_INTEGRITY_CHECK ||
      cmd === RACE_CMD.FOTA_TWS_COMMIT ||
      cmd === RACE_CMD.FOTA_TWS_CANCEL ||
      cmd === RACE_CMD.FOTA_STOP
    ) {
      this.emit(
        buildRaceFrame(cmd, new Uint8Array([0x00]), RACE_TYPE_INDICATION),
      );
      return;
    }

    if (cmd === RACE_CMD.STORAGE_PAGE_READ && payload.length >= 6) {
      const dv = new DataView(
        payload.buffer,
        payload.byteOffset,
        payload.byteLength,
      );
      const storage = payload[0];
      const addr = dv.getUint32(2, true);
      // 0x0403 reply: status, storage, two metadata bytes, address LE32, page.
      const out = new Uint8Array(8 + 256).fill(0xff);
      const odv = new DataView(out.buffer);
      out[0] = 0; // status OK
      out[1] = storage;
      out[2] = 0;
      out[3] = 0xea;
      odv.setUint32(4, addr, true);
      if (addr === 0x0046f000) {
        out.set(enc.encode("ROFS"), 8);
      }
      this.emit(buildRaceFrame(cmd, out, RACE_TYPE_RESPONSE));
      return;
    }

    if (cmd === RACE_CMD.STORAGE_PAGE_PROGRAM && payload.length >= 2 + 261) {
      this.emit(
        buildRaceFrame(cmd, this.programPages(0, payload), RACE_TYPE_RESPONSE),
      );
      return;
    }
  }

  /**
   * 0x0402 [storage][count]{[crc][addr LE32][256]}… → [status][storage][count]{addr LE32}…
   * Writes only the addressed bud: like real 865.x buds, the agent does NOT forward page
   * writes to the partner — the partner is programmed through 0x0D01 relay frames.
   */
  private programPages(role: 0 | 1, payload: Uint8Array): Uint8Array {
    const count = payload[1] ?? 0;
    const out = new Uint8Array(3 + count * 4);
    out[1] = payload[0];
    out[2] = count;
    let ok = true;
    for (let i = 0; i < count; i++) {
      const o = 2 + i * 261;
      if (payload.length < o + 261) {
        ok = false;
        break;
      }
      if (crc8Airoha(payload.slice(o + 5, o + 261)) !== payload[o]) ok = false;
      out.set(payload.slice(o + 1, o + 5), 3 + i * 4);
      const addr = new DataView(
        payload.buffer,
        payload.byteOffset + o + 1,
        4,
      ).getUint32(0, true);
      if (ok && !this.dropWrites.delete(addr)) {
        // NOR flash: programming can only clear bits.
        const at = addr % 4096;
        const sec = this.sector(role, addr);
        for (let b = 0; b < 256; b++) sec[at + b] &= payload[o + 5 + b];
        if (role === 1) this.relayedWrites++;
      }
    }
    out[0] = ok ? 0 : 1;
    return out;
  }

  async close(): Promise<void> {
    if (!this._connected) return;
    this._connected = false;
    for (const cb of this.discListeners) cb();
  }
}
