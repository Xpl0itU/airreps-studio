import { afterEach, beforeEach, describe, expect, it, vi } from "vitest";
import { decodeSound } from "../lib/eqShare";
import { createDefaultBands } from "../lib/peq";
import { fakeStorage } from "../testing/soundSessions";
import {
  chooseOnTop,
  draftBands,
  editor,
  isUntouched,
  loadSound,
  moveDraft,
  readDraft,
  resetEditorForTest,
  settleDraft,
  undoDraft,
} from "./draft";
import { gallerySound } from "./gallery";
import { NO_TONE, applyTone } from "./tone";

const KEY = "airreps.eq.v1";
let stored: Map<string, string>;
beforeEach(() => {
  stored = fakeStorage(vi.stubGlobal);
  resetEditorForTest();
});
afterEach(() => vi.unstubAllGlobals());

describe("reading the curve kept in the browser", () => {
  it.each([
    ["nothing", null],
    ["cut off", '{"bands":[{"freq":32'],
    ["another type", "7"],
    ["no bands", '{"name":"x"}'],
    ["an empty list", '{"bands":[]}'],
    ["eleven bands", JSON.stringify({ bands: [...createDefaultBands(), createDefaultBands()[0]] })],
    ["a number as text", JSON.stringify({ bands: createDefaultBands().map((b) => ({ ...b, gain: "3" })) })],
    ["a gain the earbuds don't take", JSON.stringify({ bands: createDefaultBands().map((b) => ({ ...b, gain: 40 })) })],
    ["no width", JSON.stringify({ bands: createDefaultBands().map((b) => ({ ...b, q: 0 })) })],
    ["an empty band", JSON.stringify({ bands: [null, null] })],
  ])("starts with a ready-made sound when it holds %s", (_what, text) => {
    const draft = readDraft(text);
    expect(isUntouched(draft)).toBe(true);
    expect(draft.bands).toHaveLength(10);
  });

  it("keeps a curve from before 2.0 with its own name, still replacing the earbuds' own sound", () => {
    const bands = createDefaultBands([3, 2, 0, 0, 0, 0, 0, 0, 1, 2]);
    expect(readDraft(JSON.stringify({ name: "Deep Bass (edited)", bands }))).toEqual({
      origin: null,
      name: "Deep Bass",
      from: null,
      bands,
      tone: NO_TONE,
      onTop: false,
    });
  });

  it("knows a ready-made sound from before 2.0 again", () => {
    const { bands } = gallerySound("vocal")!;
    const draft = readDraft(JSON.stringify({ name: "Vocal Clarity", bands }));
    expect(draft).toMatchObject({ origin: "vocal", name: "", onTop: true });
    expect(isUntouched(draft)).toBe(true);
  });

  it("fills a short curve up to ten bands without changing how it sounds", () => {
    const { bands } = readDraft(JSON.stringify({ name: "x", bands: createDefaultBands([4]).slice(0, 1) }));
    expect(bands).toHaveLength(10);
    expect(bands.filter((b) => b.enabled)).toHaveLength(1);
  });

  it("drops a slider value outside its range", () => {
    const text = JSON.stringify({ bands: createDefaultBands(), onTop: true, tone: { bass: 99, voices: -2, treble: null } });
    expect(readDraft(text).tone).toEqual({ bass: 0, voices: -2, treble: 0 });
  });
});

describe("changing the curve", () => {
  const now = () => editor.get().now;

  it("calls a loaded curve somebody else's until the owner changes it", () => {
    loadSound({ name: "Evening", from: "link", bands: createDefaultBands([3]) });
    settleDraft({ name: "Late evening" });
    expect(readDraft(stored.get(KEY)!).from).toBe("link");
    settleDraft({ tone: { ...NO_TONE, bass: 1 } });
    expect(now()).toMatchObject({ name: "Late evening", from: null });
    undoDraft();
    expect(now().from).toBe("link");
  });

  it("stores a change when it is finished, not while it moves", () => {
    moveDraft({ tone: { ...NO_TONE, bass: 2 } });
    expect(stored.has(KEY)).toBe(false);
    expect(editor.get().settled.tone.bass).toBe(0);
    settleDraft();
    expect(JSON.parse(stored.get(KEY)!).tone.bass).toBe(2);
    expect(editor.get().settled.tone.bass).toBe(2);
  });

  it("takes back one finished change at a time", () => {
    const first = now();
    for (const bass of [1, 2, 3]) {
      moveDraft({ tone: { ...NO_TONE, bass } });
      settleDraft();
    }
    undoDraft();
    expect(now().tone.bass).toBe(2);
    undoDraft();
    undoDraft();
    expect(now()).toEqual(first);
    undoDraft();
    expect(now()).toEqual(first);
  });

  it("doesn't count a tap that changed nothing", () => {
    moveDraft({ tone: { ...NO_TONE } });
    settleDraft();
    expect(editor.get().undo).toHaveLength(0);
  });

  it("knows a ready-made sound from the owner's version of it", () => {
    const { bands } = gallerySound("vocal")!;
    loadSound({ origin: "vocal", bands });
    expect(isUntouched(now())).toBe(true);
    settleDraft({ tone: { ...NO_TONE, treble: 0.5 } });
    expect(isUntouched(now())).toBe(false);
    settleDraft({ tone: NO_TONE, name: "Mine" });
    expect(isUntouched(now())).toBe(false);
  });
});

describe("building on the earbuds' own sound", () => {
  const { bands } = gallerySound("vocal")!;
  const onTop = () => editor.get().now.onTop;

  it("is chosen once and then goes for every sound picked later", () => {
    loadSound({ origin: "vocal", bands });
    expect(onTop()).toBe(true);
    chooseOnTop(false);
    loadSound({ origin: "vocal", bands });
    expect(onTop()).toBe(false);
    chooseOnTop(true);
    loadSound({ origin: "vocal", bands });
    expect(onTop()).toBe(true);
  });

  it("is not changed by a sound that has to sound the way it was made", () => {
    loadSound({ name: "Slot 2", bands, onTop: false });
    expect(onTop()).toBe(false);
    loadSound({ origin: "vocal", bands });
    expect(onTop()).toBe(true);
  });
});

describe("a sound from Studio 1", () => {
  it("doesn't go on top of the earbuds' own sound, also when other sounds do", () => {
    chooseOnTop(true);
    const old = decodeSound(`AIRREPS-EQ1:${btoa(JSON.stringify({ v: 1, n: "Old", b: [[1000, 2, 1, 1]] }))}`);
    loadSound({ name: old.name, bands: old.bands, onTop: old.onTop });
    expect(editor.get().now.onTop).toBe(false);
  });
});

describe("Bass, Voices and Treble", () => {
  it("changes nothing at zero", () => {
    const bands = createDefaultBands([1, 2, 3, 4, 5, 6, 7, 8, 9, 10]);
    expect(applyTone(bands, NO_TONE)).toBe(bands);
  });

  it("lifts only its own part of the sound", () => {
    const gains = applyTone(createDefaultBands(), { ...NO_TONE, bass: 6 }).map((b) => b.gain);
    expect(gains.slice(0, 2)).toEqual([6, 6]);
    expect(gains.slice(4)).toEqual([0, 0, 0, 0, 0, 0]);
  });

  it("never goes past what the editor allows", () => {
    const strong = createDefaultBands([12, 12, 12, 12, 12, 12, 12, 12, 12, 12]);
    const all = applyTone(strong, { bass: 6, voices: 6, treble: 6 });
    expect(Math.max(...all.map((b) => b.gain))).toBe(12);
  });

  it("sounds the same after the ten bands take it over", () => {
    settleDraft({ tone: { bass: 3, voices: -1.5, treble: 2 } });
    const before = draftBands(editor.get().now);
    settleDraft({ bands: before, tone: NO_TONE });
    expect(draftBands(editor.get().now)).toEqual(before);
  });
});
