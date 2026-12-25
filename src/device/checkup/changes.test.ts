import { describe, expect, it, vi } from "vitest";
import { compareNoise } from "./changes";

vi.mock("../../session", () => ({}));

type Mode = "off" | "anc" | "adaptive";
/** Earbuds with a mode. A write takes until `next()` lets it through. */
function earbuds(start: Mode) {
  const state = { mode: start, wrote: [] as Mode[] };
  let ignores = false;
  const waiting: Array<() => void> = [];
  const set = (mode: Mode) =>
    new Promise<Mode>((resolve) => {
      waiting.push(() => {
        state.wrote.push(mode);
        if (!ignores) state.mode = mode;
        resolve(state.mode);
      });
    });
  return {
    state,
    set,
    ignore: (on: boolean) => {
      ignores = on;
    },
    /** Lets every write through, also the ones that follow from it. */
    async settle() {
      for (let i = 0; i < 20; i++) {
        waiting.shift()?.();
        await Promise.resolve();
        await new Promise((r) => setTimeout(r, 0));
      }
    },
  };
}
let id = 0;
const question = (buds: ReturnType<typeof earbuds>, own: Mode | null = buds.state.mode, sessionId = ++id) =>
  Object.assign(compareNoise<Mode>(sessionId, { on: "anc", off: "off", own, set: buds.set }), { sessionId });

describe("comparing noise cancelling on and off", () => {
  it("puts the owner's own mode back", async () => {
    const buds = earbuds("adaptive");
    const noise = question(buds);
    void noise.to("off");
    await buds.settle();
    expect(buds.state.mode).toBe("off");
    void noise.leave();
    await buds.settle();
    expect(buds.state).toEqual({ mode: "adaptive", wrote: ["off", "adaptive"] });
  });

  it("leaves everything alone when nothing was tried, or when the earbuds told no mode", async () => {
    const untouched = earbuds("adaptive");
    await question(untouched).leave();
    const silent = earbuds("adaptive");
    const noise = question(silent, null);
    expect(noise.restores).toBe(false);
    void noise.to("off");
    await silent.settle();
    await noise.leave();
    expect(untouched.state.wrote).toEqual([]);
    expect(silent.state.wrote).toEqual(["off"]);
  });

  it("does not count a mode the earbuds did not take", async () => {
    const buds = earbuds("adaptive");
    buds.ignore(true);
    const refused = expect(question(buds).to("off")).rejects.toMatchObject({ text: { key: "check.notTaken" } });
    await buds.settle();
    await refused;
  });

  it("puts it back even when the question is left while a switch still runs", async () => {
    const buds = earbuds("adaptive");
    const noise = question(buds);
    void noise.to("off");
    void noise.leave();
    await buds.settle();
    expect(buds.state).toEqual({ mode: "adaptive", wrote: ["off", "adaptive"] });
  });

  it("remembers the owner's mode when the question is opened again before it is back", async () => {
    const buds = earbuds("adaptive");
    const first = question(buds);
    void first.to("off");
    await buds.settle();
    void first.leave();
    // The earbuds are still off. That is the mode of the comparison, not the owner's.
    const second = question(buds, "off", first.sessionId);
    void second.to("on");
    await buds.settle();
    expect(buds.state.mode).toBe("anc");
    void second.leave();
    await buds.settle();
    expect(buds.state.mode).toBe("adaptive");
  });

  it("says so when the way back fails, and starts afresh after that", async () => {
    const buds = earbuds("adaptive");
    const noise = question(buds);
    void noise.to("off");
    await buds.settle();
    buds.ignore(true);
    const failed = expect(noise.leave()).rejects.toMatchObject({ text: { key: "check.notTaken" } });
    await buds.settle();
    await failed;
    // The owner is asked to choose again, and that choice counts from then on.
    buds.ignore(false);
    const next = question(buds, "anc", noise.sessionId);
    void next.to("off");
    void next.leave();
    await buds.settle();
    expect(buds.state.mode).toBe("anc");
  });
});
