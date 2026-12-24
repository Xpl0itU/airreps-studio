/**
 * The curve in the editor. It belongs to the browser, not to a pair of earbuds, and stays
 * when the owner looks at another section or closes the page.
 */
import { type EqBand } from "../lib/peq";
import { cleanSoundName } from "../lib/eqShare";
import { readStore, writeStore } from "../util";
import { gallerySound } from "./gallery";
import { asRecord, parseJson, readBands, readTone } from "./storedBands";
import { createStore } from "./store";
import { NO_TONE, applyTone, hasTone, type ToneMix } from "./tone";

export interface Draft {
  /** The ready-made sound this started as, or null. */
  origin: string | null;
  /** The owner's own name for it; empty until they give it one. */
  name: string;
  /** Always ten. */
  bands: EqBand[];
  /** The Simple sliders on top of `bands`. */
  tone: ToneMix;
  /** Added to the earbuds' own sound where Studio can read it, instead of replacing it. */
  onTop: boolean;
}

interface Editor {
  /** What the page shows, also halfway through a drag. */
  now: Draft;
  /** The last finished change: this is stored, compared and sent. */
  settled: Draft;
  undo: Draft[];
}

const KEY = "airreps.eq.v1";
const UNDO_STEPS = 30;

/** What a first visitor sees: a gentle curve that makes the difference easy to try. */
function firstDraft(): Draft {
  const start = gallerySound("airpods-target")!;
  return { origin: start.id, name: "", bands: start.bands, tone: NO_TONE, onTop: true };
}

const sameBands = (a: readonly EqBand[], b: readonly EqBand[]) => JSON.stringify(a) === JSON.stringify(b);

export function readDraft(text: string | null): Draft {
  const raw = asRecord(parseJson(text));
  const bands = readBands(raw.bands);
  if (!bands) return firstDraft();
  // Up to 1.20 a ready-made sound was stored by its English name only, with " (edited)" after
  // the first change. Without an origin the owner's name is all there is, so it stays.
  const origin = typeof raw.origin === "string" && gallerySound(raw.origin) ? raw.origin : null;
  const name = cleanSoundName(raw.name).replace(/ \(edited\)$/, "");
  return { origin, name, bands, tone: readTone(raw.tone), onTop: raw.onTop !== false };
}

export const editor = createStore<Editor>(() => {
  const draft = readDraft(readStore(KEY));
  return { now: draft, settled: draft, undo: [] };
});

export const useEditor = () => editor.use();

/** Shows a change while it is still being made. */
export function moveDraft(patch: Partial<Draft>): void {
  const e = editor.get();
  editor.set({ ...e, now: { ...e.now, ...patch } });
}

/** The change is finished: it can be undone, and it is what "Try" and "Save" use. */
export function settleDraft(patch: Partial<Draft> = {}): void {
  const e = editor.get();
  const next = { ...e.now, ...patch };
  if (JSON.stringify(next) === JSON.stringify(e.settled)) {
    if (e.now !== e.settled) editor.set({ ...e, now: e.settled });
    return;
  }
  writeStore(KEY, JSON.stringify(next));
  editor.set({ now: next, settled: next, undo: [...e.undo, e.settled].slice(-UNDO_STEPS) });
}

export function undoDraft(): void {
  const e = editor.get();
  const last = e.undo.at(-1);
  if (!last) return;
  writeStore(KEY, JSON.stringify(last));
  editor.set({ now: last, settled: last, undo: e.undo.slice(0, -1) });
}

/** Puts another curve in the editor. `onTop` stays as it is unless the sound says. */
export function loadSound(sound: { origin?: string | null; name?: string; bands: EqBand[]; onTop?: boolean | null }): void {
  const { origin = null, name = "", bands, onTop } = sound;
  settleDraft({ origin, name, bands, tone: NO_TONE, onTop: onTop ?? editor.get().now.onTop });
}

/** The curve including the Simple sliders. */
export const draftBands = (d: Draft) => applyTone(d.bands, d.tone);

/** Still exactly the ready-made sound it started as. */
export function isUntouched(d: Draft): boolean {
  const origin = gallerySound(d.origin);
  return !!origin && !d.name && !hasTone(d.tone) && sameBands(d.bands, origin.bands);
}

export function resetEditorForTest(text: string | null = null): void {
  const draft = readDraft(text);
  editor.set({ now: draft, settled: draft, undo: [] });
}
