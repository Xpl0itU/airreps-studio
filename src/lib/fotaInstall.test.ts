import { afterEach, beforeEach, describe, expect, it, vi } from "vitest";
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
