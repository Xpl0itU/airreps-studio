/** Nothing touched for this long counts as having been away. */
export const AWAY_MS = 5_000;

/**
 * Wait this long before the call. The touch that shows someone is back may be a tap on a switch
 * that still shows the old state: refreshing right away would flip it under the finger, and the
 * tap would then do the opposite of what was meant.
 */
export const SETTLE_MS = 500;

type Events = Pick<EventTarget, "addEventListener" | "removeEventListener">;

/**
 * Calls `onReturn` when someone comes back to the page: the window gets focus, the page becomes
 * visible, or the pointer or a key is used again after a pause. That last one covers people who
 * changed something on their phone while Studio stayed open next to them, and iOS panels such as
 * Control Center, which don't hide the page. At most one call every `AWAY_MS`, except that coming
 * back to a page that was hidden always counts: a setting may have changed in the meantime.
 */
export function watchReturn(
  onReturn: () => void,
  win: Events = window,
  doc: Events & { readonly visibilityState: string } = document,
): () => void {
  let lastActive = Date.now();
  let lastCall = -Infinity;
  let timer: ReturnType<typeof setTimeout> | undefined;
  const call = () => {
    const t = Date.now();
    if (doc.visibilityState === "hidden") {
      clearTimeout(timer);
      timer = undefined;
      lastCall = -Infinity;
      return;
    }
    if (timer !== undefined || t - lastCall < AWAY_MS) return;
    timer = setTimeout(() => {
      timer = undefined;
      if (doc.visibilityState === "hidden") return;
      // Only a completed wait counts against the next return.
      lastCall = t;
      onReturn();
    }, SETTLE_MS);
  };
  const onActivity = () => {
    const t = Date.now();
    const away = t - lastActive >= AWAY_MS;
    lastActive = t;
    if (away) call();
  };
  const activity = ["pointerdown", "pointermove", "keydown"] as const;
  win.addEventListener("focus", call);
  doc.addEventListener("visibilitychange", call);
  for (const type of activity) win.addEventListener(type, onActivity, { passive: true });
  return () => {
    clearTimeout(timer);
    win.removeEventListener("focus", call);
    doc.removeEventListener("visibilitychange", call);
    for (const type of activity) win.removeEventListener(type, onActivity);
  };
}
