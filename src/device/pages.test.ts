import { describe, expect, it, vi } from "vitest";
import { demoSession } from "../testing/demoSession";
import { tigerBuilderDemo } from "../testing/demo";
import { iphoneGaps } from "./capabilities";
import { devicePageGroups, readDevicePage } from "./pages";

vi.mock("../session", () => ({}));

describe("the pages in Device", () => {
  it("lists only what the pair can do", async () => {
    const pages = async (chipset: Parameters<typeof demoSession>[0]) =>
      devicePageGroups((await demoSession(chipset)).session).flat();
    expect(await pages("yfy")).toEqual([
      "name", "serial", "iphone", "check", "backup", "battery", "card", "supports", "details",
    ]);
    const others = ["name", "serial", "check", "battery", "card", "supports", "details"];
    expect(await pages("huilian")).toEqual(others);
    expect(await pages("hr")).toEqual(others);
    // Bluetrum earbuds tell no name, serial number or battery level.
    expect(await pages("bluetrum")).toEqual(["check", "card", "supports", "details"]);
  });

  it("opens the list for an address this pair has no page for", async () => {
    const { session } = await demoSession("huilian");
    expect(readDevicePage(session, "serial")).toBe("serial");
    for (const section of ["iphone", "backup", "nope", null]) expect(readDevicePage(session, section)).toBeNull();
  });
});

describe("iPhone features the earbuds don't have", () => {
  it("are named only for the boards they were looked for on, and as sure as that is", async () => {
    const tigerBuilder = async (profile: Parameters<typeof tigerBuilderDemo>[0]) => iphoneGaps((await tigerBuilderDemo(profile)).session);
    for (const v of ["705.59", "705.59-ultra"] as const) {
      const known = (await tigerBuilder(v))!;
      expect(known.about).toBe("device.supports.iphoneNone");
      expect(known.gaps.every((gap) => gap.why)).toBe(true);
    }
    // Only looks the same: no reason was read there. Studio's own fit test is there either way.
    for (const v of ["865.8", "865.10-ultra"] as const) {
      const likely = (await tigerBuilder(v))!;
      expect(likely.about).toBe("device.supports.iphoneLikelyNone");
      expect(likely.gaps).toHaveLength(4);
      expect(likely.gaps.flatMap((gap) => gap.why ?? [])).toEqual(["device.supports.tipsOther"]);
    }
    expect(await tigerBuilder("505.190")).toBeNull();
    for (const chipset of ["huilian", "hr", "bluetrum"] as const) expect(iphoneGaps((await demoSession(chipset)).session)).toBeNull();
  });
});
