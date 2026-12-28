import { afterEach, beforeEach, describe, expect, it, vi } from "vitest";
import { tigerBuilderDemo } from "../testing/demo";
import { DemoTransport } from "./demo/airoha";
import {
  NOD_ASK,
  NOD_CLEAR,
  NOD_OFF,
  NOD_SAVE,
  NOD_TEST,
  isNodOff,
  matchesNods,
  nodCommands,
  nodDifference,
  parseNodReport,
  savesNods,
  type NodSetting,
} from "./nodCorrection";
import { RaceClient, fromHex, toHex } from "./race";
import { textKey } from "./say";
import { isNodTestBuild } from "./testBuild";
import { YfyDevice, buildSetSettingFrame } from "./yfy";

const T8 = "V310.1.705.59.ULTRA.v1.8T8";
const T9_1 = "V310.1.705.59.ULTRA.v1.9T1";
const V190 = "V310.1.705.59.ULTRA.v1.9.0";
const T9_2 = "V310.1.705.59.ULTRA.v1.9T2";

describe("the commands for nods", () => {
  it("are the ones from the firmware report", () => {
    expect(nodCommands({ right: 15 })).toEqual([0x4f]);
    expect(nodCommands({ left: -45 })).toEqual([0x63]);
    expect(nodCommands({ left: -30 })).toEqual([0x66]);
    expect(nodCommands({ right: -60 })).toEqual([0x40]);
    expect(nodCommands({ right: 60 })).toEqual([0x58]);
    expect(nodCommands({ left: -60 })).toEqual([0x60]);
    expect(nodCommands({ left: 60 })).toEqual([0x78]);
    expect(nodCommands(NOD_OFF)).toEqual([0x80, 0x4c, 0x6c]);
    expect(nodCommands({ formula: "upright" })).toEqual([0x81]);
    expect(nodCommands({ ...NOD_OFF, formula: "matched" })).toEqual([0x82, 0x4c, 0x6c]);
    expect(nodCommands({})).toEqual([]);
    expect(toHex(buildSetSettingFrame(33, 0x4f)).replace(/\W/g, "")).toBe("055a080000210f2100004f00");
  });

  it("never reach the values that setting 33 has on other firmware", () => {
    for (let degrees = -60; degrees <= 60; degrees += 5) {
      for (const code of nodCommands({ formula: "matched", left: degrees, right: degrees })) {
        expect(code).toBeGreaterThanOrEqual(0x40);
        expect(code).toBeLessThanOrEqual(0x82);
      }
    }
    for (const wrong of [-65, 65, 7, 2.5, NaN]) expect(() => nodCommands({ left: wrong }), String(wrong)).toThrow();
  });

  it("read what the earbuds report", () => {
    expect(parseNodReport(fromHex("0d 43 01 01 01 0f dd 08 d6 00"))).toEqual({
      side: "right",
      formula: "upright",
      right: 15,
      left: -35,
      settled: true,
      changed: 214,
      saved: null,
    });
    expect(parseNodReport(fromHex("0d 43 01 00 00 c4 3c 07 2c 01"))).toEqual({
      side: "left",
      formula: "off",
      right: -60,
      left: 60,
      settled: false,
      changed: 300,
      saved: null,
    });
    // The third formula of v1.9T2, and a number nobody knows.
    expect(parseNodReport(fromHex("0d 43 01 01 02 00 00 08 d6 00"))).toMatchObject({ formula: "matched", settled: true });
    expect(parseNodReport(fromHex("0d 43 01 01 03 00 00 08 d6 00"))).toMatchObject({ formula: "off" });
    // Other lines for the log, a later format, and one that was cut off.
    for (const other of ["0d 41 01 01 01 0f dd 08 d6 00", "0d 43 02 01 01 0f dd 08 d6 00", "0d 43 01 01 01 0f dd 08 d6", "0f 21 00 00 00"]) {
      expect(parseNodReport(fromHex(other)), other).toBeNull();
    }
  });

  it("read what the earbuds have saved, from v1.9T1 on", () => {
    // The example of the firmware report: upright and left -35, saved in both.
    const both = parseNodReport(fromHex("0d 43 01 01 01 00 dd 00 00 00 03 03"));
    const saved = { any: true, same: true, failed: false };
    expect(both).toMatchObject({ side: "right", formula: "upright", right: 0, left: -35, saved: { own: saved, other: saved } });
    const last = (bytes: string) => parseNodReport(fromHex(`0d 43 01 01 01 00 dd 00 00 00 ${bytes}`))!.saved;
    expect(last("01 ff")).toEqual({ own: { any: true, same: false, failed: false }, other: null });
    expect(last("80 02")).toEqual({
      own: { any: false, same: false, failed: true },
      other: { any: false, same: true, failed: false },
    });
    // A record that can't be read counts as nothing saved.
    expect(last("06 84")).toEqual({
      own: { any: false, same: true, failed: false },
      other: { any: false, same: false, failed: true },
    });
    // The other earbud speaks for itself a moment later, but only after some commands.
    const first = parseNodReport(fromHex("0d 43 01 01 01 00 dd 00 00 00 03 ff"))!;
    expect(NOD_TEST.more!(first, NOD_SAVE)).toBe(true);
    expect(NOD_TEST.more!(first, 0x81)).toBe(false);
    expect(NOD_TEST.more!(both!, NOD_SAVE)).toBe(false);
    expect(NOD_TEST.more!({ ...both!, saved: null }, NOD_ASK)).toBe(false);
  });

  it("compare what is wanted with what the earbuds have", () => {
    const wanted: NodSetting = { formula: "upright", left: -35, right: 15 };
    expect(nodDifference(wanted, wanted)).toEqual({});
    expect(nodDifference(wanted, { ...NOD_OFF, left: -35 })).toEqual({ formula: "upright", right: 15 });
    expect(isNodOff(NOD_OFF)).toBe(true);
    expect(isNodOff({ ...NOD_OFF, left: 5 })).toBe(false);
  });
});

describe("the builds that know them", () => {
  it("is recognised by its whole version", () => {
    expect(isNodTestBuild(T8)).toBe(true);
    expect(savesNods(T8)).toBe(false);
    expect(isNodTestBuild(T9_1)).toBe(true);
    expect(savesNods(T9_1)).toBe(true);
    expect(isNodTestBuild(V190)).toBe(true);
    expect(savesNods(V190)).toBe(true);
    expect(isNodTestBuild(T9_2)).toBe(true);
    expect(savesNods(T9_2)).toBe(true);
    expect([T8, T9_1, V190, T9_2].filter(matchesNods)).toEqual([T9_2]);
    for (const other of [
      "V310.1.705.59.ULTRA.v1.9T3",
      "V310.1.705.59.ULTRA.v1.9T20",
      "V310.1.705.59.ULTRA.v1.9.01",
      "V310.1.705.59",
      "V310.1.705.59.ULTRA.v1.7.0",
      "V310.1.705.59.ULTRA.v1.8T5",
      "V310.1.705.59.ULTRA.v1.8T9",
      "V310.1.705.59.ULTRA.v1.8T80",
      "V310.1.865.10.ULTRA.v1.8T8",
      null,
      undefined,
    ]) {
      expect(isNodTestBuild(other), String(other)).toBe(false);
    }
  });

  it("gets them, and no other firmware is ever sent one", async () => {
    const { session, transport } = await tigerBuilderDemo("705.59-t8");
    const conversation = session.settings.conversationAwareness;
    expect(session.info.firmwareVersion).toBe(T8);
    expect(typeof conversation).toBe("boolean");
    expect(await session.yfy.testCommand(NOD_TEST, 0x4f)).toMatchObject({ right: 15, left: 0, formula: "off", changed: 0 });
    expect(await session.yfy.testCommand(NOD_TEST, NOD_ASK)).toMatchObject({ right: 15, changed: 214 });
    expect(transport.nod).toMatchObject({ right: 15 });
    // It shares a number with Conversation Awareness, which stays as it is.
    expect((await session.yfy.readSettings())?.conversationAwareness).toBe(conversation);

    for (const profile of ["705.59", "705.59-ultra", "865.10-ultra", "505.190"] as const) {
      const other = await tigerBuilderDemo(profile);
      const write = vi.spyOn(other.transport, "write");
      await expect(other.session.yfy.testCommand(NOD_TEST, NOD_ASK), profile).rejects.toThrow(/does not know/);
      expect(write, profile).not.toHaveBeenCalled();
    }
  });
});

describe("an answer without the report", () => {
  beforeEach(() => void vi.useFakeTimers());
  afterEach(() => void vi.useRealTimers());

  async function connected(profile: "705.59-t8" | "705.59-v190" = "705.59-t8") {
    const transport = new DemoTransport(profile);
    const yfy = new YfyDevice(new RaceClient(transport));
    const reading = yfy.handshakeAndRead();
    await vi.advanceTimersByTimeAsync(30_000);
    await reading;
    // Only the usual answer to a setting. The report is left to the test.
    let say: (frame: Uint8Array) => void = () => {};
    vi.spyOn(transport, "write").mockImplementation(async () => {
      setTimeout(() => say(fromHex("05 5b 07 00 00 21 0f 21 00 00 00")), 10);
    });
    const listeners = (transport as unknown as { dataListeners: Set<(chunk: Uint8Array) => void> }).dataListeners;
    say = (frame) => listeners.forEach((l) => l(frame));
    return { yfy, say };
  }

  it("may come a moment later", async () => {
    const { yfy, say } = await connected();
    const asked = yfy.testCommand(NOD_TEST, NOD_ASK);
    await vi.advanceTimersByTimeAsync(100);
    say(fromHex("05 5b 0c 00 00 21 0d 43 01 00 00 00 dd 00 05 00"));
    await vi.advanceTimersByTimeAsync(1);
    expect(await asked).toMatchObject({ side: "left", left: -35, changed: 5 });
  });

  it("waits for the other earbud when it is asked to save, but not for long", async () => {
    const { yfy, say } = await connected("705.59-v190");
    let done = false;
    const saving = yfy.testCommand(NOD_TEST, NOD_SAVE).finally(() => (done = true));
    await vi.advanceTimersByTimeAsync(20);
    say(fromHex("05 5b 0e 00 00 21 0d 43 01 01 01 00 dd 00 00 00 03 ff"));
    await vi.advanceTimersByTimeAsync(100);
    expect(done).toBe(false);
    say(fromHex("05 5b 0e 00 00 21 0d 43 01 01 01 00 dd 00 00 00 03 03"));
    await vi.advanceTimersByTimeAsync(1);
    expect((await saving).saved?.other).toMatchObject({ any: true, same: true });

    const alone = yfy.testCommand(NOD_TEST, NOD_CLEAR);
    await vi.advanceTimersByTimeAsync(20);
    say(fromHex("05 5b 0e 00 00 21 0d 43 01 01 00 00 00 00 00 00 02 ff"));
    await vi.advanceTimersByTimeAsync(1100);
    expect((await alone).saved).toEqual({ own: { any: false, same: true, failed: false }, other: null });
  });

  it("counts as none when it never comes", async () => {
    const { yfy } = await connected();
    const asked = yfy.testCommand(NOD_TEST, NOD_ASK).catch((e: unknown) => e);
    await vi.advanceTimersByTimeAsync(3000);
    expect(textKey(await asked)).toBe("lab.noReport");
  });
});
