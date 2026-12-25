/**
 * The curve in the editor. It belongs to the browser, not to a pair of earbuds, and stays
 * when the owner looks at another section or closes the page.
 */
import { type EqBand } from "../lib/peq";
import { cleanSoundName } from "../lib/eqShare";
import { readStore, writeStore } from "../util";
import { GALLERY, gallerySound } from "./gallery";
import { asRecord, parseJson, readBands, readTone } from "./storedBands";
import { createStore } from "./store";
import { NO_TONE, applyTone, hasTone, type ToneMix } from "./tone";

/** A Studio link or code from somebody, or an equalizer file. */
export type SoundSource = "link" | "file";

export interface Draft {
  /** The ready-made sound this started as, or null. */
  origin: string | null;
  /** The owner's own name for it; empty until they give it one. */
  name: string;
  /** Where a curve came from that the owner loaded and has not changed; null for their own. */
  from: SoundSource | null;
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
/** Set while the owner wants curves to replace the earbuds' own sound. */
const FROM_ZERO_KEY = "airreps.eq.fromzero";
const UNDO_STEPS = 30;

const prefersOnTop = () => readStore(FROM_ZERO_KEY) !== "1";

/** What a first visitor sees: a gentle curve that makes the difference easy to try. */
function firstDraft(): Draft {
  const start = gallerySound("airpods-target")!;
  return { origin: start.id, name: "", from: null, bands: start.bands, tone: NO_TONE, onTop: prefersOnTop() };
}

const sameBands = (a: readonly EqBand[], b: readonly EqBand[]) => JSON.stringify(a) === JSON.stringify(b);

export function readDraft(text: string | null): Draft {
  const raw = asRecord(parseJson(text));
  const bands = readBands(raw.bands);
  if (!bands) return firstDraft();
  const name = cleanSoundName(raw.name);
  if (typeof raw.onTop !== "boolean") return olderDraft(name, bands);
  const origin = typeof raw.origin === "string" && gallerySound(raw.origin) ? raw.origin : null;
  const from = raw.from === "link" || raw.from === "file" ? raw.from : null;
  return { origin, name, from, bands, tone: readTone(raw.tone), onTop: raw.onTop };
}

/**
 * Up to 1.21 a ready-made sound was stored by its English name, with " (edited)" after the
 * first change, and every curve replaced the earbuds' own sound. One the owner made by ear
 * that way stays that way.
 */
function olderDraft(name: string, bands: EqBand[]): Draft {
  const same = GALLERY.find((g) => sameBands(g.bands, bands));
  if (same) return { origin: same.id, name: "", from: null, bands, tone: NO_TONE, onTop: prefersOnTop() };
  return { origin: null, name: name.replace(/ \(edited\)$/, ""), from: null, bands, tone: NO_TONE, onTop: false };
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
  // Changed by the owner, it is theirs.
  if (!patch.from && (!sameBands(next.bands, e.settled.bands) || hasTone(next.tone))) next.from = null;
  if (JSON.stringify(next) === JSON.stringify(e.settled)) {
    if (e.now !== e.settled) editor.set({ ...e, now: e.settled });
    return;
  }
  writeStore(KEY, JSON.stringify(next));
  editor.set({ now: next, settled: next, undo: [...e.undo, e.settled].slice(-UNDO_STEPS) });
}

/** A name is no step to undo: the curve is the same one. */
export function renameDraft(name: string): void {
  const e = editor.get();
  if (name === e.settled.name) return;
  writeStore(KEY, JSON.stringify({ ...e.settled, name }));
  editor.set({ ...e, now: { ...e.now, name }, settled: { ...e.settled, name } });
}

export function undoDraft(): void {
  const e = editor.get();
  const last = e.undo.at(-1);
  if (!last) return;
  writeStore(KEY, JSON.stringify(last));
  editor.set({ now: last, settled: last, undo: e.undo.slice(0, -1) });
}

/** Puts another curve in the editor. Without its own `onTop` it follows what the owner prefers. */
export function loadSound(sound: Partial<Pick<Draft, "origin" | "name" | "from">> & { bands: EqBand[]; onTop?: boolean | null }): void {
  const { origin = null, name = "", from = null, bands, onTop } = sound;
  settleDraft({ origin, name, from, bands, tone: NO_TONE, onTop: onTop ?? prefersOnTop() });
}

/** The switch on the page: for this curve, and for sounds picked later. */
export function chooseOnTop(onTop: boolean): void {
  writeStore(FROM_ZERO_KEY, onTop ? "" : "1");
  settleDraft({ onTop });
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
