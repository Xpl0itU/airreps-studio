import { describe, expect, it, vi } from "vitest";
import { appendBluetrumCrc16, BluetrumClient } from "../../lib/bluetrum";
import { BluetrumDemoTransport } from "../../lib/demo/bluetrum";
import { DemoTransport } from "../../lib/demo/airoha";
import type { BluetrumSession, Session } from "../../session";
import { demoSession } from "../../testing/demoSession";
import { READ_STAGES, readFacts, readLink, type Fresh, type ReadStage } from "./facts";
import { problemsFor } from "./rules";

vi.mock("../../session", () => ({}));

const reads = async (session: Session, headset = false) => {
  const stages: Array<[ReadStage, boolean]> = [];
  const fresh: Fresh[] = [];
  const facts = await readFacts(session, {
    headset,
    points: [],
    onStage: (stage, ok) => stages.push([stage, ok]),
    onFresh: (part) => fresh.push(part),
  });
  return { facts, fresh, stages };
};

/** The same demo earbuds, as another model. */
async function model(chipset: Session["chipset"], info: object): Promise<Session> {
  const { session } = await demoSession(chipset);
  return { ...session, info: { ...session.info, ...info } } as Session;
}

describe("what Studio reads before the first question", () => {
  it.each(["yfy", "huilian", "hr"] as const)("reports every stage it announced, in order (%s)", async (chipset) => {
    const { session } = await demoSession(chipset);
    const { stages, facts } = await reads(session);
    expect(stages.map(([stage]) => stage)).toEqual(READ_STAGES[chipset]);
    expect(stages.every(([, ok]) => ok)).toBe(true);
    expect(facts.bothReachable).toBe(true);
    expect(await readLink(session)).toBe(true);
  });

  it("reads the values of TigerBuilder earbuds", async () => {
    const { session } = await demoSession("yfy");
    const { facts } = await reads(session);
    expect(facts).toMatchObject({ sidesMatch: true, noiseSwitch: true, tapOff: { left: false, right: false } });
    expect(facts.level.left).toBeGreaterThan(0);
  });

  it("passes on what it read before the slow read of the firmware begins", async () => {
    const { session, transport } = await demoSession("yfy");
    if (session.chipset !== "yfy") throw new Error("wrong demo");
    const order: string[] = [];
    const verify = session.yfy.verifyInstalledFirmware.bind(session.yfy);
    session.yfy.verifyInstalledFirmware = (opts) => {
      order.push("firmware");
      return verify(opts);
    };
    await readFacts(session, {
      headset: false,
      points: [],
      onStage: () => {},
      onFresh: (part) => order.push(Object.keys(part)[0]),
    });
    expect(order).toEqual(["info", "settings", "firmware"]);
    await transport.close();
  });

  it.each(["huilian", "hr"] as const)("says when the battery level was read (%s)", async (chipset) => {
    const { session } = await demoSession(chipset);
    const before = Date.now();
    const { fresh } = await reads(session);
    expect((fresh[0].info as { batteryUpdatedAt: number }).batteryUpdatedAt).toBeGreaterThanOrEqual(before);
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
    expect(fresh).toEqual([]);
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
});

describe("Bluetrum earbuds", () => {
  /** As the older chips answer: "EQ0*" instead of "EQ1*". */
  class OldChip extends BluetrumDemoTransport {
    private listeners: Array<(chunk: Uint8Array) => void> = [];
    onData(cb: (chunk: Uint8Array) => void) {
      this.listeners.push(cb);
      return super.onData(cb);
    }
    async write(data: Uint8Array) {
      if (new TextDecoder().decode(data) !== "EQ?#") return super.write(data);
      const reply = appendBluetrumCrc16(new Uint8Array([0x45, 0x51, 0x30, 0x2a, 0x06, 0x00, 0x0a, 0x00, 0x00, 0x01]));
      setTimeout(() => this.listeners.forEach((cb) => cb(reply)), 1);
    }
  }
  const session = async (transport: BluetrumDemoTransport) => {
    const bt = new BluetrumClient(transport);
    return { id: 1, kind: "demo", chipset: "bluetrum", bt, ...(await bt.handshakeAndRead()) } as unknown as BluetrumSession;
  };

  it.each([
    [1, BluetrumDemoTransport],
    [0, OldChip],
  ])("are not called linked or missing from their equalizer alone (EQ%i)", async (version, Transport) => {
    const s = await session(new Transport());
    expect(s.info.eqCaps.protocolVersion).toBe(version);
    const { facts, stages } = await reads(s);
    expect(facts.bothReachable).toBeNull();
    expect(stages).toEqual([["link", false]]);
    expect(await readLink(s)).toBeNull();
  });

  it.each([true, false])("say it themselves once the update link was read (%s)", async (linked) => {
    const transport = new BluetrumDemoTransport();
    transport.twsConnected = linked;
    const s = await session(transport);
    const fot = await s.bt.probeFotInfo();
    const told = { ...s, info: { ...s.info, fot, twsConnected: fot.twsConnected } };
    expect((await reads(told)).facts.bothReachable).toBe(linked);
  });

  it("tell no battery level", async () => {
    expect((await reads(await session(new BluetrumDemoTransport()))).facts.level).toEqual({ left: null, right: null });
  });
});

describe("what fits the model", () => {
  it.each([
    ["Pro 3 V7 TB", "yfy", { firmwareVersion: "V310.1.865.10" }, { tips: true, noiseSwitch: true }],
    ["AirPods 4 TB", "yfy", { firmwareVersion: "V310.1.605.27" }, { tips: false, noiseSwitch: true }],
    ["AirPods 3 TB", "yfy", { firmwareVersion: null, modelNumber: "A2565", sdkVersion: "AB1562" }, { tips: false, noiseSwitch: false }],
    ["AirPods 2 TB", "yfy", { firmwareVersion: null, modelNumber: "A2032", sdkVersion: "AB1562" }, { tips: false, noiseSwitch: false }],
    ["an unknown TB model", "yfy", { firmwareVersion: "V310.1.999.1", modelNumber: null }, { tips: true, noiseSwitch: true }],
    ["AirPods 4 Huilian", "huilian", { chipModel: "H2", productModel: "AirPods 4", supportsAnc: true }, { tips: false, noiseSwitch: true }],
    ["Huilian without noise control", "huilian", { supportsAnc: false }, { tips: true, noiseSwitch: false }],
    ["HR without noise control", "hr", { supportsAnc: false }, { tips: true, noiseSwitch: false }],
    ["AirPods 4 Bluetrum", "bluetrum", { modelNumber: "A3053", ancSupported: false }, { tips: false, noiseSwitch: false }],
    ["Pro 3 Bluetrum", "bluetrum", { modelNumber: "A3064", ancSupported: true }, { tips: true, noiseSwitch: true }],
  ] as const)("asks about tips and noise cancelling only where there are any (%s)", async (_name, chipset, info, expected) => {
    const { facts } = await reads(await model(chipset, info));
    expect(facts).toMatchObject(expected);
    expect(problemsFor(facts).includes("noise")).toBe(expected.noiseSwitch);
  });

  it("knows that headphones have no tips", async () => {
    const { facts } = await reads(await model("yfy", { firmwareVersion: "V152.6.20.126" }), true);
    expect(facts.tips).toBe(false);
  });
});
