import { afterEach, beforeEach, describe, expect, it, vi } from "vitest";
import { AWAY_MS, SETTLE_MS, watchReturn } from "./watchReturn";

function setup() {
  const win = new EventTarget();
  const doc = Object.assign(new EventTarget(), { visibilityState: "visible" });
  const onReturn = vi.fn();
  const stop = watchReturn(onReturn, win, doc);
  return {
    onReturn,
    stop,
    doc,
    wait: (ms: number) => void vi.advanceTimersByTime(ms),
    win: (type: string) => win.dispatchEvent(new Event(type)),
    visibility: (state: string) => {
      doc.visibilityState = state;
      doc.dispatchEvent(new Event("visibilitychange"));
    },
  };
}

describe("watchReturn", () => {
  beforeEach(() => void vi.useFakeTimers());
  afterEach(() => void vi.useRealTimers());

  it("waits until the tap that brought someone back is over", () => {
    const s = setup();
    s.wait(AWAY_MS);
    s.win("pointerdown");
    s.wait(SETTLE_MS - 1);
    expect(s.onReturn).not.toHaveBeenCalled();
    s.wait(1);
    expect(s.onReturn).toHaveBeenCalledTimes(1);
  });

  it("calls when the window gets focus or the page becomes visible, not when it is hidden", () => {
    const s = setup();
    s.win("focus");
    s.wait(AWAY_MS);
    expect(s.onReturn).toHaveBeenCalledTimes(1);
    s.visibility("hidden");
    s.wait(AWAY_MS);
    expect(s.onReturn).toHaveBeenCalledTimes(1);
    s.visibility("visible");
    s.wait(SETTLE_MS);
    expect(s.onReturn).toHaveBeenCalledTimes(2);
  });

  it("cancels a pending read when hidden and refreshes on the next return", () => {
    const s = setup();
    s.win("focus");
    s.wait(SETTLE_MS - 1);
    s.visibility("hidden");
    s.wait(SETTLE_MS);
    expect(s.onReturn).not.toHaveBeenCalled();

    s.visibility("visible");
    s.wait(SETTLE_MS);
    expect(s.onReturn).toHaveBeenCalledTimes(1);
  });

  it("reads again after every hide, also when the last read was seconds ago", () => {
    const s = setup();
    s.win("focus");
    s.wait(1_000);
    expect(s.onReturn).toHaveBeenCalledTimes(1);
    s.visibility("hidden");
    s.wait(2_000);
    s.visibility("visible");
    s.wait(SETTLE_MS);
    expect(s.onReturn).toHaveBeenCalledTimes(2);
    // Focus alone, without having been hidden, stays limited.
    s.win("focus");
    s.wait(SETTLE_MS);
    expect(s.onReturn).toHaveBeenCalledTimes(2);
  });

  it("does not pile up reads when the page is hidden and shown quickly", () => {
    const s = setup();
    for (let i = 0; i < 40; i++) {
      s.visibility("hidden");
      s.wait(100);
      s.visibility("visible");
      s.win("focus");
      s.win("pointerdown");
      s.wait(100);
    }
    s.wait(SETTLE_MS);
    expect(s.onReturn).toHaveBeenCalledTimes(1);
  });

  it("calls on the first touch, mouse move or key after a pause, not while someone is active", () => {
    const s = setup();
    for (let i = 0; i < 50; i++) {
      s.wait(500);
      s.win("pointermove");
    }
    expect(s.onReturn).not.toHaveBeenCalled();
    let calls = 0;
    for (const type of ["pointerdown", "pointermove", "keydown"]) {
      s.wait(AWAY_MS);
      s.win(type);
      s.wait(SETTLE_MS);
      expect(s.onReturn, type).toHaveBeenCalledTimes(++calls);
    }
  });

  it("calls once when several of them happen together", () => {
    const s = setup();
    s.wait(60_000);
    s.visibility("visible");
    s.win("focus");
    s.win("pointerdown");
    s.wait(SETTLE_MS);
    expect(s.onReturn).toHaveBeenCalledTimes(1);
  });

  it("stops listening when asked to", () => {
    const s = setup();
    s.win("focus");
    s.stop();
    s.wait(60_000);
    s.win("focus");
    s.win("pointerdown");
    s.visibility("visible");
    s.wait(SETTLE_MS);
    expect(s.onReturn).not.toHaveBeenCalled();
  });
});
