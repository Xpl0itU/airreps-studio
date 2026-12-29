import { readFileSync } from "node:fs";
import { afterEach, describe, expect, it, vi } from "vitest";
import {
  BRIDGE_VERSION,
  BridgeUnavailableError,
  isBridgeOutdated,
  LOCAL_BRIDGE_INSTALL_CMD,
  LocalBridgeTransport,
  localAccess,
  noBridgeDevices,
  probeLocalBridge,
  type WebSocketLike,
} from "./bridge";

class FakeWebSocket implements WebSocketLike {
  binaryType = "arraybuffer";
  readyState = 0;
  onopen: ((ev: Event) => void) | null = null;
  onmessage: ((ev: MessageEvent) => void) | null = null;
  onerror: ((ev: Event) => void) | null = null;
  onclose: ((ev: CloseEvent) => void) | null = null;
  sent: Array<string | Uint8Array> = [];
  closed = false;

  constructor(private readonly handler: (ws: FakeWebSocket, data: string | Uint8Array) => void) {}

  triggerOpen(): void {
    this.readyState = 1;
    this.onopen?.(new Event("open"));
  }

  triggerError(): void {
    this.readyState = 3;
    this.onerror?.(new Event("error"));
  }

  emitJSON(obj: Record<string, unknown>): void {
    this.onmessage?.({ data: JSON.stringify(obj) } as MessageEvent);
  }

  emitBytes(bytes: Uint8Array): void {
    const ab = bytes.buffer.slice(bytes.byteOffset, bytes.byteOffset + bytes.byteLength);
    this.onmessage?.({ data: ab } as MessageEvent);
  }

  send(data: string | ArrayBuffer | Uint8Array): void {
    const item =
      typeof data === "string"
        ? data
        : data instanceof Uint8Array
          ? data.slice()
          : new Uint8Array(data).slice();
    this.sent.push(item);
    this.handler(this, item);
  }

  close(): void {
    if (this.closed) return;
    this.closed = true;
    this.readyState = 3;
    this.onclose?.({} as CloseEvent);
  }
}

it("keeps the documented macOS Bridge command in sync with Studio", () => {
  const guide = readFileSync("bridge/macos/README.md", "utf8");
  expect(guide).toContain(LOCAL_BRIDGE_INSTALL_CMD);
});

// The page joins runs of spaces when the command is selected by hand, and shasum then said
// "no properly formatted SHA checksum lines found" (AR-TCQ58B).
it("has a Terminal command that survives being copied by hand", () => {
  expect(LOCAL_BRIDGE_INSTALL_CMD).not.toMatch(/\s{2,}|\n/);
  expect(LOCAL_BRIDGE_INSTALL_CMD).toContain(' *$bridge" | shasum -a 256 -c -');
});

it("offers the Bridge version the Swift source is at, and spots an older running one", () => {
  const swift = readFileSync("bridge/macos/AirRepsBridge.swift", "utf8");
  expect(swift).toContain(`let BRIDGE_VERSION = "${BRIDGE_VERSION}"`);
  expect(LOCAL_BRIDGE_INSTALL_CMD).toContain(`/bridge-v${BRIDGE_VERSION}/`);
  // The versions seen in AR-RSH9D8, AR-EHSZ8K (1.10.4) and AR-QGMJ77, AR-SCJP5E (1.12.3).
  for (const old of ["1.10.4", "1.12.3", "1.14.0", "0.99.99"]) {
    expect(isBridgeOutdated(old), old).toBe(true);
  }
  for (const fine of [BRIDGE_VERSION, "1.14.1", "2.0.0", "unknown", ""]) {
    expect(isBridgeOutdated(fine), fine).toBe(false);
  }
  // It connects as well as the newest, so nobody has to replace it before it finds nothing.
  expect(isBridgeOutdated("1.14.1", "handshake")).toBe(false);
  expect(isBridgeOutdated("1.14.1", "bridge-no-devices")).toBe(true);
  expect(isBridgeOutdated(BRIDGE_VERSION, "bridge-no-devices")).toBe(false);
});

describe("what stands between the page and the Bridge", () => {
  afterEach(() => vi.unstubAllGlobals());

  const permissions = (states: Record<string, PermissionState>) => ({
    query: async ({ name }: { name: string }) => {
      if (!(name in states)) throw new TypeError(`'${name}' is not a valid enum value`);
      return { state: states[name] } as PermissionStatus;
    },
  });

  it("asks for Chrome's permission by its new and its old name", async () => {
    expect(await localAccess(permissions({ "loopback-network": "prompt" }))).toBe("prompt");
    expect(await localAccess(permissions({ "local-network-access": "denied" }))).toBe("denied");
    // Older Chrome, Safari and Firefox have no such rule.
    expect(await localAccess(permissions({}))).toBe("unsupported");
    expect(await localAccess(undefined)).toBe("unsupported");
  });

  it("tells a blocked page from a Bridge that is not running", async () => {
    const refused = () => {
      const ws = new FakeWebSocket(() => {});
      queueMicrotask(() => ws.triggerError());
      return ws;
    };
    const reason = () => probeLocalBridge({ wsFactory: refused }).catch((e: { reason: string }) => e.reason);
    expect(await reason()).toBe("bridge-not-running");
    vi.stubGlobal("navigator", { permissions: permissions({ "loopback-network": "denied" }) });
    expect(await reason()).toBe("bridge-blocked");
    vi.stubGlobal("navigator", { permissions: permissions({ "loopback-network": "granted" }) });
    expect(await reason()).toBe("bridge-not-running");
  });

  it("knows a Bridge without Bluetooth from one without earbuds, once the Bridge says so", async () => {
    const answering = (extra: Record<string, unknown>) => () => {
      const ws = new FakeWebSocket((sock) => sock.emitJSON({ type: "devices", version: "9.9.9", devices: [], ...extra }));
      queueMicrotask(() => ws.triggerOpen());
      return ws;
    };
    for (const [extra, state, reason] of [
      [{}, "unknown", "bridge-no-devices"],
      [{ bluetoothState: "on" }, "on", "bridge-no-devices"],
      [{ bluetoothState: "off" }, "off", "bridge-no-bluetooth"],
      [{ bluetoothState: "unauthorized" }, "unauthorized", "bridge-no-bluetooth"],
      [{ bluetoothState: "something new" }, "unknown", "bridge-no-devices"],
      [{ bluetoothState: "on", away: 0, noEntry: 0 }, "on", "bridge-no-devices"],
      [{ bluetoothState: "on", away: 1, noEntry: 0 }, "on", "earbuds-away"],
      // A speaker plays, and the earbuds are with the iPhone.
      [{ bluetoothState: "on", away: 1, noEntry: 1 }, "on", "earbuds-away"],
      [{ bluetoothState: "on", away: 0, noEntry: 1 }, "on", "bridge-no-entry"],
      [{ bluetoothState: "unauthorized", away: 1, noEntry: 1 }, "unauthorized", "bridge-no-bluetooth"],
      [{ bluetoothState: "on", away: "x", noEntry: null }, "on", "bridge-no-devices"],
    ] as const) {
      const probe = await probeLocalBridge({ wsFactory: answering(extra) });
      expect(probe.bluetooth).toBe(state);
      expect(noBridgeDevices(probe).reason).toBe(reason);
    }
  });
});

describe("a slow Bridge", () => {
  afterEach(() => void vi.useRealTimers());

  /** Answers each `open` after the given time; `null` never does. */
  function slowBridge(answers: Array<number | null>) {
    const sockets: FakeWebSocket[] = [];
    const wsFactory = () => {
      const answer = answers[sockets.length];
      const ws = new FakeWebSocket((sock, raw) => {
        if (typeof raw !== "string" || JSON.parse(raw).type !== "open" || answer === null) return;
        setTimeout(
          () => sock.emitJSON({ type: "opened", id: "rfcomm:pair:3:spp", name: "Earbuds", mode: "rfcomm", protocol: "spp", channel: 3 }),
          answer,
        );
      });
      sockets.push(ws);
      queueMicrotask(() => ws.triggerOpen());
      return ws;
    };
    return { sockets, wsFactory };
  }

  it("waits for earbuds that need 18 seconds to wake up", async () => {
    vi.useFakeTimers();
    const { sockets, wsFactory } = slowBridge([18_000]);
    const opening = LocalBridgeTransport.connect({ deviceId: "rfcomm:pair:3:spp", wsFactory });
    await vi.advanceTimersByTimeAsync(18_000);
    expect((await opening).connected).toBe(true);
    expect(sockets).toHaveLength(1);
  });

  it("tries once more by itself, because the second try is the one that works in the reports", async () => {
    vi.useFakeTimers();
    const { sockets, wsFactory } = slowBridge([null, 300]);
    const onNote = vi.fn();
    const opening = LocalBridgeTransport.connect({ deviceId: "rfcomm:pair:3:spp", wsFactory, onNote });
    await vi.advanceTimersByTimeAsync(27_000);
    expect((await opening).connected).toBe(true);
    expect(sockets[0].closed).toBe(true);
    expect(onNote).toHaveBeenCalledTimes(1);
  });

  it("does not go on trying for ever, or after Cancel", async () => {
    vi.useFakeTimers();
    const silent = slowBridge([null, null, null]);
    const failed = LocalBridgeTransport.connect({ deviceId: "a", wsFactory: silent.wsFactory }).catch((e: unknown) => e);
    await vi.advanceTimersByTimeAsync(120_000);
    expect(await failed).toBeInstanceOf(Error);
    expect(silent.sockets).toHaveLength(2);

    const cancelled = slowBridge([null, null]);
    const abort = new AbortController();
    const stopped = LocalBridgeTransport.connect({ deviceId: "a", wsFactory: cancelled.wsFactory, signal: abort.signal }).catch((e: unknown) => e);
    await vi.advanceTimersByTimeAsync(1_000);
    abort.abort();
    await vi.advanceTimersByTimeAsync(120_000);
    expect(await stopped).toBeInstanceOf(Error);
    expect(cancelled.sockets).toHaveLength(1);
    expect(cancelled.sockets[0].closed).toBe(true);
  });

  it("says once that the earbuds are gone, notes why, and closes its end", async () => {
    const { sockets, wsFactory } = slowBridge([0]);
    const onNote = vi.fn();
    const transport = await LocalBridgeTransport.connect({ deviceId: "rfcomm:pair:3:spp", wsFactory, onNote });
    const gone = vi.fn();
    transport.onDisconnect(gone);
    sockets[0].emitJSON({ type: "error", message: "write failed" });
    expect(transport.connected).toBe(true);
    sockets[0].emitJSON({ type: "closed", reason: "RFCOMM channel closed" });
    sockets[0].emitJSON({ type: "closed", reason: "RFCOMM channel closed" });
    expect(gone).toHaveBeenCalledTimes(1);
    expect(transport.connected).toBe(false);
    expect(sockets[0].closed).toBe(true);
    expect(onNote.mock.calls.flat()).toEqual(["write failed", "closed: RFCOMM channel closed", "closed: RFCOMM channel closed"]);
  });
});

describe("LocalBridgeTransport", () => {
  it("throws BridgeUnavailableError when the local bridge is not running", async () => {
    const factory = () => {
      const ws = new FakeWebSocket(() => {});
      queueMicrotask(() => ws.triggerError());
      return ws;
    };
    await expect(
      probeLocalBridge({ wsFactory: factory, connectTimeoutMs: 200 }),
    ).rejects.toBeInstanceOf(BridgeUnavailableError);
  });

  it("lists CoreBluetooth BLE and raw-SDP RFCOMM devices from the bridge", async () => {
    const factory = () => {
      const ws = new FakeWebSocket((sock, raw) => {
        if (typeof raw === "string" && JSON.parse(raw).type === "list") {
          sock.emitJSON({
            type: "devices",
            version: "1.5.1",
            devices: [
              {
                id: "rfcomm:AA:BB:CC:DD:EE:FF:3:spp",
                name: "AirPods Pro",
                mode: "rfcomm",
                protocol: "spp",
                channel: 3,
                address: "AA:BB:CC:DD:EE:FF",
                detail: "IOBluetooth RFCOMM ch 3 (SL_SPP)",
                connected: true,
              },
              {
                id: "ble:11111111-2222-3333-4444-555555555555:airoha",
                name: "AirPods Pro",
                mode: "ble",
                protocol: "airoha",
                channel: null,
                address: "11111111-2222-3333-4444-555555555555",
                detail: "CoreBluetooth BLE GATT (Airoha RACE)",
                connected: true,
              },
            ],
          });
        }
      });
      queueMicrotask(() => ws.triggerOpen());
      return ws;
    };

    const res = await probeLocalBridge({ wsFactory: factory });
    expect(res.version).toBe("1.5.1");
    expect(res.devices).toHaveLength(2);
    expect(res.devices[0].channel).toBe(3);
    expect(res.devices[1].mode).toBe("ble");
  });

  it("opens an RFCOMM ch 3 device and relays binary frames bidirectionally", async () => {
    let sockRef: FakeWebSocket | null = null;
    const factory = () => {
      const ws = new FakeWebSocket((sock, raw) => {
        if (typeof raw === "string") {
          const msg = JSON.parse(raw);
          if (msg.type === "open") {
            sock.emitJSON({
              type: "opened",
              id: msg.id,
              name: "AirPods Pro",
              mode: "rfcomm",
              protocol: "spp",
              channel: 3,
              mtu: 666,
            });
          }
        } else {
          // Echo binary frame back with leading byte flipped
          const out = raw.slice();
          out[0] ^= 0x01;
          sock.emitBytes(out);
        }
      });
      sockRef = ws;
      queueMicrotask(() => ws.triggerOpen());
      return ws;
    };

    const t = await LocalBridgeTransport.connect({
      deviceId: "rfcomm:AA:BB:CC:DD:EE:FF:3:spp",
      wsFactory: factory,
    });
    expect(t.kind).toBe("bridge");
    expect(t.mode).toBe("rfcomm");
    expect(t.channel).toBe(3);
    expect(t.protocol).toBe("spp");

    const received: Uint8Array[] = [];
    t.onData((chunk) => received.push(chunk));
    await t.write(new Uint8Array([0xc0, 0x01, 0x00]));
    await new Promise((r) => setTimeout(r, 15));
    expect(received).toHaveLength(1);
    expect(Array.from(received[0])).toEqual([0xc1, 0x01, 0x00]);

    let disconnected = false;
    t.onDisconnect(() => {
      disconnected = true;
    });
    sockRef!.emitJSON({ type: "closed", reason: "buds disconnected" });
    expect(disconnected).toBe(true);
    expect(t.connected).toBe(false);
  });

  it.each(["airoha", "huilian"])("opens the selected BLE endpoint for %s", async (protocol) => {
    const deviceId = `ble:11111111-2222-3333-4444-555555555555:${protocol}`;
    const socket = new FakeWebSocket((ws, raw) => {
      if (typeof raw === "string" && JSON.parse(raw).type === "open") {
        ws.emitJSON({ type: "opened", id: deviceId, mode: "ble", protocol, mtu: 180 });
      }
    });
    const opening = LocalBridgeTransport.connect({ deviceId, wsFactory: () => socket });
    socket.triggerOpen();
    const bridge = await opening;
    expect(bridge).toMatchObject({ deviceId, mode: "ble", protocol, connected: true });
    await bridge.close();
    expect(socket.closed).toBe(true);
  });

  it.each([
    [{ type: "closed", reason: "Dropped during discovery" }, /dropped during discovery/i],
    [{ type: "opened", id: "ble:other:airoha" }, /different Bluetooth endpoint/],
    [{ type: "opened", mode: "rfcomm", channel: 1 }, /different RFCOMM channel/],
  ] as const)("closes the socket before any handshake on %j", async (reply, message) => {
    const deviceId = "rfcomm:AA:BB:CC:DD:EE:FF:3:spp";
    const socket = new FakeWebSocket((ws) => ws.emitJSON({ id: deviceId, ...reply }));
    const opening = LocalBridgeTransport.connect({ deviceId, wsFactory: () => socket });
    socket.triggerOpen();
    await expect(opening).rejects.toThrow(message);
    expect(socket.closed).toBe(true);
    expect(socket.sent).toEqual([JSON.stringify({ type: "open", id: deviceId })]);
  });

  it("fails cleanly if bridge reports zero connected earbuds", async () => {
    const factory = () => {
      const ws = new FakeWebSocket((sock, raw) => {
        if (typeof raw === "string" && JSON.parse(raw).type === "list") {
          sock.emitJSON({ type: "devices", version: "1.5.1", devices: [] });
        }
      });
      queueMicrotask(() => ws.triggerOpen());
      return ws;
    };
    await expect(
      LocalBridgeTransport.connect({ wsFactory: factory }),
    ).rejects.toThrow(/no connected AirPods replicas/i);
  });
});
