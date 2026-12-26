import { afterEach, describe, expect, it, vi } from "vitest";
import { placeSearch, readPlace, scrollBack } from "./navigation";

describe("places in the address bar", () => {
  it("reads a section and a page inside it", () => {
    expect(readPlace("?tab=eq")).toEqual({ tab: "eq", section: null });
    expect(readPlace("?demo=tb&tab=controls&section=touch")).toEqual({ tab: "controls", section: "touch" });
    expect(readPlace("?tab=lab")).toEqual({ tab: "lab", section: null });
    expect(readPlace("?section=connect")).toEqual({ tab: "home", section: "connect" });
  });

  it("ignores places that don't exist", () => {
    expect(readPlace("")).toBeNull();
    expect(readPlace("?tab=nope")).toBeNull();
    expect(readPlace("?tab=controls&section=<b>")).toEqual({ tab: "controls", section: null });
  });

  it("keeps the other keys and round-trips", () => {
    const place = { tab: "controls", section: "noise" } as const;
    const search = placeSearch(place, "?demo&tab=eq");
    expect(search).toBe("?demo&tab=controls&section=noise");
    expect(readPlace(search)).toEqual(place);
    expect(placeSearch({ tab: "home", section: null }, "?tab=eq&section=x")).toBe("");
    expect(placeSearch({ tab: "home", section: "connect" }, "?tab=help")).toBe("?section=connect");
  });
});

describe("going back to where somebody was", () => {
  afterEach(() => vi.unstubAllGlobals());

  /** A page 560 px high in the window, `height` px in all, drawn frame by frame. */
  function page(height: number) {
    const frames: Array<() => void> = [];
    const root = { scrollHeight: height };
    const view = {
      innerHeight: 560,
      scrollY: 0,
      scrollTo: ({ top }: { top: number }) => void (view.scrollY = Math.min(top, root.scrollHeight - 560)),
    };
    vi.stubGlobal("window", view);
    vi.stubGlobal("document", { documentElement: root });
    vi.stubGlobal("requestAnimationFrame", (f: () => void) => frames.push(f));
    const draw = (n: number) => {
      for (let i = 0; i < n; i++) frames.splice(0).forEach((f) => f());
    };
    return { root, view, draw, waiting: () => frames.length };
  }

  it("waits until the page is as tall as it was", () => {
    const { root, view, draw, waiting } = page(700);
    scrollBack(400);
    draw(6);
    expect(view.scrollY).toBe(140);
    root.scrollHeight = 1500;
    draw(1);
    expect(view.scrollY).toBe(400);
    expect(waiting()).toBe(0);
  });

  it("leaves people alone who scroll by hand in the meantime", () => {
    const { root, view, draw, waiting } = page(700);
    scrollBack(400);
    draw(6);
    view.scrollY = 20;
    root.scrollHeight = 1500;
    draw(3);
    expect(view.scrollY).toBe(20);
    expect(waiting()).toBe(0);
  });
});
