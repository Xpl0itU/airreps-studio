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
  identityWriteGate,
  nvkeyCautionKey,
  nvkeyWriteOutcome,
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

describe("Lab NVKEY inspector: identity keys 0xFB00–0xFB24", () => {
  it("cautions on every identity key and only those", () => {
    for (const key of [0xfb00, 0xfb01, 0xfb17, 0xfb24]) {
      expect(nvkeyCautionKey(key), key.toString(16)).toBe("lab.identityKeyNotice");
    }
    expect(nvkeyCautionKey(0xfaff)).toBeNull();
    expect(nvkeyCautionKey(0xfb25)).toBeNull();
    expect(MESSAGES.en["lab.identityKeyNotice"]).toMatch(/0xFB00–0xFB24.*Relay.*off.*typed/);
    expect(MESSAGES.zh["lab.identityKeyNotice"]).toMatch(/0xFB00–0xFB24/);
  });

  it("needs a read first, and the key typed out when the length changes", () => {
    const serialRead = { key: 0xfb01, length: 10 };
    // The community report: a 1-byte value written to the 10-byte serial.
    expect(identityWriteGate({ key: 0xfb01, lastRead: null, newLength: 1, typed: "" })).toEqual({
      needsRead: true,
      needsTyped: false,
      cleared: false,
    });
    expect(
      identityWriteGate({ key: 0xfb01, lastRead: { key: 0xfc06, length: 10 }, newLength: 10, typed: "" })
        .needsRead,
    ).toBe(true);
    expect(identityWriteGate({ key: 0xfb01, lastRead: serialRead, newLength: 1, typed: "" })).toEqual({
      needsRead: false,
      needsTyped: true,
      cleared: false,
    });
    expect(identityWriteGate({ key: 0xfb01, lastRead: serialRead, newLength: 1, typed: "0xfb00" }).cleared).toBe(false);
    for (const typed of ["0xFB01", "fb01", " FB01 "]) {
      expect(identityWriteGate({ key: 0xfb01, lastRead: serialRead, newLength: 1, typed }).cleared, typed).toBe(true);
    }
    // Same length: the usual two-step confirmation is enough.
    expect(identityWriteGate({ key: 0xfb01, lastRead: serialRead, newLength: 10, typed: "" }).cleared).toBe(true);
    // Other keys are not gated.
    expect(identityWriteGate({ key: 0xf204, lastRead: null, newLength: 1, typed: "" }).cleared).toBe(true);
  });

  it("only says the partner was written when it reads back the value", () => {
    expect(nvkeyWriteOutcome("verified")).toEqual({ tone: "success", body: "lab.relayedPartner" });
    expect(nvkeyWriteOutcome("not-relayed").body).toBe("lab.primaryOnly");
    for (const p of ["no-partner", "mismatch", "unreadable", "relay-failed"] as const) {
      const o = nvkeyWriteOutcome(p);
      expect(o.tone, p).toBe("warning");
      expect(o.body, p).not.toBe("lab.relayedPartner");
      expect(MESSAGES.zh[o.body], p).toBeTruthy();
    }
  });
});

describe("Lab Firmware Dumper dual-cup H25 controls", () => {
  it.each(["en", "zh"] as const)(
    "shows Left/Right chip selectors for H25 and keeps non-H25 single-chip in %s",
    (locale) => {
      const prevSession = state.session;
      try {
        (state as { session: unknown }).session = {
          id: "h25-session",
          chipset: "yfy",
          info: {
            fotaCompany: "H25_cc ultra max",
            fotaModule: "AB1562AE",
            firmwareVersion: "V310.6.25.13",
            sdkVersion: "",
            buildInfo: [],
            peer: null,
          },
          race: {
            getAudioChannel: async () => null,
          },
          settings: {
            extendedFlagsRaw: 0,
          },
        };
        const h25Html = renderToStaticMarkup(
          <I18nProvider initialLocale={locale}>
            <LabTab />
          </I18nProvider>,
        );
        expect(h25Html).toContain(MESSAGES[locale]["lab.dumpSidesTitle"]);
        expect(h25Html).toContain(MESSAGES[locale]["lab.dumpSideLeft"]);
        expect(h25Html).toContain(MESSAGES[locale]["lab.dumpSideRight"]);
        expect(h25Html).toContain(MESSAGES[locale]["lab.dumpSideChecking"]);

        (state as { session: unknown }).session = {
          id: "s865-session",
          chipset: "yfy",
          info: {
            fotaCompany: "S865",
            fotaModule: "AB1571AM",
            firmwareVersion: "V310.1.865.10",
            sdkVersion: "",
            buildInfo: [],
            peer: { type: 5, id: 6 },
          },
          race: {
            getAudioChannel: async () => "left",
          },
          settings: {
            extendedFlagsRaw: 0,
          },
        };
        const s865Html = renderToStaticMarkup(
          <I18nProvider initialLocale={locale}>
            <LabTab />
          </I18nProvider>,
        );
        expect(s865Html).not.toContain(MESSAGES[locale]["lab.dumpSidesTitle"]);
      } finally {
        (state as { session: unknown }).session = prevSession;
      }
    },
  );
});
