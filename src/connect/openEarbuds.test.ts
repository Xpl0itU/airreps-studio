import { afterEach, beforeEach, describe, expect, it, vi } from "vitest";
import { BluetrumDemoTransport } from "../lib/demo/bluetrum";
import { classifyConnectError } from "../lib/connectGuidance";
import { HrDemoTransport } from "../lib/demo/hr";
import { HuilianDemoTransport } from "../lib/demo/huilian";
import type { ByteTransport } from "../lib/race";
import { AIROHA_GATT_SERVICE_UUID, AIROHA_RACE_SPP_UUID, type BleDevice } from "../lib/transport";
import { DemoTransport } from "../lib/demo/airoha";
import type { Chipset } from "../session";
import { DemoSerialPort } from "../testing/serialPort";
import { formatAutoHandshakeError, openEarbuds, type OpenHooks, type OpenTrace } from "./openEarbuds";

const SPP = "00001101-0000-1000-8000-00805f9b34fb";

const EARBUDS: Record<Chipset, { service: string; make(): ByteTransport }> = {
  yfy: { service: AIROHA_RACE_SPP_UUID, make: () => new DemoTransport("865.8") },
  huilian: { service: SPP, make: () => new HuilianDemoTransport({ customEq: true }) },
  hr: { service: SPP, make: () => new HrDemoTransport() },
  bluetrum: { service: SPP, make: () => new BluetrumDemoTransport() },
};
const CHIPSETS = Object.keys(EARBUDS) as Chipset[];

const hooks = (over: Partial<OpenHooks> = {}): OpenHooks => ({
  onLog: () => {},
  onStage: () => {},
  onBlePicked: () => {},
  onNote: () => {},
  ...over,
});

describe("openEarbuds", () => {
  beforeEach(() => {
    vi.useFakeTimers();
    vi.stubGlobal("window", { isSecureContext: true, location: { search: "" }, addEventListener() {} });
  });
  afterEach(() => {
    vi.useRealTimers();
    vi.unstubAllGlobals();
  });

  /** One attempt over the given port, with the waiting skipped. */
  async function open(port: DemoSerialPort, over: Partial<OpenHooks> = {}) {
    vi.stubGlobal("navigator", {
      platform: "Win32",
      userAgent: "Mozilla/5.0 (Windows NT 10.0; Win64; x64)",
      maxTouchPoints: 0,
      serial: { requestPort: async () => port },
    });
    const trace: OpenTrace = { linkOpened: false };
    let done = false;
    const result = openEarbuds({ id: 1, kind: "webserial" }, hooks(over), trace)
      .then(
        (opened) => ({ opened, error: null }),
        (error: unknown) => ({ opened: null, error }),
      )
      .finally(() => {
        done = true;
      });
    for (let i = 0; i < 2_000 && !done; i++) await vi.advanceTimersByTimeAsync(100);
    return { ...(await result), trace };
  }

  it.each(CHIPSETS)("connects %s earbuds and remembers the entry that answered", async (chip) => {
    const { service, make } = EARBUDS[chip];
    const port = new DemoSerialPort(service, make());
    const { opened, error, trace } = await open(port);
    expect(error).toBeNull();
    expect(opened?.session.chipset).toBe(chip);
    expect(opened?.service).toBe(service);
    expect(opened?.transport.connected).toBe(true);
    expect(trace.linkOpened).toBe(true);
    await opened?.transport.close();
  });

  it.each(CHIPSETS)("never calls %s earbuds connected when the link drops while reading them", async (chip) => {
    const { service, make } = EARBUDS[chip];
    const whole = new DemoSerialPort(service, make());
    await (await open(whole)).opened?.transport.close();
    // Early, in the middle, and with the very last question: the clients shrug that one off.
    for (const dropAfter of [1, Math.ceil(whole.writes / 2), whole.writes]) {
      const port = new DemoSerialPort(service, make(), dropAfter);
      const { opened, error } = await open(port);
      expect(opened, `write ${dropAfter} of ${whole.writes}`).toBeNull();
      expect(classifyConnectError(error, true), `write ${dropAfter}`).toBe("link-dropped");
      expect(port.isOpen, `write ${dropAfter}`).toBe(false);
    }
  });

  it("still says that nobody answered when the link holds", async () => {
    const port = new DemoSerialPort(SPP, null);
    const { error, trace } = await open(port);
    expect(classifyConnectError(error, true)).toBe("handshake");
    expect(trace.serialEntry).toBe("spp");
    expect(port.isOpen).toBe(false);
  });

  it("notes the way in and the time it took, for reports", async () => {
    const onNote = vi.fn();
    const { opened } = await open(new DemoSerialPort(AIROHA_RACE_SPP_UUID, new DemoTransport("865.8")), { onNote });
    expect(onNote).toHaveBeenCalledWith("connect.opened", expect.stringMatching(/^serial airoha entry after \d+ ms$/));
    await opened?.transport.close();
  });

  it("opens the port only after an earlier attempt has let go of it", async () => {
    const port = new DemoSerialPort(AIROHA_RACE_SPP_UUID, new DemoTransport("865.8"));
    let letGo = () => {};
    const free = new Promise<void>((done) => (letGo = done));
    const stages: string[] = [];
    const attempt = open(port, { free, onStage: (s) => stages.push(s) });
    await vi.advanceTimersByTimeAsync(5_000);
    // The list is closed and the owner sees that Studio is on it, but the port is not touched yet.
    expect(stages).toEqual(["choosing", "opening"]);
    expect(port.isOpen).toBe(false);
    letGo();
    const { opened, error } = await attempt;
    expect(error).toBeNull();
    await opened?.transport.close();
  });

  it("does not open anything when it was called off while waiting", async () => {
    const abort = new AbortController();
    const port = new DemoSerialPort(AIROHA_RACE_SPP_UUID, new DemoTransport("865.8"));
    const free = new Promise<void>((done) => setTimeout(done, 2_000));
    const attempt = open(port, { free, signal: abort.signal });
    await vi.advanceTimersByTimeAsync(500);
    abort.abort();
    const { opened, error } = await attempt;
    expect(opened).toBeNull();
    expect(error).not.toBeNull();
    expect(port.isOpen).toBe(false);
    expect(port.writes).toBe(0);
  });

  it("lets go of the port when the owner cancels", async () => {
    const abort = new AbortController();
    const port = new DemoSerialPort(SPP, null);
    const attempt = open(port, { signal: abort.signal, onStage: (s) => s === "reading" && abort.abort() });
    expect((await attempt).error).not.toBeNull();
    expect(port.isOpen).toBe(false);
  });
});

describe("the Airoha entry over Bluetooth LE", () => {
  beforeEach(() => vi.useFakeTimers());
  afterEach(() => {
    vi.useRealTimers();
    vi.unstubAllGlobals();
  });

  /** One attempt with earbuds behind that entry; `null` answers nothing. */
  async function open(earbuds: ByteTransport | null, platform: "iPhone" | "Win32") {
    vi.stubGlobal("window", { isSecureContext: true, location: { search: "" }, addEventListener() {} });
    vi.stubGlobal("navigator", { platform, userAgent: platform === "iPhone" ? "iPhone Bluefy/3.9.3" : "Windows NT 10.0", maxTouchPoints: 0, bluetooth: {} });
    const sent: string[] = [];
    let heard = (_: Event) => {};
    earbuds?.onData((chunk) => heard({ target: { value: new DataView(new Uint8Array(chunk).buffer) } } as unknown as Event));
    const channel = {
      properties: { write: true, notify: true },
      writeValueWithResponse: async (data: BufferSource) => {
        const bytes = new Uint8Array(data as ArrayBuffer);
        sent.push(new TextDecoder("latin1").decode(bytes));
        await earbuds?.write(bytes);
      },
      startNotifications: async () => {},
      stopNotifications: async () => {},
      addEventListener: (_: string, cb: (e: Event) => void) => void (heard = cb),
      removeEventListener: () => {},
    };
    const server = {
      connected: true,
      connect: async () => server,
      disconnect: () => void (server.connected = false),
      getPrimaryService: async (uuid: string) => {
        if (uuid !== AIROHA_GATT_SERVICE_UUID) throw new Error("Service not found");
        return { getCharacteristic: async () => channel };
      },
    };
    const device = { name: "AirPods Pro", gatt: server, addEventListener() {}, removeEventListener() {} } as unknown as BleDevice;
    const notes: string[] = [];
    let done = false;
    const result = openEarbuds({ id: 1, kind: "webbluetooth", device }, hooks({ onNote: (_, text) => notes.push(text) }), { linkOpened: false })
      .then(
        (opened) => ({ opened, error: null }),
        (error: unknown) => ({ opened: null, error }),
      )
      .finally(() => (done = true));
    for (let i = 0; i < 2_000 && !done; i++) await vi.advanceTimersByTimeAsync(100);
    return { ...(await result), sent, notes };
  }

  it("asks for HR on an iPhone when nothing answers as TigerBuilder", async () => {
    const { opened, error } = await open(new HrDemoTransport(), "iPhone");
    expect(error).toBeNull();
    expect(opened?.session).toMatchObject({ chipset: "hr", kind: "webbluetooth" });
    await opened?.transport.close();
  });

  it("still finds TigerBuilder earbuds there first", async () => {
    const { opened, sent } = await open(new DemoTransport("865.8"), "iPhone");
    expect(opened?.session.chipset).toBe("yfy");
    expect(sent.join("")).not.toContain("AT+");
    await opened?.transport.close();
  });

  it("says that nobody answered, and notes whether the entry is dead", async () => {
    const { error, notes } = await open(null, "iPhone");
    expect(classifyConnectError(error, true)).toBe("handshake");
    expect(notes).toContain("The Airoha entry stays silent.");
  });

  it("does not ask for HR anywhere else, where serial is the way in", async () => {
    const { error, sent } = await open(null, "Win32");
    expect(classifyConnectError(error, true)).toBe("handshake");
    expect(sent.join("")).not.toContain("AT+");
  });
});

describe("formatAutoHandshakeError", () => {
  it("adds macOS IOBluetooth SL_SPP guidance when an SPP handshake times out on macOS", () => {
    const msg = formatAutoHandshakeError(
      "spp",
      ["Huilian (StarFun): Timeout waiting for Huilian response 0x1"],
      true,
    );
    expect(msg).toContain("IOBluetooth");
    expect(msg).toContain("SL_SPP");
    expect(msg).toContain("channel 1 / Handsfree instead of channel 3");
    expect(msg).toContain("Timeout waiting for Huilian response 0x1");
    // The way out on a Mac is the Bridge, not another operating system.
    expect(msg).toContain("Connect via macOS Bridge");
    expect(msg).not.toMatch(/Windows|Linux|Android/);
  });

  it("names all four families it tried", () => {
    const msg = formatAutoHandshakeError("spp", [], false);
    for (const family of ["TigerBuilder", "Huilian", "HR", "Bluetrum"]) expect(msg).toContain(family);
  });

  it("omits macOS SL_SPP note on non-macOS hosts or Airoha ports", () => {
    const winSpp = formatAutoHandshakeError("spp", ["timeout"], false);
    expect(winSpp).not.toContain("SL_SPP");

    const macAiroha = formatAutoHandshakeError("airoha", ["timeout"], true);
    expect(macAiroha).not.toContain("SL_SPP");
  });
});
