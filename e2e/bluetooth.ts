import type { BrowserContext, Page } from "playwright-core";

const CHROME = "AppleWebKit/537.36 (KHTML, like Gecko) Chrome/147.0.0.0 Safari/537.36";
export const DEVICES = {
  windows: { platform: "Win32", userAgent: `Mozilla/5.0 (Windows NT 10.0; Win64; x64) ${CHROME}`, serial: true },
  mac: { platform: "MacIntel", userAgent: `Mozilla/5.0 (Macintosh; Intel Mac OS X 10_15_7) ${CHROME}`, serial: true },
  android: { platform: "Linux armv81", userAgent: `Mozilla/5.0 (Linux; Android 10; K) ${CHROME}`, serial: true },
  /** An Android browser that only has Bluetooth LE. */
  androidBle: { platform: "Linux armv81", userAgent: `Mozilla/5.0 (Linux; Android 10; K) ${CHROME}`, serial: false },
  iphone: {
    platform: "iPhone",
    userAgent:
      "Mozilla/5.0 (iPhone; CPU iPhone OS 18_1 like Mac OS X) AppleWebKit/605.1.15 (KHTML, like Gecko) Mobile/15E148 Bluefy",
    serial: false,
  },
  iphoneSafari: {
    platform: "iPhone",
    userAgent:
      "Mozilla/5.0 (iPhone; CPU iPhone OS 18_1 like Mac OS X) AppleWebKit/605.1.15 (KHTML, like Gecko) Version/18.1 Mobile/15E148 Safari/604.1",
    serial: false,
    bluetooth: false,
  },
  firefox: {
    platform: "Win32",
    userAgent: "Mozilla/5.0 (Windows NT 10.0; Win64; x64; rv:149.0) Gecko/20100101 Firefox/149.0",
    serial: false,
    bluetooth: false,
  },
} as const;

interface Device {
  platform: string;
  userAgent: string;
  serial: boolean;
  bluetooth?: boolean;
}

export interface FakeBluetooth {
  device: keyof typeof DEVICES;
  /**
   * What happens to the browser's list: the earbuds get picked, somebody closes it, it never opens,
   * or the browser ends it with an error of its own.
   */
  list?: "pick" | "close" | "never-opens" | "breaks";
  /** Which entry of the earbuds is in the serial list. */
  entry?: "airoha" | "spp";
  /** Earbuds with a chip Studio doesn't know: the link opens and nothing answers. */
  silent?: boolean;
  /** What the earbuds call their firmware. */
  firmware?: string;
  /** What they hold under a key. Every other key gets the name of the firmware. */
  stored?: Record<number, number[]>;
  /**
   * Answers what this stand-in has no answer for: the name of a function in the page, set up with
   * `exposeFunction()`, that gets a command and returns what the earbuds send back.
   */
  earbuds?: string;
  /** That function answers every command, also those the stand-in has an answer for. */
  wholePair?: boolean;
  /** The link breaks at this write, counted from opening the port. */
  dropAt?: number;
  /** What the earbuds do with a Bluetooth LE connection. */
  gatt?: "answers" | "refuses" | "hangs";
  /** Mac: whether the AirReps Bridge runs, and what the browser says about reaching it. */
  bridge?: boolean;
  /** The first channel opens and stays silent, as on HR earbuds. Otherwise it can't be opened. */
  mute?: boolean;
  /** Other earbuds are connected to the Mac as well. */
  twoPairs?: boolean;
  localAccess?: "granted" | "denied" | "prompt";
}

/** What the page's stand-in for Bluetooth counts and lets a test do. */
interface Fake {
  /** Times the browser was asked for its device list. */
  lists: number;
  opens: number;
  /** The Bridge entries that were opened. */
  bridged: string[];
  /** How long the list stays open. */
  listMs: number;
  /** Time the browser takes to open a serial port. */
  openMs: number;
  /** The browser is on its way to the earbuds. */
  trying: boolean;
  /** A pair the Mac is no longer connected to. */
  gone: string;
  /** Put the earbuds back into the case. */
  drop(): void;
  /** Whether the computer can still reach them. */
  here: boolean;
  list: FakeBluetooth["list"];
  gatt: FakeBluetooth["gatt"];
  bridge: boolean;
}

type FakeWindow = { fake: Fake };

export const fake = {
  lists: (page: Page) => page.evaluate(() => (window as unknown as FakeWindow).fake.lists),
  opens: (page: Page) => page.evaluate(() => (window as unknown as FakeWindow).fake.opens),
  bridged: (page: Page) => page.evaluate(() => (window as unknown as FakeWindow).fake.bridged),
  drop: (page: Page) => page.evaluate(() => (window as unknown as FakeWindow).fake.drop()),
  set: (page: Page, change: Partial<Omit<Fake, "lists" | "opens" | "bridged" | "trying" | "drop">>) =>
    page.evaluate((c) => void Object.assign((window as unknown as FakeWindow).fake, c), change),
};

/** Options for `openStudio()`: this device, with TigerBuilder earbuds that answer the first questions. */
export function withBluetooth(opts: FakeBluetooth) {
  const { platform, userAgent, serial, bluetooth = true } = DEVICES[opts.device] as Device;
  return {
    userAgent,
    init: (context: BrowserContext) => context.addInitScript(install, { ...opts, platform, serial, bluetooth }),
  };
}

/** Runs inside the page, so it can't use anything from this file. */
function install(o: FakeBluetooth & Omit<Device, "userAgent">) {
  const SERVICE =
    o.entry === "spp" ? "00001101-0000-1000-8000-00805f9b34fb" : "00000000-0000-0000-0099-aabbccddeeff";
  const wait = (ms: number) => new Promise((r) => setTimeout(r, ms));
  const lost = () => new DOMException("The device has been lost.", "NetworkError");
  const answer = (cmd: number, payload: ArrayLike<number>) =>
    new Uint8Array([5, 0x5b, payload.length + 2, 0, cmd & 255, cmd >> 8, ...Array.from(payload)]);
  // prettier-ignore
  const SETTINGS = [0x0a,1,0,0,2,1,2,2,1,2,0x50,0,1,1,1,1,1,0x4b,0x4b,0x20,1,0,1,1,0,0,0,0xff,1,1,0,0x28,0x28,1,0x10,0,1,0];
  const reply = (d: Uint8Array): Uint8Array | null => {
    const cmd = d[4] | (d[5] << 8);
    if (cmd === 0x2100 && d[6] === 9) return answer(cmd, [9, 0, 0xbd, 0, 0, 34, 0, 0, 0, 84, 88, 76, 0x85]);
    if (cmd === 0x2100 && d[6] === 0x0a) return answer(cmd, SETTINGS);
    if (cmd === 0x0a00) {
      const key = d[6] | (d[7] << 8);
      const held = o.stored?.[key] ?? new TextEncoder().encode(o.firmware ?? "V310.1.865.10.ULTRA");
      return answer(cmd, [held.length, 0, ...held]);
    }
    return null;
  };

  const ask = (name: string, command: Uint8Array) =>
    (window as unknown as Record<string, (bytes: number[]) => Promise<number[][]>>)[name](Array.from(command));

  class Port extends EventTarget {
    readable: ReadableStream<Uint8Array> | null = null;
    writable: WritableStream<Uint8Array> | null = null;
    private controller: ReadableStreamDefaultController<Uint8Array> | null = null;
    private opening = false;
    get connected() {
      return state.here;
    }
    async open() {
      // As the standard has it: one at a time, and it can't be called off.
      if (this.opening) throw new DOMException("A call to open() is already in progress.", "InvalidStateError");
      if (this.readable) throw new DOMException("The port is already open.", "InvalidStateError");
      state.opens++;
      this.opening = state.trying = true;
      await wait(state.openMs);
      this.opening = state.trying = false;
      if (!state.here) throw new DOMException("Failed to open serial port.", "NetworkError");
      let writes = 0;
      this.readable = new ReadableStream({ start: (c) => void (this.controller = c) });
      this.writable = new WritableStream({
        write: (d) => {
          if (++writes === o.dropAt) {
            this.drop();
            throw lost();
          }
          if (o.silent) return;
          const say = (r: Uint8Array) => this.readable && this.controller?.enqueue(r);
          const r = o.wholePair ? null : reply(d);
          if (r) setTimeout(() => say(r), 5);
          else if (o.earbuds) void ask(o.earbuds, d).then((all) => all.forEach((bytes) => say(new Uint8Array(bytes))));
        },
      });
    }
    drop() {
      const open = this.readable !== null;
      this.readable = null;
      this.writable = null;
      if (open) this.controller?.error(lost());
      this.dispatchEvent(new Event("disconnect"));
    }
    async close() {
      this.readable = null;
      this.writable = null;
    }
    getInfo() {
      return { bluetoothServiceClassId: SERVICE };
    }
  }

  const port = new Port();
  const ALLOWED = "fake.allowed";
  const state: Fake = {
    lists: 0,
    opens: 0,
    bridged: [],
    listMs: 500,
    openMs: 0,
    trying: false,
    gone: "",
    here: true,
    list: o.list ?? "pick",
    gatt: o.gatt ?? "refuses",
    bridge: o.bridge ?? false,
    drop: () => {
      port.drop();
      if (gatt.connected) {
        gatt.connected = false;
        earbuds.dispatchEvent(new Event("gattserverdisconnected"));
      }
      Bridge.hangUp?.();
    },
  };
  (window as unknown as { fake: Fake }).fake = state;

  const chosen = async (closed: unknown) => {
    state.lists++;
    if (state.list === "never-opens") {
      // Only the time tells this from a closed list, and a busy machine adds its own. So the clock
      // stands still until the page has dealt with the answer.
      const at = performance.now();
      performance.now = () => at;
      setTimeout(() => Reflect.deleteProperty(performance, "now"));
      throw closed;
    }
    await wait(state.listMs);
    if (state.list === "breaks") throw new Error("Something went wrong");
    if (state.list === "close") throw closed;
  };
  const define = (key: string, value: unknown) =>
    Object.defineProperty(navigator, key, { configurable: true, get: () => value });
  define("platform", o.platform);
  if (o.serial) {
    define("serial", {
      requestPort: async () => {
        await chosen(new DOMException("No port selected by the user.", "NotFoundError"));
        localStorage.setItem(ALLOWED, "yes");
        return port;
      },
      getPorts: async () => (localStorage.getItem(ALLOWED) ? [port] : []),
    });
  } else {
    Reflect.deleteProperty(Navigator.prototype, "serial");
  }

  class Characteristic extends EventTarget {
    value: DataView | null = null;
    properties = { write: true };
    async startNotifications() {}
    async writeValueWithResponse(d: Uint8Array) {
      const r = o.silent ? null : reply(new Uint8Array(d));
      if (r) setTimeout(() => answers.say(r), 5);
    }
    say(r: Uint8Array) {
      this.value = new DataView(r.buffer);
      this.dispatchEvent(new Event("characteristicvaluechanged"));
    }
  }
  const questions = new Characteristic();
  const answers = new Characteristic();
  const RX = "43484152-2dab-3141-6972-6f6861424c45";
  const gatt = {
    connected: false,
    connect: async () => {
      if (state.gatt === "refuses") throw new Error("Connection failed");
      if (state.gatt === "hangs") {
        state.trying = true;
        await new Promise(() => {});
      }
      gatt.connected = true;
      return gatt;
    },
    disconnect: () => void (gatt.connected = false),
    getPrimaryService: async () => ({
      getCharacteristic: async (id: string) => (id === RX ? answers : questions),
    }),
  };
  const earbuds = Object.assign(new EventTarget(), { name: "Earbuds", gatt });
  if (o.bluetooth) {
    define("bluetooth", {
      getAvailability: async () => true,
      getDevices: async () => [],
      requestDevice: async () => {
        // Bluefy closes its list with a bare number.
        await chosen("2");
        return earbuds;
      },
    });
  } else {
    Reflect.deleteProperty(Navigator.prototype, "bluetooth");
  }

  // A Mac lists one pair as two channels, and the first one is not the control channel.
  const channel = (pair: string, n: number) =>
    ({ id: `rfcomm:${pair}:${n}:airoha`, name: pair, address: pair, channel: n, mode: "rfcomm", protocol: "airoha", detail: "", connected: true });
  const CHANNELS = [channel("Earbuds", 1), channel("Earbuds", 3), ...(o.twoPairs ? [channel("Office earbuds", 3)] : [])];
  const Native = window.WebSocket;
  class Bridge extends EventTarget {
    static readonly OPEN = 1;
    /** Ends the connection that is open. */
    static hangUp: (() => void) | null = null;
    binaryType = "arraybuffer";
    readyState = 0;
    private mute = false;
    onopen: (() => void) | null = null;
    onmessage: ((e: { data: unknown }) => void) | null = null;
    onerror: (() => void) | null = null;
    onclose: (() => void) | null = null;
    constructor(url: string) {
      super();
      if (!url.startsWith("ws://127.0.0.1:47321")) return new Native(url) as unknown as Bridge;
      setTimeout(() => {
        const there = state.bridge && o.localAccess !== "denied";
        this.readyState = there ? 1 : 3;
        if (there) this.onopen?.();
        else this.onerror?.();
      }, 5);
    }
    send(data: string | Uint8Array) {
      const say = (m: unknown) => setTimeout(() => this.onmessage?.({ data: m }), 5);
      if (typeof data !== "string") {
        const r = this.mute ? null : reply(new Uint8Array(data));
        if (r) say(r.buffer);
        return;
      }
      const m = JSON.parse(data) as { type: string; id?: string };
      if (m.type === "list") say(JSON.stringify({ type: "devices", version: "9.0.0", devices: CHANNELS.filter((c) => c.name !== state.gone) }));
      if (m.type !== "open") return;
      state.opens++;
      state.bridged.push(m.id!);
      const picked = CHANNELS.find((c) => c.id === m.id)!;
      this.mute = o.mute === true && picked.channel === 1;
      if (picked.channel === 1 && !o.mute) return say(JSON.stringify({ type: "closed", reason: "Could not open RFCOMM channel 1." }));
      say(JSON.stringify({ ...picked, type: "opened" }));
      Bridge.hangUp = () => {
        Bridge.hangUp = null;
        this.onmessage?.({ data: JSON.stringify({ type: "closed", reason: "RFCOMM channel closed." }) });
      };
    }
    close() {
      this.readyState = 3;
    }
  }
  window.WebSocket = Bridge as unknown as typeof WebSocket;
  const query = navigator.permissions.query.bind(navigator.permissions);
  navigator.permissions.query = async (d: PermissionDescriptor) =>
    (d.name as string) === "loopback-network" && o.localAccess
      ? ({ state: o.localAccess } as PermissionStatus)
      : query(d);
}
