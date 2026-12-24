/**
 * Getting back to earbuds after the link dropped, without anybody pressing anything. Many
 * drops are only earbuds that went back into the case or out of range for a moment.
 */

/** Waits before each try, about a minute in all: long enough for a trip to the next room. */
export const RECONNECT_WAITS_MS = [1_500, 3_000, 5_000, 8_000, 12_000, 15_000, 15_000] as const;

/**
 * After an update the earbuds restart, and the engine or its card decides what comes next. Studio
 * stays out of it for this long after the firmware lock was last held.
 */
export const AFTER_UPDATE_MS = 180_000;

export interface DropFacts {
  demo: boolean;
  fotaLocked: boolean;
  /** When the firmware lock was last let go (epoch ms), or null. */
  fotaUnlockedAt: number | null;
  /** The browser can go back to these earbuds without its device list. */
  hasWay: boolean;
  now: number;
}

/** After a dropped link. When the owner presses Disconnect, nothing asks. */
export function mayReconnect(f: DropFacts): boolean {
  if (f.demo || f.fotaLocked || !f.hasWay) return false;
  return f.fotaUnlockedAt === null || f.now - f.fotaUnlockedAt > AFTER_UPDATE_MS;
}

export interface ReconnectWork {
  /** One quiet try. Resolves with whether the earbuds are connected. */
  attempt(signal: AbortSignal): Promise<boolean>;
  /** False while a try would be pointless or rude: earbuds gone from this computer, page hidden. */
  ready(): boolean;
  /** Calls back when the earbuds show up at this computer again, where the browser says so. */
  onHere?(cb: () => void): () => void;
  /** Called once: connected, gave up, or stopped. */
  onEnd(result: "connected" | "gave-up" | "stopped"): void;
}

/** Starts trying. Returns the function behind the Stop button. */
export function startReconnecting(work: ReconnectWork): () => void {
  const abort = new AbortController();
  let timer: ReturnType<typeof setTimeout> | undefined;
  let round = 0;
  let busy = false;
  let unsubscribe: (() => void) | undefined;

  const end = (result: "connected" | "gave-up" | "stopped") => {
    if (abort.signal.aborted) return;
    clearTimeout(timer);
    unsubscribe?.();
    abort.abort();
    work.onEnd(result);
  };

  const attempt = async () => {
    if (busy || abort.signal.aborted) return;
    clearTimeout(timer);
    busy = true;
    const ok = work.ready() && (await work.attempt(abort.signal).catch(() => false));
    busy = false;
    if (ok) end("connected");
    else next();
  };

  const next = () => {
    if (abort.signal.aborted) return;
    if (round >= RECONNECT_WAITS_MS.length) end("gave-up");
    else timer = setTimeout(() => void attempt(), RECONNECT_WAITS_MS[round++]);
  };

  unsubscribe = work.onHere?.(() => void attempt());
  next();
  return () => end("stopped");
}
