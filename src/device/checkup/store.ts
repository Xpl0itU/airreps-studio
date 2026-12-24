import { useSyncExternalStore } from "react";
import type { ReadStage } from "./facts";
import { evaluate, type Answers, type Facts, type Finding, type FindingId, type Problem, type Result } from "./rules";

/**
 * The running check-up. Kept outside the page, so a look at Firmware or at a setting does not
 * throw away the answers. It belongs to one connection and is gone with the next one.
 */
export interface Checkup {
  /** Tells this run from the one before, for reads that finish late. */
  run: number;
  sessionId: number;
  problem: Problem;
  /** What each automatic read brought so far. */
  reads: Partial<Record<ReadStage, boolean>>;
  /** Null until all automatic reads are through. */
  facts: Facts | null;
  answers: Answers;
  dismissed: readonly FindingId[];
  /** The setting that was just changed, until the owner says whether it helped. */
  fixed: Finding | null;
  solved: boolean;
  /** When it was last worked on (epoch ms). */
  at: number;
}

let current: Checkup | null = null;
let runs = 0;
const listeners = new Set<() => void>();

function subscribe(listener: () => void) {
  listeners.add(listener);
  return () => {
    listeners.delete(listener);
  };
}

function set(next: Checkup | null) {
  current = next;
  for (const listener of listeners) listener();
}

export function startCheckup(sessionId: number, problem: Problem): Checkup {
  const next: Checkup = {
    run: ++runs,
    sessionId,
    problem,
    reads: {},
    facts: null,
    answers: [],
    dismissed: [],
    fixed: null,
    solved: false,
    at: Date.now(),
  };
  set(next);
  return next;
}

/** Changes the running check. Ignored once another one has started. */
export function updateCheckup(run: number, patch: Partial<Omit<Checkup, "run" | "sessionId" | "at">>): void {
  if (current?.run === run) set({ ...current, ...patch, at: Date.now() });
}

/** One stage of the automatic reads is through. */
export function markRead(run: number, stage: ReadStage, answered: boolean): void {
  if (current?.run === run) set({ ...current, reads: { ...current.reads, [stage]: answered } });
}

export const clearCheckup = () => set(null);

export function useCheckupState(sessionId: number): Checkup | null {
  const state = useSyncExternalStore(subscribe, () => current, () => current);
  return state?.sessionId === sessionId ? state : null;
}

/** The result of the finished check of this connection, or null. */
export function useCheckup(sessionId: number): Result | null {
  const state = useCheckupState(sessionId);
  if (!state?.facts) return null;
  const next = evaluate({ ...state, facts: state.facts });
  return "result" in next ? next.result : null;
}
