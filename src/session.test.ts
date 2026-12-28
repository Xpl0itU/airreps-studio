import { describe, expect, it } from "vitest";
import { isRestartDrop } from "./connect/restart";
import { parseDemoQuery } from "./session";

describe("isRestartDrop", () => {
  it("takes a lost connection for the restart after an update only for a minute", () => {
    const note = { build: "ULTRA", since: 1_000 };
    expect(isRestartDrop(null, 2_000)).toBe(false);
    expect(isRestartDrop(note, 20_000)).toBe(true);
    expect(isRestartDrop(note, 61_000)).toBe(false);
  });
});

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
    // Demos of test builds come and go. A saved link still opens earbuds of that model.
    expect(parseDemoQuery("?demo=705.59-t10")).toBe("705.59-ultra");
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
