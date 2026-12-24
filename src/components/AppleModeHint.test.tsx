import { renderToStaticMarkup } from "react-dom/server";
import { beforeEach, describe, expect, it, vi } from "vitest";
import { I18nProvider } from "../i18n";
import { MESSAGES } from "../testing/messages";
import { RaceClient } from "../lib/race";
import { DemoTransport } from "../lib/transport";
import { YfyDevice } from "../lib/yfy";
import { AppleModeHint } from "./AppleModeHint";

const state = vi.hoisted(() => ({
  session: null as unknown,
  fotaLock: false,
  setTab: () => {},
  dismissed: false,
}));
vi.mock("../session", () => ({
  useSession: () => state,
  asYfy: (s: unknown) => s,
  errorMessage: (e: unknown) => String(e),
}));
vi.mock("../appleModeHintStore", () => ({
  useAppleModeHintDismissed: () => state.dismissed,
  dismissAppleModeHint: () => {},
}));

const S705 = "V310.1.705.59.ULTRA.v1.7.0";
const connect = (firmwareVersion: string, appleModeOff: boolean | undefined) => {
  state.session = {
    id: 1,
    kind: "demo",
    chipset: "yfy",
    info: { compatible: true, firmwareVersion, sdkVersion: null, buildInfo: [], modelNumber: null, appleModeOff },
    settings: { isAirPodsMax: false },
  };
};
const shown = (locale: "en" | "zh" = "en") => {
  const html = renderToStaticMarkup(
    <I18nProvider initialLocale={locale}>
      <AppleModeHint />
    </I18nProvider>,
  );
  if (html) expect(html).toContain(MESSAGES[locale]["appleModeHint.title"]);
  return html !== "";
};

describe("hint that Apple mode is off", () => {
  beforeEach(() => {
    state.fotaLock = false;
    state.dismissed = false;
  });

  it("shows where the identity check can switch it on", () => {
    for (const v of [S705, "V310.1.865.10.ULTRA.v1.5.0", "V310.1.865.10.ULTRA.v1.7.0"]) {
      connect(v, true);
      expect(shown(), v).toBe(true);
      expect(shown("zh"), v).toBe(true);
    }
  });

  it("stays away otherwise", () => {
    // On, not read, or firmware on which Studio can't switch it on.
    for (const [v, off] of [
      [S705, false],
      [S705, undefined],
      ["V310.1.705.59", true],
      ["V310.1.705.59.ULTRA.v1.5.0", true],
      ["V310.1.865.10", true],
      ["V310.1.605.27", true],
    ] as const) {
      connect(v, off);
      expect(shown(), `${v} ${off}`).toBe(false);
    }
    connect(S705, true);
    state.dismissed = true;
    expect(shown()).toBe(false);
    state.dismissed = false;
    state.fotaLock = true;
    expect(shown()).toBe(false);
    state.fotaLock = false;
    state.session = null;
    expect(shown()).toBe(false);
  });

  it("is based on what the connected bud has stored", async () => {
    const read = async (stored: Uint8Array | null, silent = false) => {
      const transport = new DemoTransport("705.59-ultra");
      if (stored) transport.nvkeys.set(0xfb00, stored);
      else transport.nvkeys.delete(0xfb00);
      if (silent) transport.silentNvkeyReads.add(0xfb00);
      const race = new RaceClient(transport);
      const { info } = await new YfyDevice(race).handshakeAndRead();
      await race.close();
      return info.appleModeOff;
    };
    expect(await read(new Uint8Array([1]))).toBe(false);
    expect(await read(new Uint8Array([0]))).toBe(true);
    expect(await read(null)).toBe(true);
    expect(await read(new Uint8Array([0]), true)).toBeUndefined();
  });
});
