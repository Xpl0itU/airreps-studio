import { describe, expect, it } from "vitest";
import { placeFiles, sidesSay } from "./sides";

type Hint = "left" | "right" | null;
const file = (sideHint: Hint, name = "") => ({ sideHint, name });
const say = (left: Hint, right: Hint) => sidesSay(file(left), file(right));

describe("two files for two earbuds", () => {
  it("only counts as clear when each file names its own side", () => {
    expect(say("left", "right")).toBe("fits");
    expect(say(null, null)).toBe("unclear");
    expect(say("left", null)).toBe("unclear");
    expect(say(null, "right")).toBe("unclear");
    expect(say("left", "left")).toBe("unclear");
    expect(say("right", "right")).toBe("unclear");
  });

  it("notices one that says the other side", () => {
    expect(say("right", "left")).toBe("swapped");
    expect(say("right", null)).toBe("swapped");
    expect(say(null, "left")).toBe("swapped");
  });

  it("are put where they belong as far as they say so, whichever was picked first", () => {
    const names = (a: Hint, b: Hint) => {
      const { left, right } = placeFiles(file(a, "first"), file(b, "second"));
      return [left.name, right.name];
    };
    expect(names("left", "right")).toEqual(["first", "second"]);
    expect(names("right", "left")).toEqual(["second", "first"]);
    expect(names("right", null)).toEqual(["second", "first"]);
    expect(names(null, "left")).toEqual(["second", "first"]);
    expect(names("left", null)).toEqual(["first", "second"]);
    expect(names(null, null)).toEqual(["first", "second"]);
  });
});
