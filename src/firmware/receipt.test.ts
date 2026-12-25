import { describe, expect, it } from "vitest";
import { expectedVersion, judgeUpdate } from "./receipt";

describe("what the reported version proves about an update", () => {
  it("expects the number the earbuds will really show", () => {
    expect(expectedVersion("V310.1.865.10.ULTRA.v1.7.0", false)).toBe("V310.1.865.10.ULTRA.v1.7.0");
    // Older chips leave out everything behind the number.
    expect(expectedVersion("V310.6.505.190.ULTRA_L", false)).toBe("31.6.505.190");
    expect(expectedVersion("V310.1.865.10.ULTRA", true)).toBeNull();
    expect(expectedVersion(null, false)).toBeNull();
  });

  const before = "V310.1.865.8";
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
