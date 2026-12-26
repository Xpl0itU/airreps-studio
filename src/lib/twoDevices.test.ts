import { describe, expect, it, vi } from "vitest";
import { tigerBuilderDemo } from "../testing/demo";
import { fromHex, toHex } from "./race";
import { isTwoDevicesBuild } from "./testBuild";
import {
  ASK_LINE,
  ROUND_IDS,
  TWO_DEVICES_TEST,
  devicesNow,
  earbudsApart,
  lineInWords,
  msBetween,
  parseTwoDevicesLine,
  roundCommands,
} from "./twoDevices";
import { buildSetSettingFrame } from "./yfy";

const T10 = "V310.1.705.59.ULTRA.v1.8T10";
/** 16 bytes as in the firmware report, with what matters in a test. */
const line = (step: string, state = "a5 8f 00 31 01 00", start = "01 07 40 e2 01") =>
  parseTwoDevicesLine(fromHex(`0d 44 ${start} ${step} ${state}`))!;

describe("the commands of the two devices test", () => {
  it("are the ones from the firmware report", () => {
    expect(ROUND_IDS.map(roundCommands)).toEqual([
      [0xd0, 0xd2],
      [0xd1, 0xd2],
      [0xd0, 0xd3],
      [0xd1, 0xd3],
    ]);
    expect(ASK_LINE).toBe(0xd4);
    expect(toHex(buildSetSettingFrame(33, 0xd1))).toBe("055a080000210f210000d100");
  });

  it("belong to one build, recognised by its whole version", () => {
    expect(isTwoDevicesBuild(T10)).toBe(true);
    for (const other of [
      "V310.1.705.59",
      "V310.1.705.59.ULTRA.v1.7.0",
      "V310.1.705.59.ULTRA.v1.8T1",
      "V310.1.705.59.ULTRA.v1.8T9",
      "V310.1.705.59.ULTRA.v1.8T100",
      "V310.1.865.10.ULTRA.v1.8T10",
      null,
      undefined,
    ]) {
      expect(isTwoDevicesBuild(other), String(other)).toBe(false);
    }
  });

  it("gives each of two commands at once its own line", async () => {
    const { session } = await tigerBuilderDemo("705.59-t10");
    const lines = await Promise.all([0xd1, 0xd3, 0xd0].map((code) => session.yfy.testCommand(TWO_DEVICES_TEST, code)));
    expect(lines.map((l) => l.switches)).toEqual([
      { a: true, b: false },
      { a: true, b: true },
      { a: false, b: true },
    ]);
    // One that fails does not hold up the next.
    await expect(session.yfy.testCommand({ ...TWO_DEVICES_TEST, runs: () => false }, 0xd1)).rejects.toThrow(/does not know/);
    expect((await session.yfy.testCommand(TWO_DEVICES_TEST, ASK_LINE)).switches).toEqual({ a: false, b: true });
  });

  it("are never sent to other firmware", async () => {
    const { session, transport } = await tigerBuilderDemo("705.59-t10");
    const conversation = session.settings.conversationAwareness;
    expect(session.info.firmwareVersion).toBe(T10);
    expect(await session.yfy.testCommand(TWO_DEVICES_TEST, 0xd1)).toMatchObject({ switches: { a: true, b: false } });
    expect(transport.twoDevices.switches).toBe(1);
    // It shares a number with Conversation Awareness, which stays as it is.
    expect((await session.yfy.readSettings())?.conversationAwareness).toBe(conversation);

    for (const profile of ["705.59", "705.59-ultra", "705.59-t8", "865.10-ultra", "505.190"] as const) {
      const other = await tigerBuilderDemo(profile);
      const write = vi.spyOn(other.transport, "write");
      await expect(other.session.yfy.testCommand(TWO_DEVICES_TEST, ASK_LINE), profile).rejects.toThrow(/does not know/);
      expect(write, profile).not.toHaveBeenCalled();
    }
  }, 30_000);
});

describe("a line of the earbuds", () => {
  it("is read byte by byte", () => {
    expect(line("05 01 00 2e 79", "a5 9e 00 32 01 02")).toEqual({
      number: 7,
      ms: 123456,
      step: 5,
      device: 1,
      detail: 0,
      productId: 0x792e,
      devices: [
        { connected: true, player: "playing", open: true, waits: false, playLater: false, decoded: true },
        { connected: true, player: "paused", open: true, waits: true, playLater: true, decoded: false },
        { connected: false, player: "stopped", open: false, waits: false, playLater: false, decoded: false },
      ],
      otherFollows: 2,
      linkState: 3,
      hasSound: 1,
      switches: { a: false, b: true },
    });
  });

  it("is nothing else: not another line for the log, a later format or one that was cut off", () => {
    for (const other of [
      "0d 43 01 07 40 e2 01 05 01 00 2e 79 a5 8f 00 31 01 00",
      "0d 44 02 07 40 e2 01 05 01 00 2e 79 a5 8f 00 31 01 00",
      "0d 44 01 07 40 e2 01 05 01 00 2e 79 a5 8f 00 31 01",
      "0f 21 01 00 00",
    ]) {
      expect(parseTwoDevicesLine(fromHex(other)), other).toBeNull();
    }
  });

  it("counts as the answer to a command only when it is one", () => {
    const { answer } = TWO_DEVICES_TEST;
    expect(answer(fromHex("0d 44 01 07 40 e2 01 08 00 00 00 00 a5 8f 00 31 01 03"))).toMatchObject({ switches: { a: true, b: true } });
    expect(answer(fromHex("0d 44 01 07 40 e2 01 05 01 00 2e 79 a5 8f 00 31 01 00"))).toBeNull();
  });

  it("is put into words, with every step the report knows", () => {
    const state = " | 1 playing open decoded | 2 unknown open waits | sound 1, other earbud 1 | A off, B off";
    for (const [step, words] of [
      ["01 01 00 2e 79", "device 1 (0x792E) opens its stream"],
      ["01 02 03 00 00", "device 2 opens its stream, was open already, was to play later"],
      ["02 02 00 00 00", "device 2 closes its stream"],
      ["03 01 01 00 00", "device 1 says: playing"],
      ["03 01 11 00 00", "device 1 says: playing, change A gives it the sound"],
      ["03 02 02 00 00", "device 2 says: paused"],
      ["03 02 00 00 00", "device 2 says: stopped"],
      ["03 02 0f 00 00", "device 2 says: unknown"],
      ["04 02 46 00 00", "device 2 is told: pause"],
      ["04 02 44 00 00", "device 2 is told: play"],
      ["04 02 41 00 00", "device 2 is told: 0x41"],
      ["05 01 00 00 00", "device 1 gets the sound"],
      ["06 02 61 00 00", "other earbud is told: stop device 2, link on"],
      ["06 01 52 00 00", "other earbud is told: start device 1, link on its way"],
      ["07 01 40 00 00", "link to the other earbud for device 1: off"],
      ["08 00 00 00 00", "answer"],
      ["09 01 05 00 00", "step 9, device 1, 0x05"],
    ]) {
      expect(lineInWords(line(step)), step).toBe(words + state);
    }
    expect(lineInWords(line("08 00 00 00 00", "00 00 00 00 00 03"))).toBe(
      "answer | sound none, other earbud none (link 0) | A on, B on",
    );
  });

  it("shows when the two earbuds follow different devices", () => {
    expect(earbudsApart(line("05 01 00 00 00", "a5 85 00 32 01 00"))).toBe(true);
    expect(earbudsApart(line("05 01 00 00 00", "a5 85 00 31 01 00"))).toBe(false);
    // Nobody has the sound, or the link is meant for nobody.
    expect(earbudsApart(line("08 00 00 00 00", "82 82 00 32 00 00"))).toBe(false);
    expect(earbudsApart(line("08 00 00 00 00", "82 82 00 00 01 00"))).toBe(false);
  });

  it("gives the state from before a stream was opened or closed, so the page works that out", () => {
    expect(devicesNow(line("01 02 00 00 00", "a5 81 00 31 01 00"))[1]).toMatchObject({ open: true, player: "playing" });
    expect(devicesNow(line("02 01 00 00 00", "a6 8d 00 31 01 00"))).toMatchObject([
      { open: false, decoded: false, player: "paused" },
      { open: true, waits: true },
      { connected: false },
    ]);
  });

  it("has a clock that starts again after 24 bits", () => {
    const late = line("08 00 00 00 00", undefined, "01 07 ff ff ff");
    const soon = line("08 00 00 00 00", undefined, "01 08 09 00 00");
    expect(msBetween(late, soon)).toBe(10);
  });
});
