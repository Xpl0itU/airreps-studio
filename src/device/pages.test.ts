import { describe, expect, it, vi } from "vitest";
import { demoSession } from "../testing/demoSession";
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
