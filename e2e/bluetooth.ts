import type { BrowserContext, Page } from "playwright-core";

const CHROME = "AppleWebKit/537.36 (KHTML, like Gecko) Chrome/147.0.0.0 Safari/537.36";
export const DEVICES = {
  windows: { platform: "Win32", userAgent: `Mozilla/5.0 (Windows NT 10.0; Win64; x64) ${CHROME}`, serial: true },
  mac: { platform: "MacIntel", userAgent: `Mozilla/5.0 (Macintosh; Intel Mac OS X 10_15_7) ${CHROME}`, serial: true },
  android: { platform: "Linux armv81", userAgent: `Mozilla/5.0 (Linux; Android 10; K) ${CHROME}`, serial: true },
  iphone: {
    platform: "iPhone",
    userAgent:
      "Mozilla/5.0 (iPhone; CPU iPhone OS 18_1 like Mac OS X) AppleWebKit/605.1.15 (KHTML, like Gecko) Mobile/15E148 Bluefy",
    serial: false,
  },
} as const;

export interface FakeBluetooth {
  device: keyof typeof DEVICES;
  /** What happens to the browser's list: the earbuds get picked, somebody closes it, or it never opens. */
  list?: "pick" | "close" | "never-opens";
  /** Which entry of the earbuds is in the serial list. */
  entry?: "airoha" | "spp";
  /** Earbuds with a chip Studio doesn't know: the link opens and nothing answers. */
  silent?: boolean;
  /** The link breaks at this write, counted from opening the port. */
  dropAt?: number;
}

/** What the page's stand-in for Bluetooth counts and lets a test do. */
interface Fake {
  /** Times the browser was asked for its device list. */
  lists: number;
  opens: number;
  /** Put the earbuds back into the case. */
  drop(): void;
  /** Whether the computer can still reach them. */
  here: boolean;
  list: FakeBluetooth["list"];
}

export const fake = {
  lists: (page: Page) => page.evaluate(() => (window as unknown as { fake: Fake }).fake.lists),
  opens: (page: Page) => page.evaluate(() => (window as unknown as { fake: Fake }).fake.opens),
  drop: (page: Page) => page.evaluate(() => (window as unknown as { fake: Fake }).fake.drop()),
  setHere: (page: Page, here: boolean) =>
    page.evaluate((v) => void ((window as unknown as { fake: Fake }).fake.here = v), here),
  setList: (page: Page, list: FakeBluetooth["list"]) =>
    page.evaluate((v) => void ((window as unknown as { fake: Fake }).fake.list = v), list),
};

/** Options for `openStudio()`: this device, with TigerBuilder earbuds that answer the first questions. */
export function withBluetooth(opts: FakeBluetooth) {
  const { platform, userAgent, serial } = DEVICES[opts.device];
  return {
    userAgent,
    init: (context: BrowserContext) => context.addInitScript(install, { ...opts, platform, serial }),
  };
}

/** Runs inside the page, so it can't use anything from this file. */
function install(o: FakeBluetooth & { platform: string; serial: boolean }) {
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
      const text = new TextEncoder().encode("V310.1.865.10.ULTRA");
      return answer(cmd, [text.length, 0, ...text]);
    }
    return null;
  };

  class Port extends EventTarget {
    readable: ReadableStream<Uint8Array> | null = null;
    writable: WritableStream<Uint8Array> | null = null;
    private controller: ReadableStreamDefaultController<Uint8Array> | null = null;
    get connected() {
      return state.here;
    }
    async open() {
      state.opens++;
      if (!state.here) throw new DOMException("Failed to open serial port.", "NetworkError");
      let writes = 0;
      this.readable = new ReadableStream({ start: (c) => void (this.controller = c) });
      this.writable = new WritableStream({
        write: (d) => {
          if (++writes === o.dropAt) {
            this.drop();
            throw lost();
          }
          const r = o.silent ? null : reply(d);
          if (r) setTimeout(() => this.readable && this.controller?.enqueue(r), 5);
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
  const state: Fake = { lists: 0, opens: 0, here: true, list: o.list ?? "pick", drop: () => port.drop() };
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
    await wait(500);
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
  define("bluetooth", {
    getAvailability: async () => true,
    requestDevice: async () => {
      // Bluefy closes its list with a bare number.
      await chosen("2");
      return Object.assign(new EventTarget(), {
        name: "Earbuds",
        gatt: { connected: false, connect: () => Promise.reject(new Error("Connection failed")), disconnect() {} },
      });
    },
  });
}
