/**
 * What was tried on the way to a connection, for the step-by-step help: which attempts failed and
 * how, which steps the owner went through, and what the device list held. It is kept for a while,
 * because reloading the page and restarting the browser are steps too. Kinds only, nothing about
 * the earbuds.
 */
import { useSyncExternalStore } from "react";
import type { MessageKey } from "../i18n";
import type { ConnectFailureReason, ConnectTransport, SerialEntry } from "../lib/connectGuidance";

export interface Attempt {
  transport: ConnectTransport;
  reason: ConnectFailureReason;
  /** Time from the click to the failure. */
  ms: number;
  serialEntry?: SerialEntry;
  /** The serial list held nothing but TigerBuilder control channels. */
  tbOnly?: boolean;
  /** Studio's own limit ran out, the browser had not answered. */
  timedOut?: boolean;
  /** The entry only repeated what Studio sent. */
  echo?: boolean;
  /** An Airoha chip answered, but not the way TigerBuilder earbuds do. */
  otherAiroha?: boolean;
}

export interface Journal {
  attempts: Attempt[];
  /** Steps the owner did or skipped, in that order. */
  tried: MessageKey[];
  /** Whether the earbuds were in the device list, for the lists of each transport. */
  listed: Partial<Record<ConnectTransport, boolean>>;
  /** The step on the screen that ends this page. Once Studio is opened again, it was done. */
  closing?: MessageKey;
}

const KEY = "airreps.connectJournal";
/** After this it is a new visit, perhaps with other earbuds. */
export const KEEP_MS = 60 * 60_000;
const EMPTY: Journal = { attempts: [], tried: [], listed: {} };
/** More than anybody needs to try, and small enough to store. */
const KEEP = 40;

const listeners = new Set<() => void>();
let journal: Journal | null = null;
let lastUpdate = 0;

function load(): Journal {
  try {
    const v = JSON.parse(window.localStorage.getItem(KEY) ?? "null") as (Partial<Journal> & { at?: number }) | null;
    if (v && typeof v.at === "number" && Array.isArray(v.attempts) && Array.isArray(v.tried)) {
      lastUpdate = v.at;
      const tried = v.closing && !v.tried.includes(v.closing) ? [...v.tried, v.closing] : v.tried;
      return { attempts: v.attempts, tried, listed: v.listed ?? {} };
    }
  } catch {
    // Storage blocked or damaged: start over.
  }
  return EMPTY;
}

export function readJournal(): Journal {
  journal ??= load();
  // An open tab can outlive a visit. Expire the old attempts before adding a new one.
  if (journal !== EMPTY && Date.now() - lastUpdate >= KEEP_MS) journal = EMPTY;
  return journal;
}

function update(next: Journal): void {
  journal = next;
  lastUpdate = Date.now();
  try {
    if (next === EMPTY) window.localStorage.removeItem(KEY);
    else window.localStorage.setItem(KEY, JSON.stringify({ ...next, at: lastUpdate }));
  } catch {
    // Kept in memory only.
  }
  for (const cb of listeners) cb();
}

export function noteAttempt(attempt: Attempt): void {
  const j = readJournal();
  update({ ...j, attempts: [...j.attempts, attempt].slice(-KEEP) });
}

export function noteTried(step: MessageKey): void {
  const j = readJournal();
  if (!j.tried.includes(step)) update({ ...j, tried: [...j.tried, step] });
}

/**
 * A step that stops the browser is on the screen, or no longer. Nobody can press "Done" there, the
 * page is gone by then.
 */
export function noteClosing(step: MessageKey | undefined): void {
  const j = readJournal();
  if (j.closing !== step) update({ ...j, closing: step });
}

/** Back to this step. */
export function forgetTried(step: MessageKey): void {
  const j = readJournal();
  update({ ...j, tried: j.tried.filter((k) => k !== step) });
}

export function noteListed(transport: ConnectTransport, listed: boolean): void {
  const j = readJournal();
  update({ ...j, listed: { ...j.listed, [transport]: listed } });
}

/** Go through the steps again. What failed stays known. */
export function restartSteps(): void {
  update({ ...readJournal(), tried: [], listed: {} });
}

/** Connected: the next problem is a new one. */
export function clearJournal(): void {
  update(EMPTY);
}

/** One line for logs and problem reports. */
export function describeJournal({ attempts, tried, listed }: Journal): string {
  const counts = new Map<string, number>();
  for (const a of attempts) {
    const what = [`${a.transport} ${a.reason}`, a.serialEntry && `${a.serialEntry} entry`, a.timedOut && "timed out"]
      .filter(Boolean)
      .join(", ");
    counts.set(what, (counts.get(what) ?? 0) + 1);
  }
  const parts = [`failed: ${[...counts].map(([what, n]) => `${n}x ${what}`).join("; ") || "nothing yet"}`];
  const answers = Object.entries(listed).map(([transport, yes]) => `${transport} ${yes ? "yes" : "no"}`);
  if (answers.length) parts.push(`in the list: ${answers.join(", ")}`);
  if (tried.length) parts.push(`steps done: ${tried.map((k) => k.replace(/^\w+\./, "")).join(", ")}`);
  return parts.join(" | ");
}

function subscribe(cb: () => void): () => void {
  listeners.add(cb);
  return () => listeners.delete(cb);
}

export function useJournal(): Journal {
  return useSyncExternalStore(subscribe, readJournal, readJournal);
}
