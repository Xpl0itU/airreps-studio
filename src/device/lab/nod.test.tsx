import { renderToStaticMarkup } from "react-dom/server";
import { afterEach, beforeEach, describe, expect, it, vi } from "vitest";
import { I18nProvider, translate, type Locale } from "../../i18n";
import { NOD_OFF, type NodReport, type NodSetting } from "../../lib/nodCorrection";
import { fromHex } from "../../lib/race";
import { reasonOf } from "../../lib/say";
import { reportLog } from "../../report/sessionLog";
import type { YfySession } from "../../session";
import { LabTab } from "../../tabs/LabTab";
import { tigerBuilderDemo } from "../../testing/demo";
import { MESSAGES } from "../../testing/messages";
import {
  askNod,
  meetNod,
  nodSaving,
  nodStatus,
  restoreNod,
  saveNod,
  sendNodAgain,
  setNod,
  turnNodOff,
  watchNod,
  type NodState,
} from "./nodStore";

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

const store = new Map<string, string>();
beforeEach(() => {
  store.clear();
  vi.stubGlobal("window", {
    localStorage: {
      getItem: (k: string) => store.get(k) ?? null,
      setItem: (k: string, v: string) => void store.set(k, v),
    },
  });
});
afterEach(() => {
  state.session = null;
  vi.unstubAllGlobals();
});

let nextId = 1;
/** A new connection: the earbuds come out of the case and have forgotten everything. */
async function connect(profile: Parameters<typeof tigerBuilderDemo>[0] = "705.59-t8", info: object = {}) {
  const { session, transport } = await tigerBuilderDemo(profile);
  const pair = { ...session, kind: "webserial", id: nextId++, info: { ...session.info, ...info } } as YfySession;
  const sent: number[] = [];
  const send = pair.yfy.testCommand.bind(pair.yfy);
  vi.spyOn(pair.yfy, "testCommand").mockImplementation((build, code) => (sent.push(code), send(build, code)));
  return { session: pair, transport, sent };
}

function lab(session: YfySession, locale: Locale = "en"): string {
  state.session = session;
  return renderToStaticMarkup(
    <I18nProvider initialLocale={locale}>
      <LabTab />
    </I18nProvider>,
  );
}

const text = (html: string) => html.replace(/<[^>]+>/g, " ").replace(/\s+/g, " ");
const kept = () => Object.values(JSON.parse(store.get("airreps.nodTest") ?? "{}") as Record<string, NodSetting>);

describe("the values for nods", () => {
  it("are kept for this pair and come back after connecting again", async () => {
    const first = await connect();
    await setNod(first.session, { right: 15 });
    await setNod(first.session, { left: -35 });
    await setNod(first.session, { formula: "upright" });
    expect(first.sent).toEqual([0x4f, 0x65, 0x81]);
    expect(kept()).toMatchObject([{ formula: "upright", left: -35, right: 15 }]);

    const again = await connect();
    await restoreNod(again.session, () => false);
    expect(again.sent).toEqual([0x81, 0x4f, 0x65]);
    expect(again.transport.nod).toMatchObject({ formula: 1, left: -35, right: 15 });

    // Another pair with the same build has values of its own.
    const other = await connect("705.59-t8", { serial: "TESTSERIAL02" });
    await restoreNod(other.session, () => false);
    expect(other.sent).toEqual([]);
    // The serial number itself is not stored.
    expect(store.get("airreps.nodTest")).not.toContain(first.session.info.serial);
  });

  it("stop being sent by themselves as soon as an update begins", async () => {
    const first = await connect();
    await setNod(first.session, { formula: "upright", right: 15, left: -35 });
    const again = await connect();
    await expect(restoreNod(again.session, () => again.sent.length > 0)).rejects.toThrow("An update is being installed.");
    expect(again.sent).toEqual([0x81]);
    const locked = await connect();
    await expect(restoreNod(locked.session, () => true)).rejects.toThrow();
    expect(locked.sent).toEqual([]);
    await restoreNod(locked.session, () => false);
  });

  it("stop halfway when an update begins, whatever was pressed before", async () => {
    for (const press of [saveNod, turnNodOff, askNod, sendNodAgain]) {
      const { session, transport, sent } = await connect("705.59-v190");
      let updateRuns = false;
      await restoreNod(session, () => updateRuns);
      await setNod(session, { formula: "upright" });
      sent.length = 0;
      // One command is on its way, and what was pressed waits for its turn.
      const asked = askNod(session);
      const pressed = press(session).catch((e: Error) => e.message);
      await vi.waitFor(() => expect(sent).toEqual([0xc0]), { interval: 1 });
      updateRuns = true;
      await asked;
      expect(await pressed).toBe("An update is being installed.");
      expect(sent).toEqual([0xc0]);
      expect(transport.savedNod.own).toEqual({ formula: 0, right: 0, left: 0 });
      expect(kept()).toMatchObject([{ formula: "upright" }]);
      updateRuns = false;
    }
    // Saving is four commands. The last one is the one that writes.
    store.clear();
    const { session, transport, sent } = await connect("705.59-v190");
    await restoreNod(session, () => sent.length > 1);
    sent.length = 0;
    await expect(saveNod(session)).rejects.toThrow("An update is being installed.");
    expect(sent).toHaveLength(2);
    expect(transport.savedNod.own).toEqual({ formula: 0, right: 0, left: 0 });
    await restoreNod(session, () => false);
  });

  it("all reach an earbud that comes fresh from the case, also when only one is changed", async () => {
    const { session, transport, sent } = await connect();
    await setNod(session, { formula: "upright" });
    await setNod(session, { left: -35 });
    Object.assign(transport.nod, { formula: 0, left: 0, right: 0, side: 0 });
    sent.length = 0;
    await setNod(session, { left: -45 });
    expect(sent).toEqual([0x63, 0x81]);
    expect(transport.nod).toMatchObject({ formula: 1, left: -45 });

    Object.assign(transport.nod, { formula: 0, left: 0, right: 0, side: 1 });
    await sendNodAgain(session);
    expect(transport.nod).toMatchObject({ formula: 1, left: -45, right: 0 });
  });

  it("are gone after Everything off, here and on the earbuds", async () => {
    const { session, transport, sent } = await connect();
    await setNod(session, { right: 15 });
    sent.length = 0;
    await turnNodOff(session);
    expect(sent).toEqual([0x80, 0x4c, 0x6c]);
    expect(transport.nod).toMatchObject({ formula: 0, left: 0, right: 0 });
    expect(kept()).toEqual([]);
    const again = await connect();
    await restoreNod(again.session, () => false);
    expect(again.sent).toEqual([]);
  });

  it("are not kept when the earbuds do not answer, or have nothing to be told apart by", async () => {
    const { session } = await connect();
    await setNod(session, { right: 15 });
    vi.spyOn(session.yfy, "testCommand").mockRejectedValue(new Error("no answer"));
    await expect(setNod(session, { right: 30 })).rejects.toThrow("no answer");
    expect(kept()).toMatchObject([{ right: 15 }]);
    expect(lab(session)).toContain('aria-valuetext="+15°, 12:30 to 6:30"');

    store.clear();
    const nameless = await connect("705.59-t8", { serial: null });
    await setNod(nameless.session, { right: 20 });
    expect(store.size).toBe(0);
    const html = text(lab(nameless.session));
    expect(html).toContain("+20°");
    expect(html).toContain(MESSAGES.en["lab.nod.forgets"]);
    expect(html).not.toContain(MESSAGES.en["lab.nod.kept"]);
  });

  it("come back from a note of Studio 2.4.0 and before", async () => {
    await setNod((await connect()).session, { right: 15 });
    const [key] = Object.keys(JSON.parse(store.get("airreps.nodTest")!));
    for (const [upright, sent] of [[true, [0x81, 0x4c, 0x65]], [false, [0x80, 0x4c, 0x65]]] as const) {
      store.set("airreps.nodTest", JSON.stringify({ [key]: { upright, left: -35, right: 0, at: 1 } }));
      const again = await connect();
      await restoreNod(again.session, () => false);
      expect(again.sent).toEqual(sent);
      expect(lab(again.session)).toContain('aria-valuetext="−35°, 10:50 to 4:50"');
    }
  });

  it("are left alone when the note in the browser is damaged", async () => {
    for (const raw of ["{", "[]", '{"x":{"upright":true,"left":7,"right":0,"at":1}}', '{"x":null}', '{"x":{"formula":"other","left":5,"right":0,"at":1}}', "null"]) {
      store.set("airreps.nodTest", raw);
      const { session, sent } = await connect();
      await restoreNod(session, () => false);
      expect(sent, raw).toEqual([]);
    }
  });
});

describe("earbuds that save the values themselves", () => {
  const V19 = "705.59-v190";
  const saving = (html: string) => /data-nod-saved="(\w+)"/.exec(html)?.[1];
  const status = (html: string) => /data-nod-status="(\w+)"/.exec(html)?.[1];
  /** The same earbuds after the case: only what they saved is left, and it is in use at once. */
  function fromCase(from: Awaited<ReturnType<typeof connect>>, to: Awaited<ReturnType<typeof connect>>) {
    Object.assign(to.transport.savedNod, structuredClone(from.transport.savedNod));
    Object.assign(to.transport.nod, from.transport.savedNod.own);
  }

  it("only do so when asked, and then in both", async () => {
    const { session, transport, sent } = await connect(V19);
    await meetNod(session);
    expect(saving(lab(session))).toBe("nothing");
    await setNod(session, { formula: "upright" });
    await setNod(session, { left: -35 });
    expect(transport.savedNod.own).toEqual({ formula: 0, right: 0, left: 0 });
    expect(saving(lab(session))).toBe("not");
    expect(text(lab(session))).toContain("The earbuds forget this in the case, unless you press “Save in the earbuds”.");
    sent.length = 0;
    await saveNod(session);
    // All of it once more in front: this earbud may have come from the case in the meantime.
    expect(sent).toEqual([0x81, 0x4c, 0x65, 0xc1]);
    expect(transport.savedNod).toEqual({ own: { formula: 1, right: 0, left: -35 }, other: { formula: 1, right: 0, left: -35 } });
    expect(saving(lab(session))).toBe("both");
    expect(text(lab(session))).toContain(MESSAGES.en["lab.nod.savedBoth"]);
    // What is only said to people whose earbuds forget it.
    for (const key of ["lab.nod.forgets", "lab.nod.kept", "sounds.check.sendAgain"] as const) {
      expect(text(lab(session)), key).not.toContain(MESSAGES.en[key]);
    }
    await setNod(session, { left: -30 });
    expect(saving(lab(session))).toBe("not");
    expect(transport.savedNod.own.left).toBe(-35);
  });

  it("come out of the case with them, and Studio sends nothing", async () => {
    const first = await connect(V19);
    await setNod(first.session, { formula: "upright", left: -35 });
    await saveNod(first.session);
    // Tried afterwards and not saved: what the earbuds have counts.
    await setNod(first.session, { left: -50 });
    const again = await connect(V19);
    fromCase(first, again);
    await restoreNod(again.session, () => false);
    expect(again.sent).toEqual([0xc0]);
    expect(kept()).toMatchObject([{ formula: "upright", left: -35, right: 0 }]);
    const html = lab(again.session);
    expect(saving(html)).toBe("both");
    expect(status(html)).toBe("now");
    expect(html).toContain('aria-valuetext="−35°, 10:50 to 4:50"');

    // Also in a browser that knows nothing about them.
    store.clear();
    const other = await connect(V19);
    fromCase(first, other);
    await meetNod(other.session);
    expect(saving(lab(other.session))).toBe("both");
    expect(kept()).toMatchObject([{ formula: "upright", left: -35, right: 0 }]);
  });

  it("tell them to a browser that has never seen them, so that an update can't lose them", async () => {
    const first = await connect(V19);
    await setNod(first.session, { formula: "upright", left: -35 });
    await saveNod(first.session);
    store.clear();
    // Another computer. The page for it stays closed, and then the update resets the earbuds.
    const before = await connect(V19);
    fromCase(first, before);
    await restoreNod(before.session, () => false);
    expect(before.sent).toEqual([0xc0]);
    expect(kept()).toMatchObject([{ formula: "upright", left: -35, right: 0 }]);
    const after = await connect(V19);
    await restoreNod(after.session, () => false);
    expect(after.sent).toEqual([0xc0, 0x81, 0x4c, 0x65]);
  });

  it("get them again after an update, or from Test 8, and are not told to save by themselves", async () => {
    const old = await connect("705.59-t8");
    await setNod(old.session, { formula: "upright", left: -35 });
    const { session, transport, sent } = await connect(V19);
    await restoreNod(session, () => false);
    expect(sent).toEqual([0xc0, 0x81, 0x4c, 0x65]);
    expect(transport.nod).toMatchObject({ formula: 1, left: -35 });
    expect(transport.savedNod.own).toEqual({ formula: 0, right: 0, left: 0 });
    expect(saving(lab(session))).toBe("not");

    const locked = await connect(V19);
    await expect(restoreNod(locked.session, () => true)).rejects.toThrow();
    expect(locked.sent).toEqual([]);
    await restoreNod(locked.session, () => false);
  });

  it("have nothing left after Everything off", async () => {
    const { session, transport, sent } = await connect(V19);
    await setNod(session, { right: 15 });
    await saveNod(session);
    sent.length = 0;
    await turnNodOff(session);
    expect(sent).toEqual([0xc2]);
    expect(transport.nod).toMatchObject({ formula: 0, left: 0, right: 0 });
    expect(transport.savedNod.other).toEqual({ formula: 0, right: 0, left: 0 });
    expect(kept()).toEqual([]);
    const html = lab(session);
    expect(saving(html)).toBe("nothing");
    expect(status(html)).toBe("allOff");
  });

  it("say so when one is in the case, and when saving fails", async () => {
    const { session, transport } = await connect(V19);
    transport.peerConnected = false;
    await setNod(session, { right: 15 });
    await saveNod(session);
    expect(saving(lab(session))).toBe("one");
    expect(text(lab(session))).toContain("take it out of the case and press “Ask the earbuds”");
    transport.peerConnected = true;
    await askNod(session);
    expect(saving(lab(session))).toBe("both");
    transport.nodSaveFails = true;
    await setNod(session, { right: 20 });
    await saveNod(session);
    expect(saving(lab(session))).toBe("failed");
    expect(transport.savedNod.own.right).toBe(15);
    expect(kept()).toMatchObject([{ right: 20 }]);
    // They keep saying so until it works.
    await askNod(session);
    expect(saving(lab(session))).toBe("failed");
    transport.nodSaveFails = false;
    await setNod(session, { right: 20 });
    await saveNod(session);
    expect(saving(lab(session))).toBe("both");

    // Everything off, but the other one is in the case: it still has the old values.
    transport.peerConnected = false;
    await turnNodOff(session);
    expect(transport.savedNod.other.right).toBe(20);
    expect(saving(lab(session))).toBe("nothingHere");
    transport.peerConnected = true;
    await askNod(session);
    expect(saving(lab(session))).toBe("nothing");
    expect(transport.savedNod.other.right).toBe(0);
  });

  it("are heard when they say something by themselves, until the connection ends", async () => {
    const { session, transport } = await connect(V19);
    const stop = watchNod(session, () => false);
    await meetNod(session);
    const listeners = (transport as unknown as { dataListeners: Set<(chunk: Uint8Array) => void> }).dataListeners;
    const say = (line: string) => listeners.forEach((l) => l(fromHex(`05 5b 0e 00 00 21 ${line}`)));
    // The other earbud came from the case with something newer.
    say("0d 43 01 01 01 00 dd 00 00 00 03 03");
    expect(saving(lab(session))).toBe("both");
    expect(lab(session)).toContain('aria-valuetext="−35°, 10:50 to 4:50"');
    expect(kept()).toMatchObject([{ formula: "upright", left: -35, right: 0 }]);
    // Not another line for the log.
    say("0d 41 01 01 01 00 00 00 00 00 03 03");
    expect(lab(session)).toContain('aria-valuetext="−35°, 10:50 to 4:50"');
    stop();
    say("0d 43 01 01 00 00 00 00 00 00 02 02");
    expect(saving(lab(session))).toBe("both");
  });

  it("are in the log with what they have saved", async () => {
    const { session, transport } = await connect(V19);
    reportLog.clear();
    transport.peerConnected = false;
    await setNod(session, { left: -35 });
    transport.peerConnected = true;
    await saveNod(session);
    const log = reportLog.snapshot();
    reportLog.clear();
    expect(log.filter((e) => e.tag === "nod.report").map((e) => e.text?.split("; ")[1])).toEqual([
      "saved: nothing, not what is in use, other earbud: unknown",
      "saved: nothing, not what is in use, other earbud: unknown",
      "saved: yes, other earbud: yes",
    ]);
  });

  it("are described by what both have", () => {
    const own = { any: true, same: true, failed: false };
    const none = { any: false, same: true, failed: false };
    const say = (o: typeof own, other: typeof own | null) =>
      nodSaving({ sessionId: 1, wanted: NOD_OFF, counted: false, report: { saved: { own: o, other } } } as NodState);
    expect(nodSaving({ sessionId: 1, wanted: NOD_OFF, counted: false, report: null })).toBeNull();
    expect(say(none, null)).toBe("nothingHere");
    expect(say(none, none)).toBe("nothing");
    // Everything off while the other one was in the case: it still has the old values.
    expect(say(none, { ...own, same: false })).toBe("one");
    expect(say(own, null)).toBe("one");
    expect(say(own, { ...own, same: false })).toBe("one");
    expect(say(own, own)).toBe("both");
    expect(say({ ...none, same: false }, own)).toBe("not");
    expect(say(own, { ...own, failed: true })).toBe("failed");
  });
});

describe("a connection on which no report arrives", () => {
  it("says so, and that a new one helps, instead of that the earbuds did not answer", async () => {
    for (const profile of ["705.59-t8", "705.59-v190"] as const) {
      const { session, transport } = await connect(profile);
      transport.nodReportsLost = true;
      const e = await askNod(session).catch((e: unknown) => e);
      expect((e as Error).message, profile).toBe("The earbuds took the nod command but sent no report.");
      for (const locale of ["en", "zh", "de", "es", "it", "ru", "vi"] as const) {
        expect(reasonOf((key, params) => translate(locale, key, params), e), locale).toBe(MESSAGES[locale]["lab.noReport"]);
      }
      transport.nodReportsLost = false;
      await askNod(session);
    }
  });
});

describe("the third formula, in v1.9T2 only", () => {
  const T2 = "705.59-v190t2";
  const chosen = (html: string) =>
    [...(html.split('role="radiogroup"')[1]?.split("data-nod-status")[0] ?? "").matchAll(/<input type="radio"([^>]*)>.*?<span class="block[^>]*>([^<]+)</g)].filter(([, a]) => a.includes("checked")).map(([, , name]) => name);

  it("is a choice there, and a switch for the others", async () => {
    for (const locale of ["en", "zh", "de", "es", "it", "ru", "vi"] as const) {
      const html = lab((await connect(T2)).session, locale);
      for (const key of ["formula", "offHelp", "upright", "uprightShort", "matched", "matchedHelp"] as const) {
        expect(html, `${locale} ${key}`).toContain(MESSAGES[locale][`lab.nod.${key}`]);
      }
      expect(html, locale).not.toContain(MESSAGES[locale]["lab.nod.uprightHelp"]);
      // With off the angles are the only correction, and one earbud can need just that (#76).
      expect(html, locale).toContain("data-nod=");
      expect(chosen(html), locale).toEqual([MESSAGES[locale]["common.off"]]);
    }
    for (const profile of ["705.59-t8", "705.59-v190"] as const) {
      const html = lab((await connect(profile)).session);
      expect(html, profile).not.toContain(MESSAGES.en["lab.nod.matched"]);
      expect(html, profile).toContain("data-nod=");
      expect(html, profile).not.toContain(`aria-label="${MESSAGES.en["lab.nod.formula"]}"`);
    }
  });

  it("is sent, read back, saved and restored like the upright one", async () => {
    const first = await connect(T2);
    await meetNod(first.session);
    first.sent.length = 0;
    reportLog.clear();
    await setNod(first.session, { formula: "matched", left: 0, right: 0 });
    expect(first.sent).toEqual([0x82, 0x4c, 0x6c]);
    expect(first.transport.nod.formula).toBe(2);
    await askNod(first.session);
    const html = lab(first.session);
    expect(chosen(html)).toEqual([MESSAGES.en["lab.nod.matched"]]);
    expect(text(html)).toContain("Matched correction On and working");
    expect(text(html)).toContain("It is working. Movements corrected: 214.");
    expect(html).not.toContain("data-nod=");
    expect(reportLog.snapshot().filter((e) => e.tag === "nod.report").at(-1)?.text).toBe(
      "right earbud answers: matched on, right 0, left 0, 214 changed; saved: nothing, not what is in use, other earbud: nothing, not what is in use",
    );
    reportLog.clear();
    await saveNod(first.session);
    expect(first.transport.savedNod.own).toEqual({ formula: 2, right: 0, left: 0 });

    // The next update clears it, and Studio sends it again. An older version doesn't know it.
    const again = await connect(T2);
    await restoreNod(again.session, () => false);
    expect(again.sent).toEqual([0xc0, 0x82, 0x4c, 0x6c]);
    const older = await connect("705.59-v190");
    await restoreNod(older.session, () => false);
    expect(older.sent).toEqual([0xc0]);
    expect(kept()).toMatchObject([{ formula: "matched" }]);
  });

  it("keeps both angles at 0, also when one was changed a moment before", async () => {
    const { session, transport, sent } = await connect(T2);
    await setNod(session, { formula: "upright", right: 15 });
    sent.length = 0;
    // The angle was moved while the earbuds had not answered yet, so the page still showed the old choice.
    await Promise.all([
      setNod(session, { formula: "matched", left: 0, right: 0 }),
      setNod(session, { right: 30 }, "matched"),
    ]);
    expect(sent).toEqual([0x82, 0x4c, 0x6c]);
    expect(transport.nod).toMatchObject({ formula: 2, right: 0, left: 0 });
    expect(kept()).toMatchObject([{ formula: "matched", right: 0, left: 0 }]);
    // Off and upright keep an angle, also one that waited.
    await setNod(session, { formula: "upright" });
    await Promise.all([setNod(session, { formula: "off" }), setNod(session, { right: 30 }, "matched")]);
    expect(transport.nod).toMatchObject({ formula: 0, right: 30 });
  });

  it("shows an angle that is still set, so that it can be taken away", async () => {
    const { session } = await connect(T2);
    await setNod(session, { formula: "upright", left: -35 });
    expect(lab(session)).toContain('aria-valuetext="−35°, 10:50 to 4:50"');
    await setNod(session, { formula: "matched" });
    expect(lab(session)).toContain('aria-valuetext="−35°, 10:50 to 4:50"');
    await setNod(session, { left: 0 });
    expect(lab(session)).not.toContain("data-nod=");
  });
});

describe("a problem report", () => {
  it("has every answer in words, also when the packets are folded", async () => {
    const { session } = await connect();
    reportLog.clear();
    await setNod(session, { right: 15, left: -35 });
    await askNod(session);
    await setNod(session, { formula: "upright" });
    const log = reportLog.snapshot();
    reportLog.clear();
    expect(log.filter((e) => e.tag === "nod.report").map((e) => e.text)).toEqual([
      "right earbud answers: upright off, right 15, left -35, 214 changed",
      "right earbud answers: upright off, right 15, left -35, 214 changed",
      "right earbud answers: upright on, not settled, right 15, left -35, 214 changed",
    ]);
  });
});

describe("what the answer means", () => {
  const report: NodReport = { ...NOD_OFF, side: "right", settled: false, changed: 0, saved: null };
  const status = (held: Partial<NodReport>, counted: boolean, wanted: Partial<NodSetting> = held) =>
    nodStatus({ sessionId: 1, wanted: { ...NOD_OFF, ...pick(wanted) }, report: { ...report, ...held }, counted });
  const pick = ({ formula = "off", left = 0, right = 0 }: Partial<NodSetting>) => ({ formula, left, right });

  it("is said in words", () => {
    expect(nodStatus({ sessionId: 1, wanted: NOD_OFF, report: null, counted: false })).toBe("none");
    expect(status({}, true)).toBe("allOff");
    expect(status({ right: 15 }, false)).toBe("now");
    expect(status({ right: 15 }, true)).toBe("nothing");
    expect(status({ right: 15, changed: 214 }, true)).toBe("works");
    expect(status({ formula: "upright", settled: true, changed: 3 }, true)).toBe("works");
    // The left angle changes nothing while the right earbud sends the movement.
    expect(status({ left: -35 }, true)).toBe("wrongSide");
    expect(status({ left: -35, formula: "upright" }, true)).toBe("nothing");
    expect(status({}, true, { right: 15 })).toBe("others");
  });
});

describe("the page for it in the Lab", () => {
  it("is there for the builds that know it and for nobody else", async () => {
    for (const locale of ["en", "zh", "de", "es", "it", "ru", "vi"] as const) {
      const { session } = await connect();
      expect(lab(session, locale), locale).toContain(MESSAGES[locale]["lab.nod.title"]);
      const saves = await connect("705.59-v190");
      expect(lab(saves.session, locale), locale).toContain(MESSAGES[locale]["lab.nod.save"]);
    }
    for (const profile of ["705.59", "705.59-ultra", "865.10-ultra", "865.8", "505.190"] as const) {
      const { session } = await connect(profile);
      const html = lab(session);
      expect(html, profile).toContain(MESSAGES.en["lab.dumperTitle"]);
      expect(html, profile).not.toContain(MESSAGES.en["lab.nod.title"]);
      expect(html, profile).not.toContain("data-nod");
    }
  });

  it("tells step by step what the earbuds answer", async () => {
    const { session, transport } = await connect();
    expect(text(lab(session))).toContain(MESSAGES.en["lab.nod.none"]);
    await meetNod(session);
    expect(text(lab(session))).toContain(MESSAGES.en["lab.nod.allOff"]);
    await setNod(session, { formula: "upright" });
    expect(text(lab(session))).toContain("Nod a few times, then press “Ask the earbuds”.");
    expect(text(lab(session))).toContain(MESSAGES.en["lab.nod.uprightWaits"]);
    await askNod(session);
    expect(text(lab(session))).toContain("It is working. Movements corrected: 214.");
    expect(text(lab(session))).toContain(MESSAGES.en["lab.nod.uprightWorks"]);
    transport.headMovements = 0;
    await askNod(session);
    expect(text(lab(session))).toContain("Nothing corrected yet. The earbuds only send head movement while the iPhone asks for it");
    Object.assign(transport.nod, { formula: 0 });
    await askNod(session);
    expect(text(lab(session))).toContain("The earbuds have other values than you set here. Press “Send again”.");
  });

  it("shows each angle as the line on the clock", async () => {
    const { session } = await connect();
    for (const [degrees, line] of [
      [0, "0°, 12:00 to 6:00"],
      [15, "+15°, 12:30 to 6:30"],
      [-45, "−45°, 10:30 to 4:30"],
      [60, "+60°, 2:00 to 8:00"],
      [-60, "−60°, 10:00 to 4:00"],
      [-5, "−5°, 11:50 to 5:50"],
    ] as const) {
      await setNod(session, { left: degrees });
      expect(lab(session), line).toContain(`aria-valuetext="${line}"`);
    }
  });
});
