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
import { ZH } from "../i18n/zh";

/** v2 loads non-English dictionaries lazily into MESSAGES; the zh module is the same dictionary, importable directly. */
const dictFor = (locale: "en" | "zh") => (locale === "zh" ? ZH : MESSAGES.en);
import {
  DUMP_PRESETS,
  DUMP_PRESETS_AB1562F,
  FlashDumpError,
} from "../lib/dumper";
import { YFY_NVKEY } from "../lib/yfy";
import { LabTab } from "./LabTab";
import {
  BootRegionDumpButton,
  EmulatorEvidenceDumpButton,
} from "../device/lab/FirmwareDumper";
import { CustomDumpRangeFields } from "../device/lab/CustomDumpRangeFields";
import { DumpOutcomeNotice } from "../device/lab/DumpOutcomeNotice";
import { buildInterruptedDumpState } from "../device/lab/dumpJob";
import {
  buildPartialDumpFilename,
  customDumpPresetId,
  formatHexLength as formatCustomHexLength,
  formatHexStart as formatCustomHexStart,
} from "../device/lab/dumpFiles";
import {
  identityWriteGate,
  nvkeyCautionKey,
  nvkeyWriteOutcome,
} from "../device/lab/nvkey";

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
      expect(chip).toContain(dictFor(locale)["lab.qkAacCodec"]);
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
    expect(ZH["lab.f204Notice"]).toMatch(/AAC.*SBC/);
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
    expect(ZH["lab.identityKeyNotice"]).toMatch(/0xFB00–0xFB24/);
  });

  it("needs a read first, and the key typed out when the length changes", () => {
    const serialRead = { sessionId: 1, key: 0xfb01, length: 10 };
    // The community report: a 1-byte value written to the 10-byte serial.
    expect(identityWriteGate({ sessionId: 1, key: 0xfb01, lastRead: null, newLength: 1, typed: "" })).toEqual({
      needsRead: true,
      needsTyped: false,
      cleared: false,
    });
    expect(
      identityWriteGate({ sessionId: 1, key: 0xfb01, lastRead: { sessionId: 1, key: 0xfc06, length: 10 }, newLength: 10, typed: "" })
        .needsRead,
    ).toBe(true);
    expect(identityWriteGate({ sessionId: 1, key: 0xfb01, lastRead: serialRead, newLength: 1, typed: "" })).toEqual({
      needsRead: false,
      needsTyped: true,
      cleared: false,
    });
    expect(identityWriteGate({ sessionId: 1, key: 0xfb01, lastRead: serialRead, newLength: 1, typed: "0xfb00" }).cleared).toBe(false);
    for (const typed of ["0xFB01", "fb01", " FB01 "]) {
      expect(identityWriteGate({ sessionId: 1, key: 0xfb01, lastRead: serialRead, newLength: 1, typed }).cleared, typed).toBe(true);
    }
    // Same length: the usual two-step confirmation is enough.
    expect(identityWriteGate({ sessionId: 1, key: 0xfb01, lastRead: serialRead, newLength: 10, typed: "" }).cleared).toBe(true);
    // Other keys are not gated.
    expect(identityWriteGate({ sessionId: 1, key: 0xf204, lastRead: null, newLength: 1, typed: "" }).cleared).toBe(true);
  });

  it("only says the partner was written when it reads back the value", () => {
    expect(nvkeyWriteOutcome("verified")).toEqual({ tone: "success", body: "lab.relayedPartner" });
    expect(nvkeyWriteOutcome("not-relayed").body).toBe("lab.primaryOnly");
    for (const p of ["no-partner", "mismatch", "unreadable", "relay-failed"] as const) {
      const o = nvkeyWriteOutcome(p);
      expect(o.tone, p).toBe("warning");
      expect(o.body, p).not.toBe("lab.relayedPartner");
      expect(ZH[o.body], p).toBeTruthy();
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
        expect(h25Html).toContain(dictFor(locale)["lab.dumpSidesTitle"]);
        expect(h25Html).toContain(dictFor(locale)["lab.dumpSideLeft"]);
        expect(h25Html).toContain(dictFor(locale)["lab.dumpSideRight"]);
        expect(h25Html).toContain(dictFor(locale)["lab.dumpSideChecking"]);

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
        expect(s865Html).not.toContain(dictFor(locale)["lab.dumpSidesTitle"]);
      } finally {
        (state as { session: unknown }).session = prevSession;
      }
    },
  );
});

describe("Lab Firmware Dumper custom hex range and localized flash-size presets", () => {
  it.each(["en", "zh"] as const)(
    "renders the Custom option and localized full-2mb / full-4mb presets in %s",
    (locale) => {
      const prevSession = state.session;
      try {
        (state as { session: unknown }).session = {
          id: "s52-session",
          chipset: "yfy",
          info: {
            fotaCompany: "S52",
            fotaModule: "AB1562F_R",
            firmwareVersion: "130.6.52.128",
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
        const ab1562fHtml = renderToStaticMarkup(
          <I18nProvider initialLocale={locale}>
            <LabTab />
          </I18nProvider>,
        );
        expect(ab1562fHtml).toContain(dictFor(locale)["lab.dump.custom"]);
        expect(ab1562fHtml).toContain(dictFor(locale)["lab.dump.customDesc"]);
        expect(ab1562fHtml).toContain(dictFor(locale)["lab.dump.full"].replace("{size}", "2 MB"));
        expect(ab1562fHtml).toContain(dictFor(locale)["lab.dump.fullDesc"]);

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
        const ab1562Html = renderToStaticMarkup(
          <I18nProvider initialLocale={locale}>
            <LabTab />
          </I18nProvider>,
        );
        expect(ab1562Html).toContain(dictFor(locale)["lab.dump.full"].replace("{size}", "4 MB"));
        expect(ab1562Html).toContain(dictFor(locale)["lab.dump.fullDesc"]);
      } finally {
        (state as { session: unknown }).session = prevSession;
      }
    },
  );

  it("formats pre-populated hex inputs and custom preset IDs cleanly", () => {
    const rofs2mb = DUMP_PRESETS_AB1562F[0];
    const rofs8mb = DUMP_PRESETS[0];
    expect(formatCustomHexStart(rofs2mb.startAddr)).toBe("0x1A6000");
    expect(formatCustomHexLength(rofs2mb.length)).toBe("0x5A000");
    expect(formatCustomHexStart(rofs8mb.startAddr)).toBe("0x46F000");
    expect(formatCustomHexLength(rofs8mb.length)).toBe("0x30000");
    expect(customDumpPresetId(rofs2mb.startAddr, rofs2mb.length)).toBe(
      "custom-0x1A6000-0x5A000",
    );
  });

  it.each(["en", "zh"] as const)(
    "displays live summary for valid custom ranges and inline error for invalid ranges in %s",
    (locale) => {
      const validHtml = renderToStaticMarkup(
        <I18nProvider initialLocale={locale}>
          <CustomDumpRangeFields
            startText="0x1A6000"
            lengthText="0x5A000"
            onStartChange={() => {}}
            onLengthChange={() => {}}
          />
        </I18nProvider>,
      );
      expect(validHtml).toContain("data-custom-dump-summary");
      expect(validHtml).toContain("0x001A6000");
      expect(validHtml).toContain("0x001FFFFF");
      expect(validHtml).toContain("360.0 KB");
      expect(validHtml).toContain("1440");
      expect(validHtml).not.toContain("data-custom-dump-error");

      const invalidHtml = renderToStaticMarkup(
        <I18nProvider initialLocale={locale}>
          <CustomDumpRangeFields
            startText="0x1A6001"
            lengthText="0x5A000"
            onStartChange={() => {}}
            onLengthChange={() => {}}
          />
        </I18nProvider>,
      );
      expect(invalidHtml).toContain("data-custom-dump-error");
      expect(invalidHtml).toContain("256-byte");
      expect(invalidHtml).toContain('aria-invalid="true"');
      expect(invalidHtml).not.toContain("data-custom-dump-summary");
    },
  );
});

describe("Lab Firmware Dumper partial dump recovery on error and cancel", () => {
  it("tags partial filenames so they are never mistaken for complete dumps", () => {
    expect(
      buildPartialDumpFilename("airreps-130.6.52.128-full-2mb-0x00000000.bin", 512),
    ).toBe("airreps-130.6.52.128-full-2mb-0x00000000-partial-512B.bin");

    expect(
      buildPartialDumpFilename(
        "H25_cc ultra max_AB1562AE_V310.6.25.13_right_full-4mb_dump.bin",
        1024,
      ),
    ).toBe(
      "H25_cc ultra max_AB1562AE_V310.6.25.13_right_full-4mb_partial_1024B_dump.bin",
    );
  });

  it("retains partialBytes and any completed dual-cup files on error and cancel, and drops to idle only when empty", () => {
    const preset = DUMP_PRESETS_AB1562F[3];
    const completedCup = {
      bytes: new Uint8Array(512),
      fileName: "H25_AB1562AE_V310.6.25.13_left_full-4mb_dump.bin",
      target: "left" as const,
      seconds: 12,
    };

    const errWithPartial = new FlashDumpError(
      "Flash read failed at 0x200000 (status 0xFD — reached end of 2 MB flash)",
      {
        partialBytes: new Uint8Array(768),
        startAddr: 0,
        pagesRead: 3,
        pagesTotal: 8,
        failedAddr: 0x200000,
        cancelled: false,
      },
    );
    const errState = buildInterruptedDumpState({
      error: errWithPartial,
      aborted: false,
      preset,
      target: "right",
      elapsedSeconds: 4,
      completedFiles: [completedCup],
      completeFileName: "H25_AB1562AE_V310.6.25.13_right_full-4mb_dump.bin",
    });
    expect(errState.phase).toBe("error");
    if (errState.phase === "error") {
      expect(errState.files).toEqual([completedCup]);
      expect(errState.partial?.pagesRead).toBe(3);
      expect(errState.partial?.pagesTotal).toBe(8);
      expect(errState.partial?.file.fileName).toBe(
        "H25_AB1562AE_V310.6.25.13_right_full-4mb_partial_768B_dump.bin",
      );
    }

    const cancelWithPartial = new FlashDumpError("Firmware dump cancelled.", {
      partialBytes: new Uint8Array(512),
      startAddr: 0,
      pagesRead: 2,
      pagesTotal: 10,
      failedAddr: null,
      cancelled: true,
    });
    const cancelState = buildInterruptedDumpState({
      error: cancelWithPartial,
      aborted: true,
      preset,
      target: "single",
      elapsedSeconds: 2,
      completedFiles: [],
      completeFileName: "airreps-130.6.52.128-full-2mb-0x00000000.bin",
    });
    expect(cancelState.phase).toBe("cancelled");
    if (cancelState.phase === "cancelled") {
      expect(cancelState.partial?.pagesRead).toBe(2);
      expect(cancelState.partial?.pagesTotal).toBe(10);
      expect(cancelState.partial?.file.fileName).toBe(
        "airreps-130.6.52.128-full-2mb-0x00000000-partial-512B.bin",
      );
    }

    const cancelEmpty = new FlashDumpError("Firmware dump cancelled.", {
      partialBytes: null,
      startAddr: 0,
      pagesRead: 0,
      pagesTotal: 10,
      failedAddr: null,
      cancelled: true,
    });
    expect(
      buildInterruptedDumpState({
        error: cancelEmpty,
        aborted: true,
        preset,
        target: "single",
        elapsedSeconds: 0,
        completedFiles: [],
        completeFileName: "airreps-130.6.52.128-full-2mb-0x00000000.bin",
      }),
    ).toEqual({ phase: "idle" });
  });

  it.each(["en", "zh"] as const)(
    "renders Save partial dump and completed cup download buttons on both error and cancelled states in %s",
    (locale) => {
      const preset = DUMP_PRESETS_AB1562F[3];
      const completedCup = {
        bytes: new Uint8Array(1024),
        fileName: "H25_AB1562AE_V310.6.25.13_left_full-4mb_dump.bin",
        target: "left" as const,
        seconds: 15,
      };
      const partial = {
        file: {
          bytes: new Uint8Array(2048),
          fileName: "H25_AB1562AE_V310.6.25.13_right_full-4mb_partial_2048B_dump.bin",
          target: "right" as const,
          seconds: 5,
        },
        pagesRead: 8,
        pagesTotal: 16,
      };
      const partialHint = dictFor(locale)["lab.dumpPartialHint"]
        .replace("{read}", "8")
        .replace("{total}", "16");

      const errorHtml = renderToStaticMarkup(
        <I18nProvider initialLocale={locale}>
          <DumpOutcomeNotice
            state={{
              phase: "error",
              preset,
              error: new Error("Flash read failed at 0x200000"),
              files: [completedCup],
              partial,
            }}
            onSave={() => {}}
            onClose={() => {}}
          />
        </I18nProvider>,
      );
      expect(errorHtml).toContain("Flash read failed at 0x200000");
      expect(errorHtml).toContain("data-dump-partial");
      expect(errorHtml).toContain(partial.file.fileName);
      expect(errorHtml).toContain("2.0 KB");
      expect(errorHtml).toContain(partialHint);
      expect(errorHtml).toContain(completedCup.fileName);
      expect(errorHtml).toContain(dictFor(locale)["lab.downloadAgain"]);

      const cancelledHtml = renderToStaticMarkup(
        <I18nProvider initialLocale={locale}>
          <DumpOutcomeNotice
            state={{
              phase: "cancelled",
              preset,
              partial,
            }}
            onSave={() => {}}
            onClose={() => {}}
          />
        </I18nProvider>,
      );
      expect(cancelledHtml).toContain(dictFor(locale)["lab.dumpCancelled"]);
      expect(cancelledHtml).toContain("data-dump-partial");
      expect(cancelledHtml).toContain(partial.file.fileName);
      expect(cancelledHtml).toContain("2.0 KB");
      expect(cancelledHtml).toContain(partialHint);
    },
  );
});
