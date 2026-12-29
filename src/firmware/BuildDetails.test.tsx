import { renderToStaticMarkup } from "react-dom/server";
import { describe, expect, it, vi } from "vitest";
import { I18nProvider } from "../i18n";
import { CUSTOM_FIRMWARE_ENTRIES } from "../lib/customFirmware";
import { COMMUNITY_FIRMWARES } from "../lib/models";
import { confirmedOnIos } from "../help/iosPairing";
import { BuildDetails } from "./BuildDetails";

vi.mock("../session", () => ({ useSession: () => ({ toast: () => {} }) }));

const text = (html: string) => html.replaceAll("&#x27;", "'").replaceAll("&amp;", "&");
const details = (build: Parameters<typeof BuildDetails>[0]["build"]) =>
  text(
    renderToStaticMarkup(
      <I18nProvider initialLocale="en">
        <BuildDetails build={build} />
      </I18nProvider>,
    ),
  );

describe("the details of a build", () => {
  it("open for every custom build, with its own notes and its build audit", () => {
    // The custom builds are generated from the manifest and have no entry in
    // buildNotes.ts; their details used to throw on exactly that and take the
    // page down. They carry their notes and features on the entry instead.
    expect(CUSTOM_FIRMWARE_ENTRIES.length).toBeGreaterThan(0);
    for (const build of CUSTOM_FIRMWARE_ENTRIES) {
      const html = details(build);
      expect(html, build.id).toContain("whole-segment source build");
      expect(html, build.id).toContain("MagicPairing iCloud Connect");
      expect(html, build.id).toContain("Build audit");
      expect(html, build.id).toContain("Package SHA-256");
    }
  });

  it("still open for a catalog build, with the notes written for it", () => {
    const ultra = COMMUNITY_FIRMWARES.find((f) => f.id === "s865-865.10-ultra")!;
    const html = details(ultra);
    expect(html).toContain("ULTRA v1.7.0 for Pro 3 V7 TB");
    expect(html).not.toContain("Build audit");
  });

  it("name no confirmed iOS version for a custom build instead of throwing", () => {
    for (const build of CUSTOM_FIRMWARE_ENTRIES) {
      expect(confirmedOnIos(build), build.id).toBeNull();
    }
  });
});
