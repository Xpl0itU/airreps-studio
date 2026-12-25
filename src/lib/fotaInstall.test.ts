import { afterEach, beforeEach, describe, expect, it, vi } from "vitest";
import { FLASH_EN } from "../i18n/parts/flash.en";
import { FLASH_ZH } from "../i18n/parts/flash.zh";
import type { FlashError } from "./flashText";
import { type FotaProgress, flashSingleFota, flashTwsFota } from "./fota";
import { flashHr1562TwsFota } from "./hrFota";
import { RACE_CMD, RaceClient } from "./race";
import { SECTOR, SimBuds, type SimFault, SimLink, simPackage } from "./testing/budSimulator";
import { saying } from "./testing/flashLines";

/** The waits in the engines are seconds long and the simulator answers at once. */
beforeEach(() => {
  const real = globalThis.setTimeout;
  vi.stubGlobal("setTimeout", (fn: () => void, ms = 0) => real(fn, ms / 100));
});
afterEach(() => vi.unstubAllGlobals());

const FILE = simPackage(4 * SECTOR, 1);
const HR_FILE = simPackage(4 * SECTOR, 2, "AB1562AE");

type Engine = "pair" | "headset" | "per-bud";

/** Writes one update and stops before the install. */
async function written(
  engine: Engine,
  fault: (cmd: number, n: number) => SimFault = () => undefined,
  agentSide?: "left" | "right",
) {
  const file = engine === "per-bud" ? HR_FILE : FILE;
  const link = new SimLink(new SimBuds(engine === "per-bud" ? 0x08300000 : 0x4a0000, file.length), {
    family: { pair: "ab157x", headset: "ab1568-headset", "per-bud": "ab1562" }[engine] as "ab157x",
    fileLength: [file.length, file.length],
    perBudCommit: engine === "per-bud",
    fault: (e) => fault(e.cmd, e.n),
  });
  const race = new RaceClient(link);
  const lines: FotaProgress[] = [];
  const options = {
    onProgress: (p: FotaProgress) => void lines.push(p),
    expectedDeviceVersion: "V310.1.865.8",
    allowNonAB1571: true,
    agentSide,
  };
  const { commit } =
    engine === "pair"
      ? await flashTwsFota(race, file, 90, 90, options)
      : engine === "headset"
        ? await flashSingleFota(race, file, 90, options)
        : await flashHr1562TwsFota(race, file, file, { type: 5, id: 6 }, options);
  return { commit, lines, link };
}

const INSTALL: number[] = [RACE_CMD.FOTA_TWS_COMMIT, RACE_CMD.FOTA_COMMIT];

describe("how sure Studio is that an update was installed", () => {
  it.each<Engine>(["pair", "headset", "per-bud"])("%s: the earbuds said yes and restarted", async (engine) => {
    const { commit } = await written(engine);
    await expect(commit()).resolves.toEqual({ outcome: "acknowledged" });
  });

  /** The last install command each engine sends: a pair written one by one gets two. */
  const LAST: [Engine, number][] = [
    ["pair", 0],
    ["headset", 0],
    ["per-bud", 1],
  ];
  const atLast = (last: number, fault: SimFault) => (cmd: number, n: number) =>
    INSTALL.includes(cmd) && n === last ? fault : undefined;

  it.each(LAST)("%s: they restarted without an answer, which proves nothing", async (engine, last) => {
    const { commit, lines, link } = await written(engine, atLast(last, "no-reply"));
    await expect(commit()).resolves.toEqual({ outcome: "link-closed" });
    expect(link.committed).toHaveLength(engine === "headset" ? 1 : 2);
    expect(lines.filter((line) => line.text?.key.startsWith("flash.done."))).toEqual([]);
  });

  it.each(LAST)("%s: the link broke while the command was being sent", async (engine, last) => {
    const { commit } = await written(engine, atLast(last, "drop"));
    await expect(commit()).rejects.toEqual(saying("flash.commit.unknown"));
  });

  it("does not send the install command over a closed link", async () => {
    const { commit, link } = await written("pair");
    await link.close();
    await expect(commit()).rejects.toEqual(saying("flash.commit.notSent"));
    expect(link.committed).toEqual([]);
  });
});

describe("a second earbud that cannot take its file", () => {
  it("is not reported as if nothing had been written yet", async () => {
    const bigger = simPackage(5 * SECTOR, 3, "AB1562AE");
    const link = new SimLink(new SimBuds(0x08300000, HR_FILE.length), {
      family: "ab1562",
      fileLength: [HR_FILE.length, bigger.length],
      perBudCommit: true,
    });
    const update = flashHr1562TwsFota(
      new RaceClient(link),
      HR_FILE,
      bigger,
      { type: 5, id: 6 },
      { onProgress: () => {}, agentSide: "left" },
    );
    await expect(update).rejects.toEqual(
      saying("flash.file.tooBig.both", "right earbud: 20480 of 16384 bytes"),
    );
    expect(link.count(RACE_CMD.STORAGE_PAGE_PROGRAM, 0)).toBeGreaterThan(0);
    expect(link.count(RACE_CMD.STORAGE_PAGE_PROGRAM, 1)).toBe(0);
    // The two texts such an answer can lead to.
    for (const key of ["flash.file.tooBig.both", "flash.badReply.both"] as const) {
      expect(FLASH_EN[key]).toContain("Nothing was installed.");
      expect(FLASH_EN[key]).not.toContain("written");
      expect(FLASH_ZH[key]).not.toContain("写入");
    }
  });
});

describe("which earbud a progress line is about", () => {
  const named = async (engine: Engine, side?: "left" | "right") => {
    const { lines } = await written(engine, undefined, side);
    const writes = lines.filter((line) => line.text?.key.startsWith("flash.write."));
    return [...new Set(writes.map((line) => `${line.bud} ${line.text?.key}`))];
  };

  it.each<Engine>(["pair", "per-bud"])("%s: by side when it is known", async (engine) => {
    expect(await named(engine, "right")).toEqual(["1 flash.write.right", "2 flash.write.left"]);
    expect(await named(engine, "left")).toEqual(["1 flash.write.left", "2 flash.write.right"]);
  });

  it.each<Engine>(["pair", "per-bud"])("%s: by turn when it is not", async (engine) => {
    expect(await named(engine)).toEqual(["1 flash.write.first", "2 flash.write.second"]);
  });

  it("names no earbud on a headset", async () => {
    expect(await named("headset")).toEqual(["undefined flash.write.headset"]);
  });
});

describe("a headset whose two sides get their own file", () => {
  /** Every text of one update, and how it ended. */
  const read = async (fault: (cmd: number, relayed: boolean) => SimFault) => {
    const link = new SimLink(new SimBuds(0x08300000, HR_FILE.length), {
      family: "ab1562",
      fileLength: [HR_FILE.length, HR_FILE.length],
      perBudCommit: true,
      fault: (e) => fault(e.cmd, e.role === 1),
    });
    const said: string[] = [];
    const failure = await flashHr1562TwsFota(
      new RaceClient(link),
      HR_FILE,
      HR_FILE,
      { type: 5, id: 6 },
      { onProgress: (p) => void said.push(p.text!.key), agentSide: "left", headset: true },
    )
      .then(({ commit }) => commit())
      .then(() => null, (e: FlashError) => e);
    const error = failure?.text.key ?? null;
    return { error, log: failure?.message, keys: [...new Set([...said, ...(error ? [error] : [])])] as (keyof typeof FLASH_EN)[] };
  };
  const at = (command: number, onOther: boolean, fault: SimFault) => (cmd: number, relayed: boolean) =>
    cmd === command && relayed === onOther ? fault : undefined;

  it.each<[string, string | null, (cmd: number, relayed: boolean) => SimFault]>([
    ["is updated", null, () => undefined],
    ["loses its other side", "flash.noAnswer.headset", at(RACE_CMD.FOTA_START, true, "no-reply")],
    ["fails its check", "flash.noAnswer.headset", at(RACE_CMD.FOTA_INTEGRITY_CHECK, false, "no-reply")],
    ["drops after the first install command", "flash.commit.oneUnknown.headset", at(RACE_CMD.FOTA_COMMIT, true, "drop")],
  ])("reads nothing about two earbuds and their case when it %s", async (_, ending, fault) => {
    const { error, keys } = await read(fault);
    expect(error).toBe(ending);
    expect(keys.length).toBeGreaterThan(1);
    for (const key of keys) {
      expect(FLASH_EN[key], key).not.toMatch(/earbud|\bcase\b/i);
      expect(FLASH_ZH[key], key).not.toMatch(/两只耳机|充电盒|左耳|右耳/);
    }
  });

  it.each<[string, number, SimFault, string]>([
    ["start", RACE_CMD.FOTA_START, "no-reply", "flash.noAnswer.headset"],
    ["erase", RACE_CMD.STORAGE_PARTITION_ERASE, "no-reply", "flash.noAnswer.headset"],
    ["write", RACE_CMD.STORAGE_PAGE_PROGRAM, "no-reply", "flash.noAnswer.headset"],
    // Pages that were confirmed and never arrived make the check fail.
    ["check", RACE_CMD.STORAGE_PAGE_PROGRAM, "lost", "flash.checkFailed.headset"],
  ])("names the side in the log when the %s fails", async (_, command, fault, key) => {
    for (const [onOther, side] of [[false, "left"], [true, "right"]] as const) {
      const { error, log } = await read(at(command, onOther, fault));
      expect(error).toBe(key);
      expect(log).toContain(`${side} earbud`);
    }
  });
});
