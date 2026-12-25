import { afterEach, beforeEach, describe, expect, it, vi } from "vitest";
import { renderToStaticMarkup } from "react-dom/server";
import { lazyView, preloadViews, retryFailedViews } from "./lazyView";
import { fetchPart } from "./platform/fetchPart";

const Hello = ({ name }: { name: string }) => <b>{name}</b>;
const MISSING = "Failed to fetch dynamically imported module: https://studio.example/assets/Tab-1.js";

describe("lazyView", () => {
  let online = true;
  const loadHello = () =>
    vi.fn(async () => {
      if (!online) throw new TypeError(MISSING);
      return Hello;
    });
  const refetch = vi.fn(async () => {});

  beforeEach(() => {
    online = true;
    refetch.mockClear();
    vi.useFakeTimers();
    vi.stubGlobal("studioBoot", { refetch });
  });
  afterEach(() => {
    vi.useRealTimers();
    vi.unstubAllGlobals();
    retryFailedViews();
  });
  const finish = async (job: Promise<unknown>) => {
    await vi.runAllTimersAsync();
    return job;
  };

  it("renders at once after a preload, without a loading state", async () => {
    const load = loadHello();
    const View = lazyView(load);
    await finish(preloadViews());
    await finish(preloadViews());
    expect(load).toHaveBeenCalledTimes(1);
    expect(renderToStaticMarkup(<View name="Studio" />)).toBe("<b>Studio</b>");
  });

  it("tries again by itself after 1 and 4 seconds, past a wrong answer in the browser's cache", async () => {
    online = false;
    const load = loadHello();
    const job = fetchPart(load);
    await vi.advanceTimersByTimeAsync(900);
    expect(load).toHaveBeenCalledTimes(1);
    await vi.advanceTimersByTimeAsync(200);
    expect(load).toHaveBeenCalledTimes(2);
    expect(refetch).toHaveBeenCalledWith(["https://studio.example/assets/Tab-1.js"]);
    online = true;
    await vi.advanceTimersByTimeAsync(4000);
    expect(await job).toBe(Hello);
  });

  it("fetches again after giving up, but only when asked to", async () => {
    online = false;
    const load = loadHello();
    const View = lazyView(load);
    await finish(preloadViews()); // must not reject
    expect(load).toHaveBeenCalledTimes(3);
    online = true;
    await finish(preloadViews());
    expect(load).toHaveBeenCalledTimes(4);
    expect(renderToStaticMarkup(<View name="back" />)).toBe("<b>back</b>");
  });

  it("holds back a view that needs all others until they are in memory", async () => {
    const ready = vi.fn();
    const rest = loadHello();
    lazyView(rest);
    const all = vi.fn(async () => Hello);
    const Firmware = lazyView(all, { needsAll: true });
    online = false;
    const failed = preloadViews().then(ready);
    await finish(failed);
    expect(all).toHaveBeenCalled();
    // Its own file is here, but another one is not: it must not render.
    expect(() => renderToStaticMarkup(<Firmware name="x" />)).toThrow();
    online = true;
    await finish(preloadViews());
    expect(renderToStaticMarkup(<Firmware name="x" />)).toBe("<b>x</b>");
  });
});
