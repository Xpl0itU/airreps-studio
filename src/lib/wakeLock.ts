/**
 * Keep the screen on while a firmware update or a long read runs. A phone or laptop that locks its screen
 * suspends the tab, and the Bluetooth link goes with it. Browsers release the lock when the
 * tab is hidden, so it is taken again when the tab comes back. Best effort: a browser
 * without the API, or one that refuses (battery saver), changes nothing.
 */
export function keepScreenAwake(
  nav: { wakeLock?: Pick<WakeLock, "request"> } = navigator,
  doc: Pick<
    Document,
    "visibilityState" | "addEventListener" | "removeEventListener"
  > = document,
): () => void {
  let stopped = false;
  // A slow request can overlap the next one, so every lock that arrived is kept.
  const held = new Set<WakeLockSentinel>();
  const acquire = async () => {
    if (stopped || doc.visibilityState !== "visible") return;
    try {
      const lock = await nav.wakeLock?.request("screen");
      if (!lock) return;
      if (stopped) await lock.release();
      else held.add(lock);
    } catch {
      // Refused: the update goes on without it.
    }
  };
  const onVisibility = () => void acquire();
  doc.addEventListener("visibilitychange", onVisibility);
  void acquire();
  return () => {
    stopped = true;
    doc.removeEventListener("visibilitychange", onVisibility);
    for (const lock of held) void lock.release().catch(() => {});
    held.clear();
  };
}
