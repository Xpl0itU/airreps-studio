import { afterEach, beforeEach, describe, expect, it, vi } from "vitest";
import { intoCards } from "./cards";
import { latestWrite, oneAtATime } from "./deviceValue";
import { clearMarks, markOf, reported, setMark } from "./marks";
import type { ControlItem } from "./types";

/** A write that ends when the test says so. */
function slowWrites() {
  const started: number[] = [];
  let finish = () => {};
  return {
    started,
    finish: () => finish(),
    write: (value: number) => {
      started.push(value);
      return new Promise<void>((resolve) => (finish = resolve));
    },
  };
}
const settle = () => new Promise((resolve) => setTimeout(resolve));

describe("latestWrite", () => {
  it("writes the first value and then only the last one of a burst", async () => {
    const { started, finish, write } = slowWrites();
    const settled: number[] = [];
    const commit = latestWrite<number>(write, (v) => settled.push(v));
    void commit(1);
    void commit(2);
    void commit(3);
    expect(started).toEqual([1]);
    finish();
    await settle();
    expect(started).toEqual([1, 3]);
    expect(settled).toEqual([]);
    finish();
    await settle();
    expect(settled).toEqual([3]);
  });
});

describe("oneAtATime", () => {
  it("keeps the order and goes on after a job that failed", async () => {
    const turn = oneAtATime();
    const done: string[] = [];
    const first = turn(async () => {
      await settle();
      done.push("first");
      throw new Error("failed");
    });
    const second = turn(async () => void done.push("second"));
    await expect(first).rejects.toThrow("failed");
    await second;
    expect(done).toEqual(["first", "second"]);
  });
});

describe("marks", () => {
  beforeEach(() => void vi.useFakeTimers());
  afterEach(() => {
    clearMarks();
    vi.useRealTimers();
  });

  it("show success for a moment, and anything else until the next change", () => {
    setMark("game", "done");
    setMark("siri", "sent");
    setMark("popup", "refused");
    vi.advanceTimersByTime(5000);
    expect([markOf("game"), markOf("siri"), markOf("popup")]).toEqual([null, "sent", "refused"]);
    setMark("siri", null);
    expect(markOf("siri")).toBeNull();
  });

  it("are no longer unconfirmed once the earbuds told all of it", () => {
    setMark("game", "sent", ["gameMode"]);
    setMark("press", "sent", ["left", "right"]);
    setMark("head", "sent");
    setMark("popup", "refused");
    reported(["gameMode", "left", "popupEnabled"]);
    expect(["game", "press", "head", "popup"].map(markOf)).toEqual([null, "sent", "sent", "refused"]);
    reported(["left", "right"]);
    expect(markOf("press")).toBeNull();
  });

  it("do not let an old success end a new one early", () => {
    setMark("game", "done");
    vi.advanceTimersByTime(600);
    setMark("game", "done");
    vi.advanceTimersByTime(600);
    expect(markOf("game")).toBe("done");
  });
});

describe("intoCards", () => {
  it("gives a card to those that want one and lets the others share", () => {
    const item = (id: string, card = false) => ({ id, card }) as ControlItem;
    const cards = intoCards([item("a", true), item("b"), item("c"), item("d", true), item("e")]);
    expect(cards.map((c) => c.map((i) => i.id).join(""))).toEqual(["a", "bc", "d", "e"]);
    expect(intoCards([])).toEqual([]);
  });
});
