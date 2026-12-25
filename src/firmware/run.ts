/**
 * The update that is running, or that just ended.
 *
 * It lives outside the components because the earbuds restart at the end of every update: the
 * connection is gone then, and so was everything a card had on screen. Success, an error and
 * "now the second earbud" stay here until the owner has seen them.
 */
import { useSyncExternalStore } from "react";
import type { Session } from "../session";
import type { SettingsBackupSnapshot } from "../lib/settingsBackup";
import { logRun } from "./runLog";
import { addSample, holdMinutes, minutesLeft, type RateSample, type TimeLeft } from "./timeLeft";

export type FlashFamily = Session["chipset"];
export type EarbudSide = "left" | "right" | "both";
/** `one`: an earbud that does not say which of the two it is. */
export type WhichEarbud = EarbudSide | "one";
/** The earbud that still needs the update. `other`: neither of them says which one it is. */
export type NextEarbud = "left" | "right" | "other";

/** Check file, Prepare, Copy, Compare, Restart. */
export const STEP = { check: 0, prepare: 1, copy: 2, compare: 3, restart: 4 } as const;
export type Step = (typeof STEP)[keyof typeof STEP];

/** What a flasher reports, in the same words for every family. */
export interface RunProgress {
  step: Step;
  percent: number;
  /** Which earbud is written, where one is done after the other. */
  bud?: 1 | 2;
  /** The side being written, where the earbuds say so. */
  side?: EarbudSide;
  /** Written and total in the unit the engine counts, for this earbud. */
  done?: number;
  total?: number;
  /** How much of the earbud in `bud` is written, 0 to 1, where a report without `total` shows it. */
  fill?: number;
  /** The engine's own report: `textOf` turns it into words. */
  report?: unknown;
}

/** What the last report proves about the firmware that was there before. */
export type Aftermath =
  /** Nothing was sent that changes the earbuds. */
  | "nothing-written"
  /** Huilian: nothing was written either, but the earbud was told to wait for an update. */
  | "update-mode"
  /** The update went to a spare area and was never switched on. */
  | "old-version-runs"
  /** This model is written in place, so it may not start until the update is finished. */
  | "partly-written"
  /** Sent only in part, so the new version is not installed. More is not known. */
  | "incomplete"
  /** One of the two may have the new version. They need the same one, so it is sent again. */
  | "one-of-two"
  | "unknown";

export interface RunFailure {
  error: unknown;
  /** The owner pressed Stop. */
  stopped: boolean;
  aftermath: Aftermath;
  /** What was written is kept, so the same file continues. */
  canContinue: boolean;
  /** Huilian: the same earbud answered twice. Nothing was written. */
  sameSide?: "left" | "right";
  /**
   * Huilian: may not start until its update is finished. Not always the earbud this update was
   * sent to: an earlier one can have left the other earbud like that.
   */
  halfWritten?: WhichEarbud;
  /** The earbuds do not take this build, so sending it again leads nowhere. */
  refused?: boolean;
  /**
   * The install may have happened all the same, on both earbuds or on neither: what they should
   * report then. The version they come back with decides, as after any other update.
   */
  maybe?: RunResult;
}

export interface RunDevice {
  modelId: string | null;
  modelName: string;
  /** Photo of the model. */
  image: string;
  /** One headset, a pair written in one go, or one earbud per pass (Huilian). */
  units: "headset" | "pair" | "one-by-one";
  versionBefore: string | null;
}

export interface RunBuild {
  /** Short name, e.g. "ULTRA 1.7.0". */
  name: string;
  /** Catalog entry, or null for a file of one's own. */
  entryId: string | null;
  sha256: string;
  /** Only sounds: nothing else changes, also not the settings. */
  soundsOnly: boolean;
  /** The build brings new sounds, so they can be listened for. */
  newSounds: boolean;
  tester: boolean;
}

export interface RunStart {
  family: FlashFamily;
  build: RunBuild;
  device: RunDevice;
  link: { kind: Session["kind"]; demoProfile: Session["demoProfile"]; sessionId: number };
  /** Huilian: the earbud that already has this update. */
  otherSideDone?: "left" | "right" | "one";
}

export interface RunResult {
  /** What the earbuds should report afterwards, or null when nobody can tell. */
  expected: string | null;
  /** False when the earbuds did not confirm that they restart. */
  restartConfirmed: boolean;
  /** Settings saved right before the update. */
  settings: { kept: boolean; snapshot: SettingsBackupSnapshot | null };
  /** Huilian: this earbud is done and the other one still needs the update. */
  nextSide?: NextEarbud;
  /** Huilian: the tuning in the file took the place of the earbud's own. */
  tuningLost?: boolean;
}

export interface FlashRun extends RunStart {
  id: number;
  phase: "writing" | "restarting" | "back" | "failed";
  /** On screen. Closing it only hides it; the status page brings it back. */
  open: boolean;
  startedAt: number;
  /** The command that installs the update is on its way: stopping is no longer possible. */
  installing: boolean;
  installingSince: number | null;
  stopping: boolean;
  progress: RunProgress;
  samples: RateSample[];
  timeLeft: TimeLeft;
  restartedAt: number | null;
  result: RunResult | null;
  failure: RunFailure | null;
  /** What the earbuds report since they are back. */
  after: { sessionId: number; version: string | null } | null;
}

let run: FlashRun | null = null;
/** Not part of the state: nothing on screen depends on it. */
let abort: AbortController | null = null;
let nextId = 1;
const listeners = new Set<() => void>();

function set(next: FlashRun | null) {
  logRun(run, next);
  run = next;
  listeners.forEach((l) => l());
}

export function currentRun(): FlashRun | null {
  return run;
}

export function useFlashRun(): FlashRun | null {
  return useSyncExternalStore(
    (l) => {
      listeners.add(l);
      return () => listeners.delete(l);
    },
    currentRun,
    currentRun,
  );
}

export interface RunHandle {
  signal: AbortSignal;
  report(p: RunProgress): void;
  /** Call right before the command that installs the update. */
  installing(): void;
  finish(result: RunResult): void;
  fail(failure: RunFailure): void;
}

/** Percent may fall back a little between steps; falling far means writing started over. */
const STARTED_OVER = 10;

/** Keeps the steps in order while an engine goes back and forth between two earbuds. */
function nextProgress(prev: RunProgress, p: RunProgress): RunProgress {
  const startedOver = p.percent < prev.percent - STARTED_OVER;
  const bud = p.bud ?? (startedOver ? undefined : prev.bud);
  return {
    ...p,
    step: startedOver ? p.step : (Math.max(prev.step, p.step) as Step),
    bud,
    side: p.side ?? prev.side,
    // Between two reports that count, an earbud keeps what was written on it.
    fill: p.total ? (p.done ?? 0) / p.total : (p.fill ?? (startedOver || bud !== prev.bud ? undefined : prev.fill)),
  };
}

export function beginRun(start: RunStart, now = Date.now()): RunHandle {
  const id = nextId++;
  const controller = new AbortController();
  abort = controller;
  const change = (patch: (r: FlashRun) => Partial<FlashRun>) => {
    if (run?.id === id) set({ ...run, ...patch(run) });
  };
  set({
    ...start,
    id,
    phase: "writing",
    open: true,
    startedAt: now,
    installing: false,
    installingSince: null,
    stopping: false,
    progress: { step: STEP.check, percent: 0 },
    samples: [],
    timeLeft: { minutes: null, higherSince: null },
    restartedAt: null,
    result: null,
    failure: null,
    after: null,
  });
  return {
    signal: controller.signal,
    report: (p) =>
      change((r) => {
        const now = Date.now();
        const progress = nextProgress(r.progress, p);
        const samples = p.done === undefined ? r.samples : addSample(r.samples, { at: now, done: p.done });
        const guess = minutesLeft(samples, unitsLeft({ ...r, progress }), now);
        return { progress, samples, timeLeft: holdMinutes(r.timeLeft, guess, now) };
      }),
    installing: () =>
      change((r) => ({ installing: true, installingSince: Date.now(), progress: { ...r.progress, step: STEP.restart } })),
    finish: (result) =>
      change((r) => ({
        phase: "restarting",
        result,
        restartedAt: Date.now(),
        progress: { ...r.progress, step: STEP.restart, percent: 100 },
      })),
    fail: (failure) => change(() => ({ phase: "failed", open: true, failure })),
  };
}

/** Units still to write, or null when the engine does not say which of two earbuds this is. */
export function unitsLeft(r: FlashRun): number | null {
  const { step, bud, done, total } = r.progress;
  if (step !== STEP.copy || done === undefined || total === undefined) return null;
  if (r.device.units !== "pair" || r.family === "bluetrum") return total - done;
  if (!bud) return null;
  // The second earbud gets a file of the same size.
  return total - done + (bud === 1 ? total : 0);
}

/** How far each earbud is filled, 0 to 1. A headset and a pair written together use `first`. */
export function fillOf(r: FlashRun): { first: number; second: number } {
  const { step, bud, side, fill, percent } = r.progress;
  // The percentage is for the whole update, so it says nothing about one of two earbuds.
  const copied = fill ?? (r.device.units === "pair" && bud ? 0 : percent / 100);
  const written = step > STEP.copy ? 1 : step < STEP.copy ? 0 : copied;
  if (r.device.units === "one-by-one") {
    // One that does not say which it is lights up both: naming the left one would be a guess.
    const light = (one: "left" | "right") =>
      side === one || side === "both" ? written : r.otherSideDone === one ? 1 : side ? 0 : written;
    return { first: light("left"), second: light("right") };
  }
  if (step > STEP.copy || r.device.units === "headset" || !bud) return { first: written, second: written };
  return bud === 1 ? { first: written, second: 0 } : { first: 1, second: written };
}

export function stopRun(): void {
  if (!run || run.phase !== "writing" || run.installing) return;
  abort?.abort();
  set({ ...run, stopping: true });
}

export function hideRun(): void {
  if (run && run.phase !== "writing") set({ ...run, open: false });
}

export function showRun(): void {
  if (run) set({ ...run, open: true });
}

export function clearRun(): void {
  if (run?.phase !== "writing") set(null);
}

/** Whether a new connection can be the earbuds that just restarted. The serial number is no
 * help here: an update can reset it. */
export function isReturn(r: FlashRun, session: Session | null, modelId: string | null): session is Session {
  return (
    session !== null &&
    session.id !== r.link.sessionId &&
    session.chipset === r.family &&
    (session.kind === "demo") === (r.link.kind === "demo") &&
    (r.device.modelId === null || modelId === null || r.device.modelId === modelId)
  );
}

/**
 * The earbuds are connected again. Only the first report after the restart counts. It also
 * settles an update of which nobody knew whether it was installed.
 */
export function markBack(sessionId: number, version: string | null): void {
  if (!run) return;
  const after = { sessionId, version };
  const result = run.phase === "restarting" ? run.result : run.phase === "failed" ? run.failure?.maybe : null;
  if (result) set({ ...run, phase: "back", open: true, result, failure: null, after });
  else if (waitsForVersion(run)) set({ ...run, after });
}

/** Whether what the earbuds report next says how this update ended. */
export const waitsForVersion = (r: FlashRun): boolean =>
  r.phase === "restarting" ||
  (r.phase === "failed" && (r.failure?.aftermath === "unknown" || r.failure?.aftermath === "one-of-two"));
