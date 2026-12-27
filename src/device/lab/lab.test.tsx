import { renderToStaticMarkup } from "react-dom/server";
import { afterEach, describe, expect, it, vi } from "vitest";
import { I18nProvider, type Locale } from "../../i18n";
import { RaceClient } from "../../lib/race";
import { DemoTransport } from "../../lib/demo/airoha";
import { DUMP_PRESETS, DUMP_PRESETS_AB1562F, FlashDumpError } from "../../lib/dumper";
import { YFY_NVKEY } from "../../lib/yfy";
import { reportLog } from "../../report/sessionLog";
import type { LogEntry, YfySession } from "../../session";
import { LabTab } from "../../tabs/LabTab";
import { MESSAGES } from "../../testing/messages";
import { CustomDumpRangeFields } from "./CustomDumpRangeFields";
import { buildPartialDumpFilename, customDumpPresetId, dumpRegionText, formatHexLength, formatHexStart } from "./dumpFiles";
import { buildInterruptedDumpState, cancelDump, clearDump, currentDump, runDump } from "./dumpJob";
import { DumpOutcomeNotice } from "./DumpOutcomeNotice";
import { filledUp, identityWriteGate, lengthNeeded, nvkeyCautionKey, nvkeyWriteOutcome } from "./nvkey";
import { PacketConsole } from "./PacketConsole";

const state = vi.hoisted(() => ({
  session: null as unknown,
  pending: {},
  logs: [] as LogEntry[],
  act: async () => undefined,
  toast: () => {},
  clearLogs: () => {},
  setTab: () => {},
}));
vi.mock("../../session", () => ({
  useSession: () => state,
  asYfy: (s: unknown) => s,
}));

let nextId = 1;
/** Only what the Lab reads. */
function pair(info: Partial<YfySession["info"]>, race: unknown = { getAudioChannel: async () => null }): YfySession {
  return {
    id: nextId++,
    chipset: "yfy",
    info: { sdkVersion: "", buildInfo: [], peer: null, ...info },
    race,
    settings: { extendedFlagsRaw: 0 },
  } as unknown as YfySession;
}

const H25 = { fotaCompany: "H25_cc ultra max", fotaModule: "AB1562AE", firmwareVersion: "V310.6.25.13" };
const S865 = { fotaCompany: "S865", fotaModule: "AB1571AM", firmwareVersion: "V310.1.865.10" };
const S52 = { fotaCompany: "S52", fotaModule: "AB1562F_R", firmwareVersion: "130.6.52.128" };

function lab(locale: Locale, session: YfySession | null): string {
  state.session = session;
  return renderToStaticMarkup(
    <I18nProvider initialLocale={locale}>
      <LabTab />
    </I18nProvider>,
  );
}

afterEach(() => {
  state.session = null;
  clearDump();
});

describe("Lab tab NVKEY 0xF204", () => {
  it.each(["en", "zh"] as const)(
    "labels the quick key as the AAC codec switch in %s",
    (locale) => {
      const html = lab(locale, pair(S865));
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
      /AAC codec switch.*not the setting for two devices.*use the SBC codec.*second press on the Write button/,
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
    expect(MESSAGES.en["lab.identityKeyNotice"]).toMatch(
      /0xFB00–0xFB24.*“Also write to the other earbud” starts off.*type the key/,
    );
    expect(MESSAGES.zh["lab.identityKeyNotice"]).toMatch(/0xFB00–0xFB24/);
  });

  it("needs a read first, and the key typed out when the length changes", () => {
    const serialRead = { sessionId: 1, key: 0xfb01, length: 10 };
    const gate = (over: Partial<Parameters<typeof identityWriteGate>[0]>) =>
      identityWriteGate({ sessionId: 1, key: 0xfb01, lastRead: serialRead, newLength: 1, typed: "", ...over });
    // The community report: a 1-byte value written to the 10-byte serial.
    expect(gate({ lastRead: null })).toEqual({ needsRead: true, needsTyped: false, cleared: false });
    expect(gate({ lastRead: { ...serialRead, key: 0xfc06 }, newLength: 10 }).needsRead).toBe(true);
    expect(gate({})).toEqual({ needsRead: false, needsTyped: true, cleared: false });
    expect(gate({ typed: "0xfb00" }).cleared).toBe(false);
    for (const typed of ["0xFB01", "fb01", " FB01 "]) expect(gate({ typed }).cleared, typed).toBe(true);
    // Same length: the usual two-step confirmation is enough.
    expect(gate({ newLength: 10 }).cleared).toBe(true);
    // Other keys are not gated.
    expect(gate({ key: 0xf204, lastRead: null }).cleared).toBe(true);
  });

  it("says how long a text has to be on this model, and fills it up with spaces, never with NUL", () => {
    const S705 = "V310.1.705.59";
    const text = (s: string) => new TextEncoder().encode(s);
    expect(lengthNeeded(0xfb07, text("Maker"), S705)).toBe(10);
    expect(lengthNeeded(0xfb17, text("SYNLEFT001"), S705)).toBe(12);
    expect(lengthNeeded(0xfb17, text("SYNLEFT001\0\0"), S705)).toBe(12);
    expect(lengthNeeded(0xfb17, text("SYNLEFT00001"), S705)).toBeNull();
    expect(lengthNeeded(0xfb17, text("SYNLEFT00001"), S865.firmwareVersion)).toBe(18);
    // Nothing typed yet, a value with no fixed length, and models this isn't known for.
    expect(lengthNeeded(0xfb07, new Uint8Array(0), S705)).toBeNull();
    expect(lengthNeeded(0xfb07, null, S705)).toBeNull();
    expect(lengthNeeded(0xfb00, new Uint8Array([1]), S705)).toBeNull();
    expect(lengthNeeded(0xf204, new Uint8Array([1]), S705)).toBeNull();
    expect(lengthNeeded(0xfb07, text("Maker"), "V1.0.0")).toBeNull();
    expect(lengthNeeded(0xfb07, text("Maker"), null)).toBeNull();

    expect(filledUp(text("Maker"), 10)).toEqual(text("Maker     "));
    expect(filledUp(text("SYNLEFT001\0\0"), 12)).toEqual(text("SYNLEFT001  "));
  });

  it("warns that Studio goes by the version text", () => {
    expect(nvkeyCautionKey(0xfc06)).toBe("lab.fc06Notice");
  });

  it("does not count a value read from the pair that was connected before", () => {
    const lastRead = { sessionId: 1, key: 0xfb01, length: 10 };
    const next = { key: 0xfb01, lastRead, newLength: 10, typed: "FB01" };
    expect(identityWriteGate({ ...next, sessionId: 1 }).cleared).toBe(true);
    for (const sessionId of [2, null]) {
      expect(identityWriteGate({ ...next, sessionId })).toEqual({ needsRead: true, needsTyped: false, cleared: false });
    }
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

describe("Packet console", () => {
  it("masks the serial number that was read when connecting, and leaves the rest", () => {
    const hex = (text: string) => Buffer.from(text, "ascii").toString("hex");
    const packet = (body: string): LogEntry =>
      ({ ts: 0, dir: "rx", cmd: 0x0a00, type: 0x5b, proto: "race", hex: `055b0e00000a0a00${body}` }) as LogEntry;
    reportLog.noteIdentifiers({ serials: ["ZZTEST00K7"] });
    state.logs = [packet(hex("ZZTEST00K7")), packet("0102ff")];
    const html = renderToStaticMarkup(
      <I18nProvider initialLocale="en">
        <PacketConsole view={{ filter: "all", setFilter: () => {}, frozen: null, setFrozen: () => {} }} />
      </I18nProvider>,
    );
    const spaced = (text: string) => text.replace(/(..)(?!$)/g, "$1 ");
    expect(html).not.toContain(spaced(hex("ZZTEST00")));
    expect(html).toContain(`${"xx ".repeat(8)}${spaced(hex("K7"))}`);
    expect(html).toContain("0a 00 01 02 ff");
    state.logs = [];
  });
});

describe("Firmware dumper: what it offers", () => {
  it.each(["en", "zh"] as const)("asks which cup to read on an H25 headset only, in %s", (locale) => {
    const m = MESSAGES[locale];
    const h25 = lab(locale, pair(H25));
    for (const key of ["lab.dumpSidesTitle", "lab.dumpSideLeft", "lab.dumpSideRight", "lab.dumpSideChecking"] as const) {
      expect(h25, key).toContain(m[key]);
    }
    expect(lab(locale, pair(S865))).not.toContain(m["lab.dumpSidesTitle"]);
  });

  it.each(["en", "zh"] as const)("names every region in %s, with the size of this chip", (locale) => {
    const m = MESSAGES[locale];
    for (const [info, size] of [[S52, "2 MB"], [H25, "4 MB"], [S865, "8 MB"]] as const) {
      const html = lab(locale, pair(info));
      expect(html).toContain(m["lab.dump.full"].replace("{size}", size));
      for (const key of ["lab.dump.chimes", "lab.dump.settings", "lab.dump.boot", "lab.dump.custom"] as const) {
        expect(html, key).toContain(m[key]);
      }
    }
  });

  it("offers nothing to press without TigerBuilder earbuds", () => {
    const m = MESSAGES.en;
    expect(lab("en", null)).toContain(m["lab.dumperConnectFirst"]);
    const other = lab("en", { ...pair({}), chipset: "huilian" } as unknown as YfySession);
    expect(other).toContain(m["lab.dumperNeedsYfy"]);
    expect(other).not.toContain('type="radio" name');
    expect(other).not.toContain(m["common.write"]);
  });

  it("mentions the unexplained 865.10 keys on 865.10 only", () => {
    const title = MESSAGES.en["lab.liveTransTitle"];
    expect(lab("en", pair(S865))).toContain(title);
    expect(lab("en", pair({ ...S865, firmwareVersion: "V310.1.865.8" }))).not.toContain(title);
  });

  it("formats pre-populated hex inputs and custom preset IDs cleanly", () => {
    const rofs2mb = DUMP_PRESETS_AB1562F[0];
    const rofs8mb = DUMP_PRESETS[0];
    expect(formatHexStart(rofs2mb.startAddr)).toBe("0x1A6000");
    expect(formatHexLength(rofs2mb.length)).toBe("0x5A000");
    expect(formatHexStart(rofs8mb.startAddr)).toBe("0x46F000");
    expect(formatHexLength(rofs8mb.length)).toBe("0x30000");
    expect(customDumpPresetId(rofs2mb.startAddr, rofs2mb.length)).toBe(
      "custom-0x1A6000-0x5A000",
    );
    const said = (length: number) => dumpRegionText({ startAddr: 0, length }, (key, p) => `${key} ${p?.n}`);
    expect(said(0x30000)).toBe("lab.dump.regionSec 5");
    expect(said(0x800000)).toBe("lab.dump.regionMin 4");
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
      expect(invalidHtml).toContain("256");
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
      expect(errorHtml).toContain(MESSAGES[locale]["lab.dumpPartialHint"].replace("{read}", "8").replace("{total}", "16"));
      expect(errorHtml).toContain(completedCup.fileName);
      expect(errorHtml).toContain(MESSAGES[locale]["lab.downloadAgain"]);

      const cancelledHtml = renderToStaticMarkup(
        <I18nProvider initialLocale={locale}>
          <DumpOutcomeNotice
            state={{
              phase: "cancelled",
              preset,
              partial,
            }}
            earlierPair="130.6.52.128"
            onSave={() => {}}
            onClose={() => {}}
          />
        </I18nProvider>,
      );
      expect(cancelledHtml).toContain(MESSAGES[locale]["lab.dumpCancelled"]);
      expect(cancelledHtml).toContain("data-dump-partial");
      expect(cancelledHtml).toContain(partial.file.fileName);
      expect(cancelledHtml).toContain("2.0 KB");
      expect(cancelledHtml).toContain(MESSAGES[locale]["lab.dump.earlierPair"].replace("{version}", "130.6.52.128"));
    },
  );
});

describe("Firmware dumper: a dump outlives the page it was started on", () => {
  const preset = { id: "test", label: "", description: "", startAddr: 0, length: 256 * 64 };

  const demoPair = () => pair(S865, new RaceClient(new DemoTransport()));

  it("saves a complete read and keeps it for saving again", async () => {
    const session = demoPair();
    const saved: string[] = [];
    const end = await runDump(session, preset, [{ target: "single" }], (bytes, name) => saved.push(`${name} ${bytes.length}`));
    expect(end.phase).toBe("done");
    expect(saved).toEqual(["airreps-V310.1.865.10-test-0x00000000.bin 16384"]);
    expect(currentDump()).toMatchObject({ sessionId: session.id, version: "V310.1.865.10", state: { phase: "done" } });
    clearDump();
    expect(currentDump().state.phase).toBe("idle");
  });

  it("reads the other side at its present address, not the one from the start", async () => {
    const session = demoPair();
    const now = { type: 5, id: 9 };
    vi.spyOn(session.race, "getPeerDestination").mockResolvedValue(now);
    const asked = vi.spyOn(session.race, "relayRaceFrame").mockRejectedValue(new Error("stop here"));
    await runDump(session, preset, [{ target: "left", peer: { type: 5, id: 7 } }], () => {});
    expect(asked.mock.calls[0][1]).toEqual(now);
  });

  it("keeps what was read when the owner stops it, and never saves half a file by itself", async () => {
    const session = demoPair();
    const save = vi.fn();
    const running = runDump(session, { ...preset, length: 0x800000 }, [{ target: "single" }], save);
    await vi.waitFor(() => {
      const s = currentDump().state;
      expect(s.phase === "running" && s.progress.pagesRead).toBeGreaterThan(0);
    });
    // A running read is not thrown away by closing a notice.
    clearDump();
    expect(currentDump().state.phase).toBe("running");
    cancelDump();
    const end = await running;
    expect(end.phase).toBe("cancelled");
    expect(end.phase === "cancelled" && end.partial?.file.bytes.length).toBeGreaterThan(0);
    expect(currentDump().state).toBe(end);
    expect(save).not.toHaveBeenCalled();
  });

  it("keeps what was read when the connection drops", async () => {
    const session = demoPair();
    const running = runDump(session, { ...preset, length: 0x800000 }, [{ target: "single" }], () => {});
    await vi.waitFor(() => {
      const s = currentDump().state;
      expect(s.phase === "running" && s.progress.pagesRead).toBeGreaterThan(0);
    });
    void session.race.close();
    const end = await running;
    expect(end.phase).toBe("error");
    expect(end.phase === "error" && end.partial?.pagesRead).toBeGreaterThan(0);
    // The next pair sees where it came from.
    expect(lab("en", pair(S52))).toContain(
      MESSAGES.en["lab.dump.earlierPair"].replace("{version}", "V310.1.865.10"),
    );
  });
});
