import { afterEach, beforeEach, describe, expect, it, vi, type Mock } from "vitest";
import {
  AFTER_UPDATE_MS,
  RECONNECT_WAITS_MS,
  mayReconnect,
  startReconnecting,
  type DropFacts,
  type ReconnectWork,
} from "./autoReconnect";

describe("mayReconnect", () => {
  const drop: DropFacts = { demo: false, fotaLocked: false, fotaUnlockedAt: null, hasWay: true, now: 1_000_000 };

  it("tries where the browser can go back without its list", () => {
    expect(mayReconnect(drop)).toBe(true);
    expect(mayReconnect({ ...drop, hasWay: false })).toBe(false);
    expect(mayReconnect({ ...drop, demo: true })).toBe(false);
  });

  it("stays out of the way during an update and while the earbuds restart after it", () => {
    expect(mayReconnect({ ...drop, fotaLocked: true })).toBe(false);
    expect(mayReconnect({ ...drop, fotaUnlockedAt: drop.now - 1 })).toBe(false);
    expect(mayReconnect({ ...drop, fotaUnlockedAt: drop.now - AFTER_UPDATE_MS })).toBe(false);
    expect(mayReconnect({ ...drop, fotaUnlockedAt: drop.now - AFTER_UPDATE_MS - 1 })).toBe(true);
  });
});

describe("startReconnecting", () => {
  beforeEach(() => void vi.useFakeTimers());
  afterEach(() => void vi.useRealTimers());

  function work(over: Partial<ReconnectWork> = {}) {
    const all: ReconnectWork = { attempt: vi.fn(async () => false), ready: () => true, onEnd: vi.fn(), ...over };
    return all as ReconnectWork & { attempt: Mock; onEnd: Mock };
  }

  it("gives up after a few tries, and says so once", async () => {
    const w = work();
    startReconnecting(w);
    expect(w.attempt).not.toHaveBeenCalled();
    await vi.advanceTimersByTimeAsync(RECONNECT_WAITS_MS.reduce((a, b) => a + b, 0) + 60_000);
    expect(w.attempt).toHaveBeenCalledTimes(RECONNECT_WAITS_MS.length);
    expect(w.onEnd.mock.calls).toEqual([["gave-up"]]);
  });

  it("stops as soon as the earbuds are back", async () => {
    const w = work({ attempt: vi.fn().mockResolvedValueOnce(false).mockResolvedValue(true) });
    startReconnecting(w);
    await vi.advanceTimersByTimeAsync(600_000);
    expect(w.attempt).toHaveBeenCalledTimes(2);
    expect(w.onEnd.mock.calls).toEqual([["connected"]]);
  });

  it("aborts the try that is running when the owner presses Stop", async () => {
    let signal: AbortSignal | undefined;
    const w = work({
      attempt: vi.fn((s: AbortSignal) => {
        signal = s;
        return new Promise<boolean>(() => {});
      }),
    });
    const stop = startReconnecting(w);
    await vi.advanceTimersByTimeAsync(RECONNECT_WAITS_MS[0]);
    expect(signal?.aborted).toBe(false);
    stop();
    stop();
    expect(signal?.aborted).toBe(true);
    await vi.advanceTimersByTimeAsync(600_000);
    expect(w.attempt).toHaveBeenCalledTimes(1);
    expect(w.onEnd.mock.calls).toEqual([["stopped"]]);
  });

  it("leaves absent earbuds alone, and goes the moment they show up", async () => {
    let here = false;
    let arrived = () => {};
    const w = work({
      ready: () => here,
      attempt: vi.fn(async () => true),
      onHere: (cb) => {
        arrived = cb;
        return () => {};
      },
    });
    startReconnecting(w);
    await vi.advanceTimersByTimeAsync(RECONNECT_WAITS_MS[0] + RECONNECT_WAITS_MS[1]);
    expect(w.attempt).not.toHaveBeenCalled();
    here = true;
    arrived();
    await vi.advanceTimersByTimeAsync(0);
    expect(w.attempt).toHaveBeenCalledTimes(1);
    expect(w.onEnd).toHaveBeenCalledWith("connected");
  });
});
