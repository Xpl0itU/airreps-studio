import { afterEach, describe, expect, it, vi } from "vitest";
import {
  BRAVE_WEB_BLUETOOTH_FLAG,
  ConnectError,
  classifyConnectError,
  isChooserDismissal,
} from "./connectGuidance";
import {
  AIROHA_GATT_SERVICE_UUID,
  AIROHA_RACE_SPP_UUID,
  BLE_GATT_CONNECT_TIMEOUT_MS,
  BleTimeoutError,
  HUILIAN_GATT_SERVICE_UUID,
  IOS_GATT_CONNECT_TIMEOUT_MS,
  WebBluetoothRaceTransport,
  WebSerialTransport,
  checkWebSerialSupport,
  findSerialWay,
} from "./transport";
import { DemoSerialPort } from "../testing/serialPort";

const MAC = {
  platform: "MacIntel",
  userAgent: "Mozilla/5.0 (Macintosh; Intel Mac OS X 10_15_7)",
  maxTouchPoints: 0,
};
const IPHONE_BLUEFY = {
  platform: "iPhone",
  userAgent:
    "Mozilla/5.0 (iPhone; CPU iPhone OS 18_7 like Mac OS X) AppleWebKit/605.1.15 (KHTML, like Gecko) Mobile/15E148 Bluefy/3.9.3",
  maxTouchPoints: 5,
};
const WINDOWS = {
  platform: "Win32",
  userAgent: "Mozilla/5.0 (Windows NT 10.0; Win64; x64)",
  maxTouchPoints: 0,
};

async function failure(run: () => Promise<unknown>): Promise<unknown> {
  try {
    await run();
  } catch (e) {
    return e;
  }
  throw new Error("expected the connect attempt to fail");
}

/** A BLE device whose GATT layer behaves as the given overrides say. */
function bleDevice(gatt: {
  connect?: () => Promise<unknown>;
  getPrimaryService?: (uuid: string) => Promise<unknown>;
}) {
  const server: {
    connected: boolean;
    connect: () => Promise<unknown>;
    disconnect: () => void;
    getPrimaryService: (uuid: string) => Promise<unknown>;
  } = {
    connected: true,
    connect: gatt.connect ?? (async () => server),
    disconnect: () => {
      server.connected = false;
    },
    getPrimaryService:
      gatt.getPrimaryService ??
      (async () => {
        throw new Error("Service not found");
      }),
  };
  return {
    name: "AirPods Pro 2",
    gatt: server,
    addEventListener: () => {},
    removeEventListener: () => {},
  };
}

function reusableBleDevice() {
  const rx = {
    startNotifications: vi.fn(async () => {}),
    stopNotifications: vi.fn(async () => {}),
    addEventListener: vi.fn(),
    removeEventListener: vi.fn(),
  };
  const service = { getCharacteristic: async () => rx };
  const device = bleDevice({ getPrimaryService: async () => service });
  const server = device.gatt;
  server.connect = async () => {
    server.connected = true;
    return server;
  };
  vi.stubGlobal("navigator", {
    ...IPHONE_BLUEFY,
    bluetooth: { requestDevice: async () => device },
  });
  return { server, service, rx };
}

describe("connect failures carry their reason", () => {
  afterEach(() => vi.unstubAllGlobals());

  it("keeps the BLE chooser unfiltered with both control services reachable", async () => {
    let options: Record<string, unknown> = {};
    vi.stubGlobal("navigator", {
      ...WINDOWS,
      bluetooth: {
        requestDevice: async (opts: Record<string, unknown>) => {
          options = opts;
          throw new DOMException("User cancelled the requestDevice() chooser.", "NotFoundError");
        },
      },
    });
    const e = await failure(() => WebBluetoothRaceTransport.connect());
    // No `filters`: supported earbuds that advertise no name or service must stay listed.
    expect(options).toEqual({
      acceptAllDevices: true,
      optionalServices: [
        AIROHA_GATT_SERVICE_UUID,
        HUILIAN_GATT_SERVICE_UUID,
        "0000180a-0000-1000-8000-00805f9b34fb",
      ],
    });
    expect(isChooserDismissal(e)).toBe(true);
    expect(classifyConnectError(e)).toBe("picker-dismissed");
  });

  it("notes what kind of row was picked on iPhone, without the device name", async () => {
    for (const [name, note] of [
      ["AirPods Max von Kim", "is named like AirPods"],
      ["Kitchen Speaker", "is not named like AirPods"],
      ["StarFun BLE", "is named like Huilian earbuds"],
      [undefined, "has no name"],
    ] as const) {
      vi.stubGlobal("navigator", {
        ...IPHONE_BLUEFY,
        bluetooth: {
          requestDevice: async () => ({
            name,
            gatt: {
              connected: false,
              connect: async () => {
                throw "2";
              },
              disconnect: () => {},
            },
            addEventListener: () => {},
            removeEventListener: () => {},
          }),
        },
      });
      const e = (await failure(() => WebBluetoothRaceTransport.connect())) as Error;
      expect(classifyConnectError(e)).toBe("ble-connect");
      expect(e.message).toContain(note);
      // The open case first, just taken out second (#60).
      expect(e.message).toMatch(/in the case with the lid open.*Take them out and retry right away/);
      expect(e.message).not.toMatch(/Kim|Kitchen/);
    }
  });

  it("filters the device list to earbuds when asked, and only then", async () => {
    let options: Record<string, unknown> | null = null;
    vi.stubGlobal("navigator", {
      ...IPHONE_BLUEFY,
      bluetooth: {
        requestDevice: async (opts: Record<string, unknown>) => {
          options = opts;
          throw "2";
        },
      },
    });
    const e = await failure(() => WebBluetoothRaceTransport.connect({ scan: "filtered" }));
    expect(options).toEqual({
      filters: [
        { services: [AIROHA_GATT_SERVICE_UUID] },
        { services: [HUILIAN_GATT_SERVICE_UUID] },
        { namePrefix: "AirPods" },
        { namePrefix: "StarFun" },
      ],
      optionalServices: [
        AIROHA_GATT_SERVICE_UUID,
        HUILIAN_GATT_SERVICE_UUID,
        "0000180a-0000-1000-8000-00805f9b34fb",
      ],
    });
    expect(options).not.toHaveProperty("acceptAllDevices");
    expect(classifyConnectError(e)).toBe("ble-nothing-found");
    expect((e as Error).message).toContain("filtered to earbuds");

    await failure(() => WebBluetoothRaceTransport.connect({ scan: "all" }));
    expect(options).toEqual({
      acceptAllDevices: true,
      optionalServices: [
        AIROHA_GATT_SERVICE_UUID,
        HUILIAN_GATT_SERVICE_UUID,
        "0000180a-0000-1000-8000-00805f9b34fb",
      ],
    });
  });

  it("does not mistake Brave's disabled Web Bluetooth for a cancelled chooser", async () => {
    vi.stubGlobal("navigator", {
      ...WINDOWS,
      brave: { isBrave: async () => true },
      bluetooth: {
        requestDevice: async () => {
          throw new DOMException("Web Bluetooth API globally disabled.", "NotFoundError");
        },
      },
    });
    const e = await failure(() => WebBluetoothRaceTransport.connect());
    expect(isChooserDismissal(e)).toBe(false);
    expect(classifyConnectError(e)).toBe("ble-disabled");
  });

  it("names the Brave flag when the browser has no Web Bluetooth at all", async () => {
    vi.stubGlobal("navigator", { ...WINDOWS });
    const e = await failure(() => WebBluetoothRaceTransport.connect());
    expect(e).toBeInstanceOf(ConnectError);
    expect(classifyConnectError(e)).toBe("unsupported");
    expect((e as Error).message).toContain(BRAVE_WEB_BLUETOOTH_FLAG);
  });

  it.each([
    ["timeout", "connect"],
    ["timeout", "discovery"],
    ["timeout", "notifications"],
    ["cancel", "connect"],
    ["cancel", "discovery"],
    ["cancel", "notifications"],
    ["cancel", "settling"],
  ])("keeps a BLE retry alive after %s during %s", async (reason, stage) => {
    vi.useFakeTimers();
    let finish!: () => void;
    const stall = new Promise<void>((resolve) => { finish = resolve; });
    const { server, service, rx } = reusableBleDevice();
    if (stage === "connect") {
      vi.spyOn(server, "connect").mockImplementationOnce(async () => {
        await stall;
        return { ...server }; // The browser can return a different wrapper than device.gatt.
      });
    } else if (stage === "discovery") {
      vi.spyOn(server, "getPrimaryService").mockImplementationOnce(async () => {
        await stall;
        return service;
      });
    } else if (stage === "notifications") {
      rx.startNotifications.mockImplementationOnce(() => stall);
    }
    let retry: WebBluetoothRaceTransport | undefined;
    try {
      const ctrl = new AbortController();
      const secondary = reason === "cancel";
      const first = failure(() => WebBluetoothRaceTransport.connect({
        connectTimeoutMs: 50, discoveryTimeoutMs: 50, secondary, signal: ctrl.signal,
      }));
      await vi.advanceTimersByTimeAsync(secondary ? 10 : 50);
      if (secondary) ctrl.abort();
      const next = WebBluetoothRaceTransport.connect({ secondary });
      await vi.advanceTimersByTimeAsync(120);
      retry = await next;
      expect(await first).toMatchObject({
        message: expect.stringMatching(secondary ? /cancelled/ : /timed out/),
      });
      expect(retry.connected).toBe(true);
      finish();
      await vi.advanceTimersByTimeAsync(0);
      expect(retry.connected).toBe(true);
      expect(rx.stopNotifications).not.toHaveBeenCalled();
      expect(rx.startNotifications).toHaveBeenCalledTimes(stage === "notifications" || stage === "settling" ? 2 : 1);
    } finally {
      await retry?.close();
      vi.useRealTimers();
    }
  });

  it("rejects a link lost during BLE settling and releases it for retry", async () => {
    const { server, rx } = reusableBleDevice();
    vi.useFakeTimers();
    try {
      const first = failure(() => WebBluetoothRaceTransport.connect({ secondary: true }));
      await vi.advanceTimersByTimeAsync(60);
      server.connected = false;
      await vi.advanceTimersByTimeAsync(60);
      expect(classifyConnectError(await first)).toBe("ble-connect");
      expect(rx.removeEventListener).toHaveBeenCalledTimes(1);
      const next = WebBluetoothRaceTransport.connect({ secondary: true });
      await vi.advanceTimersByTimeAsync(120);
      const retry = await next;
      expect(retry.connected).toBe(true);
      await retry.close();
    } finally {
      vi.useRealTimers();
    }
  });

  it.each(["before", "during"])("cleans up a late link established %s a failed retry", async (when) => {
    const { server } = reusableBleDevice();
    let finish!: (value: unknown) => void;
    let failRetry!: (error: Error) => void;
    vi.spyOn(server, "connect")
      .mockImplementationOnce(() => new Promise((resolve) => { finish = resolve; }))
      .mockImplementationOnce(() => new Promise((_, reject) => { failRetry = reject; }));
    vi.useFakeTimers();
    try {
      const first = failure(() => WebBluetoothRaceTransport.connect({ connectTimeoutMs: 50 }));
      await vi.advanceTimersByTimeAsync(50);
      expect(await first).toBeInstanceOf(ConnectError);
      if (when === "before") server.connected = true;
      const retry = failure(() => WebBluetoothRaceTransport.connect());
      await vi.advanceTimersByTimeAsync(0);
      server.connected = true;
      finish(server);
      await vi.advanceTimersByTimeAsync(0);
      expect(server.connected).toBe(true);
      failRetry(new Error("Connection failed"));
      expect(await retry).toBeInstanceOf(ConnectError);
      expect(server.connected).toBe(false);
    } finally {
      vi.useRealTimers();
    }
  });

  it("releases a BLE device on close even if notification shutdown would stall", async () => {
    const { rx } = reusableBleDevice();
    rx.stopNotifications.mockImplementation(() => new Promise(() => {}));
    const first = await WebBluetoothRaceTransport.connect();
    const closing = first.close();
    const retry = await WebBluetoothRaceTransport.connect();
    try {
      await closing;
      await first.close();
      expect(retry.connected).toBe(true);
      expect(rx.removeEventListener).toHaveBeenCalledTimes(1);
    } finally {
      await retry.close();
    }
  });

  it("points a Mac at the Bridge when GATT will not connect, never at another OS", async () => {
    const connect = async () => {
      throw new Error("Connection attempt failed.");
    };
    vi.stubGlobal("navigator", {
      ...MAC,
      bluetooth: { requestDevice: async () => bleDevice({ connect }) },
    });
    const onMac = await failure(() => WebBluetoothRaceTransport.connect());
    expect(classifyConnectError(onMac)).toBe("ble-connect");
    expect((onMac as Error).message).toContain("Connect via macOS Bridge");
    expect((onMac as Error).message).not.toMatch(/Windows|Linux|Android/);

    vi.stubGlobal("navigator", {
      ...WINDOWS,
      bluetooth: { requestDevice: async () => bleDevice({ connect }) },
    });
    const onWindows = await failure(() => WebBluetoothRaceTransport.connect());
    expect(classifyConnectError(onWindows)).toBe("ble-connect");
    expect((onWindows as Error).message).toContain("pairing mode");
    expect((onWindows as Error).message).not.toMatch(/macOS|Bridge/);
  });

  it("turns Bluefy's bare numeric rejection into iOS guidance and keeps the code", async () => {
    vi.stubGlobal("navigator", {
      ...IPHONE_BLUEFY,
      bluetooth: {
        requestDevice: async () => {
          throw "2";
        },
      },
    });
    const e = await failure(() => WebBluetoothRaceTransport.connect());
    expect(classifyConnectError(e)).toBe("ble-nothing-found");
    expect((e as Error).message).toContain("Bluefy code 2");
  });

  it("gives an iPhone longer, because Bluefy refuses everything after a try that ran out of time", async () => {
    vi.useFakeTimers();
    try {
      for (const [host, limit] of [
        [IPHONE_BLUEFY, IOS_GATT_CONNECT_TIMEOUT_MS],
        [WINDOWS, BLE_GATT_CONNECT_TIMEOUT_MS],
      ] as const) {
        vi.stubGlobal("navigator", {
          ...host,
          bluetooth: { requestDevice: async () => bleDevice({ connect: () => new Promise(() => {}) }) },
        });
        let ended: unknown = null;
        void failure(() => WebBluetoothRaceTransport.connect({ secondary: true })).then((e) => (ended = e));
        await vi.advanceTimersByTimeAsync(limit - 1);
        expect(ended).toBeNull();
        await vi.advanceTimersByTimeAsync(1);
        expect(ended).toBeInstanceOf(BleTimeoutError);
        expect(classifyConnectError(ended)).toBe("ble-connect");
      }
    } finally {
      vi.useRealTimers();
    }
  });

  it("goes back to a device that was picked before without opening a list", async () => {
    const { server } = reusableBleDevice();
    const picked: unknown[] = [];
    const first = await WebBluetoothRaceTransport.connect({ onPicked: (d) => picked.push(d) });
    await first.close();
    expect(server.connected).toBe(false);
    const requestDevice = vi.fn();
    vi.stubGlobal("navigator", { ...IPHONE_BLUEFY, bluetooth: { requestDevice } });
    const again = await WebBluetoothRaceTransport.connect({ device: picked[0] as never });
    expect(again.connected).toBe(true);
    expect(requestDevice).not.toHaveBeenCalled();
    await again.close();
  });

  it("tells a device without either control service apart from a stalled discovery", async () => {
    vi.stubGlobal("navigator", {
      ...WINDOWS,
      bluetooth: { requestDevice: async () => bleDevice({}) },
    });
    const missing = await failure(() => WebBluetoothRaceTransport.connect());
    expect(classifyConnectError(missing)).toBe("ble-no-service");
    expect((missing as Error).message).not.toContain("macOS");

    vi.stubGlobal("navigator", {
      ...WINDOWS,
      bluetooth: {
        requestDevice: async () =>
          bleDevice({ getPrimaryService: () => new Promise(() => {}) }),
      },
    });
    const stalled = await failure(() =>
      WebBluetoothRaceTransport.connect({ discoveryTimeoutMs: 30 }),
    );
    expect(classifyConnectError(stalled)).toBe("ble-connect");
  });

  it("asks an iPhone once more on the same link, because Bluefy says \"2\" to everything", async () => {
    const { server, service } = reusableBleDevice();
    const connect = vi.spyOn(server, "connect");
    const notes: string[] = [];
    let asked = 0;
    server.getPrimaryService = async () => {
      // The first round asks for the services of both chips.
      if (++asked <= 2) throw 2;
      return service;
    };
    const back = await WebBluetoothRaceTransport.connect({ onNote: (n) => notes.push(n) });
    expect(connect).toHaveBeenCalledTimes(1);
    expect(notes).toEqual([expect.stringContaining("asking once more")]);
    await back.close();

    asked = 0;
    server.getPrimaryService = async () => {
      asked++;
      throw 2;
    };
    const missing = await failure(() => WebBluetoothRaceTransport.connect());
    expect(asked).toBe(4);
    expect(classifyConnectError(missing)).toBe("ble-no-service");
    expect((missing as Error).message).toContain("The picked device is named like AirPods.");
  });

  it("does not blame a device that went away before it could answer", async () => {
    const device = bleDevice({
      getPrimaryService: async () => {
        device.gatt.connected = false;
        throw new DOMException("GATT Server is disconnected.", "NetworkError");
      },
    });
    vi.stubGlobal("navigator", { ...IPHONE_BLUEFY, bluetooth: { requestDevice: async () => device } });
    const gone = await failure(() => WebBluetoothRaceTransport.connect());
    expect(classifyConnectError(gone)).toBe("ble-connect");
    expect((gone as Error).message).toContain("disconnected during setup");
  });

  it("reports a serial port that will not open, with the macOS cause only on a Mac", async () => {
    const serial = {
      requestPort: async () => ({
        readable: null,
        writable: null,
        open: async () => {
          throw new Error("Failed to open serial port.");
        },
        close: async () => {},
        getInfo: () => ({ bluetoothServiceClassId: AIROHA_RACE_SPP_UUID }),
      }),
    };
    vi.stubGlobal("window", { isSecureContext: true });

    vi.stubGlobal("navigator", { ...MAC, serial });
    const onMac = await failure(() => WebSerialTransport.connect());
    expect(classifyConnectError(onMac)).toBe("port-open");
    expect((onMac as Error).message).toContain("Connect via macOS Bridge");
    expect((onMac as Error).message).not.toMatch(/Windows|Linux|Android/);

    vi.stubGlobal("navigator", { ...WINDOWS, serial });
    const onWindows = await failure(() => WebSerialTransport.connect());
    expect(classifyConnectError(onWindows)).toBe("port-open");
    expect((onWindows as Error).message).toBe(
      `Failed to open serial port. (service: ${AIROHA_RACE_SPP_UUID})`,
    );
  });

  it("classifies a browser without Web Serial as unsupported", async () => {
    vi.stubGlobal("window", { isSecureContext: true });
    vi.stubGlobal("navigator", { ...WINDOWS });
    const e = await failure(() => WebSerialTransport.connect());
    expect(classifyConnectError(e)).toBe("unsupported");
  });
});

/**
 * A Web Serial port that behaves like Chromium's: one object per device, `readable` and
 * `writable` are null once the link dropped, and the port still counts as open until
 * `close()` (third_party/blink/renderer/modules/serial/serial_port.cc).
 */
class FakeSerialPort {
  isOpen = false;
  closes = 0;
  readable: ReadableStream<Uint8Array> | null = null;
  writable: WritableStream<Uint8Array> | null = null;
  private controller: ReadableStreamDefaultController<Uint8Array> | null = null;

  async open(): Promise<void> {
    if (this.isOpen) throw new DOMException("The port is already open.", "InvalidStateError");
    this.isOpen = true;
    this.readable = new ReadableStream<Uint8Array>({
      start: (c) => {
        this.controller = c;
      },
    });
    this.writable = new WritableStream<Uint8Array>();
  }

  async close(): Promise<void> {
    if (!this.isOpen) {
      throw new DOMException("The port is already closed.", "InvalidStateError");
    }
    this.closes++;
    this.isOpen = false;
    this.readable = null;
    this.writable = null;
  }

  /** The earbuds went back in the case or out of range. */
  drop(): void {
    const c = this.controller;
    this.readable = null;
    this.writable = null;
    c?.error(new DOMException("The device has been lost.", "NetworkError"));
  }

  getInfo() {
    return { bluetoothServiceClassId: AIROHA_RACE_SPP_UUID };
  }
}

describe("Web Serial port lifecycle", () => {
  afterEach(() => vi.unstubAllGlobals());

  function stubSerial(port: FakeSerialPort) {
    vi.stubGlobal("window", { isSecureContext: true });
    vi.stubGlobal("navigator", {
      ...WINDOWS,
      serial: { requestPort: async () => port },
    });
  }

  it("lets go of the port when the link drops, so the next connect can open it", async () => {
    const port = new FakeSerialPort();
    stubSerial(port);
    const first = await WebSerialTransport.connect();
    const dropped = new Promise<void>((resolve) => first.onDisconnect(resolve));
    port.drop();
    await dropped;
    expect(port.closes).toBe(1);

    const second = await WebSerialTransport.connect();
    expect(second.connected).toBe(true);
    // Late clean-up of the dropped session must not close the port under the new one.
    await first.close();
    expect(port.isOpen).toBe(true);
    await second.close();
    expect(port.isOpen).toBe(false);
  });

  it("closes a port left open by a drop before opening it again", async () => {
    const port = new FakeSerialPort();
    stubSerial(port);
    await port.open();
    port.drop();
    const transport = await WebSerialTransport.connect();
    expect(port.closes).toBe(1);
    expect(transport.connected).toBe(true);
    await transport.close();
  });

  it("leaves a newer session's port alone when its own close was refused", async () => {
    const port = new FakeSerialPort();
    stubSerial(port);
    const first = await WebSerialTransport.connect();
    const working = port.close.bind(port);
    port.close = async () => {
      throw new Error("port is busy");
    };
    const dropped = new Promise<void>((resolve) => first.onDisconnect(resolve));
    port.drop();
    await dropped;
    port.close = working;
    const second = await WebSerialTransport.connect();
    await first.close();
    expect(port.isOpen).toBe(true);
    await second.close();
  });

  it("closes the port again next time when one close failed outright", async () => {
    const port = new FakeSerialPort();
    stubSerial(port);
    await port.open();
    port.drop();
    const working = port.close.bind(port);
    port.close = () => {
      throw new Error("port is busy");
    };
    await failure(() => WebSerialTransport.connect());
    port.close = working;
    const transport = await WebSerialTransport.connect();
    expect(transport.connected).toBe(true);
    await transport.close();
  });
});

describe("the way back to allowed earbuds", () => {
  afterEach(() => vi.unstubAllGlobals());

  const SPP = "00001101-0000-1000-8000-00805f9b34fb";
  function allow(...ports: DemoSerialPort[]) {
    const requestPort = vi.fn();
    vi.stubGlobal("window", { isSecureContext: true });
    vi.stubGlobal("navigator", { ...WINDOWS, serial: { requestPort, getPorts: async () => ports } });
    return requestPort;
  }

  it("opens the known entry without the device list", async () => {
    const port = new DemoSerialPort(AIROHA_RACE_SPP_UUID, null);
    const requestPort = allow(new DemoSerialPort(SPP, null), port);
    const way = await findSerialWay(AIROHA_RACE_SPP_UUID);
    const { transport, hint } = await way!.open();
    expect(hint).toBe("airoha");
    expect(port.isOpen).toBe(true);
    expect(transport.serviceId).toBe(AIROHA_RACE_SPP_UUID);
    expect(requestPort).not.toHaveBeenCalled();
    await transport.close();
  });

  it("says when the earbuds are somewhere else, instead of blaming the port", async () => {
    const port = new DemoSerialPort(AIROHA_RACE_SPP_UUID, null);
    allow(port);
    port.open = async () => {
      throw new DOMException("Failed to open serial port.", "NetworkError");
    };
    const open = async () => (await findSerialWay(AIROHA_RACE_SPP_UUID))!.open();
    expect(classifyConnectError(await failure(open))).toBe("port-open");
    port.connected = false;
    expect(classifyConnectError(await failure(open))).toBe("earbuds-away");
  });

  it("shows the list instead when it is not clear which earbuds are meant", async () => {
    const [a, b] = [new DemoSerialPort(SPP, null), new DemoSerialPort(SPP, null)];
    allow(a, b);
    expect(await findSerialWay(SPP)).toBeNull();
    // Of two allowed pairs, the one that is connected to this computer is meant.
    a.connected = false;
    expect((await findSerialWay(SPP))?.here()).toBe(true);
    allow();
    expect(await findSerialWay(SPP)).toBeNull();
  });

  it("does not trust the list of a Firefox that ignores Studio's filter", () => {
    vi.stubGlobal("window", { isSecureContext: true });
    const firefox = (version: number) => ({
      userAgent: `Mozilla/5.0 (Windows NT 10.0; Win64; x64; rv:${version}.0) Gecko/20100101 Firefox/${version}.0`,
      platform: "Win32",
      serial: {},
    });
    vi.stubGlobal("navigator", firefox(152));
    expect(checkWebSerialSupport()).toEqual({ supported: false, reason: { key: "connect2.firefoxTooOld" } });
    // Without Web Serial the way out is the same: another browser.
    vi.stubGlobal("navigator", { ...firefox(149), serial: undefined });
    expect(checkWebSerialSupport()).toEqual({ supported: false, reason: { key: "connect2.firefoxTooOld" } });
    vi.stubGlobal("navigator", firefox(156));
    expect(checkWebSerialSupport().supported).toBe(true);
  });
});
