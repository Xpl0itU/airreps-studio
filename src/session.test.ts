import { describe, expect, it } from "vitest";
import { parseDemoQuery } from "./session";

describe("parseDemoQuery", () => {
  it("returns null when demo param is absent or disabled", () => {
    expect(parseDemoQuery("")).toBeNull();
    expect(parseDemoQuery("?tab=eq")).toBeNull();
    expect(parseDemoQuery("?demo=0")).toBeNull();
    expect(parseDemoQuery("?demo=false")).toBeNull();
    expect(parseDemoQuery("?demo=off")).toBeNull();
  });

  it("maps tb, 1, and bare ?demo to TigerBuilder 865.8", () => {
    expect(parseDemoQuery("?demo")).toBe("865.8");
    expect(parseDemoQuery("?demo=1")).toBe("865.8");
    expect(parseDemoQuery("?demo=tb")).toBe("865.8");
    expect(parseDemoQuery("?demo=TB")).toBe("865.8");
    expect(parseDemoQuery("?demo=865.8")).toBe("865.8");
  });

  it("supports specific TB firmware profiles, huilian, and hr", () => {
    expect(parseDemoQuery("?demo=865.10")).toBe("865.10");
    expect(parseDemoQuery("?demo=865.10-patched")).toBe("865.10-patched");
    expect(parseDemoQuery("?demo=huilian")).toBe("huilian-377h3");
    expect(parseDemoQuery("?demo=hl")).toBe("huilian-377h3");
    expect(parseDemoQuery("?demo=hr")).toBe("hr-v53");
    expect(parseDemoQuery("?demo=bullsuper")).toBe("hr-v53");
  });

  it("offers a Huilian demo whose firmware has EQ presets only", () => {
    expect(parseDemoQuery("?demo=huilian-presets-only")).toBe("huilian-presets-only");
    expect(parseDemoQuery("?demo=huilian-noeq")).toBe("huilian-presets-only");
  });
});
