import { afterEach, beforeEach, describe, expect, it, vi } from "vitest";
import { buildDemoBluetrumFot } from "../demoFota";
import { BluetrumClient, formatBluetrumVersion } from "../lib/bluetrum";
import { BluetrumDemoTransport } from "../lib/demo/bluetrum";
import { textKey } from "../lib/say";
import type { Session } from "../session";
import { useReturn } from "../tabs/FirmwareTab";
import { mountHook } from "../testing/mountHook";
import { clearRun, currentRun, stopRun, useFlashRun } from "./run";
import { useBluetrumFlasher } from "./useBluetrumFlasher";

const studio = vi.hoisted(() => ({
  session: null as unknown,
  pending: {} as Record<string, boolean>,
  fotaLock: false,
  setFotaLock: (locked: boolean) => void (studio.fotaLock = locked),
  expectRestart: () => {},
  act: async <T>(key: string, ask: (s: unknown) => Promise<T>): Promise<T | undefined> => {
    studio.pending = { [key]: true };
    try {
      return await ask(studio.session);
    } catch {
      return undefined;
    } finally {
      studio.pending = {};
    }
  },
  patchBluetrumInfo: (patch: object) => {
    const session = studio.session as Session;
    studio.session = { ...session, info: { ...session.info, ...patch } };
  },
}));
vi.mock("../session", () => ({ useSession: () => studio, asBluetrum: (s: unknown) => s }));

const [BLOCK, UPDATE, QUESTION, STATUS] = [0xa0, 0x91, 0x92, 0x90];
/** Five blocks. */
const bytes = buildDemoBluetrumFot(2048).slice();
const file = new File([bytes], "own.fot");
const OLD = 0x0010;
const NEW = 0x0011;

class Earbuds extends BluetrumDemoTransport {
  /** Where an update that was cut off before goes on. */
  from = 0;
  needsUpdate = true;
  /** What they say after this block, instead of taking it. */
  refusal: { block: number; status: number } | null = null;
  /** Called with every question and block that reaches them. */
  on: (cmd: number, block: number) => "swallow" | void = () => {};
  questions = 0;
  private blocks = 0;
  private silent = false;

  override onData(cb: (chunk: Uint8Array) => void): () => void {
    return super.onData((chunk) => {
      if (chunk[0] === UPDATE && chunk[2] === 2) {
        new DataView(chunk.buffer).setUint32(3, this.from, true);
        chunk[13] = Number(this.needsUpdate);
      }
      if (chunk[0] === STATUS && this.refusal?.block === this.blocks) chunk[2] = this.refusal.status;
      cb(chunk);
    });
  }

  override async write(data: Uint8Array): Promise<void> {
    if (data[0] === BLOCK) this.blocks++;
    if (data[0] === QUESTION) this.questions++;
    if (this.on(data[0], this.blocks) === "swallow") this.silent = true;
    if (!this.silent) await super.write(data);
  }
}

/** Real earbuds are given 8 seconds for a block. The simulated ones answer at once or not at all. */
class Client extends BluetrumClient {
  override waitFor(label: string, match: (buf: Uint8Array) => number | null) {
    return super.waitFor(label, match, 60);
  }
}

let nextId = 1;
let hook: ReturnType<typeof mountHook<ReturnType<typeof useBluetrumFlasher>>>;
let reading = false;

/** A new connection, with the page that waits for the earbuds to come back. */
async function connect(earbuds = new Earbuds()): Promise<Earbuds> {
  const bt = new Client(earbuds);
  const read = await bt.handshakeAndRead();
  studio.session = { id: nextId++, kind: "serial", chipset: "bluetrum", bt, ...read };
  hook ??= mountHook(() => {
    const flasher = useBluetrumFlasher();
    reading = useReturn(useFlashRun(), studio.session as Session, flasher);
    return flasher;
  });
  await hook.render();
  return earbuds;
}

/** Waits until the earbuds were asked what they run, and the page has taken it in. */
async function settle(): Promise<void> {
  await hook.during(() => new Promise((done) => setTimeout(done, 20)));
  await vi.waitFor(() => expect(studio.pending).toEqual({}));
  await hook.render();
}

async function install(earbuds: Earbuds) {
  await connect(earbuds);
  await hook.during(() => hook.now!.flasher.recheck!());
  await settle();
  await hook.during(() => hook.now!.flasher.loadFiles([file]));
  await hook.during(() => hook.now!.flasher.confirmations[0].onChange(true));
  expect(hook.now!.flasher.canInstall).toBe(true);
  earbuds.fotSimulatedFileSize = bytes.length;
  await hook.during(() => hook.now!.flasher.install());
  const { phase, failure, device } = currentRun()!;
  return { phase, ...failure, error: textKey(failure?.error), before: device.versionBefore };
}

beforeEach(() => {
  const store = new Map<string, string>();
  vi.stubGlobal("window", {
    localStorage: {
      getItem: (k: string) => store.get(k) ?? null,
      setItem: (k: string, v: string) => void store.set(k, v),
      removeItem: (k: string) => void store.delete(k),
    },
    addEventListener: () => {},
    removeEventListener: () => {},
  });
  hook = undefined!;
  studio.fotaLock = false;
  clearRun();
});
afterEach(async () => {
  await hook?.unmount();
  vi.unstubAllGlobals();
});

describe("an update of Bluetrum earbuds that stops", () => {
  const after = (block: number, status: number) => Object.assign(new Earbuds(), { refusal: { block, status } });

  it("offers another file when the earbuds refuse this one", async () => {
    expect(await install(after(1, 0x04))).toMatchObject({ error: "flash.bt.wrongFile", refused: true, aftermath: "incomplete" });
    expect(await install(after(1, 0x03))).toMatchObject({ error: "flash.bt.badFile", refused: true, aftermath: "incomplete" });
    const same = { error: "flash.bt.sameVersion", refused: true, aftermath: "nothing-written" };
    expect(await install(Object.assign(new Earbuds(), { needsUpdate: false }))).toMatchObject(same);
    expect(await install(after(1, 0x01))).toMatchObject(same);
    expect(await install(after(2, 0x80))).toMatchObject({ error: "flash.bt.partnerLost", refused: false, aftermath: "incomplete" });
  });

  it("does not call them unchanged once a block was sent, or was there from before", async () => {
    const lost = new Earbuds();
    lost.on = (cmd) => {
      if (cmd !== BLOCK) return;
      void lost.close();
      return "swallow";
    };
    expect(await install(lost)).toMatchObject({ error: "flash.bt.linkDropped", aftermath: "incomplete" });

    const silent = new Earbuds();
    silent.on = (cmd) => (cmd === BLOCK ? "swallow" : undefined);
    expect(await install(silent)).toMatchObject({ error: "flash.bt.noAnswer", aftermath: "incomplete" });

    const goesOn = Object.assign(new Earbuds(), { from: 1024 });
    goesOn.on = (cmd) => void (cmd === UPDATE && stopRun());
    expect(await install(goesOn)).toMatchObject({ error: "flash.bt.cancelled", stopped: true, aftermath: "incomplete" });

    const untouched = new Earbuds();
    untouched.on = (cmd) => void (cmd === UPDATE && stopRun());
    expect(await install(untouched)).toMatchObject({ error: "flash.cancelledEarly", stopped: true, aftermath: "nothing-written" });
  });
});

describe("a Bluetrum earbud that went missing after the checks", () => {
  it("shows once they are asked again, and so does its return", async () => {
    const earbuds = await connect();
    const ask = async (both: boolean) => {
      earbuds.twsConnected = both;
      await hook.during(() => hook.now!.flasher.recheck!());
      await settle();
      return hook.now!.flasher.checks.find((c) => c.id === "buds")?.state;
    };
    expect(await ask(true)).toBe("ok");
    expect(await ask(false)).toBe("failed");
    expect(await ask(true)).toBe("ok");
  });
});

describe("Bluetrum earbuds that are back after an update", () => {
  it("are asked for their version once, and only then", async () => {
    expect(await install(new Earbuds())).toMatchObject({ phase: "restarting", before: formatBluetrumVersion(OLD) });
    const back = await connect(Object.assign(new Earbuds(), { versionCode: NEW }));
    // Until they answer, the screen goes on waiting instead of offering help.
    expect(currentRun()!.phase).toBe("restarting");
    expect(reading).toBe(true);
    await settle();
    expect(reading).toBe(false);
    const { id } = studio.session as Session;
    expect(currentRun()).toMatchObject({ phase: "back", after: { sessionId: id, version: formatBluetrumVersion(NEW) } });
    await settle();
    expect(back.questions).toBe(1);

    // The question ends the noise control of this connection, so nobody asks without a reason.
    const later = await connect();
    await settle();
    expect(later.questions).toBe(0);
  });

  it("tell their version also when the end of the update was unclear", async () => {
    const earbuds = new Earbuds();
    earbuds.on = (cmd, block) => (cmd === BLOCK && block === 5 ? "swallow" : undefined);
    expect(await install(earbuds)).toMatchObject({ phase: "failed", error: "flash.bt.unsure", aftermath: "unknown" });
    await connect(Object.assign(new Earbuds(), { versionCode: OLD }));
    await settle();
    expect(currentRun()).toMatchObject({ phase: "failed", after: { version: formatBluetrumVersion(OLD) } });
  });

  it("are not waited for when they do not answer", async () => {
    await install(new Earbuds());
    const silent = new Earbuds();
    silent.on = (cmd) => (cmd === QUESTION ? "swallow" : undefined);
    await connect(silent);
    await vi.waitFor(async () => {
      await settle();
      expect(currentRun()).toMatchObject({ phase: "back", after: { version: null } });
    }, 5000);
    expect(silent.questions).toBe(1);
  });
});
