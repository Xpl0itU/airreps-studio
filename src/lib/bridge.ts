import { ConnectError } from "./connectGuidance";
import type { ByteTransport } from "./race";
import { StudioError } from "./say";

export const LOCAL_BRIDGE_URL = "ws://127.0.0.1:47321";
// The Bridge has releases of its own: `v1.15.0` is an old Studio. Update the version and digest together.
export const BRIDGE_VERSION = "1.15.0";
const BRIDGE_DOWNLOAD = `https://github.com/airpodsreplicas/airreps-studio/releases/download/bridge-v${BRIDGE_VERSION}/airreps-macos-bridge`;
const BRIDGE_SHA256 = "629f408e5e84580fed01bcd3429d609c824b35270ffd84b471e039e3fa61b1b6";
// " *" instead of two spaces: a page turns two spaces into one when the text is copied by
// hand, and then shasum finds no checksum in it (AR-TCQ58B).
export const LOCAL_BRIDGE_INSTALL_CMD =
  `(bridge=$(mktemp -t airreps-macos-bridge.XXXXXXXX) && trap 'rm -f "$bridge"' EXIT && ` +
  `curl -fsSL ${BRIDGE_DOWNLOAD} -o "$bridge" && ` +
  `echo "${BRIDGE_SHA256} *$bridge" | shasum -a 256 -c - && chmod u+x "$bridge" && "$bridge")`;

/** Bridges before this one open the wrong RFCOMM channel. */
const RIGHT_CHANNEL_SINCE = "1.14.1";

/**
 * Whether a newer Bridge would help. People leave an old one running. One that opens the right
 * channel is good enough, unless it found nothing: only the newest says why, and asks the earbuds
 * for their services first. An unreadable version is not reported as old.
 */
export function isBridgeOutdated(version: string, failedWith?: string): boolean {
  const parse = (v: string) => /^v?(\d+)\.(\d+)\.(\d+)/.exec(v)?.slice(1).map(Number);
  const running = parse(version);
  const current = parse(failedWith === "bridge-no-devices" ? BRIDGE_VERSION : RIGHT_CHANNEL_SINCE);
  if (!running || !current) return false;
  const diff = running.map((n, i) => n - current[i]).find((d) => d !== 0) ?? 0;
  return diff < 0;
}

export type BridgeDeviceMode = "ble" | "rfcomm";
export type BridgeDeviceProtocol = "airoha" | "huilian" | "spp";

export interface BridgeDeviceInfo {
  id: string;
  name: string;
  mode: BridgeDeviceMode;
  protocol: BridgeDeviceProtocol;
  channel: number | null;
  address: string | null;
  detail: string;
  connected: boolean;
  /** Optional Bluetooth Classic SDP PnP Vendor ID (e.g. `0x004C` = Apple). */
  pnpVendorId?: number | null;
  /** Optional Bluetooth Classic SDP PnP Product ID (e.g. `0x2027` = AirPods Pro 3, `0x2024` = Pro 2 USB-C). */
  pnpProductId?: number | null;
}

/** Sent by Bridges newer than 1.14.1. Older ones list no earbuds and don't say why. */
export type BridgeBluetoothState = "on" | "off" | "unauthorized" | "unknown";

export interface BridgeProbeResult {
  version: string;
  devices: BridgeDeviceInfo[];
  bluetooth: BridgeBluetoothState;
  /** Earbuds paired with this Mac, with an entry Studio knows, that are not connected to it now. */
  away: number;
  /** Audio devices connected to this Mac that have no such entry. */
  noEntry: number;
}

export interface WebSocketLike {
  binaryType: string;
  readonly readyState: number;
  onopen: ((ev: Event) => void) | null;
  onmessage: ((ev: MessageEvent) => void) | null;
  onerror: ((ev: Event) => void) | null;
  onclose: ((ev: CloseEvent) => void) | null;
  send(data: string | ArrayBuffer | Uint8Array): void;
  close(code?: number, reason?: string): void;
}

export type WebSocketFactory = (url: string) => WebSocketLike;

const WS_OPEN = 1;

function defaultWsFactory(url: string): WebSocketLike {
  return new WebSocket(url) as unknown as WebSocketLike;
}

/** Nothing could be reached where the Bridge listens. */
export class BridgeUnavailableError extends ConnectError {
  constructor(blocked = false) {
    super(
      blocked ? "bridge-blocked" : "bridge-not-running",
      blocked ? "connect2.errBridgeBlocked" : "connect2.errBridgeNotRunning",
    );
    this.name = "BridgeUnavailableError";
  }
}

/** The Bridge answered, and there is nothing to connect to. */
export function noBridgeDevices(probe?: Pick<BridgeProbeResult, "bluetooth" | "away" | "noEntry">): ConnectError {
  const { bluetooth = "unknown", away = 0, noEntry = 0 } = probe ?? {};
  if (bluetooth === "off" || bluetooth === "unauthorized") {
    return new ConnectError("bridge-no-bluetooth", "connect2.bridgeNoBtSummary", {}, `macOS Bridge: Bluetooth is ${bluetooth}.`);
  }
  // Before the next one: what is connected instead can be a speaker.
  if (away > 0) {
    return new ConnectError("earbuds-away", "connect2.awayTitle", {}, "macOS Bridge: the earbuds are paired, but not connected to this Mac.");
  }
  if (noEntry > 0) return new ConnectError("bridge-no-entry", "connect2.bridgeNoEntry");
  return new ConnectError("bridge-no-devices", "connect2.errBridgeNoDevices");
}

export type LocalAccess = "granted" | "denied" | "prompt" | "unsupported";

/** The permission has been renamed and split; newest name first (Chrome 147 and later). */
const LOCAL_ACCESS_NAMES = ["loopback-network", "local-network-access"];

/**
 * Whether this page may reach programs on this computer, such as the Bridge. Asking does not
 * open Chrome's prompt. `unsupported`: the browser has no such rule.
 */
export async function localAccess(
  permissions: Pick<Permissions, "query"> | undefined = typeof navigator === "undefined"
    ? undefined
    : navigator.permissions,
): Promise<LocalAccess> {
  for (const name of LOCAL_ACCESS_NAMES) {
    try {
      const status = await permissions?.query({ name: name as PermissionName });
      if (status) return status.state;
    } catch {
      // This browser doesn't know that name.
    }
  }
  return "unsupported";
}

async function normalizeBinaryPayload(raw: unknown): Promise<Uint8Array | null> {
  if (raw instanceof Uint8Array) return raw.slice();
  if (raw instanceof ArrayBuffer) return new Uint8Array(raw).slice();
  if (typeof Blob !== "undefined" && raw instanceof Blob) {
    return new Uint8Array(await raw.arrayBuffer());
  }
  return null;
}

function openSocket(
  url: string,
  timeoutMs: number,
  factory: WebSocketFactory,
  signal?: AbortSignal,
): Promise<WebSocketLike> {
  return new Promise<WebSocketLike>((resolve, reject) => {
    let ws: WebSocketLike;
    try {
      ws = factory(url);
      ws.binaryType = "arraybuffer";
    } catch {
      reject(new BridgeUnavailableError());
      return;
    }
    let settled = false;
    const settle = (finish: () => void) => {
      if (settled) return;
      settled = true;
      clearTimeout(timer);
      signal?.removeEventListener("abort", fail);
      finish();
    };
    const fail = () =>
      settle(() => {
        closeQuietly(ws);
        // The browser reports a refused and a forbidden connection alike; only the permission tells.
        void localAccess().then((access) => reject(new BridgeUnavailableError(access === "denied")));
      });
    const timer = setTimeout(fail, timeoutMs);
    signal?.addEventListener("abort", fail);
    ws.onopen = () => settle(() => resolve(ws));
    ws.onerror = fail;
    ws.onclose = fail;
  });
}

function closeQuietly(ws: WebSocketLike): void {
  try {
    ws.close();
  } catch {
    // Already closing.
  }
}

class BridgeReplyTimeout extends ConnectError {
  constructor(log: string) {
    super("unknown", "connect2.errBridgeSilent", {}, log);
    this.name = "BridgeReplyTimeout";
  }
}

function waitForControlMessage(
  ws: WebSocketLike,
  predicate: (msg: Record<string, unknown>) => boolean,
  timeoutMs: number,
  timeoutMsg: string,
): Promise<Record<string, unknown>> {
  return new Promise((resolve, reject) => {
    let done = false;
    const prevMsg = ws.onmessage;
    const prevClose = ws.onclose;
    const prevErr = ws.onerror;

    const cleanup = () => {
      clearTimeout(timer);
      ws.onmessage = prevMsg;
      ws.onclose = prevClose;
      ws.onerror = prevErr;
    };

    const timer = setTimeout(() => {
      if (done) return;
      done = true;
      cleanup();
      reject(new BridgeReplyTimeout(timeoutMsg));
    }, timeoutMs);

    ws.onmessage = (ev: MessageEvent) => {
      if (typeof ev.data !== "string") return;
      let parsed: Record<string, unknown>;
      try {
        parsed = JSON.parse(ev.data) as Record<string, unknown>;
      } catch {
        return;
      }
      if (parsed.type === "error") {
        done = true;
        cleanup();
        reject(new Error(String(parsed.message ?? "macOS Bridge returned an error.")));
        return;
      }
      if (predicate(parsed)) {
        done = true;
        cleanup();
        resolve(parsed);
      }
    };

    ws.onclose = () => {
      if (done) return;
      done = true;
      cleanup();
      reject(new Error("macOS Bridge connection closed unexpectedly."));
    };

    ws.onerror = () => {
      if (done) return;
      done = true;
      cleanup();
      reject(new Error("macOS Bridge socket error."));
    };
  });
}

export interface BridgeConnectOptions {
  url?: string;
  deviceId?: string;
  connectTimeoutMs?: number;
  openTimeoutMs?: number;
  wsFactory?: WebSocketFactory;
  /** Give up at once, for a Cancel button. */
  signal?: AbortSignal;
  /** What the Bridge says about a running connection: write errors and why it ended. */
  onNote?: (note: string) => void;
}

/**
 * Opening an RFCOMM channel can keep the Bridge busy for 4.8 s, an `openConnection()` of unknown
 * length and 6 s more. Two reports ended at Studio's old limit of 15 s, and the next try worked.
 */
const BRIDGE_OPEN_TIMEOUT_MS = 25_000;
/** Time for the Bridge to let go of the first try. */
const BRIDGE_RETRY_WAIT_MS = 1_000;

/**
 * Probe the local macOS companion bridge (`ws://127.0.0.1:47321`) and list
 * connected Bluetooth earbuds exposed via CoreBluetooth BLE GATT or raw-SDP
 * IOBluetooth RFCOMM.
 */
export async function probeLocalBridge(
  /** `ask`: the Bridge may ask connected earbuds for their services first, which takes a few seconds. */
  opts: Omit<BridgeConnectOptions, "deviceId"> & { ask?: boolean } = {},
): Promise<BridgeProbeResult> {
  const url = opts.url ?? LOCAL_BRIDGE_URL;
  const factory = opts.wsFactory ?? defaultWsFactory;
  const ws = await openSocket(url, opts.connectTimeoutMs ?? 2000, factory, opts.signal);
  try {
    const replyPromise = waitForControlMessage(
      ws,
      (m) => m.type === "devices",
      opts.openTimeoutMs ?? (opts.ask ? 8000 : 5000),
      "Timed out waiting for device list from macOS Bridge.",
    );
    ws.send(JSON.stringify({ type: "list", ask: opts.ask }));
    const reply = await replyPromise;
    const devices = Array.isArray(reply.devices)
      ? (reply.devices as BridgeDeviceInfo[])
      : [];
    const state = reply.bluetoothState;
    return {
      version: String(reply.version ?? "unknown"),
      devices,
      bluetooth: state === "on" || state === "off" || state === "unauthorized" ? state : "unknown",
      away: Number(reply.away) || 0,
      noEntry: Number(reply.noEntry) || 0,
    };
  } finally {
    closeQuietly(ws);
  }
}

/**
 * ByteTransport backed by the optional local AirReps macOS Companion Bridge
 * (`ws://127.0.0.1:47321`). Keeps all RACE / StarFun / BullSuper protocol logic
 * inside Studio while bypassing macOS IOBluetooth SDP bugs (#6) and Chrome's
 * Web Bluetooth connect() stall on already-connected AB1562AE buds (#1).
 */
export class LocalBridgeTransport implements ByteTransport {
  readonly kind = "bridge" as const;
  readonly name: string;
  readonly protocol: BridgeDeviceProtocol;
  readonly mode: BridgeDeviceMode;
  readonly channel: number | null;
  readonly deviceId: string;
  readonly pnpVendorId: number | null;
  readonly pnpProductId: number | null;

  private ws: WebSocketLike;
  private dataListeners = new Set<(chunk: Uint8Array) => void>();
  private discListeners = new Set<() => void>();
  private _connected = true;
  private closing = false;

  private constructor(
    ws: WebSocketLike,
    meta: {
      id: string;
      name: string;
      mode: BridgeDeviceMode;
      protocol: BridgeDeviceProtocol;
      channel: number | null;
      pnpVendorId: number | null;
      pnpProductId: number | null;
    },
    onNote?: (note: string) => void,
  ) {
    this.ws = ws;
    this.deviceId = meta.id;
    this.name = meta.name;
    this.mode = meta.mode;
    this.protocol = meta.protocol;
    this.channel = meta.channel;
    this.pnpVendorId = meta.pnpVendorId;
    this.pnpProductId = meta.pnpProductId;

    this.ws.onmessage = (ev: MessageEvent) => {
      if (typeof ev.data === "string") {
        try {
          const msg = JSON.parse(ev.data) as Record<string, unknown>;
          if (msg.type === "error") onNote?.(String(msg.message ?? "error"));
          if (msg.type === "closed") {
            onNote?.(`closed: ${String(msg.reason ?? "no reason given")}`);
            // The Bridge keeps the socket open after the earbuds are gone; nothing else would close it.
            this.closing = true;
            closeQuietly(this.ws);
            this.handleDisconnect();
          }
        } catch {
          // ignore malformed control messages
        }
        return;
      }
      void normalizeBinaryPayload(ev.data).then((bytes) => {
        if (!bytes || bytes.length === 0 || !this._connected) return;
        for (const cb of this.dataListeners) cb(bytes);
      });
    };

    this.ws.onclose = () => {
      if (!this.closing) this.handleDisconnect();
    };
    this.ws.onerror = () => {
      if (!this.closing) this.handleDisconnect();
    };
  }

  get connected(): boolean {
    return this._connected && this.ws.readyState === WS_OPEN;
  }

  static async connect(
    opts: BridgeConnectOptions = {},
  ): Promise<LocalBridgeTransport> {
    try {
      return await LocalBridgeTransport.open(opts);
    } catch (e) {
      if (!(e instanceof BridgeReplyTimeout)) throw e;
      opts.onNote?.("no answer in time, trying once more");
      await new Promise((r) => setTimeout(r, BRIDGE_RETRY_WAIT_MS));
      if (opts.signal?.aborted) throw e;
      return LocalBridgeTransport.open(opts);
    }
  }

  private static async open(opts: BridgeConnectOptions): Promise<LocalBridgeTransport> {
    const url = opts.url ?? LOCAL_BRIDGE_URL;
    const factory = opts.wsFactory ?? defaultWsFactory;
    const ws = await openSocket(url, opts.connectTimeoutMs ?? 2000, factory, opts.signal);
    const abandon = () => closeQuietly(ws);
    opts.signal?.addEventListener("abort", abandon);

    try {
      let targetDevice: BridgeDeviceInfo | null = null;
      let targetId = opts.deviceId;

      if (!targetId) {
        const listPromise = waitForControlMessage(
          ws,
          (m) => m.type === "devices",
          opts.openTimeoutMs ?? 5000,
          "Timed out waiting for Bluetooth device list from macOS Bridge.",
        );
        ws.send(JSON.stringify({ type: "list" }));
        const listReply = await listPromise;
        const devices = Array.isArray(listReply.devices)
          ? (listReply.devices as BridgeDeviceInfo[])
          : [];
        if (devices.length === 0) throw noBridgeDevices();
        targetDevice = devices[0];
        targetId = targetDevice.id;
      }

      const openPromise = waitForControlMessage(
        ws,
        (m) => m.type === "opened" || m.type === "closed",
        opts.openTimeoutMs ?? BRIDGE_OPEN_TIMEOUT_MS,
        "Timed out opening earbuds through macOS Bridge.",
      );
      ws.send(JSON.stringify({ type: "open", id: targetId }));
      const opened = await openPromise;
      if (opened.type === "closed") {
        throw new Error(String(opened.reason || "Bluetooth connection closed during setup."));
      }
      if (opened.id !== targetId) {
        throw new Error("macOS Bridge opened a different Bluetooth endpoint. Reconnect and try again.");
      }
      // On affected Huilian Macs the OS can report Handsfree (1) instead
      // of the selected SL_SPP channel (3). Stop before sending a handshake.
      const rfcomm = /^rfcomm:.+:(\d+):[^:]+$/.exec(targetId);
      if (rfcomm && (opened.mode !== "rfcomm" || opened.channel !== Number(rfcomm[1]))) {
        throw new Error("macOS Bridge opened a different RFCOMM channel than the one selected.");
      }

      const mode =
        opened.mode === "ble" || opened.mode === "rfcomm"
          ? opened.mode
          : (targetDevice?.mode ?? "rfcomm");
      const protocol: BridgeDeviceProtocol =
        opened.protocol === "airoha" ||
        opened.protocol === "huilian" ||
        opened.protocol === "spp"
          ? opened.protocol
          : (targetDevice?.protocol ?? "spp");
      const channel =
        typeof opened.channel === "number"
          ? opened.channel
          : (targetDevice?.channel ?? null);
      const baseName =
        typeof opened.name === "string" && opened.name.trim()
          ? opened.name.trim()
          : (targetDevice?.name ?? "AirPods Replica");
      const label =
        mode === "ble"
          ? `${baseName} · macOS Bridge BLE (${protocol === "huilian" ? "StarFun" : "Airoha RACE"})`
          : `${baseName} · macOS Bridge RFCOMM ch ${channel ?? "?"}`;

      const pnpVendorId =
        typeof opened.pnpVendorId === "number"
          ? opened.pnpVendorId
          : (targetDevice?.pnpVendorId ?? null);
      const pnpProductId =
        typeof opened.pnpProductId === "number"
          ? opened.pnpProductId
          : (targetDevice?.pnpProductId ?? null);

      return new LocalBridgeTransport(ws, {
        id: targetId,
        name: label,
        mode,
        protocol,
        channel,
        pnpVendorId,
        pnpProductId,
      }, opts.onNote);
    } catch (e) {
      closeQuietly(ws);
      throw e;
    } finally {
      opts.signal?.removeEventListener("abort", abandon);
    }
  }

  onData(cb: (chunk: Uint8Array) => void): () => void {
    this.dataListeners.add(cb);
    return () => this.dataListeners.delete(cb);
  }

  onDisconnect(cb: () => void): () => void {
    this.discListeners.add(cb);
    return () => this.discListeners.delete(cb);
  }

  async write(data: Uint8Array): Promise<void> {
    if (!this.connected) {
      throw new StudioError("connect2.errLinkLost");
    }
    this.ws.send(data);
  }

  async close(): Promise<void> {
    if (this.closing) return;
    this.closing = true;
    try {
      if (this.ws.readyState === WS_OPEN) {
        this.ws.send(JSON.stringify({ type: "close" }));
      }
    } catch {
      // ignore
    }
    closeQuietly(this.ws);
    this.handleDisconnect();
  }

  private handleDisconnect(): void {
    if (!this._connected) return;
    this._connected = false;
    for (const cb of this.discListeners) cb();
  }
}
