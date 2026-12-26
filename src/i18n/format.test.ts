import { describe, expect, it } from "vitest";
import { fill } from "./format";

describe("filling a text", () => {
  const text = "“{name}” was saved. You can keep {max}.";

  it("shows a name as it is, whatever it contains", () => {
    for (const name of ["Cash$$", "A$&B", "x$'y", "x$`y", "$1", "{max}", "{name}"]) {
      expect(fill(text, { name, max: 50 })).toBe(`“${name}” was saved. You can keep 50.`);
    }
  });

  it("fills a placeholder everywhere, and leaves one alone that has no value", () => {
    expect(fill("{a} and {a}, {b}", { a: 0 })).toBe("0 and 0, {b}");
    expect(fill(text)).toBe(text);
  });
});
