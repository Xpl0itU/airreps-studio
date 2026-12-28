/**
 * The head gestures test: what the owner set, and what the earbuds said last. Only for the builds in
 * `lib/nodCorrection.ts`. Studio keeps the values in this browser for each pair and sends them again
 * after connecting, because the earbuds forget them in the case. Where they can save them, what they
 * have counts, and Studio's note is only for after an update, which resets it.
 */
import { useSyncExternalStore } from "react";
import { oneAtATime } from "../../controls/deviceValue";
import { stableDeviceKey } from "../../lib/deviceKey";
import {
  NOD_ASK,
  NOD_CLEAR,
  NOD_FORMULAS,
  NOD_MAX,
  NOD_OFF,
  NOD_SAVE,
  NOD_STEP,
  NOD_TEST,
  isNodOff,
  matchesNods,
  nodCommands,
  nodDifference,
  parseNodReport,
  savesNods,
  type NodFormula,
  type NodReport,
  type NodSaved,
  type NodSetting,
} from "../../lib/nodCorrection";
import { RACE_CMD } from "../../lib/race";
import { reportLog } from "../../report/sessionLog";
import type { YfySession } from "../../session";
import { readStore, writeStore } from "../../util";

const KEY = "airreps.nodTest";
const KEEP = 12;

interface Note extends NodSetting {
  at: number;
}

export interface NodState {
  sessionId: number;
  wanted: NodSetting;
  /** Null until the earbuds have answered on this connection. */
  report: NodReport | null;
  /** The earbuds were asked, so `report.changed` counts since the values were set. */
  counted: boolean;
}

let state: NodState | null = null;
const listeners = new Set<() => void>();
const inTurn = oneAtATime();
/** Commands on their way. Their lines are answers, all others come by themselves. */
let asking = 0;
/** Whether an update runs. Then nothing else may be sent, also not what was waiting for its turn. */
let isLocked = () => false;

const isAngle = (v: unknown): v is number =>
  typeof v === "number" && Math.abs(v) <= NOD_MAX && Number.isInteger(v / NOD_STEP);

/** Up to v2.4.0 a note had `upright`, true or false, where it now has the formula. */
type StoredNote = Partial<Note> & { upright?: boolean };

function readNote(n: StoredNote | null): Note | null {
  const formula = typeof n?.upright === "boolean" ? (n.upright ? "upright" : "off") : n?.formula;
  if (!n || !formula || !NOD_FORMULAS.includes(formula) || !isAngle(n.left) || !isAngle(n.right)) return null;
  if (typeof n.at !== "number") return null;
  return { formula, left: n.left, right: n.right, at: n.at };
}

function notes(): Record<string, Note> {
  try {
    const all = JSON.parse(readStore(KEY) || "{}") as Record<string, StoredNote | null>;
    return Object.fromEntries(
      Object.entries(all).flatMap(([key, stored]) => {
        const note = readNote(stored);
        return note ? [[key, note]] : [];
      }),
    );
  } catch {
    return {};
  }
}

/** Whether these earbuds can keep the values themselves. */
export const canSave = (session: YfySession): boolean => savesNods(session.info.firmwareVersion);

/** Whether they know the third formula. */
export const canMatch = (session: YfySession): boolean => matchesNods(session.info.firmwareVersion);

/** Without a stable key the values last as long as the connection. */
export const isKept = (session: YfySession): boolean => stableDeviceKey(session) !== null;

function keep(session: YfySession, { formula, left, right }: NodSetting): void {
  const key = stableDeviceKey(session);
  if (!key) return;
  const { [key]: _old, ...others } = notes();
  const all = isNodOff({ formula, left, right }) ? others : { ...others, [key]: { formula, left, right, at: Date.now() } };
  const newest = Object.entries(all).sort((a, b) => b[1].at - a[1].at).slice(0, KEEP);
  writeStore(KEY, JSON.stringify(Object.fromEntries(newest)));
}

function stateOf(session: YfySession, now: NodState | null = state): NodState {
  if (now?.sessionId === session.id) return now;
  const { formula, left, right } = notes()[stableDeviceKey(session) ?? ""] ?? NOD_OFF;
  // Back on an older version. It has no such formula, and the other one may be the one that made it worse.
  const known = formula === "matched" && !canMatch(session) ? "off" : formula;
  return { sessionId: session.id, wanted: { formula: known, left, right }, report: null, counted: false };
}

function update(session: YfySession, change: Partial<NodState>): void {
  // Session ids only grow: an answer for an earlier connection says nothing about this one.
  if (state && session.id < state.sessionId) return;
  state = { ...stateOf(session), ...change };
  // In words too: after a dozen quick commands the log folds their packets into one.
  if (change.report) reportLog.event("nod.report", inWords(change.report));
  listeners.forEach((l) => l());
}

const inWords = ({ side, formula, settled, right, left, changed, saved }: NodReport): string =>
  `${side} earbud answers: ${formula === "off" ? "upright off" : `${formula} on${settled ? "" : ", not settled"}`}, right ${right}, left ${left}, ${changed} changed` +
  (saved ? `; saved: ${savedInWords(saved.own)}, other earbud: ${savedInWords(saved.other)}` : "");

const savedInWords = (saved: NodSaved | null): string =>
  !saved ? "unknown" : (saved.failed ? "failed, " : "") + (saved.any ? "yes" : "nothing") + (saved.same ? "" : ", not what is in use");

async function command(session: YfySession, code: number): Promise<NodReport> {
  if (isLocked()) throw new Error("An update is being installed.");
  asking++;
  try {
    return await session.yfy.testCommand(NOD_TEST, code);
  } finally {
    asking--;
  }
}

/** Whether earbuds that can save have anything. If not, they are fresh from an update or never had it. */
const holds = ({ saved, ...values }: NodReport): boolean => saved !== null && (saved.own.any || !isNodOff(values));

/** What earbuds that can save have is what counts, also when another browser set it. */
function take(session: YfySession, report: NodReport, change: Partial<NodState> = {}): void {
  const { wanted } = stateOf(session);
  if (holds(report) && Object.keys(nodDifference(wanted, report)).length) {
    const { formula, left, right } = report;
    change = { ...change, wanted: { formula, left, right } };
    keep(session, { formula, left, right });
  }
  update(session, { ...change, report });
}

/** Sends `change`, then whatever else the answer shows to be missing: a fresh earbud has nothing. */
async function bring(session: YfySession, wanted: NodSetting, change: Partial<NodSetting>): Promise<void> {
  let report: NodReport | null = null;
  const send = async (part: Partial<NodSetting>) => {
    for (const code of nodCommands(part)) report = await command(session, code);
  };
  try {
    await send(change);
    await send(nodDifference(wanted, report ?? wanted));
    update(session, { wanted, report, counted: false });
  } catch (e) {
    // What they took before that is on them all the same.
    if (report) update(session, { report, counted: false });
    throw e;
  }
}

/**
 * Changes a part and keeps it, once the earbuds have answered. With `onlyWith` nothing happens when another
 * formula was chosen in the meantime: an angle that waited for its turn would undo what came with that one.
 */
export const setNod = (session: YfySession, change: Partial<NodSetting>, onlyWith?: NodFormula): Promise<void> =>
  inTurn(async () => {
    if (onlyWith && stateOf(session).wanted.formula !== onlyWith) return;
    const wanted = { ...stateOf(session).wanted, ...change };
    await bring(session, wanted, change);
    keep(session, wanted);
  });

/** Everything again, for an earbud that was in the case. */
export const sendNodAgain = (session: YfySession): Promise<void> =>
  inTurn(() => {
    const { wanted } = stateOf(session);
    return bring(session, wanted, wanted);
  });

/** What is set now, into both earbuds for good. All of it goes along: an earbud may have come from the case. */
export const saveNod = (session: YfySession): Promise<void> =>
  inTurn(async () => {
    const { wanted } = stateOf(session);
    await bring(session, wanted, wanted);
    update(session, { report: await command(session, NOD_SAVE), counted: false });
    keep(session, wanted);
  });

export const turnNodOff = (session: YfySession): Promise<void> =>
  !canSave(session)
    ? setNod(session, NOD_OFF)
    : inTurn(async () => {
        update(session, { report: await command(session, NOD_CLEAR), wanted: NOD_OFF, counted: false });
        keep(session, NOD_OFF);
      });

export const askNod = (session: YfySession): Promise<void> =>
  inTurn(async () => take(session, await command(session, NOD_ASK), { counted: true }));

/** The first time the page is open: what the earbuds have. */
export const meetNod = (session: YfySession): Promise<void> =>
  inTurn(async () => {
    if (!stateOf(session).report) take(session, await command(session, NOD_ASK));
  });

/**
 * After connecting, where nobody has pressed anything. It stops when an update begins. Earbuds that can save
 * are asked in any case: an update resets what they have, and this browser may never have seen it (#76).
 */
export async function restoreNod(session: YfySession, updateRuns: () => boolean): Promise<void> {
  isLocked = updateRuns;
  if (canSave(session)) {
    await meetNod(session);
    const { report } = stateOf(session);
    if (report && holds(report)) return;
  }
  if (!isNodOff(stateOf(session).wanted)) await sendNodAgain(session);
}

/**
 * From connecting until the returned function is called: sends what the earbuds have forgotten, and
 * listens. The other earbud may answer late, and one that was in the case may bring something newer.
 * Quiet: when the sending fails, the page says that the earbuds do not have the values.
 */
export function watchNod(session: YfySession, updateRuns: () => boolean): () => void {
  void restoreNod(session, updateRuns).catch(() => {});
  return session.race.onFrame((frame) => {
    const report = !asking && frame.cmd === RACE_CMD.YFY_VENDOR ? parseNodReport(frame.payload) : null;
    if (report) take(session, report);
  });
}

export type NodStatus = "none" | "others" | "allOff" | "wrongSide" | "now" | "works" | "nothing";

/** What the last answer means, in one word. */
export function nodStatus({ wanted, report, counted }: NodState): NodStatus {
  if (!report) return "none";
  if (Object.keys(nodDifference(wanted, report)).length) return "others";
  if (isNodOff(report)) return "allOff";
  if (report.formula === "off" && report[report.side] === 0) return "wrongSide";
  if (!counted) return "now";
  return report.changed > 0 ? "works" : "nothing";
}

export type NodSaving = "nothing" | "nothingHere" | "not" | "one" | "both" | "failed";

/** Where what is in use is saved. Null for earbuds that can't save, or haven't answered. */
export function nodSaving({ report }: NodState): NodSaving | null {
  if (!report?.saved) return null;
  const { own, other } = report.saved;
  if (own.failed || other?.failed) return "failed";
  if (!own.same) return "not";
  // Another earbud that says nothing may still have what this one was told to forget.
  if (!own.any) return !other ? "nothingHere" : other.any ? "one" : "nothing";
  return other?.any && other.same ? "both" : "one";
}

function subscribe(cb: () => void): () => void {
  listeners.add(cb);
  return () => listeners.delete(cb);
}

export function useNod(session: YfySession): NodState {
  return stateOf(session, useSyncExternalStore(subscribe, () => state, () => state));
}
