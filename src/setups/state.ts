/** What the setup sheet shows and what can be undone. It outlives the page it was started from. */
import type { Plain } from "../controls/holdings";
import { ignoreDoubleTap } from "../navigation";
import { createStore } from "../sound/store";
import type { ReadyId } from "./ready";
import type { Line, SettingId } from "./settings";

/** Which setup: a ready-made one, one of the owner's, or the text of a link. */
export type Source = { kind: "ready"; id: ReadyId } | { kind: "mine"; id: string } | { kind: "link"; text: string };

/** The source stays while the sheet slides away. `turn` counts how often one was opened. */
export const sheet = createStore<{ open: boolean; source: Source | null; turn: number }>(() => ({
  open: false,
  source: null,
  turn: 0,
}));

/** A setup that is opened as soon as earbuds are connected, and what it is called. */
export const waiting = createStore<{ source: Source; name: string | null } | null>(() => null);

/** Why the earbuds did not take a change. */
export interface Reason {
  title: string;
  body?: string;
  /** Something went wrong, as opposed to earbuds that kept the old value. */
  error: boolean;
}

/**
 * `sent`: written, but the earbuds said nothing back. `unsure`: the earbuds were gone before they
 * could answer.
 */
export type StepState = "waiting" | "writing" | "done" | "sent" | "failed" | "skipped" | "unsure";

/** One setting on its way. The words are kept, because they can't be asked for without earbuds. */
export interface Step {
  id: SettingId;
  title: string;
  lines: Line[];
  /** Which end of the scale is which, for a bare number. */
  scale: string | null;
  before: Plain[] | null;
  to: Plain[];
  /** Does nothing without this other step. */
  needs: SettingId | null;
  state: StepState;
  reason?: Reason;
  /** What it holds after a write that changed something. Null: something may have changed, and nobody knows. */
  holds?: Plain[] | null;
  /** The same in words, where it is not what was asked for. */
  says?: string;
  /** What is left to do by hand. */
  then?: string;
}

/** Something that keeps the value it has when the rest is undone. After `silent` it can be tried again. */
export interface Stays {
  id: SettingId;
  title: string;
  why: "unknown" | "changed" | "silent";
}

/** One setup being written, or written back. */
export interface Run {
  id: number;
  /** The connection it belongs to. */
  session: number;
  name: string;
  /** The run whose old values this one puts back. */
  undoes: number | null;
  steps: Step[];
  stays: Stays[];
  /** The name under which My setups has the settings from before, if they were kept. */
  kept: string | null;
  state: "busy" | "stopping" | "stopped" | "failed" | "done" | "lost";
}

export const run = createStore<Run | null>(() => null);

export const isBusy = (r: Run | null) => r?.state === "busy" || r?.state === "stopping";

/** The old values of one run. */
export interface Undo {
  run: number;
  session: number;
  name: string;
  /** Whether all of the setup was written, a part of it, or a part is already put back. */
  extent: "whole" | "part" | "halfUndone";
  /** `after` is null when nobody knows whether the change got through. */
  values: Array<{ id: SettingId; title: string; before: Plain[]; after: Plain[] | null }>;
  stays: Stays[];
}

/** Of the connected pair, the last one first. */
export const undos = createStore<Undo[]>(() => []);

/** Shows what a setup would change. While one is being written, that stays on screen. */
export function openSetup(source: Source): void {
  if (!isBusy(run.get())) {
    run.set(null);
    sheet.set({ ...sheet.get(), source, turn: sheet.get().turn + 1 });
  }
  showSheet();
}

export const showSheet = () => sheet.set({ ...sheet.get(), open: true });

/** Nothing is written behind a closed sheet: the change on its way is the last one. */
export function closeSetup(): void {
  stopRun();
  sheet.set({ ...sheet.get(), open: false });
}

/** Another button takes the place of Stop in a moment, and no second tap is meant for that. */
export function stopRun(): void {
  const now = run.get();
  if (now?.state !== "busy") return;
  ignoreDoubleTap();
  run.set({ ...now, state: "stopping" });
}
