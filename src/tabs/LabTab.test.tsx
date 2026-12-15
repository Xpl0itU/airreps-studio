/**
 * UI-level check for the Lab tab's dedicated dump buttons (boot region
 * and the emulator evidence bundle). The repo has no DOM test harness
 * (no jsdom / testing-library), so this is the closest existing
 * equivalent: server-render the actual exported component (its i18n
 * context has an English default, so no providers are needed) and
 * assert the label and description the maintainer reads are really in
 * the rendered output.
 */
import { renderToStaticMarkup, renderToString } from "react-dom/server";
import { describe, expect, it, vi } from "vitest";
import { I18nProvider, MESSAGES } from "../i18n";
import { YFY_NVKEY } from "../lib/yfy";
import {
  BootRegionDumpButton,
  EmulatorEvidenceDumpButton,
  LabTab,
  nvkeyCautionKey,
} from "./LabTab";

describe("BootRegionDumpButton (Lab tab)", () => {
  it("renders a button labelled for the boot region, with the FOTA-coverage description", () => {
    const html = renderToString(
      <BootRegionDumpButton disabled={false} onDump={() => {}} />,
    );
    expect(html).toContain("<button");
    expect(html).toContain("Dump boot region (0x0–0x14000)");
    expect(html).toContain("The first 80 KB of flash (0x00000–0x13FFF)");
    expect(html).toContain("FOTA packages don");
    expect(html).not.toContain("disabled");
  });

  it("renders disabled when no dump can start (no device / dump running)", () => {
    const html = renderToString(
      <BootRegionDumpButton disabled onDump={() => {}} />,
    );
    expect(html).toContain("Dump boot region (0x0–0x14000)");
    expect(html).toContain("disabled");
  });
});

describe("EmulatorEvidenceDumpButton (Lab tab)", () => {
  it("renders a button labelled for the evidence bundle, with the two-leg description", () => {
    const html = renderToString(
      <EmulatorEvidenceDumpButton disabled={false} onDump={() => {}} />,
    );
    expect(html).toContain("<button");
    expect(html).toContain("Dump emulator evidence (NVDM area + security registers)");
    expect(html).toContain("One .zip bundle: both live NVDM areas (0x408000–0x427FFF and 0x7F0000–0x7FFFFF)");
    expect(html).toContain("stock, ULTRA or custom");
    expect(html).toContain("can&#x27;t be read over the host link");
    expect(html).not.toContain("disabled");
  });

  it("renders disabled when no dump can start (no device / dump running)", () => {
    const html = renderToString(
      <EmulatorEvidenceDumpButton disabled onDump={() => {}} />,
    );
    expect(html).toContain("Dump emulator evidence (NVDM area + security registers)");
    expect(html).toContain("disabled");
  });
});


const state = vi.hoisted(() => ({
  session: null,
  pending: {},
  fotaLock: false,
  logs: [],
  act: async () => undefined,
  toast: () => {},
  clearLogs: () => {},
  setTab: () => {},
}));
vi.mock("../session", () => ({
  useSession: () => state,
  asYfy: (s: unknown) => s,
  errorMessage: (e: unknown) => String(e),
}));

describe("Lab tab NVKEY 0xF204", () => {
  it.each(["en", "zh"] as const)(
    "labels the quick key as the AAC codec switch in %s",
    (locale) => {
      const html = renderToStaticMarkup(
        <I18nProvider initialLocale={locale}>
          <LabTab />
        </I18nProvider>,
      );
      const chip = html
        .split("<button")
        .find((part) => part.includes("0xF204"));
      expect(chip).toBeDefined();
      expect(chip).toContain(MESSAGES[locale]["lab.qkAacCodec"]);
      // The old label called this key the multipoint ("EMP") switch.
      expect(html).not.toMatch(/EMP enable|一拖二开关/);
    },
  );

  it("warns about the SBC fallback while the key is selected, and only then", () => {
    expect(nvkeyCautionKey(YFY_NVKEY.AAC_ENABLE)).toBe("lab.f204Notice");
    expect(nvkeyCautionKey(0xf203)).toBeNull();
    expect(nvkeyCautionKey(null)).toBeNull();
    expect(MESSAGES.en["lab.qkAacCodec"]).toBe("AAC codec");
    expect(MESSAGES.en["lab.f204Notice"]).toMatch(
      /AAC codec switch.*not the multipoint.*drops the earbuds to the SBC codec.*two-step confirmation/,
    );
    expect(MESSAGES.zh["lab.f204Notice"]).toMatch(/AAC.*SBC/);
  });
});
