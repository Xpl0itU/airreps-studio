import { describe, expect, it } from "vitest";
import { forTerminal, stripControls } from "./plainText";

describe("stripControls", () => {
  it("keeps what people type and drops what they can't see", () => {
    expect(stripControls("line one\n\tline two\r\n耳机 🎧 عربي")).toBe("line one\n\tline two\r\n耳机 🎧 عربي");
    expect(stripControls("a\u0000b\u0007c\u007Fd\u009Be")).toBe("abcde");
  });
});

describe("forTerminal", () => {
  it.each([
    ["an escape sequence", "ok\u001B[2Jgone", "ok[2Jgone"],
    ["its one-character form", "ok\u009B2Jgone", "ok2Jgone"],
    ["a return that writes over the line", "Contact: none\rContact: fake", "Contact: none\nContact: fake"],
    ["a reversed text", "photo\u202Egnp.exe", "photognp.exe"],
    ["an isolated direction", "a\u2067b\u2069c", "abc"],
  ])("defuses %s", (_label, text, expected) => {
    expect(forTerminal(text)).toBe(expected);
  });
});
