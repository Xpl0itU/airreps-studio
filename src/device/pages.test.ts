import { describe, expect, it, vi } from "vitest";
import { demoSession } from "../testing/demoSession";
import { canCheckSounds, devicePageGroups, readDevicePage } from "./pages";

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

  it("has the check for chimes on the one board that Studio has the sounds of", async () => {
    const { session } = await demoSession("yfy");
    const withFirmware = (firmwareVersion: string) =>
      ({ ...session, info: { ...session.info, firmwareVersion, fotaCompany: null } }) as typeof session;
    const s52 = withFirmware("130.6.52.29");
    expect(readDevicePage(s52, "chimes")).toBe("chimes");
    // The other boards that lose their sounds have others, and a pair that says nothing is no S52.
    for (const version of [25, 30, 32, 400, 410].map((board) => `130.6.${board}.3`).concat("")) {
      expect(readDevicePage(withFirmware(version), "chimes"), version).toBeNull();
    }
    expect(canCheckSounds(null)).toBe(false);
  });

  it("opens the list for an address this pair has no page for", async () => {
    const { session } = await demoSession("huilian");
    expect(readDevicePage(session, "serial")).toBe("serial");
    for (const section of ["iphone", "backup", "nope", null]) expect(readDevicePage(session, section)).toBeNull();
  });
});
