import { renderToStaticMarkup } from "react-dom/server";
import { describe, expect, it, vi } from "vitest";
import { I18nProvider } from "../i18n";
import { HrFotaCard } from "../components/HrFotaCard";
import { HuilianFotaCard } from "../components/HuilianFotaCard";
import { COMMUNITY_FIRMWARES } from "../lib/models";
import { FirmwareTab } from "./FirmwareTab";

const state = vi.hoisted(() => ({ session: {}, pending: {}, fotaLock: false }));
vi.mock("../session", () => ({ useSession: () => state }));

describe("firmware catalog during an update", () => {
  it.each([
    { chipset: "huilian", info: { productModel: "H2S Ultra", chipModel: "377H3" } },
    { chipset: "hr", info: { otaVersion: "A5G_BY_G23_M03_EQ2", chipModel: "AB1562AE" } },
  ])("locks package loading for $chipset until the update finishes", (session) => {
    state.session = session;
    const loadButtons = (locked: boolean) => {
      state.fotaLock = locked;
      const html = renderToStaticMarkup(
        <I18nProvider initialLocale="en">
          <FirmwareTab />
        </I18nProvider>,
      );
      return html.split("<button").slice(1)
        .map((part) => part.split("</button>")[0])
        .filter((button) => button.includes("Load &amp; Verify Directly"));
    };
    const available = loadButtons(false);
    expect(available.length).toBeGreaterThan(0);
    expect(available.every((button) => !button.includes('disabled=""'))).toBe(true);
    const locked = loadButtons(true);
    expect(locked).toHaveLength(available.length);
    expect(locked.every((button) => button.includes('disabled=""'))).toBe(true);
  });

  it.each([
    { chipset: "hr", Card: HrFotaCard },
    { chipset: "huilian", Card: HuilianFotaCard },
  ])("blocks acknowledgement before the $chipset catalog effect runs", ({ chipset, Card }) => {
    state.session = { chipset, info: {} };
    state.fotaLock = false;
    const entry = COMMUNITY_FIRMWARES.find((fw) =>
      chipset === "hr" ? fw.hrDeviceType : fw.huilianProductMode,
    )!;
    const pkg = { entry, loadedAt: 1, bytes: new Uint8Array(), fileName: "test" };
    const html = renderToStaticMarkup(
      <I18nProvider initialLocale="en">
        <Card catalogPackage={pkg} />
      </I18nProvider>,
    );
    const checkboxes = html.match(/<input type="checkbox"[^>]*>/g);
    expect(checkboxes?.at(-1)).toContain('disabled=""');
  });

  it("shows an unread HR battery level as a blocker, not as a pass", () => {
    state.fotaLock = false;
    const render = (info: Record<string, unknown>) => {
      state.session = { chipset: "hr", info };
      return renderToStaticMarkup(
        <I18nProvider initialLocale="en">
          <HrFotaCard />
        </I18nProvider>,
      );
    };
    const blocked = "Flashing stays blocked until both buds report it.";
    expect(render({})).toContain(blocked);
    // One bud reporting is still not enough.
    expect(render({ batteryLeft: 80 })).toContain(blocked);
    const both = render({ batteryLeft: 80, batteryRight: 75 });
    expect(both).not.toContain(blocked);
    expect(both).toContain("L 80% · R 75%");
  });

  it("warns that buds charging in the case will drop the update", () => {
    state.fotaLock = false;
    const render = (left: boolean | null, right: boolean | null) => {
      state.session = {
        id: 1,
        chipset: "yfy",
        kind: "webserial",
        race: {},
        settings: {},
        info: {
          firmwareVersion: "31.6.505.68",
          buildInfo: [],
          peer: {},
          batteryLeft: 100,
          batteryRight: 100,
          batteryAgent: 100,
          batteryPartner: 100,
          batteryUpdatedAt: 1,
          batterySource: "event",
          batteryCharging: { left, right, case: false },
        },
      };
      return renderToStaticMarkup(
        <I18nProvider initialLocale="en">
          <FirmwareTab />
        </I18nProvider>,
      );
    };
    const warning = "still charging in the case";
    // AR-BKR8ST: both buds in the case, link up, every update cut off by the lid.
    expect(render(true, true)).toContain(warning);
    expect(render(true, false)).toContain(warning);
    expect(render(false, false)).not.toContain(warning);
    expect(render(null, null)).not.toContain(warning);
  });

  it("points an H230 Max on an older version at the manufacturer's iOS update", () => {
    state.fotaLock = false;
    const render = (firmwareVersion: string, fotaCompany: string) => {
      state.session = {
        id: 1,
        chipset: "yfy",
        kind: "webserial",
        race: {},
        settings: { isAirPodsMax: true },
        info: {
          firmwareVersion,
          fotaCompany,
          fotaModule: "AB1561M",
          buildInfo: [],
          batteryAgent: 100,
          batteryCharging: { left: null, right: null, case: null },
        },
      };
      return renderToStaticMarkup(
        <I18nProvider initialLocale="en">
          <FirmwareTab />
        </I18nProvider>,
      );
    };
    const hint = "152.6.230.5 adds support for newer iOS versions";
    expect(render("152.6.230.1", "H230_cc pro max")).toContain(hint);
    expect(render("152.6.230.4", "H230_cc pro max")).toContain(hint);
    // Already there, or another board: that file is not for them.
    expect(render("152.6.230.5", "H230_cc pro max")).not.toContain(hint);
    expect(render("152.6.23.43", "H23_cc pro max")).not.toContain(hint);
    expect(render("152.6.22.31", "H22_cc pro max")).not.toContain(hint);
  });
});
