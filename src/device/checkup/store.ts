import { useSyncExternalStore } from "react";
import { stableDeviceKey } from "../../lib/deviceKey";
import type { Session } from "../../session";
import type { ReadStage } from "./facts";
import { evaluate, type Answers, type Facts, type Finding, type FindingId, type Problem, type Result } from "./rules";

export type SettingValue = string | number | boolean | readonly number[];

/** A setting the check changed, with the values it had before. */
export interface Changed {
  finding: Finding;
  before: readonly SettingValue[];
}

/**
 * The running check-up. Kept outside the page, so a look at Firmware or at a setting does not
 * throw away the answers. It belongs to one pair: many steps put the earbuds into their case,
 * which ends the connection, and the check goes on when the same pair is back.
 */
export interface Checkup {
  /** Tells this run from the one before, for reads that finish late. */
  run: number;
  sessionId: number;
  /** The pair it is about; null when these earbuds tell nothing that identifies them. */
  pair: string | null;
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
/**
 * Everything the checks changed on each pair and nobody put back. It outlives the connection
 * and the check: a setting that did not help can still go back after "Check again".
 */
const changes = new Map<string, readonly Changed[]>();
const NONE: readonly Changed[] = [];
const listeners = new Set<() => void>();

function subscribe(listener: () => void) {
  listeners.add(listener);
  return () => {
    listeners.delete(listener);
  };
}

function tellAll() {
  for (const listener of listeners) listener();
}

function set(next: Checkup | null) {
  current = next;
  tellAll();
}

const ownerOf = (session: Session) => stableDeviceKey(session) ?? `session-${session.id}`;
const changesOf = (session: Session) => changes.get(ownerOf(session)) ?? NONE;

/** One entry for each setting: made twice, the way back is to what it was before the last time. */
export function keepChange(session: Session, change: Changed): void {
  const { id, side } = change.finding;
  const others = changesOf(session).filter(({ finding }) => finding.id !== id || finding.side !== side);
  changes.set(ownerOf(session), [...others, change]);
  tellAll();
}

export function dropChange(session: Session, change: Changed): void {
  changes.set(ownerOf(session), changesOf(session).filter((c) => c !== change));
  tellAll();
}

export function useKeptChanges(session: Session): readonly Changed[] {
  const read = () => changesOf(session);
  return useSyncExternalStore(subscribe, read, read);
}

export function startCheckup(session: Session, problem: Problem): Checkup {
  const next: Checkup = {
    run: ++runs,
    sessionId: session.id,
    pair: stableDeviceKey(session),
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
export function updateCheckup(run: number, patch: Partial<Omit<Checkup, "run" | "sessionId" | "pair" | "at">>): void {
  if (current?.run === run) set({ ...current, ...patch, at: Date.now() });
}

/** One stage of the automatic reads is through. */
export function markRead(run: number, stage: ReadStage, answered: boolean): void {
  if (current?.run === run) set({ ...current, reads: { ...current.reads, [stage]: answered } });
}

export const clearCheckup = () => set(null);

/** True when there is something to go on with. Reads that ended with the connection are not. */
const underway = ({ answers, facts }: Checkup) => answers.length > 0 || facts?.bothReachable === false;

/** The running check, when it is about these earbuds. */
export function checkupOf(session: Session): Checkup | null {
  if (!current) return null;
  if (current.sessionId === session.id) return current;
  return current.pair !== null && current.pair === stableDeviceKey(session) && underway(current) ? current : null;
}

export function useCheckupState(session: Session): Checkup | null {
  const read = () => checkupOf(session);
  return useSyncExternalStore(subscribe, read, read);
}

/** The result of the finished check of this pair, or null. */
export function useCheckup(session: Session): Result | null {
  const state = useCheckupState(session);
  if (!state?.facts) return null;
  const next = evaluate({ ...state, facts: state.facts });
  return "result" in next ? next.result : null;
}

/** The whole check went through without a fault or a gap. Only then a quality card may say so. */
export function usePassedEverything(session: Session): boolean {
  const problem = useCheckupState(session)?.problem;
  const result = useCheckup(session);
  return problem === "all" && result?.verdict.kind === "fine" && !result.incomplete;
}
