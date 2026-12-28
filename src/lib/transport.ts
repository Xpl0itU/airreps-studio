/**
 * Bluetooth Classic RFCOMM transport via Chrome/Edge Web Serial API, and Bluetooth LE.
 */

import type { ByteTransport } from "./race";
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
/** Before an iPhone is asked again for a service it did not find. */
const IOS_ASK_AGAIN_MS = 1_000;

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
  /** Something worth having in a problem report. */
  onNote?: (note: string) => void;
}

/** A picked device. The browser forgets it when the page closes. */
export type BleDevice = BluetoothDeviceLike;

/**
 * What Huilian earbuds are called over Bluetooth LE, whatever name they have elsewhere. It is in the
 * maker's firmware of all five models Studio has files for, and an owner saw it in Bluefy (AR-M659HJ).
 */
const HUILIAN_BLE_NAME = "StarFun";

/** Which devices the Bluetooth device list shows. */
export type BleScanMode = "filtered" | "all";

/**
 * The filtered device list: earbuds that advertise the Airoha RACE or the Huilian
 * (StarFun) GATT service, or have the name such earbuds use. Untested on real hardware:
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
  { namePrefix: HUILIAN_BLE_NAME },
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
 * What kind of row was picked, never its name: it tells a wrong pick from earbuds that would not
 * connect, and goes into problem reports.
 */
export function pickedDeviceNote(name: string | null | undefined): string {
  if (!name?.trim()) return "The picked device has no name.";
  if (name.trim().toLowerCase().startsWith(HUILIAN_BLE_NAME.toLowerCase())) {
    return "The picked device is named like Huilian earbuds.";
  }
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
          const find = async () => {
            try {
              const found = await discover(AIROHA_GATT_SERVICE_UUID, AIROHA_GATT_TX_UUID, AIROHA_GATT_RX_UUID);
              return { ...found, protocol: "airoha" as BleGattProtocol, kind: "RACE" };
            } catch (airohaErr) {
              try {
                const found = await discover(HUILIAN_GATT_SERVICE_UUID, HUILIAN_GATT_TX_UUID, HUILIAN_GATT_RX_UUID);
                return { ...found, protocol: "huilian" as BleGattProtocol, kind: "StarFun" };
              } catch {
                throw airohaErr;
              }
            }
          };
          const { tx, rx, protocol, kind } = await find().catch(async (e: unknown) => {
            // Bluefy says "2" to everything, so it need not be the earbuds' own "not found": it said
            // so five times to an owner who got in after that (AR-BC4D42, #60).
            const code = os === "ios" ? bareNumericRejectionCode(e) : null;
            if (code === null || !gatt.connected) throw e;
            opts.onNote?.(`no service yet (Bluefy code ${code}), asking once more on the same link`);
            await new Promise((r) => setTimeout(r, IOS_ASK_AGAIN_MS));
            return find();
          });
          const label = device.name ? `${device.name} · BLE GATT (${kind})` : `Bluetooth LE GATT (${kind})`;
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
        `Neither Airoha RACE nor Huilian StarFun BLE GATT service was found on this device (${msg}). ${pickedDeviceNote(device.name)} ` +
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
