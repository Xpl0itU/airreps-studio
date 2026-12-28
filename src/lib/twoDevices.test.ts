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
  otherFollows,
  parseTwoDevicesLine,
  roundCommands,
} from "./twoDevices";
import { buildSetSettingFrame } from "./yfy";

const T12 = "V310.1.705.59.ULTRA.v1.8T12";
/** 16 bytes as in the firmware report, with what matters in a test. */
const line = (step: string, state = "e5 cf 00 8f 01 00", start = "03 07 40 e2 01") =>
  parseTwoDevicesLine(fromHex(`0d 44 ${start} ${step} ${state}`))!;

describe("the commands of the two devices test", () => {
  it("are the ones from the firmware report", () => {
    expect(ROUND_IDS.map(roundCommands)).toEqual([
      [0xd0, 0xd2, 0xd5],
      [0xd0, 0xd3, 0xd5],
      [0xd0, 0xd3, 0xd6],
      [0xd1, 0xd3, 0xd6],
    ]);
    expect(ASK_LINE).toBe(0xd4);
    expect(toHex(buildSetSettingFrame(33, 0xd1))).toBe("055a080000210f210000d100");
  });

  it("belong to one build, recognised by its whole version", () => {
    expect(isTwoDevicesBuild(T12)).toBe(true);
    for (const other of [
      "V310.1.705.59",
      "V310.1.705.59.ULTRA.v1.7.0",
      "V310.1.705.59.ULTRA.v1.8T1",
      "V310.1.705.59.ULTRA.v1.8T11",
      "V310.1.705.59.ULTRA.v1.8T120",
      "V310.1.865.10.ULTRA.v1.8T12",
      null,
      undefined,
    ]) {
      expect(isTwoDevicesBuild(other), String(other)).toBe(false);
    }
  });

  it("gives each of two commands at once its own line", async () => {
    const { session } = await tigerBuilderDemo("705.59-t12");
    const lines = await Promise.all([0xd1, 0xd3, 0xd6, 0xd0].map((code) => session.yfy.testCommand(TWO_DEVICES_TEST, code)));
    expect(lines.map((l) => l.switches)).toEqual([
      { a: true, c: false, d: false },
      { a: true, c: true, d: false },
      { a: true, c: true, d: true },
      { a: false, c: true, d: true },
    ]);
    // One that fails does not hold up the next.
    await expect(session.yfy.testCommand({ ...TWO_DEVICES_TEST, runs: () => false }, 0xd1)).rejects.toThrow(/does not know/);
    expect((await session.yfy.testCommand(TWO_DEVICES_TEST, ASK_LINE)).switches).toEqual({ a: false, c: true, d: true });
  });

  it("are never sent to other firmware", async () => {
    const { session, transport } = await tigerBuilderDemo("705.59-t12");
    const conversation = session.settings.conversationAwareness;
    expect(session.info.firmwareVersion).toBe(T12);
    expect(await session.yfy.testCommand(TWO_DEVICES_TEST, 0xd1)).toMatchObject({ switches: { a: true, c: false, d: false } });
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
    expect(line("05 01 00 2e 79", "e5 9e 84 7a 51 02")).toEqual({
      number: 7,
      ms: 123456,
      step: 5,
      device: 1,
      detail: 0,
      productId: 0x792e,
      devices: [
        {
          connected: true, player: "playing", open: true, waits: false, playLater: false, decoded: true, control: true,
          link: { state: "coming", meant: false, possible: true },
        },
        {
          connected: true, player: "paused", open: true, waits: true, playLater: true, decoded: false, control: false,
          link: { state: "on", meant: true, possible: false },
        },
        {
          connected: true, player: "stopped", open: true, waits: false, playLater: false, decoded: false, control: false,
          link: { state: "going off", meant: true, possible: false },
        },
      ],
      hasSound: 1,
      switches: { a: false, c: true, d: false },
    });
  });

  it("is nothing else: not another line for the log, the formats of Test 10 and 11 or one that was cut off", () => {
    for (const other of [
      "0d 43 02 07 40 e2 01 05 01 00 2e 79 e5 cf 00 8f 01 00",
      "0d 44 01 07 40 e2 01 05 01 00 2e 79 a5 8f 00 31 01 00",
      "0d 44 02 07 40 e2 01 05 01 00 2e 79 e5 cf 00 8f 01 00",
      "0d 44 03 07 40 e2 01 05 01 00 2e 79 e5 cf 00 8f 01",
      "0f 21 01 00 00",
    ]) {
      expect(parseTwoDevicesLine(fromHex(other)), other).toBeNull();
    }
  });

  it("counts as the answer to a command only when it is one", () => {
    const { answer } = TWO_DEVICES_TEST;
    expect(answer(fromHex("0d 44 03 07 40 e2 01 08 00 00 00 00 e5 cf 00 8f 01 07"))).toMatchObject({ switches: { a: true, c: true, d: true } });
    expect(answer(fromHex("0d 44 03 07 40 e2 01 05 01 00 2e 79 e5 cf 00 8f 01 00"))).toBeNull();
  });

  it("is put into words, with every step the report knows", () => {
    const state = " | 1 playing open decoded | 2 unknown open waits | sound 1, other earbud 1 | A off, C off, D off";
    for (const [step, words] of [
      ["01 01 00 2e 79", "device 1 (0x792E) opens its stream, order to say when it plays: not known"],
      ["01 02 33 00 00", "device 2 opens its stream, was open already, was to play later, order to say when it plays: lost"],
      ["02 02 00 00 00", "device 2 closes its stream"],
      ["03 01 01 00 00", "device 1 says: playing"],
      ["03 02 02 00 00", "device 2 says: paused"],
      ["03 02 00 00 00", "device 2 says: stopped"],
      ["03 02 0f 00 00", "device 2 says: unknown"],
      ["04 02 46 00 00", "device 2 is told: pause"],
      ["04 02 44 00 00", "device 2 is told: play"],
      ["04 02 41 00 00", "device 2 is told: 0x41"],
      ["05 01 00 00 00", "device 1 gets the sound"],
      ["05 01 41 00 00", "device 1 gets the sound again, asked for by the sound chip, buffer 130 ms"],
      ["06 02 61 00 00", "other earbud is told: stop device 2, link on"],
      ["06 01 52 00 00", "other earbud is told: start device 1, link on its way"],
      ["07 01 40 00 00", "link to the other earbud for device 1: off"],
      ["08 00 00 00 00", "answer"],
      // What the earbuds ask a device, and why it was not sent.
      ["09 01 01 00 00", "device 1 is asked what it can report"],
      ["09 01 02 00 00", "device 1 is asked to say when it plays"],
      ["09 02 03 00 00", "device 2 is asked to say it the next time"],
      ["09 02 13 00 00", "device 2 is asked to say it the next time, but another question is open"],
      ["09 02 23 00 00", "device 2 is asked to say it the next time, but there is no buffer"],
      ["09 02 34 00 00", "device 2 is asked to say when it plays, repair A, but that failed"],
      ["09 02 05 00 00", "device 2 is asked whether it plays, repair A"],
      // What it answers.
      ["0a 01 50 00 00", "device 1 answers, can be controlled now"],
      ["0a 01 01 00 00", "device 1 answers, what it can report: also when it plays"],
      ["0a 01 00 00 00", "device 1 answers, what it can report: not when it plays"],
      ["0a 01 12 00 00", "device 1 answers, will say when it plays: paused"],
      ["0a 01 21 00 00", "device 1 answers, reports: playing"],
      ["0a 01 3f 00 00", "device 1 answers, whether it plays: unknown"],
      ["0a 02 91 00 00", "device 2 answers, will say when it plays: refused"],
      ["0a 02 92 00 00", "device 2 answers, will say when it plays: not supported"],
      ["0a 02 c3 00 00", "device 2 answers, key: no answer"],
      ["0a 02 b4 00 00", "device 2 answers, whether it plays: failed"],
      // Why the other earbud has no sound.
      ["0b 01 07 00 00", "no link to the other earbud, meant for device 1: no reason known"],
      ["0b 02 34 00 00", "no link to the other earbud, meant for device 2: wrong role, other earbud not ready, role is changing, was refused"],
      ["0b 02 c3 00 00", "no link to the other earbud, meant for device 2: not encrypted, other links are closing, is being moved"],
      // What repair C does.
      ["0c 01 00 2e 79", "device 1 (0x792E) is to get the sound, play was pressed on it, repair C"],
      ["0d 01 05 00 00", "step 13, device 1, 0x05"],
    ]) {
      expect(lineInWords(line(step)), step).toBe(words + state);
    }
    // A device that can't be controlled, a link that is late, and one that is on for the wrong device.
    expect(lineInWords(line("08 00 00 00 00", "a5 c5 00 be 01 05"))).toBe(
      "answer | 1 playing open decoded no control | 2 playing open | sound 1, other earbud 1 coming and 2 not meant | A on, C off, D on",
    );
    expect(lineInWords(line("08 00 00 00 00", "00 00 00 00 00 00"))).toBe("answer | sound none, other earbud none | A off, C off, D off");
  });

  it("shows when the other earbud has no link to the sound", () => {
    // Meant for the other device, still there, or asked for and not yet on.
    for (const links of ["f8", "b8", "8c", "8e", "f4", "4c"]) {
      expect(earbudsApart(line("05 01 00 00 00", `e5 c5 00 ${links} 01 00`)), links).toBe(true);
    }
    for (const links of ["8f", "0f", "0b"]) {
      expect(earbudsApart(line("05 01 00 00 00", `e5 c5 00 ${links} 01 00`)), links).toBe(false);
    }
    expect(earbudsApart(line("05 02 00 00 00", "c5 e5 00 f8 02 00"))).toBe(false);
    // With one earbud in the case no link is possible, whatever it was last meant for.
    expect(earbudsApart(line("08 00 00 00 00", "e5 c5 00 00 01 00"))).toBe(false);
    expect(earbudsApart(line("08 00 00 00 00", "e5 c5 00 04 01 00"))).toBe(false);
    // The earbuds say so themselves.
    expect(earbudsApart(line("0b 01 24 00 00", "e5 c5 00 04 01 00"))).toBe(true);
    // Nobody has the sound.
    expect(earbudsApart(line("08 00 00 00 00", "c2 c2 00 f8 00 00"))).toBe(false);
  });

  it("names the device that the other earbud plays", () => {
    expect(otherFollows(line("08 00 00 00 00", "e5 c5 00 8f 01 00"))).toBe(1);
    expect(otherFollows(line("08 00 00 00 00", "e5 c5 00 bc 01 00"))).toBe(2);
    expect(otherFollows(line("08 00 00 00 00", "e5 c5 85 88 f3 00"))).toBe(3);
    expect(otherFollows(line("08 00 00 00 00", "e5 c5 00 8e 01 00"))).toBe(0);
  });

  it("gives the state from before a stream was opened or closed, so the page works that out", () => {
    expect(devicesNow(line("01 02 00 00 00", "e5 c1 00 8f 01 00"))[1]).toMatchObject({ open: true, player: "playing" });
    expect(devicesNow(line("02 01 00 00 00", "e6 cd 00 8f 01 00"))).toMatchObject([
      { open: false, decoded: false, player: "paused" },
      { open: true, waits: true },
      { connected: false },
    ]);
  });

  it("has a clock that starts again after 24 bits", () => {
    const late = line("08 00 00 00 00", undefined, "03 07 ff ff ff");
    const soon = line("08 00 00 00 00", undefined, "03 08 09 00 00");
    expect(msBetween(late, soon)).toBe(10);
  });
});
