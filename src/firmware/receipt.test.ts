import { describe, expect, it } from "vitest";
import { expectedVersion, judgeUpdate } from "./receipt";

describe("what the reported version proves about an update", () => {
  const before = "V310.1.865.8";

  it("expects the number the earbuds will really show", () => {
    expect(expectedVersion("V310.1.865.10.ULTRA.v1.7.0", false, before)).toBe("V310.1.865.10.ULTRA.v1.7.0");
    // Older chips leave out everything behind the number.
    expect(expectedVersion("V310.6.505.190.ULTRA_L", false, before)).toBe("31.6.505.190");
    expect(expectedVersion(null, false, before)).toBeNull();
  });

  it("expects no number of an official package that names none", () => {
    // What AB156x and HR packages of the maker have in place of a version.
    const expected = expectedVersion("version_string", false, "31.6.505.153");
    expect(expected).toBeNull();
    expect(judgeUpdate({ before: "31.6.505.153", after: "31.6.505.190", expected })).toBe("changed");
    expect(judgeUpdate({ before: "V152.6.20.126", after: "V152.6.20.126", expected })).toBe("same-number");
  });

  it("does not take another pair for the one that got a sound pack", () => {
    // Sounds leave the number alone, so another number is from other earbuds.
    const expected = expectedVersion("V310.1.865.10.ULTRA", true, before);
    expect(judgeUpdate({ before, after: before, expected })).toBe("same-number");
    expect(judgeUpdate({ before, after: "V310.1.865.10", expected })).toBe("other");
    expect(judgeUpdate({ before: null, after: before, expected: expectedVersion("V310.1.865.10", true, null) })).toBe("unread");
  });

  const ultra = "V310.1.865.10.ULTRA.v1.7.0";
  it.each([
    ["confirmed", { before, after: ultra, expected: ultra }],
    ["confirmed", { before: null, after: ultra, expected: ultra }],
    ["old", { before, after: before, expected: ultra }],
    ["other", { before, after: "V310.1.705.59", expected: ultra }],
    // The same number before and after proves nothing, even when it is the expected one.
    ["same-number", { before: "31.6.505.190", after: "31.6.505.190", expected: "V310.6.505.190" }],
    ["same-number", { before, after: before, expected: null }],
    ["changed", { before: "261118", after: "261212", expected: null }],
    ["unread", { before, after: null, expected: ultra }],
    // Nothing to compare with: a number alone is no news.
    ["unread", { before: null, after: "261212", expected: null }],
    // What is stored on the earbuds counts more than any number.
    ["confirmed", { before: "31.6.505.190", after: "31.6.505.190", expected: "V310.6.505.190", matches: true }],
    ["same-number", { before: "31.6.505.190", after: "31.6.505.190", expected: "V310.6.505.190", matches: false }],
  ] as const)("%s", (verdict, versions) => expect(judgeUpdate(versions)).toBe(verdict));
});
