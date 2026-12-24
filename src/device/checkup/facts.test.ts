import { describe, expect, it, vi } from "vitest";
import { BluetrumDemoTransport } from "../../lib/bluetrum";
import { DemoTransport } from "../../lib/transport";
import { demoSession } from "../../testing/demoSession";
import { READ_STAGES, readFacts, readLink, type ReadStage } from "./facts";

vi.mock("../../session", () => ({}));

const reads = async (session: Parameters<typeof readFacts>[0], headset = false) => {
  const stages: Array<[ReadStage, boolean]> = [];
  const result = await readFacts(session, { headset, points: [], onStage: (stage, ok) => stages.push([stage, ok]) });
  return { ...result, stages };
};

describe("what Studio reads before the first question", () => {
  it.each(["yfy", "huilian", "hr", "bluetrum"] as const)("reports every stage it announced, in order (%s)", async (chipset) => {
    const { session } = await demoSession(chipset);
    const { stages, facts } = await reads(session);
    expect(stages.map(([stage]) => stage)).toEqual(READ_STAGES[chipset]);
    expect(stages.every(([, ok]) => ok)).toBe(true);
    expect(facts.bothReachable).toBe(true);
    expect(await readLink(session)).toBe(true);
  });

  it("reads the values of TigerBuilder earbuds", async () => {
    const { session } = await demoSession("yfy");
    const { facts, fresh } = await reads(session);
    expect(facts).toMatchObject({ sidesMatch: true, noiseSwitch: true, tapOff: { left: false, right: false } });
    expect(facts.level.left).toBeGreaterThan(0);
    expect(fresh.settings).toBeDefined();
  });

  it("notices a missing earbud, and does not compare it with the other one", async () => {
    const { session, transport } = await demoSession("yfy");
    (transport as DemoTransport).peerConnected = false;
    const { facts } = await reads(session);
    expect(facts.bothReachable).toBe(false);
    expect(facts.sidesMatch).toBeNull();
    expect(await readLink(session)).toBe(false);
  });

  it("knows nothing when the connection is gone, instead of calling an earbud missing", async () => {
    const { session, transport } = await demoSession("yfy");
    await transport.close();
    const { facts, stages, fresh } = await reads(session);
    expect(stages.every(([, ok]) => !ok)).toBe(true);
    // Nothing of this may replace what Home shows from the last good read.
    expect(fresh).toEqual({ info: undefined, settings: undefined });
    expect(facts).toMatchObject({
      bothReachable: null,
      sidesMatch: null,
      firmwareOld: null,
      level: { left: null, right: null },
      noiseOff: null,
      inEar: null,
      tapOff: { left: null, right: null },
      pressLow: { left: null, right: null },
    });
    expect(await readLink(session)).toBeNull();
  });

  it("does not ask headphones for a second earbud", async () => {
    const { session, transport } = await demoSession("yfy");
    (transport as DemoTransport).peerConnected = false;
    expect((await reads(session, true)).facts.bothReachable).toBeNull();
  });

  it("claims no level for Bluetrum earbuds, which tell none", async () => {
    const { session, transport } = await demoSession("bluetrum");
    expect(transport).toBeInstanceOf(BluetrumDemoTransport);
    expect((await reads(session)).facts.level).toEqual({ left: null, right: null });
  });
});
