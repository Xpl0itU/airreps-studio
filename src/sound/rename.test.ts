import { afterEach, beforeEach, describe, expect, it, vi } from "vitest";
import { translate, type MessageKey } from "../i18n";
import { createDefaultBands } from "../lib/peq";
import type { Session, YfySession } from "../session";
import { closeSessions, fakeStorage, huilianSession, yfySession } from "../testing/soundSessions";
import { ownSound, sendable, type NamedCurve } from "./curve";
import { draftBands, editor, loadSound, resetEditorForTest, undoDraft } from "./draft";
import { earbudState, readEarbudSounds, readHuilianEq } from "./earbudSounds";
import { keepSound, library } from "./library";
import { forgetPairsForTest, pairMemory } from "./pairMemory";
import { playingOn } from "./playing";
import { renameCurve } from "./rename";
import { saveHuilian, saveToSlot, tryCurve } from "./send";
import { draftTitle, playingTitle } from "./titles";

const t = (key: MessageKey, params?: Record<string, string | number>) => translate("en", key, params);
const ROCK = createDefaultBands([4, 3, 0, 0, -1, 0, 1, 2, 0, 0]);
const OTHER = createDefaultBands([0, 0, 0, 5, 0, 0, 0, 0, 0, 0]);

/** The curve in the editor, as the page hands it over. */
function onPage(s: Session): NamedCurve {
  const { settled: draft } = editor.get();
  const state = earbudState(s);
  const own = s.chipset === "yfy" ? ownSound(state, pairMemory(s)) : null;
  const bands = draftBands(draft);
  return { curve: sendable(s, state, bands, own), name: draft.name, origin: draft.origin, from: draft.from, bands, base: own?.key ?? null };
}

function rename(s: Session, name: string): boolean {
  const { settled: draft } = editor.get();
  const { curve, base } = onPage(s);
  return renameCurve(t, s, { sig: curve.sig, title: draftTitle(t, draft, base !== null), bands: draftBands(draft), onTop: draft.onTop }, name);
}

async function save(s: YfySession, slot: 1 | 2 | 3 | 4): Promise<YfySession> {
  const { settings } = await saveToSlot(s, slot, onPage(s));
  const next = settings ? { ...s, settings } : s;
  await readEarbudSounds(next, "all");
  return next;
}

const names = (s: YfySession) => Object.fromEntries(Object.entries(pairMemory(s).slots).map(([slot, kept]) => [slot, kept.name]));

beforeEach(() => {
  fakeStorage(vi.stubGlobal);
  forgetPairsForTest();
  resetEditorForTest();
});
afterEach(() => {
  closeSessions();
  vi.unstubAllGlobals();
});

describe("a new name for the curve on the page", () => {
  it("goes to its slot and to My sounds, and to nothing else", async () => {
    const { session } = await yfySession();
    session.race.getAudioChannel = async () => "left";
    await readEarbudSounds(session, "all");
    loadSound({ name: "Rock", bands: OTHER });
    let now = await save(session, 2);
    loadSound({ name: "Rock", bands: ROCK });
    now = await save(now, 1);
    keepSound({ name: "Rock", bands: ROCK, onTop: editor.get().settled.onTop });
    keepSound({ name: "Quiet", bands: OTHER, onTop: editor.get().settled.onTop });

    expect(rename(now, "Friday")).toBe(true);
    expect(editor.get().settled.name).toBe("Friday");
    expect(names(now)).toEqual({ 1: "Friday", 2: "Rock" });
    expect(library.get().map((s) => s.name)).toEqual(["Quiet", "Friday"]);
    expect(playingTitle(t, "yfy", playingOn(now, earbudState(now)), pairMemory(now))).toBe("Friday");
  });

  it("leaves the owner's other name for the same curve alone, unless it is the slot that plays", async () => {
    const { session } = await yfySession();
    session.race.getAudioChannel = async () => "left";
    await readEarbudSounds(session, "all");
    loadSound({ name: "For the train", bands: ROCK });
    let now = await save(session, 1);
    loadSound({ name: "Rock", bands: ROCK });
    keepSound({ name: "At home", bands: ROCK, onTop: editor.get().settled.onTop });
    now = await save(now, 3);
    rename(now, "Friday");
    expect(names(now)).toEqual({ 1: "For the train", 3: "Friday" });
    expect(library.get().map((s) => s.name)).toEqual(["At home"]);
  });

  it("goes to what plays on earbuds without a list of sounds", async () => {
    const { session } = await huilianSession();
    await readHuilianEq(session);
    const title = () => playingTitle(t, "huilian", playingOn(session, earbudState(session)), { slots: {}, base: null, oneSided: {}, trial: null });
    loadSound({ name: "Rock", bands: ROCK });
    await tryCurve(session, onPage(session));
    rename(session, "Friday");
    expect(title()).toBe("Friday");
    await saveHuilian(session, onPage(session));
    rename(session, "Saturday");
    expect(title()).toBe("Saturday");
  });

  it("is no step for Undo", async () => {
    const { session } = await yfySession();
    loadSound({ name: "First", bands: OTHER });
    loadSound({ name: "Second", bands: ROCK });
    rename(session, "Third");
    undoDraft();
    expect(editor.get().settled.name).toBe("First");
  });
});

describe("a curve without a name of its own", () => {
  it("is called after where it came from, in words that also work for a friend", () => {
    const draft = { ...editor.get().settled, origin: null, name: "" };
    expect(draftTitle(t, { ...draft, from: "file" }, false)).toBe("Loaded curve");
    expect(draftTitle(t, { ...draft, from: "link" }, false)).toBe("A shared sound");
  });
});
