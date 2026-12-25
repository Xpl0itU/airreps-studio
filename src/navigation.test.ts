import { describe, expect, it } from "vitest";
import { placeSearch, readPlace } from "./navigation";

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
