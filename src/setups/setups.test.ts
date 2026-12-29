import { afterEach, beforeEach, describe, expect, it, vi } from "vitest";
import { translate, type MessageKey } from "../i18n";
import { toBase64Url } from "../lib/eqShare";
import { StudioError } from "../lib/say";
import type { Session } from "../session";
import { bluetrumDemo, fakeStudio, hrDemo, huilianDemo, tigerBuilderDemo } from "../testing/demo";
import { fakeStorage, type FakeStorage } from "../testing/soundSessions";
import { decodeSetup, encodeSetup } from "./code";
import { keepSetup, MAX_MY_SETUPS, mySetups, readMySetups, removeSetup, renameSetup } from "./library";
import { outcomeOf } from "./outcome";
import { chosen, leftBehind, planFor } from "./plan";
import { READY, readyFor, readyValues } from "./ready";
import { apply, earbudsOf, resume, undo, undoable } from "./run";
import { isSettingId, readAll, settingsOf, valuesOf, type Setting, type SettingId, type Values } from "./settings";
import { closeSetup, run, sheet, stopRun, undos } from "./state";

const t = (key: MessageKey, params?: Record<string, string | number>) => translate("en", key, params);

const PAIRS = [
  ["TigerBuilder", async () => (await tigerBuilderDemo()).session],
  ["TigerBuilder 865.10", async () => (await tigerBuilderDemo("865.10")).session],
  ["TigerBuilder 505.190", async () => (await tigerBuilderDemo("505.190")).session],
  ["Huilian", async () => (await huilianDemo()).session],
  ["HR", async () => (await hrDemo()).session],
] as const satisfies ReadonlyArray<readonly [string, () => Promise<Session>]>;

/** A connected pair, as the sheet has it. */
function connected(session: Session) {
  const { api, studio, toasts } = fakeStudio(session);
  const read = () => readAll(settingsOf(api, session));
  return {
    studio,
    toasts,
    read,
    earbuds: earbudsOf(session.id, () => api),
    values: async () => Object.fromEntries((await read()).map((s) => [s.id, s.now])),
    plan: async (values: Values) => planFor(t, values, await read()),
  };
}

const steps = () => run.get()!.steps.map((s) => [s.id, s.state]);

/** Changes on their own, to settings that are switched. */
const toggled = async ({ plan, values }: ReturnType<typeof connected>, ...ids: SettingId[]) => {
  const now = await values();
  return (await plan(Object.fromEntries(ids.map((id) => [id, [!now[id]![0]]])))).changes;
};

beforeEach(() => {
  run.set(null);
  undos.set([]);
  sheet.set({ ...sheet.get(), open: true });
});

describe("ready-made setups", () => {
  it.each(PAIRS)("offer %s only what it has, in values it knows", async (_, open) => {
    const settings = await connected(await open()).read();
    const offered = readyFor(settings);
    expect(offered.map((r) => r.id)).toEqual(READY.map((r) => r.id));
    for (const ready of offered) {
      const { changes, same, leftOut } = planFor(t, readyValues(ready, settings), settings);
      expect(leftOut, ready.id).toEqual([]);
      expect(changes.length + same.length, ready.id).toBeGreaterThan(1);
    }
  });

  it("leave out a volume that this firmware does not have", async () => {
    const { session } = await tigerBuilderDemo();
    session.race.readNvkey = async () => null;
    const { earbuds, read } = connected(session);
    for (const id of ["sleep", "home"]) {
      const ready = READY.find((r) => r.id === id)!;
      const planned = async () => {
        const settings = await read();
        return planFor(t, readyValues(ready, settings), settings);
      };
      await apply(earbuds, id, (await planned()).changes);
      expect(await planned(), id).toMatchObject({ changes: [], leftOut: [] });
    }
    // Somebody else's setup asks for it, so it says why it can't.
    expect(planFor(t, { chimeVolume: [3] }, await read()).leftOut).toMatchObject([{ id: "chimeVolume", why: t("setups.left.unread") }]);
  });

  it("are not offered where they would come down to one setting", async () => {
    expect(readyFor(await connected((await bluetrumDemo()).session).read())).toEqual([]);
  });

  it("never make chimes louder or a press lighter than they are", async () => {
    const settings = await connected((await tigerBuilderDemo()).session).read();
    const quiet = settings.map(
      (s): Setting => (s.id === "chimeVolume" ? { ...s, now: [1] } : s.id === "pressStrength" ? { ...s, now: [5, 80] } : s),
    );
    const sleep = READY.find((r) => r.id === "sleep")!;
    expect(readyValues(sleep, quiet)).toMatchObject({ chimeVolume: [1], pressStrength: [5, 10] });
  });
});

describe("what a setup may change", () => {
  it("leaves out what belongs to the pair and not to a situation", async () => {
    for (const id of ["popup", "twoDevices", "switching", "headsetStyle", "soundDelay", "fineLevel", "hearing", "constructor"]) {
      expect(isSettingId(id), id).toBe(false);
    }
  });

  it("is said in advance, in the order it is written", async () => {
    const { session } = await tigerBuilderDemo();
    session.settings = { ...session.settings, inEarDetection: true, headGestures: false, doubleTapL: 1, doubleTapR: 4 };
    const { plan } = connected(session);
    const { changes, same, leftOut } = await plan({
      inEar: [false],
      headAnswer: ["shake"],
      headGestures: [true],
      "press.2": ["playPause"],
      noise: [session.settings.ancMode],
      personalVolume: [true],
      endCall: [9],
    });
    // Off first: earbuds that are not worn refuse a noise mode while it is on.
    expect(changes.map((c) => [c.id, c.lines])).toEqual([
      ["inEar", [{ side: null, from: "On", to: "Off" }]],
      ["press.2", [{ side: "right", from: "Nothing", to: "Play or pause" }]],
      ["headGestures", [{ side: null, from: "Off", to: "On" }]],
      ["headAnswer", [{ side: null, from: "A nod", to: "A shake" }]],
    ]);
    expect(same.map((s) => s.id)).toEqual(["noise"]);
    expect(leftOut.map((l) => [l.id, l.why])).toEqual([
      ["endCall", t("setups.left.noChoice")],
      ["personalVolume", t("setups.left.notHere")],
    ]);
    // Without the switch, how to answer does nothing.
    expect(chosen(changes, new Set<SettingId>(["headGestures"])).map((c) => c.id)).toEqual(["inEar", "press.2"]);
  });

  it("switches Hey Siri last, because some earbuds drop the link for it", async () => {
    const { session } = await tigerBuilderDemo();
    session.settings = { ...session.settings, inEarDetection: false, heySiri: false, gameMode: false };
    const { changes } = await connected(session).plan({ siri: [true], inEar: [true], game: [true] });
    expect(changes.map((c) => c.id)).toEqual(["game", "inEar", "siri"]);
  });

  it("does not include what needs a switch that stays as it is", async () => {
    const { session } = await tigerBuilderDemo();
    session.settings = { ...session.settings, headGestures: false, adaptiveAnc: true, adaptiveAncSupported: true };
    const { plan } = connected(session);
    const { changes, leftOut } = await plan({ headAnswer: ["shake"], ancType: ["deep"] });
    expect(changes).toEqual([]);
    expect(leftOut.map((l) => l.why)).toEqual([
      t("setups.left.needsOff", { setting: t("controls.adaptiveAnc") }),
      t("setups.left.needsOn", { setting: t("controls.headGestures") }),
    ]);
  });

  it("includes what only shows up in Controls after another change of the same setup", async () => {
    const tb = (await tigerBuilderDemo()).session;
    tb.settings = { ...tb.settings, adaptiveAnc: true, ancFilter: 1 };
    const hr = (await hrDemo()).session;
    hr.settings = { ...hr.settings, keyLeft: 1, keyRight: 1, ancCycleMask: 15 };
    const cases = [
      [tb, { ancType: ["mild"], adaptiveAnc: [false] }, ["adaptiveAnc", "ancType"]],
      [hr, { holdCycle: [6], "press.hold": ["siri", "noiseMode"] }, ["press.hold", "holdCycle"]],
    ] as const satisfies ReadonlyArray<readonly [Session, Values, readonly SettingId[]]>;
    for (const [session, wanted, order] of cases) {
      const { earbuds, plan, read, values } = connected(session);
      // The second one does nothing at the moment, so keeping it would keep nothing.
      expect(valuesOf(await read())).not.toHaveProperty([order[1]]);
      const before = await values();
      const { changes, leftOut } = await plan(wanted);
      expect(leftOut).toEqual([]);
      expect(changes.map((c) => [c.id, c.needs])).toEqual([[order[0], null], [order[1], order[0]]]);
      await apply(earbuds, "Test", changes);
      expect(run.get()!.state).toBe("done");
      expect(await values()).toEqual({ ...before, ...wanted });
      await undo(earbuds, undoable(undos.get(), earbuds.session, await read())!);
      expect(await values()).toEqual(before);
    }
  });

  it("names the choice that another setting would need", async () => {
    const { session } = await hrDemo();
    session.settings = { ...session.settings, keyLeft: 1, keyRight: 1, ancCycleMask: 15 };
    const { leftOut } = await connected(session).plan({ holdCycle: [6] });
    expect(leftOut.map((l) => l.why)).toEqual([
      "Only works while “Press and hold” is set to “Change the noise mode”.",
    ]);
  });

  it("does not include what the earbuds did not say", async () => {
    const { session } = await hrDemo();
    session.settings = { ...session.settings, gameMode: null, conversationAwareness: null };
    const { changes, leftOut } = await connected(session).plan({ game: [true], conversation: [true] });
    expect(leftOut.map((l) => [l.id, l.why])).toEqual([["game", t("setups.left.unread")]]);
    // This one can't be read on HR at all, and can still be set.
    expect(changes.map((c) => [c.id, c.from, c.lines])).toEqual([
      ["conversation", null, [{ side: null, from: null, to: "On" }]],
    ]);
  });
});

describe("applying a setup", () => {
  it.each(PAIRS)("writes on %s exactly what it said, and undo returns every value", async (_, open) => {
    for (const ready of READY) {
      const { earbuds, plan, read, values, toasts } = connected(await open());
      const before = await values();
      const { changes } = await plan(readyValues(ready, await read()));
      await apply(earbuds, ready.id, changes);
      expect(run.get()!.state, ready.id).toBe("done");
      const wanted = Object.fromEntries(changes.map((c) => [c.id, c.to]));
      expect(await values(), ready.id).toEqual({ ...before, ...wanted });
      expect(toasts).toEqual([]);

      const known = changes.filter((c) => c.from);
      const last = undoable(undos.get(), earbuds.session, await read());
      expect(last?.values.length ?? 0, ready.id).toBe(known.length);
      if (last) await undo(earbuds, last);
      const after = await values();
      for (const c of known) expect(after[c.id], `${ready.id} ${c.id}`).toEqual(c.from);
      expect(undoable(undos.get(), earbuds.session, await read())).toBeNull();
    }
  });

  it("stops at the first setting the earbuds do not take, and can go on without it", async () => {
    const { session, transport } = await hrDemo();
    const { earbuds, plan, values, toasts } = connected(session);
    const before = await values();
    const other = (id: SettingId) => [!before[id]![0]];
    transport.dropReplyFor = "AT+CD=";
    const { changes } = await plan({ siri: other("siri"), inEar: other("inEar"), game: other("game") });
    const order = ["siri", "inEar", "game"].map((id) => changes.find((c) => c.id === id)!);
    await apply(earbuds, "Test", order);
    expect(run.get()!.state).toBe("failed");
    expect(steps()).toEqual([["siri", "done"], ["inEar", "failed"], ["game", "waiting"]]);
    expect(run.get()!.steps[1].reason).toMatchObject({ title: t("controls2.kept"), error: false });
    expect(await values()).toEqual({ ...before, siri: other("siri") });
    // The sheet says it. A toast as well would say it twice.
    expect(toasts).toEqual([]);

    await resume(earbuds, "again");
    expect(steps()).toEqual([["siri", "done"], ["inEar", "failed"], ["game", "waiting"]]);
    await resume(earbuds, "skip");
    expect(run.get()!.state).toBe("done");
    expect(steps()).toEqual([["siri", "done"], ["inEar", "skipped"], ["game", "done"]]);

    await undo(earbuds, undoable(undos.get(), earbuds.session, settingsOf(fakeStudio(session).api, session))!);
    expect(await values()).toEqual(before);
  });

  it("skips what needs the skipped setting, and says that only a part was applied", async () => {
    const { session } = await tigerBuilderDemo();
    session.settings = await session.yfy.setHeadGestures(false, session.settings.headGesturesRaw);
    session.settings = { ...session.settings, gameMode: false };
    const { earbuds, plan } = connected(session);
    const { changes } = await plan({ headGestures: [true], headAnswer: ["shake"], game: [true] });
    expect(changes.map((c) => c.id)).toEqual(["headGestures", "headAnswer", "game"]);
    session.yfy.setHeadGestures = async () => {
      throw new Error("Lost");
    };
    await apply(earbuds, "Test", changes);
    await resume(earbuds, "skip");
    expect(steps()).toEqual([["headGestures", "skipped"], ["headAnswer", "skipped"], ["game", "done"]]);
    expect(undos.get()[0]).toMatchObject({ extent: "part", values: [{ id: "game" }] });

    run.set(null);
    undos.set([]);
    session.settings = { ...session.settings, gameMode: false };
    await apply(earbuds, "Test", (await plan({ game: [true] })).changes);
    expect(undos.get()[0].extent).toBe("whole");
  });

  it("tells a change without an answer from a confirmed one", async () => {
    const { session, transport } = await hrDemo();
    session.settings = { ...session.settings, voiceWake: false };
    transport.dropReplyFor = "AT+CK";
    const { earbuds, plan } = connected(session);
    await apply(earbuds, "Test", (await plan({ siri: [true] })).changes);
    expect(steps()).toEqual([["siri", "sent"]]);

    // The same setup once more: nobody knows whether it is on, so it is sent again.
    const { changes, same } = await plan({ siri: [true] });
    expect(same).toEqual([]);
    expect(changes).toMatchObject([{ id: "siri", again: true, lines: [{ side: null, from: "On", to: "On" }] }]);
    transport.dropReplyFor = null;
    await apply(earbuds, "Test", changes);
    expect(steps()).toEqual([["siri", "done"]]);
    expect(await plan({ siri: [true] })).toMatchObject({ changes: [], same: [{ id: "siri" }] });
  });

  it("says when only one earbud took a change, and undoes that half", async () => {
    const { session, transport } = await tigerBuilderDemo();
    const { earbuds, plan, values } = connected(session);
    const before = await values();
    const [left, right] = before.pressStrength as number[];
    const { changes } = await plan({ pressStrength: [left === 20 ? 21 : 20, right === 30 ? 31 : 30] });
    const send = transport.write.bind(transport);
    let writes = 0;
    // The second write of a setting gets lost.
    transport.write = async (bytes) => {
      if (session.settings.pressSensitivityL === changes[0].to[0] && ++writes === 1) throw new Error("Lost");
      return send(bytes);
    };
    await apply(earbuds, "Test", changes);
    const [step] = run.get()!.steps;
    expect([step.state, step.reason?.error, step.holds]).toEqual(["failed", true, [changes[0].to[0], right]]);
    expect(step.says).toBe(t("setups.half"));
    await undo(earbuds, undos.get()[0]);
    expect(await values()).toEqual(before);
  });

  it("stops after the change on its way when the sheet is closed", async () => {
    const { session } = await hrDemo();
    session.settings = { ...session.settings, gameMode: false, voiceWake: false };
    const { earbuds, plan } = connected(session);
    const { changes } = await plan({ siri: [true], game: [true] });
    const writing = apply(earbuds, "Test", changes);
    await new Promise((r) => setTimeout(r));
    closeSetup();
    await writing;
    expect(run.get()!.state).toBe("stopped");
    expect(steps()).toEqual([["game", "done"], ["siri", "waiting"]]);
    expect(undos.get()[0].values.map((v) => v.id)).toEqual(["game"]);

    await resume(earbuds, "on");
    expect(run.get()!.state).toBe("done");
    expect(steps()).toEqual([["game", "done"], ["siri", "done"]]);
    expect(undos.get()).toMatchObject([{ extent: "whole", values: [{ id: "game" }, { id: "siri" }] }]);
  });

  it("says outside the sheet what a closed sheet can't", async () => {
    const { session } = await huilianDemo();
    const pair = connected(session);
    session.hl.setGameMode = async () => {
      await new Promise((r) => setTimeout(r, 20));
      throw new Error("Timeout");
    };
    const writing = apply(pair.earbuds, "Night", await toggled(pair, "game"));
    closeSetup();
    await writing;
    expect(run.get()!.state).toBe("failed");
    const said = pair.toasts as Array<(typeof pair.toasts)[number] & { action?: { run(): void } }>;
    expect(said).toMatchObject([{ tone: "warning", title: "Night", body: t("setups.failed", { setting: t("controls.gameMode") }) }]);
    said[0].action!.run();
    expect(sheet.get().open).toBe(true);
  });

  it("is done when it is stopped during the last change", async () => {
    const { session } = await hrDemo();
    session.settings = { ...session.settings, voiceWake: false };
    const { earbuds, plan } = connected(session);
    const writing = apply(earbuds, "Test", (await plan({ siri: [true] })).changes);
    stopRun();
    await writing;
    expect(run.get()!.state).toBe("done");
  });

  it("does not claim to know what a lost connection did", async () => {
    const { session } = await huilianDemo();
    session.settings = { ...session.settings, gameMode: false, voiceWake: false };
    const { earbuds, plan, studio } = connected(session);
    const { changes } = await plan({ siri: [true], game: [true] });
    const { act } = studio;
    studio.act = async (key, fn, opts) => {
      if (key !== "hlVoice") return act(key, fn, opts);
      studio.session = null as never;
      return undefined;
    };
    await apply(earbuds, "Test", changes);
    expect(run.get()!.state).toBe("lost");
    expect(steps()).toEqual([["game", "done"], ["siri", "unsure"]]);
    await expect(earbuds.read()).resolves.toBeNull();
  });
});

describe("a change whose answer got lost", () => {
  /** TigerBuilder earbuds that take a new game mode, and then keep silent for `lost.answers` questions. */
  async function forgetful(answers: number) {
    const { session } = await tigerBuilderDemo();
    const { yfy } = session;
    const read = yfy.readSettings.bind(yfy);
    const before = (await read())!.gameMode;
    const lost = { answers };
    yfy.readSettings = async () => {
      const now = await read();
      return now!.gameMode !== before && lost.answers-- > 0 ? null : now;
    };
    return { ...connected(session), lost, before, held: async () => (await read())!.gameMode };
  }

  it("counts as done when the earbuds say so on the second question", async () => {
    const pair = await forgetful(1);
    await apply(pair.earbuds, "Test", await toggled(pair, "game"));
    expect(steps()).toEqual([["game", "done"]]);
    expect(await pair.held()).toBe(!pair.before);
    await undo(pair.earbuds, undos.get()[0]);
    expect(await pair.held()).toBe(pair.before);
  });

  it("counts as done on Huilian too, where answers get lost on real pairs", async () => {
    const { session } = await huilianDemo();
    const pair = connected(session);
    const send = session.hl.setGameMode.bind(session.hl);
    session.hl.setGameMode = async (on) => {
      await send(on);
      throw new Error("Timeout waiting for Huilian response 0x67");
    };
    await apply(pair.earbuds, "Test", await toggled(pair, "game"));
    expect(steps()).toEqual([["game", "done"]]);
    expect(undos.get()).toMatchObject([{ values: [{ id: "game" }] }]);
  });

  it("is undone on both sides of a Huilian press", async () => {
    const { session, transport } = await huilianDemo();
    const pair = connected(session);
    const before = (await pair.values())["press.hold"]!;
    const other = before[0] === "siri" ? "allFour" : "siri";
    const write = transport.write.bind(transport);
    // The earbuds take the right side, and their answer never arrives.
    transport.write = async (data) => {
      if (data[1] === 0x6b) transport.setState(0x5b, data.slice(3));
      return data[1] === 0x6b ? undefined : write(data);
    };
    await apply(pair.earbuds, "Test", (await pair.plan({ "press.hold": [other] })).changes);
    expect(steps()).toEqual([["press.hold", "done"]]);
    expect(await pair.values()).toMatchObject({ "press.hold": [other, other] });
    await undo(pair.earbuds, undos.get()[0]);
    expect(await pair.values()).toMatchObject({ "press.hold": before });
    expect(undos.get()).toEqual([]);
  });

  it("is called unknown while they stay silent, and can still be undone", async () => {
    const pair = await forgetful(Infinity);
    await apply(pair.earbuds, "Test", await toggled(pair, "touchWorn", "game", "caseSound"));
    expect(steps()).toEqual([["touchWorn", "done"], ["game", "failed"], ["caseSound", "waiting"]]);
    expect(run.get()!.steps[1]).toMatchObject({ holds: null, says: t("setups.unknown") });
    // No count, and no word about the others being as they were.
    expect(outcomeOf(t, run.get()!).body).toBe(t("setups.progressMixed"));
    expect(await pair.held()).toBe(!pair.before);

    // One more question without an answer: not put back, not forgotten either.
    pair.lost.answers = 1;
    const last = async () => undoable(undos.get(), pair.earbuds.session, await pair.read())!;
    await undo(pair.earbuds, await last());
    expect(steps()).toEqual([["touchWorn", "done"]]);
    expect(run.get()!.stays).toEqual([{ id: "game", title: t("controls.gameMode"), why: "silent" }]);
    expect(outcomeOf(t, run.get()!)).toEqual({ tone: "warn", title: t("setups.undoneNotAll") });
    expect(await last()).toMatchObject({ extent: "halfUndone", values: [{ id: "game", before: [pair.before] }] });

    await undo(pair.earbuds, await last());
    expect(steps()).toEqual([["game", "done"]]);
    expect(await pair.held()).toBe(pair.before);
    expect(undos.get()).toEqual([]);
  });

  it("does not hide what one earbud took when the other one is missing", async () => {
    const { session } = await tigerBuilderDemo();
    const { earbuds, plan, values } = connected(session);
    const before = (await values()).chimeVolume;
    session.info = { ...session.info, peer: { type: 5, id: 6 } };
    session.race.relayFrame = async () => {
      throw new Error("Timed out");
    };
    const { changes } = await plan({ chimeVolume: [3] });
    await apply(earbuds, "Test", changes);
    expect((await values()).chimeVolume).toEqual([3]);
    expect(run.get()!.steps).toMatchObject([
      { state: "failed", reason: { error: true }, holds: [3], says: t("setups.reports", { value: "3" }) },
    ]);
    await undo(earbuds, undos.get()[0]);
    expect((await values()).chimeVolume).toEqual(before);
  });
});

it("says what a setting is now when the earbuds chose something else", async () => {
  const { session } = await hrDemo();
  session.settings = { ...session.settings, ancStrength: 80 };
  const { earbuds, plan } = connected(session);
  session.hr.setAncStrength = async () => ({ ancStrength: 90 });
  await apply(earbuds, "Test", (await plan({ ancStrength: [100] })).changes);
  expect(run.get()!.steps).toMatchObject([{ state: "failed", holds: [90], says: "The earbuds now report: 90%." }]);
});

describe("undo", () => {
  it("leaves alone what was changed again since then", async () => {
    const { session } = await huilianDemo();
    session.settings = { ...session.settings, gameMode: false, voiceWake: false };
    const { earbuds, plan, read, values } = connected(session);
    await apply(earbuds, "Test", (await plan({ siri: [true], game: [true] })).changes);
    session.settings = { ...session.settings, gameMode: false };
    await undo(earbuds, undoable(undos.get(), earbuds.session, await read())!);
    expect(steps()).toEqual([["siri", "done"]]);
    expect(run.get()!.stays).toEqual([{ id: "game", title: t("controls.gameMode"), why: "changed" }]);
    expect((await values()).game).toEqual([false]);
  });

  it("is not offered when everything was changed again, or for other earbuds", async () => {
    const { session } = await huilianDemo();
    session.settings = { ...session.settings, gameMode: false };
    const { earbuds, plan, read } = connected(session);
    await apply(earbuds, "Test", (await plan({ game: [true] })).changes);
    expect(undoable(undos.get(), session.id, await read())).not.toBeNull();
    expect(undoable(undos.get(), session.id + 1, await read())).toBeNull();
    session.settings = { ...session.settings, gameMode: false };
    expect(undoable(undos.get(), session.id, await read())).toBeNull();
  });

  it("says that a value nobody could read stays", async () => {
    const { session } = await hrDemo();
    session.settings = { ...session.settings, conversationAwareness: null, gameMode: false };
    const { earbuds, plan } = connected(session);
    await apply(earbuds, "Test", (await plan({ conversation: [true], game: [true] })).changes);
    await undo(earbuds, undos.get()[0]);
    expect(steps()).toEqual([["game", "done"]]);
    expect(run.get()!.stays).toEqual([
      { id: "conversation", title: t("controls.conversationAwareness"), why: "unknown" },
    ]);
  });

  it("asks once more before it gives up on a value, and keeps it when nobody answers", async () => {
    const { session } = await tigerBuilderDemo();
    const { earbuds, plan, values, read } = connected(session);
    const before = (await values()).chimeVolume;
    const answer = session.race.readNvkey.bind(session.race);
    let lost = 0;
    session.race.readNvkey = async (...asked) => (lost-- > 0 ? null : answer(...asked));

    const { changes } = await plan({ chimeVolume: [3] });
    await apply(earbuds, "Test", changes);
    lost = 1;
    await undo(earbuds, undos.get()[0]);
    expect(run.get()).toMatchObject({ state: "done", stays: [] });
    expect((await values()).chimeVolume).toEqual(before);

    await apply(earbuds, "Test", changes);
    lost = 2;
    await undo(earbuds, undos.get()[0]);
    expect(run.get()!.stays).toEqual([{ id: "chimeVolume", title: t("dsp.chimeTitle"), why: "silent" }]);
    expect((await values()).chimeVolume).toEqual([3]);
    await undo(earbuds, undoable(undos.get(), earbuds.session, await read())!);
    expect((await values()).chimeVolume).toEqual(before);
    expect(undos.get()).toEqual([]);
  });

  it("tells a part that was put back from a setup that is still there as a whole", async () => {
    const { session } = await huilianDemo();
    const pair = connected(session);
    await apply(pair.earbuds, "Test", await toggled(pair, "siri", "game"));
    const stopped = async () => {
      const undoing = undo(pair.earbuds, undos.get()[0]);
      stopRun();
      await undoing;
      expect(run.get()!.state).toBe("stopped");
    };
    await stopped();
    expect(undos.get()).toMatchObject([{ extent: "whole", values: [{ id: "game" }, { id: "siri" }] }]);

    const { earbuds } = pair;
    const write = earbuds.write.bind(earbuds);
    earbuds.write = (step) => {
      stopRun();
      return write(step);
    };
    await undo(earbuds, undos.get()[0]);
    earbuds.write = write;
    expect(undos.get()).toMatchObject([{ extent: "halfUndone", values: [{ id: "siri" }] }]);
    await resume(earbuds, "on");
    expect(run.get()!.state).toBe("done");
    expect(undos.get()).toEqual([]);
  });
});

describe("one setup after another", () => {
  it("offers to put back what the earlier one changed and this one does not need", async () => {
    const pair = connected((await tigerBuilderDemo()).session);
    const { earbuds, read, values } = pair;
    const before = await values();
    const planned = async (id: string) => {
      const settings = await read();
      const own = readyValues(READY.find((r) => r.id === id)!, settings);
      return planFor(t, own, settings, leftBehind(undos.get(), own, settings));
    };
    const go = async (id: string) => apply(earbuds, id, (await planned(id)).changes);
    await go("sleep");
    expect((await planned("sleep")).changes).toEqual([]);

    const commute = await planned("commute");
    const back = commute.changes.filter((c) => c.leftBy);
    expect(back.map((c) => c.id)).toEqual(expect.arrayContaining(["pressStrength", "chimeVolume", "caseSound"]));
    expect(new Set(back.map((c) => c.leftBy))).toEqual(new Set(["sleep"]));
    for (const c of back) expect(c.to, c.id).toEqual(before[c.id]);

    // The gym leaves a very firm press as it is, and the way back still leads past it to the first value.
    await go("gym");
    await go("commute");
    const after = await values();
    for (const id of ["pressStrength", "chimeVolume", "caseSound"]) expect(after[id], id).toEqual(before[id]);
    expect((await planned("commute")).changes).toEqual([]);
  });

  it("leaves alone what somebody set by hand since then", async () => {
    const { session } = await huilianDemo();
    session.settings = { ...session.settings, gameMode: false, voiceWake: false };
    const pair = connected(session);
    await apply(pair.earbuds, "Night", await toggled(pair, "siri", "game"));
    session.settings = { ...session.settings, gameMode: false };
    expect([...leftBehind(undos.get(), {}, await pair.read())]).toEqual([["siri", { to: [false], name: "Night" }]]);
    expect(leftBehind(undos.get(), { siri: [true] }, await pair.read()).size).toBe(0);
  });
});

describe("a setup as a link", () => {
  const values: Values = { noise: ["anc"], siri: [false], "press.2": ["playPause", "nothing"], pressStrength: [40, 40] };

  it("comes back as it was, from a link or a message around it", () => {
    const code = encodeSetup({ name: "Night train 😴", values });
    expect(decodeSetup(code)).toEqual({ name: "Night train 😴", values });
    const link = `https://example.org/#setup=${code}`;
    for (const text of [`Try this ${link} and tell me`, `${link}.`, `<${link}>`, `[Night](${link}).`, `试试${link}。很好`]) {
      expect(decodeSetup(text).values, text).toEqual(values);
    }
    const gym = "\u{1F3CB}\u{1F3FD}\u200D\u2640\uFE0F Gym";
    expect(decodeSetup(encodeSetup({ name: gym, values })).name).toBe(gym);
  });

  it.each(PAIRS)("holds everything %s can keep", async (_, open) => {
    const kept = valuesOf(await connected(await open()).read());
    expect(Object.keys(kept).length).toBeGreaterThan(5);
    expect(decodeSetup(encodeSetup({ name: "All", values: kept })).values).toEqual(kept);
  });

  const errorOf = (text: string) => {
    try {
      decodeSetup(text);
    } catch (e) {
      return (e as StudioError).text.key;
    }
    return null;
  };
  const coded = (json: unknown) => `1.${toBase64Url(JSON.stringify(json))}`;

  it("is refused as a whole when anything in it is off", () => {
    const code = encodeSetup({ name: "Night", values });
    for (const text of [
      "#setup=",
      "#setup=hello",
      code.slice(0, -5),
      `1.${"A".repeat(5000)}`,
      coded(null),
      coded({ n: "x" }),
      coded({ n: "x", v: {} }),
      coded({ v: { siri: 1 } }),
      coded({ v: { noise: true } }),
      coded({ v: { noise: "<img src=x>" } }),
      coded({ v: { pressStrength: 1e9 } }),
      coded({ v: { pressStrength: [1, 2, 3] } }),
      coded({ v: { pressStrength: 1.5 } }),
      coded({ v: { siri: null } }),
      coded({ v: { "a b": true } }),
      `#setup=${coded({ v: [true] }).replace("1.", "x.")}`,
      `1.${toBase64Url('{"v":{"__proto__":true}}')}`,
    ]) {
      expect(errorOf(text), text.slice(0, 60)).toBe("setups.errBroken");
    }
  });

  it("is not called broken when it is something else", () => {
    for (const text of ["", "hello", "https://example.org/"]) expect(errorOf(text), text).toBe("setups.errNoLink");
    expect(errorOf("https://example.org/#eq=1.abc")).toBe("setups.errSound");
  });

  it("asks for a reload when it knows more than this version", () => {
    expect(errorOf(coded({ v: { siri: true, telepathy: true } }))).toBe("setups.errNewer");
    expect(errorOf(`2.${toBase64Url("{}")}`)).toBe("setups.errNewer");
    // Damage counts first: reloading would not help.
    expect(errorOf(coded({ v: { telepathy: true, siri: 7 } }))).toBe("setups.errBroken");
  });

  it("shows a name as plain text", () => {
    expect(decodeSetup(coded({ n: "  a‮b\n c ", v: { siri: true } })).name).toBe("a b c");
    expect(decodeSetup(coded({ n: 5, v: { siri: true } })).name).toBe("");
  });

  it("means the same on another pair", async () => {
    const tb = connected((await tigerBuilderDemo()).session);
    const { changes, same, leftOut } = await connected((await huilianDemo()).session).plan(valuesOf(await tb.read()));
    expect(changes.length + same.length).toBeGreaterThan(4);
    expect(leftOut.map((l) => l.id)).toEqual(expect.arrayContaining(["pressStrength", "wind"]));
    expect(changes.flatMap((c) => c.lines).every((l) => l.from && l.to)).toBe(true);
  });
});

describe("my setups", () => {
  const setup = (name: string) => ({ name, values: { siri: [true] } as Values });
  let stored: FakeStorage;
  beforeEach(() => {
    stored = fakeStorage(vi.stubGlobal);
  });
  afterEach(() => vi.unstubAllGlobals());

  it("are kept in the browser, newest first, each with a name of its own", () => {
    expect(keepSetup(setup("Night"))).toEqual({ name: "Night" });
    expect(keepSetup(setup("Night"))).toEqual({ name: "Night 2" });
    expect(readMySetups(JSON.stringify(mySetups.get()))).toEqual(mySetups.get());
    expect(mySetups.get().map((s) => s.name)).toEqual(["Night 2", "Night"]);
    renameSetup(mySetups.get()[0].id, "Day");
    renameSetup(mySetups.get()[0].id, "");
    const undoDelete = removeSetup(mySetups.get()[1].id);
    expect(mySetups.get().map((s) => s.name)).toEqual(["Day"]);
    undoDelete!();
    expect(mySetups.get().map((s) => s.name)).toEqual(["Day", "Night"]);
  });

  it("have a limit", () => {
    for (let i = 0; i < MAX_MY_SETUPS; i++) keepSetup(setup("Night"));
    expect(keepSetup(setup("One more"))).toEqual({ problem: "full" });
    // What was deleted to make room does not push out the oldest one when it is brought back late.
    const undoDelete = removeSetup(mySetups.get()[0].id);
    keepSetup(setup("New"));
    const full = mySetups.get();
    undoDelete!();
    expect(mySetups.get()).toBe(full);
  });

  it("are not called kept when the browser stored nothing", () => {
    keepSetup(setup("Night"));
    const [{ id }] = mySetups.get();
    stored.refuses = true;
    expect(keepSetup(setup("Before"))).toEqual({ problem: "refused" });
    expect(renameSetup(id, "Day")).toBe(false);
    expect(removeSetup(id)).toBeNull();
    expect(mySetups.get().map((s) => s.name)).toEqual(["Night"]);
  });

  it("do not break on what somebody else wrote there", () => {
    expect(readMySetups("{")).toEqual([]);
    expect(readMySetups('{"a":1}')).toEqual([]);
    const good = { id: "1", shared: true, ...setup("Night") };
    expect(readMySetups(JSON.stringify([null, good, { ...good, values: { siri: 3 } }, { ...good, name: " " }]))).toEqual([good]);
  });

  it("do not hold what does nothing at the moment", async () => {
    const { session } = await tigerBuilderDemo();
    session.settings = { ...session.settings, headGestures: false, tripleTapL: 9 };
    const kept = valuesOf(await connected(session).read());
    expect(kept.headGestures).toEqual([false]);
    for (const id of ["headAnswer", "press.3"] as const) expect(kept[id], id).toBeUndefined();
  });
});
