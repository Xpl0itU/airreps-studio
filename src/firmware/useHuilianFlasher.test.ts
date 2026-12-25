import { afterEach, beforeAll, beforeEach, describe, expect, it, vi } from "vitest";
import { HuilianDemoTransport } from "../lib/demo/huilian";
import { HuilianClient, crc16Ccitt } from "../lib/huilian";
import {
  HUILIAN_UP_HEADER_LENGTH,
  buildDemoHuilianUpPackage,
  parseHuilianUpPackage,
  type HuilianOtaOptions,
  type HuilianUpPackageInfo,
} from "../lib/huilianFota";
import { textKey } from "../lib/say";
import type { Session } from "../session";
import { mountHook } from "../testing/mountHook";
import { clearRun, currentRun, stopRun } from "./run";
import { useHuilianFlasher } from "./useHuilianFlasher";

const studio = vi.hoisted(() => ({
  session: null as unknown,
  fotaLock: false,
  setFotaLock: (locked: boolean) => void (studio.fotaLock = locked),
  expectRestart: () => {},
  patchHlInfo: () => {},
}));
vi.mock("../session", () => ({ useSession: () => studio }));
// Real earbuds are given 42 seconds to answer. The simulated ones answer at once or not at all.
vi.mock("../lib/huilianFota", async (original) => {
  const real = await original<typeof import("../lib/huilianFota")>();
  return {
    ...real,
    flashHuilianOta: (client: HuilianClient, pkg: HuilianUpPackageInfo, options: HuilianOtaOptions) =>
      real.flashHuilianOta(client, pkg, { ...options, timeoutMs: 60, maxRetries: 1 }),
  };
});

const [ENTER, PREPARE, DATA, REBOOT] = [0x80, 0x81, 0x83, 0x04];
const [LEFT, RIGHT, BOTH, UNNAMED] = [0x11, 0x22, 0x33, 0];
const MODEL = "H2S Ultra";

let file: File;
let pkg: HuilianUpPackageInfo;
beforeAll(async () => {
  file = await buildDemoHuilianUpPackage({ version: 261212, firmwareKb: 3, productMode: MODEL });
  pkg = await parseHuilianUpPackage(new Uint8Array(await file.arrayBuffer()));
});

/** One earbud, with a tuning of its own. Writing it destroys the only place that is kept in. */
class Earbud extends HuilianDemoTransport {
  sent: number[] = [];
  /** `swallow`: the frame gets no answer. */
  on: (cmd: number) => "swallow" | void = () => {};
  readonly tuning: Uint8Array;

  constructor(side: number, seed: number) {
    super();
    this.otaSide = side;
    this.rebootDisconnects = true;
    this.tuning = this.customEqFlash.map((b, i) => (i % 5 === seed ? b ^ 0x2a : b));
    this.hold(this.tuning);
  }

  private hold(tuning: Uint8Array) {
    const { offset } = pkg.partitions.find((p) => p.tag === "OTAP")!;
    this.setDemoFlashBytes(0x7000, tuning);
    this.setDemoPartitionTable({
      version: 261118,
      partitions: [
        { tag: "FIRM", offset: 0x4000, length: 0x2000, crc: 0 },
        { tag: "EQ2P", offset: 0x7000, length: tuning.length, crc: crc16Ccitt(0xffff, tuning) },
        { tag: "OTAP", offset, length: 0x100, crc: 0 },
      ],
    });
  }

  override async write(data: Uint8Array): Promise<void> {
    if (data[0] === 0x55) {
      this.sent.push(data[2]);
      if (this.on(data[2]) === "swallow") return;
      if (data[2] === DATA) this.setDemoFlashBytes(0x7000, new Uint8Array(64).fill(0xff));
      if (data[2] === REBOOT) this.hold(this.received()!);
    }
    return super.write(data);
  }

  /** The tuning that came with the update. */
  private received(): Uint8Array | null {
    const { offset } = pkg.partitions.find((p) => p.tag === "EQ2P")!;
    const at = (i: number) => this.otaWrittenChunks.find((c) => c.offset <= i && i < c.offset + c.data.length);
    if (!at(offset)) return null;
    return this.tuning.map((_, i) => at(offset + i)!.data[offset + i - at(offset + i)!.offset]);
  }

  /** Whose tuning the update put on it. */
  get written(): "own" | "file" | "other" | null {
    const got = this.received();
    if (!got) return null;
    const { offset } = pkg.partitions.find((p) => p.tag === "EQ2P")!;
    const is = (what: Uint8Array) => got.every((b, i) => b === what[i]);
    return is(this.tuning) ? "own" : is(pkg.rawBytes.subarray(HUILIAN_UP_HEADER_LENGTH + offset)) ? "file" : "other";
  }
}

const enc = (text: string) => new TextEncoder().encode(`${text}\0`);
let nextId = 1;
let hook: ReturnType<typeof mountHook<ReturnType<typeof useHuilianFlasher>>>;

/** A new connection. An earbud that was there before still holds what was done to it. */
async function connect(earbud: Earbud, state: Record<number, number[]> = {}): Promise<Earbud> {
  Object.assign(earbud, { _connected: true, sent: [], on: () => {} });
  earbud.setState(0x03, enc("SL6801"));
  earbud.setState(0x04, enc(MODEL));
  for (const [cmd, bytes] of Object.entries(state)) earbud.setState(Number(cmd), Uint8Array.from(bytes));
  const hl = new HuilianClient(earbud);
  const read = await hl.handshakeAndRead();
  studio.session = { id: nextId++, kind: "webserial", chipset: "huilian", hl, ...read } as unknown as Session;
  hook ??= mountHook(useHuilianFlasher);
  await settle();
  await hook.during(() => hook.now.flasher.loadFiles([file]));
  await agree("risk");
  return earbud;
}

/** Until the page has read the state of the earbuds. */
async function settle(): Promise<void> {
  await hook.render();
  for (let tries = 0; tries < 200; tries++) {
    await hook.during(() => new Promise((done) => setTimeout(done, 20)));
    if (hook.now.answered && hook.now.liveTable && !hook.now.flasher.rechecking) return;
  }
  const { answered, liveTable, preflightError, flasher } = hook.now;
  throw new Error(`The page never got ready: ${JSON.stringify([answered, liveTable, preflightError, flasher.checks])}`);
}

const agree = (id: string) =>
  hook.during(() => hook.now.flasher.confirmations.find((c) => c.id === id)?.onChange(true));

async function install() {
  expect(hook.now.flasher.canInstall).toBe(true);
  await hook.during(() => hook.now.flasher.install());
  const { phase, failure, result } = currentRun()!;
  // The restart ends the connection a moment later.
  const { transport } = (studio.session as { hl: HuilianClient }).hl;
  if (phase === "restarting") await vi.waitFor(() => expect(transport.connected).toBe(false));
  return { phase, ...failure, error: textKey(failure?.error), ...result };
}

/** Drops the connection in the middle of the writing. */
const cutOff = (earbud: Earbud) => {
  let parts = 0;
  earbud.on = (cmd) => {
    if (cmd !== DATA || ++parts !== 3) return;
    void earbud.close();
    return "swallow";
  };
};
const silentTo = (wanted: number) => (cmd: number) => (cmd === wanted ? ("swallow" as const) : undefined);
const check = (id: string) => hook.now.flasher.checks.find((c) => c.id === id)!;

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

describe("a second try after the left earbud was cut off", () => {
  const PARTLY = { aftermath: "partly-written", halfWritten: "left" };
  /** The left one is half-written, and the right one answers. */
  async function rightAnswers() {
    const left = await connect(new Earbud(LEFT, 1));
    cutOff(left);
    expect(await install()).toMatchObject({ ...PARTLY, error: "flash.hl.partway.left" });
    return connect(new Earbud(RIGHT, 2));
  }

  it("never calls the pair unchanged or sends both into the case", async () => {
    let right = await rightAnswers();
    right.on = silentTo(ENTER);
    expect(await install()).toMatchObject({ ...PARTLY, error: "flash.hl.partway.left" });

    right = await connect(right);
    right.otaStatusOverride[ENTER] = 5;
    expect(await install()).toMatchObject({ ...PARTLY, error: "flash.hl.partway.left" });

    right = await connect(right);
    right.otaStatusOverride[ENTER] = 3;
    expect(await install()).toMatchObject({ ...PARTLY, error: "flash.hl.otherDevice" });

    right = await connect(right);
    right.otaStatusOverride = {};
    right.on = (cmd) => void (cmd === ENTER && stopRun());
    expect(await install()).toMatchObject({ ...PARTLY, stopped: true });
    expect(right.sent).not.toContain(PREPARE);
    expect(hook.now.halfDone).toMatchObject({ done: null, cutOff: "left" });
  });

  it("still knows the left one after the right one was updated or cut off", async () => {
    const right = await rightAnswers();
    expect(await install()).toMatchObject({ phase: "restarting", nextSide: "left" });
    expect(hook.now.halfDone).toMatchObject({ done: "right", cutOff: "left" });

    // The finished one answers again. It may go into the case, the other one may not.
    await connect(right);
    expect(await install()).toMatchObject({ ...PARTLY, sameSide: "right" });

    await hook.during(() => hook.now.updateAgain());
    await settle();
    await agree("risk");
    cutOff(right);
    expect(await install()).toMatchObject({ halfWritten: "both", error: "flash.hl.partway.both" });
  });

  it("gives each earbud its own tuning back", async () => {
    const right = await rightAnswers();
    cutOff(right);
    await install();
    const again = await connect(right);
    expect(hook.now.cutOff).toBe("both");
    expect(hook.now.tuningLost).toBeNull();
    expect(await install()).toMatchObject({ nextSide: "left", tuningLost: false });
    expect(again.written).toBe("own");
  });
});

describe("the tuning of an earbud that was cut off", () => {
  it("is the one that was read before, also when nothing but the note is left", async () => {
    const left = await connect(new Earbud(LEFT, 1));
    cutOff(left);
    await install();
    await connect(left);
    expect(hook.now.tuningLost).toBeNull();
    expect(hook.now.flasher.confirmations.map((c) => c.id)).toEqual(["risk"]);
    expect(await install()).toMatchObject({ phase: "restarting", tuningLost: false, nextSide: "right" });
    expect(left.written).toBe("own");
    // It holds it again, so the next update reads it from there.
    expect(window.localStorage.getItem("airreps.huilianTuning")).toBe("[]");
  });

  it("is only called lost when nobody has it, and never replaced by that of the other earbud", async () => {
    // Cut off by something else: Studio never read this one.
    const left = await connect(new Earbud(LEFT, 1), { 0x11: [1] });
    expect(hook.now).toMatchObject({ cutOff: "one", tuningLost: "interrupted" });
    expect(hook.now.flasher.canInstall).toBe(false);

    const right = await connect(new Earbud(RIGHT, 2));
    cutOff(right);
    await install();
    // There is a copy, but it turns out to be from the other one.
    await connect(left, { 0x11: [1] });
    expect(await install()).toMatchObject({ aftermath: "partly-written", error: "fw.huilian.tuningLost" });
    expect(left.sent).toEqual([ENTER]);
    await settle();
    expect(hook.now.tuningLost).toBe("interrupted");
    await agree("tuning");
    expect(await install()).toMatchObject({ tuningLost: true });
    expect(left.written).toBe("file");
  });

  it("is not mixed up with that of another pair of the same model", async () => {
    const left = await connect(new Earbud(LEFT, 1));
    cutOff(left);
    await install();
    const other = await connect(new Earbud(LEFT, 3), { 0x06: [0x4c, 0x77, 0x37, 1, 2, 3] });
    await install();
    expect(other.written).toBe("own");

    // Only the first pair says that it waits. Its left earbud is not the one that is done.
    await connect(left);
    expect(hook.now).toMatchObject({ cutOff: "one", tuningLost: null });
    expect(await install()).toMatchObject({ phase: "restarting", tuningLost: false });
    expect(left.written).toBe("own");
  });

  it("of another pair is no replacement for one that cannot be read right now", async () => {
    const left = await connect(new Earbud(LEFT, 1));
    cutOff(left);
    await install();
    const other = new Earbud(LEFT, 3);
    other.setDemoFlashBytes(0x7000, Uint8Array.of(9, 9, 9));
    await connect(other, { 0x06: [0x4c, 0x77, 0x37, 1, 2, 3] });
    expect(await install()).toMatchObject({ phase: "failed", error: "flash.hl.eq.unreadable" });
    expect(other.sent).toEqual([ENTER]);
  });
});

describe("an earbud that Studio only told to wait for an update", () => {
  it("is not called cut off after the same one answered twice", async () => {
    const left = await connect(new Earbud(LEFT, 1));
    expect(await install()).toMatchObject({ nextSide: "right" });
    await connect(left);
    const again = await install();
    expect(again).toMatchObject({ sameSide: "left", aftermath: "update-mode" });
    expect(again.halfWritten).toBeUndefined();
    expect(left.sent).toEqual([ENTER]);

    await hook.during(() => hook.now.updateAgain());
    await settle();
    expect(hook.now).toMatchObject({ cutOff: null, tuningLost: null });
    expect(check("battery").title).toContain("50%");
    expect(await install()).toMatchObject({ phase: "restarting", tuningLost: false });
  });

  it("is not called cut off after an early Stop", async () => {
    const left = await connect(new Earbud(LEFT, 1));
    left.on = (cmd) => void (cmd === ENTER && stopRun());
    expect(await install()).toMatchObject({ stopped: true, aftermath: "update-mode" });
    await settle();
    expect(hook.now).toMatchObject({ cutOff: null, tuningLost: null, halfDone: null });
    left.on = () => {};
    expect(await install()).toMatchObject({ phase: "restarting", tuningLost: false });
    expect(left.written).toBe("own");
  });

  it("counts as cut off again once something was written", async () => {
    const left = await connect(new Earbud(LEFT, 1));
    left.on = (cmd) => void (cmd === ENTER && stopRun());
    await install();
    await settle();
    left.on = (cmd) => void (cmd === DATA && stopRun());
    expect(await install()).toMatchObject({ aftermath: "partly-written", halfWritten: "left" });
    // Without the note as well.
    window.localStorage.setItem("airreps.huilianUpdate", "");
    await settle();
    expect(hook.now.cutOff).toBe("one");
  });
});

describe("the battery", () => {
  const levels = (left: number, right: number) => ({ 0x09: [right, left, 78] });

  it("may be lower to finish an update that was cut off", async () => {
    const left = await connect(new Earbud(LEFT, 1));
    cutOff(left);
    await install();
    await connect(left, levels(19, 51));
    expect(hook.now.flasher.canInstall).toBe(false);
    expect(check("battery")).toMatchObject({ state: "failed", detail: expect.stringContaining("may not start again") });
    expect(check("buds").keepOut).toBe(true);

    await connect(left, levels(48, 51));
    expect(check("battery")).toMatchObject({ state: "ok", title: expect.stringContaining("20%") });
    left.setState(0x09, Uint8Array.of(51, 15, 78));
    expect(await install()).toMatchObject({ error: "flash.hl.finishLow", halfWritten: "left" });
    left.setState(0x09, Uint8Array.of(51, 48, 78));
    await hook.during(() => hook.now.flasher.recheck!());
    await settle();
    expect(await install()).toMatchObject({ phase: "restarting", nextSide: "right" });
  });

  it("may not be lower for the other earbud", async () => {
    const left = await connect(new Earbud(LEFT, 1));
    cutOff(left);
    await install();
    const right = await connect(new Earbud(RIGHT, 2), levels(48, 51));
    expect(await install()).toMatchObject({ error: "flash.hl.otherLow.right", halfWritten: "left" });
    expect(right.sent).toEqual([ENTER]);

    clearRun();
    window.localStorage.setItem("airreps.huilianUpdate", "");
    await connect(new Earbud(RIGHT, 2), levels(48, 51));
    expect(hook.now.flasher.canInstall).toBe(false);
    expect(check("battery")).toMatchObject({ state: "failed", detail: expect.stringContaining("at least 50%") });
  });
});

describe("which earbud it was", () => {
  it("is not guessed when the earbuds do not say", async () => {
    const first = await connect(new Earbud(UNNAMED, 1));
    expect(await install()).toMatchObject({ nextSide: "other", tuningLost: false });
    expect(currentRun()!.progress.side).toBeUndefined();
    expect(hook.now.halfDone).toMatchObject({ done: "one", cutOff: null });
    const second = await connect(new Earbud(UNNAMED, 2));
    const both = await install();
    expect(both).toMatchObject({ phase: "restarting", tuningLost: false });
    expect(both.nextSide).toBeUndefined();
    expect([first.written, second.written]).toEqual(["own", "own"]);
    expect(hook.now.halfDone).toBeNull();
  });

  it("is noted when both were written at once", async () => {
    const both = await connect(new Earbud(BOTH, 1));
    cutOff(both);
    expect(await install()).toMatchObject({ halfWritten: "both", error: "flash.hl.partway.both" });
    expect(hook.now.halfDone).toMatchObject({ done: null, cutOff: "both" });
    await connect(both);
    const done = await install();
    expect(done).toMatchObject({ phase: "restarting", tuningLost: false });
    expect(done.nextSide).toBeUndefined();
    expect(hook.now.halfDone).toBeNull();
  });
});

describe("the restart at the end", () => {
  it("cannot be stopped any more: the update is written and checked", async () => {
    const left = await connect(new Earbud(LEFT, 1));
    const offered: boolean[] = [];
    left.on = (cmd) => {
      if (cmd !== REBOOT) return;
      offered.push(!currentRun()!.installing);
      stopRun();
      return "swallow";
    };
    expect(await install()).toMatchObject({
      stopped: false,
      aftermath: "unknown",
      error: "flash.hl.notRestarted.left",
    });
    expect(offered).toEqual([false, false]);
    expect(hook.now.halfDone).toMatchObject({ done: "left", cutOff: null });
  });
});
