import { renderToStaticMarkup } from "react-dom/server";
import { afterEach, describe, expect, it, vi } from "vitest";
import { I18nProvider, type Locale } from "../../i18n";
import { ASK_LINE, type Round } from "../../lib/twoDevices";
import { Redactor } from "../../report/redact";
import { reportLog } from "../../report/sessionLog";
import { takeMeasurement } from "../../report/store";
import type { YfySession } from "../../session";
import { LabTab } from "../../tabs/LabTab";
import { tigerBuilderDemo } from "../../testing/demo";
import { MESSAGES } from "../../testing/messages";
import { HEARD, chooseRound, measured, meetTwoDevices, sayHeard, watchTwoDevices, type Heard } from "./twoDevicesStore";

const state = vi.hoisted(() => ({
  session: null as unknown,
  pending: {},
  logs: [],
  act: async () => undefined,
  toast: () => {},
  clearLogs: () => {},
  setTab: () => {},
}));
vi.mock("../../session", () => ({ useSession: () => state, asYfy: (s: unknown) => s }));

const PHONE = 1;
const MAC = 2;
const en = MESSAGES.en;

let nextId = 1;
let stops: (() => void)[] = [];
afterEach(() => {
  stops.forEach((stop) => stop());
  stops = [];
  state.session = null;
  vi.useRealTimers();
});

/** A connection. Without a serial number of its own it is a pair that was never here before. */
async function connect({
  serial = `TESTPAIR${nextId}`,
  isLocked = (): boolean => false,
  watch = true,
} = {}) {
  // Connecting takes real time, the test does not.
  vi.useRealTimers();
  const { session, transport } = await tigerBuilderDemo("705.59-t12");
  const pair = { ...session, kind: "webserial", id: nextId++, info: { ...session.info, serial } } as YfySession;
  const sent: number[] = [];
  const send = pair.yfy.testCommand.bind(pair.yfy);
  vi.spyOn(pair.yfy, "testCommand").mockImplementation((build, code) => (sent.push(code), send(build, code)));
  const write = vi.spyOn(transport, "write");
  vi.useFakeTimers();
  const stop = watch ? watchTwoDevices(pair, isLocked) : () => {};
  stops.push(stop);
  return { session: pair, transport, demo: transport.twoDevices, sent, write, stop, serial };
}

const wait = (ms: number) => vi.advanceTimersByTimeAsync(ms);

async function choose(session: YfySession, round: Round) {
  const chosen = chooseRound(session, round);
  await wait(400);
  await chosen;
}

function lab(session: YfySession, locale: Locale = "en"): string {
  state.session = session;
  const html = renderToStaticMarkup(
    <I18nProvider initialLocale={locale}>
      <LabTab />
    </I18nProvider>,
  );
  return html.replace(/<[^>]+>/g, " ").replace(/\s+/g, " ");
}

const text = () => measured()?.text ?? "";
const notes = () => text().split("\n").flatMap((row) => /^[\d:.]{12} \| ([^|]+)$/.exec(row)?.[1] ?? []);

describe("a round", () => {
  it("switches all repairs, and is written into the measurement once the earbuds have answered", async () => {
    const { session, demo, sent } = await connect();
    for (const [round, codes, switches] of [
      [1, [0xd0, 0xd2, 0xd5], 0],
      [2, [0xd0, 0xd3, 0xd5], 2],
      [3, [0xd0, 0xd3, 0xd6], 6],
      [4, [0xd1, 0xd3, 0xd6], 7],
    ] as const) {
      sent.length = 0;
      await choose(session, round);
      expect(sent).toEqual(codes);
      expect(demo.switches).toBe(switches);
    }
    expect(notes()).toEqual([
      "Studio is connected",
      "Round 1: A off, C off, D off",
      "Round 2: A off, C on, D off",
      "Round 3: A off, C on, D on",
      "Round 4: A on, C on, D on",
    ]);
    expect(measured()!.note).toMatch(/^two devices test: \d+ lines, 0 lost, rounds 1, 2, 3, 4$/);
    expect(lab(session)).toContain("Rounds: 1, 2, 3, 4.");
  });

  it("is sent again after connecting, and the measurement of this pair goes on", async () => {
    const first = await connect();
    await choose(first.session, 4);
    const lines = measured()!.lines;
    first.stop();
    const again = await connect({ serial: first.serial });
    await wait(400);
    // A question first: with Bluetooth off for a moment at the computer they still have it.
    expect(again.sent).toEqual([ASK_LINE, 0xd1, 0xd3, 0xd6]);
    expect(again.demo.switches).toBe(7);
    expect(measured()!.lines).toBeGreaterThan(lines);
    expect(notes().slice(2)).toEqual(["Studio is disconnected", "Studio is connected", "Sent again, round 4: A on, C on, D on"]);
    expect(lab(again.session)).toMatch(/The earbuds had lost round 4\. Studio sent it again at \d\d:\d\d:\d\d\./);

    // Another pair with the same build starts with nothing.
    again.stop();
    const other = await connect();
    await wait(400);
    expect(other.sent).toEqual([]);
    expect(measured()).toBeNull();
    expect(takeMeasurement()).toBeNull();
  });

  it("is sent after connecting as well when the first question gets no answer", async () => {
    const first = await connect();
    await choose(first.session, 4);
    first.stop();
    const { session, demo } = await connect({ serial: first.serial, watch: false });
    vi.mocked(session.yfy.testCommand).mockRejectedValueOnce(new Error("no answer"));
    stops.push(watchTwoDevices(session, () => false));
    await wait(400);
    expect(demo.switches).toBe(7);
    expect(notes().at(-1)).toBe("Sent again, round 4: A on, C on, D on");
  });

  it("is not sent again when only the connection was gone", async () => {
    const first = await connect();
    await choose(first.session, 4);
    first.stop();
    const again = await connect({ serial: first.serial, watch: false });
    again.demo.switches = 7;
    stops.push(watchTwoDevices(again.session, () => false));
    await wait(400);
    expect(again.sent).toEqual([ASK_LINE]);
    expect(lab(again.session)).not.toContain("had lost round");
  });

  it("stops being sent by itself as soon as an update begins", async () => {
    const first = await connect();
    await choose(first.session, 4);
    first.stop();
    let locked = false;
    const again = await connect({ serial: first.serial, isLocked: () => locked });
    locked = true;
    await wait(400);
    expect(again.sent.length).toBeLessThan(2);
    again.stop();
    const later = await connect({ serial: first.serial, isLocked: () => true });
    await wait(400);
    // Nor when the lines show that it is missing.
    later.demo.say(8);
    await wait(2000);
    expect(later.sent).toEqual([]);
  });

  it("is not sent, nor anything else, once an update has begun, whoever asked for it", async () => {
    let locked = false;
    const { session, sent } = await connect({ isLocked: () => locked });
    await wait(400);
    const both = Promise.allSettled([chooseRound(session, 4), sayHeard(session, "oneSide")]);
    await wait(0);
    locked = true;
    await wait(2000);
    // What was on its way before is all there is.
    expect((await both).map((r) => r.status)).toEqual(["rejected", "fulfilled"]);
    expect(sent).toEqual([0xd4, 0xd1]);
    await expect(meetTwoDevices(session)).resolves.toBeUndefined();
    await expect(sayHeard(session, "oneSide")).rejects.toThrow(/update/);
    expect(sent).toHaveLength(2);
  });

  it("says in the measurement when nobody can tell whose earbuds these are", async () => {
    const first = await connect();
    await choose(first.session, 1);
    first.stop();
    await connect({ serial: "" });
    await wait(400);
    expect(notes()).toContain("These may be other earbuds than before");
    // The same pair again is no question.
    const count = notes().filter((n) => n.startsWith("These may be")).length;
    await connect({ serial: first.serial });
    await wait(400);
    expect(notes().filter((n) => n.startsWith("These may be"))).toHaveLength(count);
  });

  it("reaches the other earbud when that one becomes the main one", async () => {
    const { session, demo, sent } = await connect();
    await choose(session, 4);
    await wait(3000);
    sent.length = 0;
    // It has a clock, a count and switches of its own.
    Object.assign(demo, { switches: 0, number: 0, startedAt: demo.startedAt - 60_000 });
    demo.say(3, MAC, 1);
    await wait(400);
    expect(sent).toEqual([0xd1, 0xd3, 0xd6]);
    expect(demo.switches).toBe(7);
    expect(notes()).toContain("Another earbud sends the lines now, or it has started again");
    expect(notes().at(-1)).toBe("Sent again, round 4: A on, C on, D on");
    expect(lab(session)).toContain("The earbuds had lost round 4.");
    expect(measured()!.note).toContain(" 0 lost");
  });

  it("is tried once and then left to the owner, who is told that it is missing", async () => {
    const { session, demo } = await connect();
    await choose(session, 2);
    await wait(3000);
    expect(lab(session)).not.toContain("not set to round");
    const send = vi.spyOn(session.yfy, "testCommand").mockRejectedValue(new Error("no answer"));
    send.mockClear();
    demo.switches = 0;
    for (let i = 0; i < 4; i++) {
      demo.say(3, MAC, 1);
      await wait(200);
    }
    expect(send).toHaveBeenCalledTimes(1);
    expect(lab(session)).toContain("The earbuds are not set to round 2. Press “Send the round again”.");
    demo.switches = 2;
    demo.say(3, MAC, 1);
    await wait(50);
    expect(lab(session)).not.toContain("not set to round");
  });
});

describe("what the owner heard", () => {
  it("is one line with the time each, and only one of them asks the earbuds", async () => {
    const { session, sent, write } = await connect();
    await choose(session, 1);
    await wait(3000);
    write.mockClear();
    sent.length = 0;
    for (const what of ["good", "stayed", "noPause", "late", "gap", "silent", "itself"] as Heard[]) await sayHeard(session, what);
    expect(write).not.toHaveBeenCalled();
    const asked = sayHeard(session, "oneSide");
    expect(sent).toEqual([ASK_LINE]);
    await wait(200);
    await asked;
    const { oneSide, ...others } = HEARD;
    expect(notes().slice(-8)).toEqual([...Object.values(others), oneSide].map((words) => `HEARD: ${words}`));
    // The answer of the earbuds comes right after it.
    expect(text().trimEnd().split("\n").at(-1)).toContain("| answer |");
    expect(lab(session)).toMatch(/Noted at \d\d:\d\d:\d\d: Only one earbud played/);
  });

  it("asks at once, also while Studio is still sending a round", async () => {
    const { session, sent } = await connect();
    const chosen = chooseRound(session, 4);
    await wait(1);
    const asked = sayHeard(session, "oneSide");
    expect(sent).toEqual([0xd1, ASK_LINE]);
    await wait(800);
    await Promise.all([chosen, asked]);
    expect(sent).toEqual([0xd1, ASK_LINE, 0xd3, 0xd6]);
  });
});

describe("while the panel measures", () => {
  it("Studio sends nothing of its own when all goes well", async () => {
    const { session, write } = await connect();
    await choose(session, 1);
    const before = write.mock.calls.length;
    await wait(20_000);
    expect(write.mock.calls.length).toBe(before);
    expect(measured()!.lines).toBeGreaterThan(10);
    expect(lab(session)).not.toContain("isn’t connected to the device that plays");
  });

  it("one question makes sure that the other earbud really has no link to the sound", async () => {
    const { session, demo, sent } = await connect();
    await choose(session, 2);
    sent.length = 0;
    await wait(1600);
    expect(lab(session)).not.toContain("isn’t connected to the device that plays");
    await wait(1000);
    expect(sent).toEqual([ASK_LINE]);
    expect(lab(session)).toContain("The other earbud isn’t connected to the device that plays, so it may be silent.");
    expect(notes().at(-1)).toBe("The other earbud is not linked to the sound for more than a second");
    // It comes late, and nothing more was sent.
    await wait(10_000);
    expect(sent).toEqual([ASK_LINE]);
    expect(demo.linkedTo).toBe(PHONE);
    expect(lab(session)).not.toContain("isn’t connected to the device that plays");
    expect(notes().filter((n) => n.includes("not linked to the sound"))).toHaveLength(1);
  });

  it("asks once when the page opens for the first time", async () => {
    const { session, sent } = await connect();
    expect(lab(session)).toContain(en["lab.nod.none"]);
    for (let i = 0; i < 2; i++) {
      const met = meetTwoDevices(session);
      await wait(200);
      await met;
    }
    expect(sent).toEqual([ASK_LINE]);
  });
});

describe("the measurement in a report", () => {
  it("holds no name, address or serial number, so nothing in it has to be hidden", async () => {
    const { session } = await connect({ serial: "GX7TESTSERIAL" });
    await choose(session, 1);
    await wait(3000);
    await sayHeard(session, "good");
    await choose(session, 4);
    await wait(5000);
    const known = { addresses: ["AA:BB:CC:DD:EE:4F"], serials: ["GX7TESTSERIAL", "GMPHK302SKG0"], names: ["Someone’s AirPods"] };
    const { text, lines, note } = takeMeasurement()!;
    expect(lines).toBeGreaterThan(20);
    for (const own of [...known.serials, ...known.names, session.info.bluetoothName, session.transportName]) {
      if (own) expect(text + note).not.toContain(own);
    }
    const redactor = new Redactor(known);
    expect(redactor.text(text)).toBe(text);
    expect(redactor.text(note)).toBe(note);
    // Every line is made of the lines of the earbuds and of words from here.
    for (const row of text.trimEnd().split("\n").slice(6)) {
      expect(row).toMatch(
        /^\d\d:\d\d:\d\d\.\d{3} \| (\d+\.\d{3} \| [\w :,()|]+ \| 0d4403[0-9a-f]{30}|HEARD: [\w ']+|Round \d: A \w+, C \w+, D \w+|Studio is connected|The other earbud [\w ]+)$/,
      );
    }
  });

  it("is told in the session log as well, where lines are folded", async () => {
    reportLog.clear();
    const { session } = await connect();
    await choose(session, 3);
    await sayHeard(session, "late");
    const log = reportLog.snapshot();
    reportLog.clear();
    expect(log.filter((e) => e.tag === "two-devices").map((e) => e.text)).toEqual([
      "Studio is connected",
      "Round 3: A off, C on, D on",
      "HEARD: sound came late",
    ]);
  });
});

describe("the page for it in the Lab", () => {
  it("is there for this one build and for nobody else", async () => {
    const { session } = await connect({ watch: false });
    vi.useRealTimers();
    for (const locale of ["en", "zh", "de", "es", "it", "ru", "vi"] as const) {
      const html = lab(session, locale);
      for (const key of ["title", "round1", "round2", "round3", "round4", "step1", "step3", "heard.stayed", "heard.oneSide", "heard.itself", "send"] as const) {
        expect(html, `${locale} ${key}`).toContain(MESSAGES[locale][`lab.two.${key}`]);
      }
    }
    for (const profile of ["705.59", "705.59-ultra", "705.59-t8", "865.10-ultra", "505.190"] as const) {
      const html = lab((await tigerBuilderDemo(profile)).session);
      expect(html, profile).toContain(en["lab.dumperTitle"]);
      expect(html, profile).not.toContain(en["lab.two.title"]);
    }
  }, 30_000);

  it("shows a press on play that the earbuds ignore, as they do without repair C", async () => {
    const { session, demo } = await connect();
    await choose(session, 1);
    await wait(3000);
    const html = lab(session);
    expect(html).toContain("Device 1 0x792E plays, stream open, waits for the sound");
    expect(html).toContain("Has the sound Device 2 Other earbud follows Device 2 Repair A Off Repair C Off Repair D Off");
    // It only gets the sound once the other one closes its stream.
    await wait(4000);
    expect(demo.hasSound).toBe(PHONE);
    await choose(session, 3);
    await wait(1300);
    expect(demo.hasSound).toBe(PHONE);
    expect(text()).toContain("device 1 (0x792E) is to get the sound, play was pressed on it, repair C");
  });

  it("says in words what the last line says", async () => {
    const { session } = await connect();
    await choose(session, 4);
    await wait(3000);
    const html = lab(session);
    expect(html).toContain("Device 1 0x792E plays, stream open");
    // Its stream was closed by the last step. A number the earbuds don't know is left out.
    expect(html).toContain("Device 2 paused Has the sound Device 1 Other earbud follows Device 1 Repair A On Repair C On Repair D On");
    expect(html).not.toContain("Device 3");
  });
});
