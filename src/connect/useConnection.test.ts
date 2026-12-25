import { describe, expect, it } from "vitest";
import { defaultBleScan } from "./useConnection";

describe("defaultBleScan", () => {
  it("filters the first device list on Android only", () => {
    expect(defaultBleScan("android")).toBe("filtered");
    for (const os of ["ios", "macos", "windows", "linux", "chromeos", "unknown"] as const) {
      expect(defaultBleScan(os), os).toBe("all");
    }
  });
});
