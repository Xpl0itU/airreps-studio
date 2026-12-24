import { afterEach, describe, expect, it, vi } from "vitest";
import { renderToStaticMarkup } from "react-dom/server";
import { lazyView, preloadViews, retryFailedViews } from "./lazyView";

const Hello = ({ name }: { name: string }) => <b>{name}</b>;

describe("lazyView", () => {
  afterEach(() => retryFailedViews());

  it("renders at once after a preload, without a loading state", async () => {
    const load = vi.fn(async () => Hello);
    const View = lazyView(load);
    await preloadViews();
    await preloadViews();
    expect(load).toHaveBeenCalledTimes(1);
    expect(renderToStaticMarkup(<View name="Studio" />)).toBe("<b>Studio</b>");
  });

  it("fetches again after a failure, but only when asked to", async () => {
    let online = false;
    const load = vi.fn(async () => {
      if (!online) throw new TypeError("Failed to fetch dynamically imported module");
      return Hello;
    });
    const View = lazyView(load);
    await preloadViews(); // must not reject
    expect(load).toHaveBeenCalledTimes(1);
    online = true;
    await preloadViews();
    expect(load).toHaveBeenCalledTimes(2);
    expect(renderToStaticMarkup(<View name="back" />)).toBe("<b>back</b>");
  });
});
