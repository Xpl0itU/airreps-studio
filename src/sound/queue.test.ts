import { describe, expect, it } from "vitest";
import { latestOnly } from "./queue";

describe("sending curves one at a time", () => {
  it("skips the ones that were overtaken, and always sends the last", async () => {
    const queue = latestOnly();
    const sent: number[] = [];
    let running = 0;
    const send = (n: number) =>
      queue.run(async () => {
        expect(++running).toBe(1);
        await new Promise((r) => setTimeout(r, 5));
        sent.push(n);
        running--;
      });
    await Promise.all([1, 2, 3, 4].map(send));
    await queue.settled();
    expect(sent.at(-1)).toBe(4);
    expect(sent.length).toBeLessThan(4);
  });

  it("goes on after an error", async () => {
    const queue = latestOnly();
    const sent: string[] = [];
    await queue.run(async () => Promise.reject(new Error("link lost"))).catch(() => {});
    await queue.run(async () => void sent.push("next"));
    expect(sent).toEqual(["next"]);
  });
});
