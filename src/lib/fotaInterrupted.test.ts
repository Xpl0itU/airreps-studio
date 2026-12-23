import { createHash } from "node:crypto";
import { afterAll, beforeAll, describe, expect, it } from "vitest";
import { flashSingleFota, flashTwsFota } from "./fota";
import { flashHr1562TwsFota } from "./hrFota";
import { RACE_CMD, RaceClient } from "./race";
import {
  SECTOR,
  SimBuds,
  type SimEvent,
  type SimFault,
  SimLink,
  type SimOptions,
  simPackage,
} from "./testing/budSimulator";

/** Waits in the flashers are seconds long. Replies here are immediate, so shrink the waits. */
const SPEEDUP = 300;
const realSetTimeout = globalThis.setTimeout;
const realNow = Date.now;
beforeAll(() => {
  // The clock moves with the waits, not with the wall clock: on a busy machine the two-minute
  // wait for a bud would otherwise be over after 0.4 real seconds.
  let now = realNow();
  globalThis.setTimeout = ((fn: (...a: []) => void, ms = 0, ...args: []) => {
    const due = now + ms;
    return realSetTimeout(() => {
      now = Math.max(now, due);
      fn(...args);
    }, ms / SPEEDUP);
  }) as typeof setTimeout;
  Date.now = () => now;
});
afterAll(() => {
  globalThis.setTimeout = realSetTimeout;
  Date.now = realNow;
});

type Kind = "pair" | "per-bud" | "max" | "headset";
const chipOf = (kind: Kind) =>
  kind === "per-bud" || kind === "max" ? "AB1562AE" : "AB1571AM_Earbuds";
const baseOf = (kind: Kind) => (kind === "per-bud" || kind === "max" ? 0x08300000 : 0x4a0000);
const familyOf = (kind: Kind): SimOptions["family"] =>
  kind === "pair" ? "ab157x" : kind === "headset" ? "ab1568-headset" : "ab1562";

interface Outcome {
  error: string | null;
  link: SimLink;
  messages: string[];
  /** Pages sent to the connected / the other bud. */
  pages: [number, number];
}

async function attempt(
  kind: Kind,
  buds: SimBuds,
  files: [Uint8Array, Uint8Array],
  options: Partial<SimOptions> = {},
): Promise<Outcome> {
  // files[0] belongs to physical bud 0; either one can be the connected bud.
  const mine = files[buds.connected];
  const other = files[1 - buds.connected];
  const link = new SimLink(buds, {
    family: familyOf(kind),
    fileLength: [mine.length, other.length],
    perBudCommit: kind === "per-bud",
    ...options,
  });
  const race = new RaceClient(link);
  const messages: string[] = [];
  const common = {
    onProgress: (p: { message: string }) => messages.push(p.message),
    expectedDeviceVersion: "V310.1.865.8",
    allowNonAB1571: true,
  };
  let error: string | null = null;
  try {
    let run: { commit: () => Promise<void> };
    if (kind === "pair") {
      run = await flashTwsFota(race, mine, 90, 90, { ...common, partnerFotaData: other });
    } else if (kind === "per-bud") {
      run = await flashHr1562TwsFota(race, mine, other, { type: 5, id: 6 }, common);
    } else {
      run = await flashSingleFota(race, mine, 90, {
        ...common,
        singleProtocol: kind === "max" ? "ab1562" : "ab1568",
      });
    }
    await run.commit();
  } catch (e) {
    error = e instanceof Error ? e.message : String(e);
  }
  await race.close();
  // Whatever happened: never install on a bud without a complete copy.
  for (const c of link.committed) {
    expect(c.intact).toBe(true);
    if (!options.stateInFirstPage) expect(holds(buds, c.bud, files[c.bud])).toBe(true);
  }
  if (error === null) expect(link.committed.length).toBe(kind === "pair" || kind === "per-bud" ? 2 : 1);
  const sent = (role: 0 | 1) =>
    link.log
      .filter((e) => e.cmd === RACE_CMD.STORAGE_PAGE_PROGRAM && e.role === role)
      .reduce((n, e) => n + e.payload[1], 0);
  return { error, link, messages, pages: [sent(0), sent(1)] };
}

const holds = (buds: SimBuds, bud: 0 | 1, file: Uint8Array) =>
  Buffer.from(buds.flash[bud].subarray(0, file.length)).equals(Buffer.from(file));
const budsFor = (kind: Kind, length: number) =>
  new SimBuds(baseOf(kind), Math.ceil(length / SECTOR) * SECTOR);
/** Fault on the nth page write (from 0) to one bud, counted per bud. */
const atWrite = (n: number, fault: SimFault, role: 0 | 1 = 0) => {
  let seen = 0;
  return (e: SimEvent): SimFault =>
    e.cmd === RACE_CMD.STORAGE_PAGE_PROGRAM && e.role === role && seen++ === n ? fault : undefined;
};

describe("interrupted updates on simulated flash", () => {
  it.each(["pair", "per-bud", "max", "headset"] as const)(
    "always ends with the right file on every bud (%s)",
    async (kind) => {
      let seed = 4711;
      const random = () => (seed = (Math.imul(seed, 1103515245) + 12345) & 0x7fffffff) / 0x7fffffff;
      const single = kind === "max" || kind === "headset";
      for (let round = 0; round < 12; round++) {
        const length = Math.floor(0x6000 + random() * 0x18000);
        const a = simPackage(length, round * 2 + 1, chipOf(kind));
        const b = round % 2 ? simPackage(length, round * 2 + 2, chipOf(kind)) : a;
        const buds = budsFor(kind, length);
        let done = false;
        for (let tries = 1; tries <= 14 && !done; tries++) {
          if (!single && tries > 1 && random() < 0.3) buds.connected = buds.connected ? 0 : 1;
          const calm = tries >= 9;
          const dropAt = calm ? Infinity : Math.floor(random() * 700);
          const lossy = random() < 0.3;
          let n = 0;
          const result = await attempt(kind, buds, [a, b], {
            fault: (e) => {
              if (n++ >= dropAt) return random() < 0.5 ? "drop" : "drop-before";
              if (calm || !lossy || random() > 0.005) return undefined;
              if (e.cmd === RACE_CMD.STORAGE_PAGE_PROGRAM && random() < 0.5) return "lost";
              return e.cmd >= 0x0402 && e.cmd <= 0x0432 ? "no-reply" : undefined;
            },
          });
          done = result.error === null;
          if (done) {
            expect(holds(buds, 0, a)).toBe(true);
            if (!single) expect(holds(buds, 1, b)).toBe(true);
          }
        }
        expect(done).toBe(true);
      }
    },
    60_000,
  );

  it("erases the second bud again, because it only takes writes erased in this session", async () => {
    const file = simPackage(0x20000, 21);
    const buds = budsFor("pair", file.length);
    const first = await attempt("pair", buds, [file, file], { fault: atWrite(150, "drop") });
    expect(first.error).toMatch(/link dropped/);
    const retry = await attempt("pair", buds, [file, file]);
    expect(retry.error).toBeNull();
    expect(retry.messages.some((m) => /already on the earbuds/.test(m))).toBe(true);
    expect(retry.messages.some((m) => /Partner pass 2/.test(m))).toBe(false);
    expect(retry.pages[0]).toBeLessThan(first.pages[0]);
    expect(holds(buds, 0, file) && holds(buds, 1, file)).toBe(true);
  });

  it("writes everything in the same attempt when a one-sided erase is refused", async () => {
    const file = simPackage(0x20000, 22);
    const buds = budsFor("pair", file.length);
    const refuse = { refuseOneSidedErase: true };
    await attempt("pair", buds, [file, file], { ...refuse, fault: atWrite(150, "drop") });
    const retry = await attempt("pair", buds, [file, file], refuse);
    expect(retry.error).toBeNull();
    expect(retry.messages.some((m) => /Writing everything again/.test(m))).toBe(true);
    expect(holds(buds, 0, file) && holds(buds, 1, file)).toBe(true);
  });

  it("writes a pair in full when the continued copy fails the integrity check", async () => {
    const file = simPackage(0x20000, 23);
    const buds = budsFor("pair", file.length);
    await attempt("pair", buds, [file, file], { fault: atWrite(100, "drop", 1) });
    const retry = await attempt("pair", buds, [file, file], { failIntegrityChecks: 1 });
    expect(retry.error).toBeNull();
    expect(retry.messages.some((m) => /Writing everything again/.test(m))).toBe(true);
    // A first attempt that fails its check is reported, not repeated on its own.
    const other = simPackage(0x20000, 24);
    const failed = await attempt("pair", buds, [other, other], { failIntegrityChecks: 1 });
    expect(failed.error).toMatch(/rejected its staged firmware/);
    expect(failed.link.committed).toEqual([]);
  });

  it("still reads back and repairs when the first flash hashes went unanswered", async () => {
    const file = simPackage(0x20000, 25);
    const buds = budsFor("pair", file.length);
    let hashes = 0;
    const lost = atWrite(40, "lost");
    const result = await attempt("pair", buds, [file, file], {
      fault: (e) =>
        e.cmd === RACE_CMD.STORAGE_PARTITION_SHA256 && hashes++ < 2 ? "no-reply" : lost(e),
    });
    expect(result.error).toBeNull();
    expect(result.messages.some((m) => /^Pass 2: /.test(m))).toBe(true);
    expect(holds(buds, 0, file)).toBe(true);
  });

  it.each(["per-bud", "max", "headset"] as const)(
    "keeps the progress when single page reads go unanswered (%s)",
    async (kind) => {
      const file = simPackage(0x40000, 26, chipOf(kind));
      const buds = budsFor(kind, file.length);
      const batches = kind === "headset" ? 400 : 800;
      const first = await attempt(kind, buds, [file, file], { fault: atWrite(batches, "drop") });
      expect(first.error).toMatch(/link dropped/);
      let reads = 0;
      const retry = await attempt(kind, buds, [file, file], {
        fault: (e) =>
          e.cmd === RACE_CMD.STORAGE_PAGE_READ && reads++ % 5 === 4 ? "no-reply" : undefined,
      });
      expect(retry.error).toBeNull();
      expect(retry.messages.some((m) => /already on the/.test(m))).toBe(true);
      expect(retry.pages[0]).toBeLessThan(300);
      expect(holds(buds, 0, file)).toBe(true);
    },
  );

  it.each(["per-bud", "max", "headset"] as const)(
    "writes in full by itself when a page kept from a very early stop is bad (%s)",
    async (kind) => {
      // One kept sector of 2 MB is under 1% of the file.
      const file = simPackage(0x200000, 27, chipOf(kind));
      const buds = budsFor(kind, file.length);
      await attempt(kind, buds, [file, file], { fault: atWrite(55, "drop") });
      buds.flash[0].fill(0, 0xa00, 0xa10);
      const retry = await attempt(kind, buds, [file, file]);
      expect(retry.error).toBeNull();
      expect(holds(buds, 0, file)).toBe(true);
    },
    30_000,
  );

  it.each(["pair", "per-bud", "max", "headset"] as const)(
    "erases a page that was cut off halfway before writing it again (%s)",
    async (kind) => {
      const file = simPackage(0x20000, 32, chipOf(kind));
      const buds = budsFor(kind, file.length);
      const perWrite = kind === "pair" || kind === "headset" ? 2 : 1;
      await attempt(kind, buds, [file, file], { fault: atWrite(200 / perWrite, "drop") });
      // The first page that is still blank got half of its bits wrong when the link died.
      const flash = buds.flash[0];
      let torn = 0x5000;
      while (flash.subarray(torn, torn + 256).some((b) => b !== 0xff)) torn += 256;
      flash.fill(0, torn, torn + 64);
      const retry = await attempt(kind, buds, [file, file]);
      expect(retry.error).toBeNull();
      expect(retry.messages.some((m) => /already on the/.test(m))).toBe(true);
      expect(retry.messages.some((m) => /from the start|everything again|Pass 2/.test(m))).toBe(false);
      expect(holds(buds, 0, file)).toBe(true);
    },
  );

  it.each(["pair", "per-bud", "max"] as const)(
    "looks again after the transaction starts, in case that cleared the staging flash (%s)",
    async (kind) => {
      const file = simPackage(0x20000, 33, chipOf(kind));
      const buds = budsFor(kind, file.length);
      const clears = { startClearsStaging: true };
      await attempt(kind, buds, [file, file], { ...clears, fault: atWrite(100, "drop") });
      const retry = await attempt(kind, buds, [file, file], clears);
      expect(retry.error).toBeNull();
      expect(retry.messages.some((m) => /from the start|everything again|already on the/.test(m))).toBe(false);
      expect(holds(buds, 0, file)).toBe(true);
    },
  );

  it("never accepts an older package when the other bud's reads are answered by this one", async () => {
    const file = simPackage(0x10000, 28, chipOf("per-bud"));
    const older = simPackage(0x10000, 29, chipOf("per-bud"));
    const buds = budsFor("per-bud", file.length);
    buds.flash[1].set(older);
    const result = await attempt("per-bud", buds, [file, file], { relayReadsWrongBud: true });
    expect(result.error).toBeNull();
    expect(holds(buds, 0, file)).toBe(true);
    expect(holds(buds, 1, file)).toBe(true);
  });

  it("never keeps another package that ends in the same 4 KB", async () => {
    // The S65 left and right packages are the same length and share their last sector.
    const file = simPackage(0x10000, 28, chipOf("per-bud"));
    const other = Buffer.from(file);
    other.fill(0x3c, 0x5000, 0x6000);
    createHash("sha256").update(other.subarray(0x100)).digest().copy(other, 0);
    const buds = budsFor("per-bud", file.length);
    buds.flash[1].set(other);
    const result = await attempt("per-bud", buds, [file, file], { relayReadsWrongBud: true });
    expect(result.error).toBeNull();
    expect(holds(buds, 0, file)).toBe(true);
    expect(holds(buds, 1, file)).toBe(true);
  });

  it("does not rewrite a finished bud because the other one's copy was bad", async () => {
    const file = simPackage(0x40000, 30, chipOf("per-bud"));
    const buds = budsFor("per-bud", file.length);
    await attempt("per-bud", buds, [file, file], { fault: atWrite(700, "drop", 1) });
    buds.flash[1].fill(0, 0x1a00, 0x1a10);
    let partnerErases = 0;
    const second = await attempt("per-bud", buds, [file, file], {
      // The bad copy is found and rewritten; the link drops during that rewrite.
      fault: (e) =>
        e.cmd === RACE_CMD.STORAGE_PARTITION_ERASE && e.role === 1 && ++partnerErases === 50
          ? "drop"
          : undefined,
    });
    expect(second.error).toMatch(/link dropped/);
    const third = await attempt("per-bud", buds, [file, file]);
    expect(third.error).toBeNull();
    // Only its first and last 4 KB.
    expect(third.pages[0]).toBeLessThanOrEqual(32);
    expect(holds(buds, 1, file)).toBe(true);
  });

  describe("when the second bud drops off during a per-bud update", () => {
    const file = simPackage(0x20000, 40, chipOf("per-bud"));

    it.each([
      { when: "before its first command", after: 0 },
      { when: "in the middle of its write", after: 300 },
    ])("waits for it $when and carries on by itself", async ({ after }) => {
      const buds = budsFor("per-bud", file.length);
      let partnerWrites = 0;
      let agentChecked = false;
      let refusals = 0;
      const result = await attempt("per-bud", buds, [file, file], {
        fault: (e) => {
          if (e.cmd === RACE_CMD.STORAGE_PAGE_PROGRAM && e.role === 1) partnerWrites++;
          if (e.cmd === RACE_CMD.FOTA_INTEGRITY_CHECK && e.role === 0) agentChecked = true;
          return undefined;
        },
        // Longer than every retry the flasher makes on its own.
        partnerAway: () =>
          agentChecked && partnerWrites >= after && refusals < 20
            ? (refusals++, "refused")
            : undefined,
      });
      expect(result.error).toBeNull();
      expect(result.messages.some((m) => /Waiting for it to come back/.test(m))).toBe(true);
      // The first bud is not written again, and the second one continues where it was.
      expect(result.pages[0]).toBeLessThan(520);
      expect(result.pages[1]).toBeLessThan(520 + 32);
      expect(holds(buds, 0, file) && holds(buds, 1, file)).toBe(true);
    });

    it("stops with a clear message when it stays away, and keeps the first bud's copy", async () => {
      const buds = budsFor("per-bud", file.length);
      let agentChecked = false;
      const result = await attempt("per-bud", buds, [file, file], {
        fault: (e) => {
          if (e.cmd === RACE_CMD.FOTA_INTEGRITY_CHECK) agentChecked = true;
          return undefined;
        },
        partnerAway: () => (agentChecked ? "gone" : undefined),
      });
      expect(result.error).toMatch(/did not come back\. Nothing was installed/);
      expect(result.link.committed).toEqual([]);
      const retry = await attempt("per-bud", buds, [file, file]);
      expect(retry.error).toBeNull();
      // Only its first and last 4 KB.
      expect(retry.pages[0]).toBeLessThanOrEqual(32);
    });

    describe.each(["the same file", "a left and a right file"])("with %s", (files) => {
      const right = files === "the same file" ? file : simPackage(0x20000, 41, chipOf("per-bud"));

      it.each([
        { when: "before its first page", after: 0, silentSide: false },
        { when: "before its first page, and sides are unknown", after: 0, silentSide: true },
        { when: "and neither side nor flash can be read", after: 0, silentSide: true, noReads: true },
        { when: "in the middle of its write", after: 200, silentSide: false },
        { when: "in the middle, and sides are unknown", after: 200, silentSide: true },
      ])("installs nothing when it comes back as the connected bud ($when)", async (c) => {
        const buds = budsFor("per-bud", file.length);
        // A complete older package on the second bud passes that bud's own check.
        if (c.after === 0) buds.flash[1].set(simPackage(0x20000, 42, chipOf("per-bud")));
        let partnerWrites = 0;
        let agentChecked = false;
        let refusals = 0;
        const result = await attempt("per-bud", buds, [file, right], {
          silentSide: c.silentSide,
          fault: (e) => {
            if (e.cmd === RACE_CMD.STORAGE_PAGE_PROGRAM && e.role === 1) partnerWrites++;
            if (e.cmd === RACE_CMD.FOTA_INTEGRITY_CHECK && e.role === 0) agentChecked = true;
            return "noReads" in c && e.cmd === RACE_CMD.STORAGE_PAGE_READ ? "no-reply" : undefined;
          },
          partnerAway: () => {
            if (!agentChecked || partnerWrites < c.after || refusals >= 20) return undefined;
            if (++refusals === 20) buds.connected = 1;
            return "refused";
          },
        });
        expect(result.link.committed).toEqual([]);
        if (c.silentSide && right !== file) {
          expect(result.error).toMatch(/could not read which side.*Nothing was written/);
          expect(result.link.count(RACE_CMD.STORAGE_PARTITION_ERASE)).toBe(0);
          return;
        }
        // Waiting is no use when nothing can tell the buds apart afterwards.
        if ("noReads" in c) expect(result.error).toMatch(/Partner relay rejected/);
        else expect(result.error).toMatch(/(switched roles|last check).*Nothing was installed/);
        // The finished bud was not written over with the other side's file.
        expect(holds(buds, 0, file)).toBe(true);
        const retry = await attempt("per-bud", buds, [file, right]);
        expect(retry.error).toBeNull();
        expect(holds(buds, 0, file) && holds(buds, 1, right)).toBe(true);
      });

      it.each([
        { when: "right after the first bud is done", at: 0, silentSide: false },
        { when: "right after the first bud, and sides are unknown", at: 0, silentSide: true },
        { when: "while the second bud is written", at: 200, silentSide: false },
        { when: "while the second bud is written, and sides are unknown", at: 200, silentSide: true },
      ])("installs nothing when the buds swap roles without a pause ($when)", async (c) => {
        const { at, silentSide } = c;
        const buds = budsFor("per-bud", file.length);
        let partnerWrites = 0;
        const result = await attempt("per-bud", buds, [file, right], {
          silentSide,
          fault: (e) => {
            if (e.cmd === RACE_CMD.FOTA_WRITE_STATE && e.role === 0 && at === 0) buds.connected = 1;
            if (e.cmd === RACE_CMD.STORAGE_PAGE_PROGRAM && e.role === 1 && ++partnerWrites === at) {
              buds.connected = 1;
            }
            return undefined;
          },
        });
        expect(result.error).toMatch(/Nothing was (installed|written)|integrity check/);
        expect(result.link.committed).toEqual([]);
        if (at === 0 && !(silentSide && right !== file)) expect(holds(buds, 0, file)).toBe(true);
      });
    });

    it("stops when it keeps rejecting a command, without waiting for it", async () => {
      const buds = budsFor("per-bud", file.length);
      const link = new SimLink(buds, { family: "ab1562", fileLength: [file.length, file.length] });
      const race = new RaceClient(link);
      const relay = race.relayRaceFrame.bind(race);
      race.relayRaceFrame = async (inner, peer, cmd, ...rest) => {
        const reply = await relay(inner, peer, cmd, ...rest);
        return cmd === RACE_CMD.STORAGE_PAGE_PROGRAM
          ? { ...reply, payload: new Uint8Array([5, 0, 1]) }
          : reply;
      };
      await expect(
        flashHr1562TwsFota(race, file, file, { type: 5, id: 6 }, { onProgress: () => {} }),
      ).rejects.toThrow(/Failed writing second bud.*status 0x5/);
      // Five tries of one page, and no second round.
      expect(link.count(RACE_CMD.STORAGE_PAGE_PROGRAM, 1)).toBe(5);
      await race.close();
    });

    it("never writes a left file to the right bud after a swap spoiled a continued copy", async () => {
      const right = simPackage(0x20000, 41, chipOf("per-bud"));
      const buds = budsFor("per-bud", file.length);
      await attempt("per-bud", buds, [file, right], { fault: atWrite(300, "drop") });
      let writes = 0;
      const result = await attempt("per-bud", buds, [file, right], {
        silentSide: () => writes > 0,
        fault: (e) => {
          if (e.cmd === RACE_CMD.STORAGE_PAGE_PROGRAM && ++writes === 60) buds.connected = 1;
          return undefined;
        },
      });
      expect(result.error).toMatch(/could not confirm.*Nothing was installed/);
      expect(holds(buds, 1, file)).toBe(false);
      expect(result.link.committed).toEqual([]);
    });

    it.each([
      { name: "keeps its ready state in the first page", options: { stateInFirstPage: true } },
      { name: "stops saying its side once the update runs", options: { quietLater: true } },
      {
        name: "then falls back to a value that is the same on both buds",
        options: { quietLater: true, nvkeySide: "left" as const },
      },
      { name: "never says its side", options: { silentSide: true } },
      // Every AB1562AE bud in the user logs so far.
      { name: "only has its side stored", options: { silentSide: true, nvkeySide: "own" as const } },
      {
        name: "only has its side stored and keeps its ready state in the first page",
        options: { silentSide: true, nvkeySide: "own" as const, stateInFirstPage: true },
      },
    ])("does not stop a normal update on a bud that $name", async ({ options }) => {
      const { quietLater, ...rest } = { quietLater: false, ...options };
      const right = simPackage(0x20000, 41, chipOf("per-bud"));
      const sideKnown = !("silentSide" in options) || "nvkeySide" in options;
      for (const other of sideKnown ? [file, right] : [file]) {
        for (const connected of [0, 1] as const) {
          const buds = budsFor("per-bud", file.length);
          buds.connected = connected;
          let writes = 0;
          const result = await attempt("per-bud", buds, [file, other], {
            ...(quietLater ? { silentSide: () => writes > 0 } : {}),
            ...rest,
            fault: (e) => {
              if (e.cmd === RACE_CMD.STORAGE_PAGE_PROGRAM) writes++;
              return undefined;
            },
          });
          expect(result.error).toBeNull();
        }
      }
    });

    it("does not erase the finished bud when nothing can tell the buds apart any more", async () => {
      const buds = budsFor("per-bud", file.length);
      let agentChecked = false;
      let refusals = 0;
      const result = await attempt("per-bud", buds, [file, file], {
        silentSide: () => refusals > 0,
        fault: (e) => {
          if (e.cmd === RACE_CMD.FOTA_INTEGRITY_CHECK && e.role === 0) agentChecked = true;
          return e.cmd === RACE_CMD.STORAGE_PAGE_READ ? "no-reply" : undefined;
        },
        partnerAway: () => {
          if (!agentChecked || refusals >= 20) return undefined;
          if (++refusals === 20) buds.connected = 1;
          return "refused";
        },
      });
      expect(result.error).toMatch(/could not confirm.*Nothing was installed/);
      expect(result.link.committed).toEqual([]);
      expect(holds(buds, 0, file)).toBe(true);
    });

    describe("when the side can't be read reliably", () => {
      const right = simPackage(0x20000, 41, chipOf("per-bud"));
      const older = simPackage(0x20000, 42, chipOf("per-bud"));
      const asked = (e: SimEvent) => e.cmd === RACE_CMD.GET_AUDIO_CHANNEL;

      it.each([
        RACE_CMD.FOTA_START,
        RACE_CMD.STORAGE_PARTITION_ERASE,
        RACE_CMD.STORAGE_PAGE_PROGRAM,
        RACE_CMD.FOTA_INTEGRITY_CHECK,
        RACE_CMD.FOTA_WRITE_STATE,
      ])("installs nothing after a swap at command %i on buds that only have their side stored", async (at) => {
        for (const other of [file, right]) {
          for (const nth of [0, 1]) {
            const buds = budsFor("per-bud", file.length);
            buds.flash[1].set(older);
            const result = await attempt("per-bud", buds, [file, other], {
              silentSide: true,
              nvkeySide: "own",
              fault: (e) => {
                if (e.cmd === at && e.n === nth) buds.connected = 1;
                return undefined;
              },
            });
            expect(result.error).toMatch(/switched roles.*Nothing was installed/);
            expect(result.link.committed).toEqual([]);
          }
        }
      });

      it("writes a rejected continued copy again on buds that only have their side stored", async () => {
        const buds = budsFor("per-bud", file.length);
        const stored = { silentSide: true, nvkeySide: "own" as const };
        await attempt("per-bud", buds, [file, right], { ...stored, fault: atWrite(300, "drop") });
        const result = await attempt("per-bud", buds, [file, right], {
          ...stored,
          failIntegrityChecks: 1,
        });
        expect(result.error).toBeNull();
        expect(result.messages.some((m) => /did not pass its check/.test(m))).toBe(true);
      });

      it("writes no left or right file to a bud that stopped saying its side", async () => {
        for (const swapAt of [RACE_CMD.FOTA_START, RACE_CMD.STORAGE_PARTITION_ERASE]) {
          const buds = budsFor("per-bud", file.length);
          let quiet = false;
          const result = await attempt("per-bud", buds, [file, right], {
            silentSide: () => quiet,
            fault: (e) => {
              if (e.cmd === swapAt && e.n === 0) {
                quiet = true;
                buds.connected = 1;
              }
              return undefined;
            },
          });
          expect(result.error).toMatch(/could not confirm.*Nothing was installed/);
          expect(result.link.count(RACE_CMD.STORAGE_PAGE_PROGRAM)).toBe(0);
        }
      });

      it.each([
        { lost: 1, swap: true, error: /switched roles.*Nothing was installed/ },
        { lost: 3, swap: false, error: /could not confirm.*Nothing was installed/ },
        { lost: 2, swap: false, error: null },
      ])("asks again after $lost lost answers (swap: $swap)", async ({ lost, swap, error }) => {
        const buds = budsFor("per-bud", file.length);
        buds.connected = 1;
        const result = await attempt("per-bud", buds, [file, right], {
          // The stored setting says "left" on both buds. The connected one is the right one.
          nvkeySide: "left",
          fault: (e) => {
            if (e.cmd === RACE_CMD.FOTA_START && swap) buds.connected = 0;
            return asked(e) && e.n < lost ? "no-reply" : undefined;
          },
        });
        if (error) {
          expect(result.error).toMatch(error);
          expect(result.link.count(RACE_CMD.STORAGE_PARTITION_ERASE)).toBe(0);
        } else expect(result.error).toBeNull();
      });

      it.each(["the same file", "a left and a right file"])(
        "notices when an older package on the other bud passes the check (%s)",
        async (files) => {
          const same = files === "the same file";
          const buds = budsFor("per-bud", file.length);
          buds.flash[1].set(older);
          let writes = 0;
          const result = await attempt("per-bud", buds, [file, same ? file : right], {
            silentSide: same ? true : () => writes > 0,
            fault: (e) => {
              if (e.cmd === RACE_CMD.STORAGE_PAGE_PROGRAM) writes++;
              if (e.cmd === RACE_CMD.FOTA_INTEGRITY_CHECK && e.n === 0) buds.connected = 1;
              return undefined;
            },
          });
          expect(result.error).toMatch(/switched roles.*Nothing was installed/);
          expect(result.link.committed).toEqual([]);
          expect(result.link.count(RACE_CMD.FOTA_WRITE_STATE)).toBe(0);
        },
      );

      it("carries on when one answer is lost after the second bud came back", async () => {
        const buds = budsFor("per-bud", file.length);
        let agentChecked = false;
        let refusals = 0;
        let lostAnswer = false;
        const result = await attempt("per-bud", buds, [file, file], {
          fault: (e) => {
            if (e.cmd === RACE_CMD.FOTA_INTEGRITY_CHECK && e.role === 0) agentChecked = true;
            if (e.cmd === RACE_CMD.STORAGE_PAGE_READ) return "no-reply";
            if (!asked(e) || refusals < 20 || lostAnswer) return undefined;
            lostAnswer = true;
            return "no-reply";
          },
          partnerAway: () => (agentChecked && refusals < 20 ? (refusals++, "refused") : undefined),
        });
        expect(result.error).toBeNull();
        expect(lostAnswer).toBe(true);
      });

      it("does not install on one bud when the other is gone before the last check", async () => {
        const buds = budsFor("per-bud", file.length);
        let ready = false;
        const result = await attempt("per-bud", buds, [file, file], {
          silentSide: true,
          fault: (e) => {
            if (e.cmd === RACE_CMD.FOTA_INTEGRITY_CHECK && e.role === 0 && e.n > 0) ready = true;
            return undefined;
          },
          partnerAway: () => (ready ? "gone" : undefined),
        });
        expect(result.error).toMatch(/did not answer the last check.*Nothing was installed/);
        expect(result.link.committed).toEqual([]);
      });

      it("still installs on buds that ignore a second check but are there", async () => {
        const buds = budsFor("per-bud", file.length);
        const result = await attempt("per-bud", buds, [file, file], {
          silentSide: true,
          fault: (e) => (e.cmd === RACE_CMD.FOTA_INTEGRITY_CHECK && e.n > 1 ? "no-reply" : undefined),
        });
        expect(result.error).toBeNull();
      });
    });

    it("does not take a single answer for a bud that is back", async () => {
      const buds = budsFor("per-bud", file.length);
      let partnerWrites = 0;
      let relayed = 0;
      const result = await attempt("per-bud", buds, [file, file], {
        fault: (e) => {
          if (e.cmd === RACE_CMD.STORAGE_PAGE_PROGRAM && e.role === 1) partnerWrites++;
          return undefined;
        },
        // Answers one relayed command in eight until it is really back.
        partnerAway: (cmd) =>
          partnerWrites >= 100 && cmd === RACE_CMD.RELAY_PASS_TO_DST && relayed < 24
            ? ++relayed % 8 === 0
              ? undefined
              : "refused"
            : undefined,
      });
      expect(result.error).toBeNull();
      expect(holds(buds, 1, file)).toBe(true);
    });

    it("does not start when the sides changed since the files were picked", async () => {
      const buds = budsFor("per-bud", file.length);
      const right = simPackage(0x20000, 41, chipOf("per-bud"));
      const link = new SimLink(buds, { family: "ab1562", fileLength: [file.length, file.length] });
      const race = new RaceClient(link);
      await expect(
        // Bud 0, the left one, is connected.
        flashHr1562TwsFota(race, right, file, { type: 5, id: 6 }, {
          onProgress: () => {},
          agentSide: "right",
        }),
      ).rejects.toThrow(/not the one that was checked before\. Nothing was written/);
      expect(link.count(RACE_CMD.STORAGE_PARTITION_ERASE)).toBe(0);
      await race.close();
    });

    it("stops after two returns, and at once when cancelled or cut off while waiting", async () => {
      const waits = (m: string[]) =>
        m.filter((x, i) => /Waiting for it/.test(x) && !/Waiting for it/.test(m[i - 1] ?? "")).length;
      const lossy = budsFor("per-bud", file.length);
      let sinceBack = 0;
      let refusals = 0;
      const flapping = await attempt("per-bud", lossy, [file, file], {
        fault: (e) => {
          if (e.cmd === RACE_CMD.STORAGE_PAGE_PROGRAM && e.role === 1) sinceBack++;
          return undefined;
        },
        partnerAway: () => {
          if (sinceBack < 50) return undefined;
          if (++refusals < 20) return "refused";
          refusals = sinceBack = 0;
          return undefined;
        },
      });
      expect(flapping.error).toMatch(/second bud/);
      expect(waits(flapping.messages)).toBe(2);

      for (const how of ["cancel", "drop"] as const) {
        const buds = budsFor("per-bud", file.length);
        const link: SimLink = new SimLink(buds, {
          family: "ab1562",
          fileLength: [file.length, file.length],
          partnerAway: (): "refused" | undefined => (link.count(RACE_CMD.FOTA_WRITE_STATE) ? "refused" : undefined),
        });
        const race = new RaceClient(link);
        const stop = new AbortController();
        let seen = 0;
        const run = flashHr1562TwsFota(race, file, file, { type: 5, id: 6 }, {
          signal: stop.signal,
          onProgress: (p) => {
            if (!/Waiting for it/.test(p.message) || seen++) return;
            if (how === "cancel") stop.abort();
            else void link.close();
          },
        });
        await expect(run).rejects.toThrow(how === "cancel" ? /cancelled/ : /link dropped/);
        expect(seen).toBe(1);
        await race.close();
      }
    });

    it("does not start when it is not answering at all", async () => {
      const buds = budsFor("per-bud", file.length);
      const result = await attempt("per-bud", buds, [file, file], { partnerAway: () => "gone" });
      expect(result.error).toMatch(/Both buds must be connected.*Nothing was written/);
      expect(result.link.count(RACE_CMD.STORAGE_PARTITION_ERASE)).toBe(0);
      expect(result.pages).toEqual([0, 0]);
    });
  });

  it("gives up on continuing when attempts keep stopping at the same place", async () => {
    const file = simPackage(0x20000, 31, chipOf("max"));
    const buds = budsFor("max", file.length);
    await attempt("max", buds, [file, file], { fault: atWrite(200, "drop") });
    const continued: boolean[] = [];
    for (let i = 0; i < 4; i++) {
      const r = await attempt("max", buds, [file, file], { fault: atWrite(0, "drop-before") });
      continued.push(r.messages.some((m) => /already on the headset/.test(m)));
    }
    expect(continued.slice(0, 3)).toEqual([true, true, false]);
    expect((await attempt("max", buds, [file, file])).error).toBeNull();
    expect(holds(buds, 0, file)).toBe(true);
  });
});
