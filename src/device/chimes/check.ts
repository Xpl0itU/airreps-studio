/**
 * Asks the earbuds whether they still have the sounds they play themselves. It only reads: the
 * way to put sounds back (`restoreSounds`) was never tried on real earbuds and is not used here.
 *
 * It takes a while, so it goes on when the owner looks at another page, and its answer is kept
 * for the connection.
 */
import { useSyncExternalStore } from "react";
import { StudioError } from "../../lib/say";
import { checkSounds, loadSoundImage, soundCheckLines, type SoundCheck } from "../../lib/soundRestore";
import { keepScreenAwake } from "../../lib/wakeLock";
import { reportLog } from "../../report/sessionLog";
import type { Session, YfySession } from "../../session";

type Running =
  | { state: "download" }
  | { state: "reading"; bud: 1 | 2; percent: number };

export type ChimeCheck =
  | Running
  | { state: "stopped" }
  | { state: "failed"; error: unknown }
  | { state: "done"; result: SoundCheck };

let current: { sessionId: number; stop: AbortController; check: ChimeCheck } | null = null;
const listeners = new Set<() => void>();

function set(next: typeof current) {
  current = next;
  listeners.forEach((l) => l());
}

export const isRunning = (check: ChimeCheck | null): check is Running =>
  check?.state === "download" || check?.state === "reading";

export const errorKey = (error: unknown) => (error instanceof StudioError ? error.text.key : null);

/** The connection it belonged to is gone. The next one is where the owner looks for the reason. */
const lostItsLink = (check: ChimeCheck) =>
  check.state === "failed" && errorKey(check.error) === "sounds.err.linkDropped";

/** The check of this connection, or null when nobody asked for one yet. */
export function useChimeCheck(session: Session): ChimeCheck | null {
  const get = () =>
    current && (current.sessionId === session.id || lostItsLink(current.check)) ? current.check : null;
  return useSyncExternalStore(
    (l) => {
      listeners.add(l);
      return () => listeners.delete(l);
    },
    get,
    get,
  );
}

export async function startChimeCheck(session: YfySession): Promise<void> {
  if (current?.sessionId === session.id && isRunning(current.check)) return;
  const stop = new AbortController();
  const { signal } = stop;
  const show = (check: ChimeCheck) => {
    // Stopped, or another check took over: the earbuds may still answer a last question.
    if (current?.stop === stop && !signal.aborted) set({ sessionId: session.id, stop, check });
  };
  set({ sessionId: session.id, stop, check: { state: "download" } });
  // A phone that locks its screen meanwhile takes the connection with it.
  const letSleep = keepScreenAwake();
  try {
    const original = await loadSoundImage();
    if (signal.aborted) return;
    const result = await checkSounds(session.race, original, {
      signal,
      onProgress: ({ bud = 1, percent }) => show({ state: "reading", bud, percent }),
    });
    reportLog.event("sound-check", soundCheckLines(result).join("; "));
    show({ state: "done", result });
  } catch (error) {
    if (!signal.aborted) reportLog.error("sound-check", error instanceof Error ? error.message : String(error));
    show({ state: "failed", error });
  } finally {
    letSleep();
  }
}

/** Ends at once for the owner. A question that is on its way to the earbuds is still answered. */
export function stopChimeCheck(): void {
  if (!current || !isRunning(current.check)) return;
  current.stop.abort();
  set({ ...current, check: { state: "stopped" } });
}
