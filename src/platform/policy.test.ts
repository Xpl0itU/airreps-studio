import { describe, expect, it } from "vitest";
import { describeViolation } from "./policy";

const violation = (effectiveDirective: string, blockedURI: string, sourceFile = "") =>
  describeViolation({ effectiveDirective, blockedURI, sourceFile });

describe("describeViolation", () => {
  it("names the rule and the host, not the whole address", () => {
    expect(violation("connect-src", "https://example.com/check?serial=ABC123")).toBe("connect-src example.com");
    expect(violation("script-src-elem", "inline")).toBe("script-src-elem inline");
    expect(violation("img-src", "data")).toBe("img-src data");
  });

  it("leaves out what a browser extension did", () => {
    expect(violation("script-src-elem", "chrome-extension://abc/inject.js")).toBeNull();
    expect(violation("style-src-elem", "inline", "moz-extension")).toBeNull();
  });
});
