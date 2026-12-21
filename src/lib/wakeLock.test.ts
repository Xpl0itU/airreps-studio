import { describe, expect, it, vi } from "vitest";
import { keepScreenAwake } from "./wakeLock";

function fakeDoc() {
  const listeners = new Set<() => void>();
  return {
    visibilityState: "visible" as DocumentVisibilityState,
    addEventListener: (_: string, cb: unknown) => void listeners.add(cb as () => void),
    removeEventListener: (_: string, cb: unknown) => void listeners.delete(cb as () => void),
    change(state: DocumentVisibilityState) {
      this.visibilityState = state;
      for (const cb of listeners) cb();
    },
    listeners,
  };
}
const flush = () => new Promise((r) => setTimeout(r, 0));

describe("keepScreenAwake", () => {
  it("takes the lock, takes it again when the tab returns, and lets go at the end", async () => {
    const doc = fakeDoc();
    const release = vi.fn(async () => {});
    const request = vi.fn(async () => ({ release }) as unknown as WakeLockSentinel);
    const stop = keepScreenAwake({ wakeLock: { request } }, doc);
    await flush();
    expect(request).toHaveBeenCalledTimes(1);
    doc.change("hidden");
    await flush();
    expect(request).toHaveBeenCalledTimes(1);
    doc.change("visible");
    await flush();
    expect(request).toHaveBeenCalledTimes(2);
    stop();
    expect(release).toHaveBeenCalledTimes(1);
    expect(doc.listeners.size).toBe(0);
  });

  it("releases a lock that arrives after the update ended, and tolerates no support", async () => {
    const release = vi.fn(async () => {});
    const request = vi.fn(async () => ({ release }) as unknown as WakeLockSentinel);
    keepScreenAwake({ wakeLock: { request } }, fakeDoc())();
    await flush();
    expect(release).toHaveBeenCalledTimes(1);
    expect(() => keepScreenAwake({}, fakeDoc())()).not.toThrow();
    const refused = keepScreenAwake(
      { wakeLock: { request: async () => Promise.reject(new Error("battery saver")) } },
      fakeDoc(),
    );
    await flush();
    refused();
  });
});
