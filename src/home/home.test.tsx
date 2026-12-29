import { renderToStaticMarkup } from "react-dom/server";
import { describe, expect, it, vi } from "vitest";
import { bluetrumItems } from "../controls/bluetrum";
import { hrItems } from "../controls/hr";
import { huilianItems } from "../controls/huilian";
import type { ControlItem } from "../controls/types";
import { yfyItems } from "../controls/yfy";
import { describeSession } from "../deviceView";
import type { FirmwareSummary } from "../firmware/summary";
import { I18nProvider, translate, type MessageKey } from "../i18n";
import { parseYfyBattery } from "../lib/battery";
import { SUPPORTED_MODELS } from "../lib/models";
import { modelChoice, productName, splitModelName } from "../productName";
import type { Session } from "../session";
import { bluetrumDemo, fakeStudio, hrDemo, huilianDemo, tigerBuilderDemo } from "../testing/demo";
import { readingAge } from "../components/BatteryHistory";
import { firmwareText } from "./cards";
import { batteryGap, batteryParts, earbudsTogether, historyReading, isLow } from "./pair";
import { Stage } from "./Stage";
import { tileItems } from "./Tiles";

const studio = vi.hoisted(() => ({
  pending: {},
  fotaLock: false,
  refreshBattery: async () => {},
}));
vi.mock("../session", async (load) => ({
  ...(await load<typeof import("../session")>()),
  useSession: () => studio,
}));

const together = (s: Session) => earbudsTogether(s, describeSession(s));
const levels = (s: Session) => batteryParts(s, describeSession(s)).map((p) => [p.id, p.value, p.charging]);

describe("the pair", () => {
  it("counts an earbud as missing only when the other one answers", async () => {
    const { session } = await hrDemo();
    const with_ = (leftConnected: boolean, rightConnected: boolean) =>
      together({ ...session, info: { ...session.info, leftConnected, rightConnected } });
    expect(with_(true, true)).toBe("both");
    expect(with_(false, true)).toBe("left");
    expect(with_(true, false)).toBe("right");
    expect(with_(false, false)).toBe("unknown");
  });

  it("follows what TigerBuilder earbuds report, not only what was found while connecting", async () => {
    const { session } = await tigerBuilderDemo();
    const report = (...frame: number[]) => {
      session.info = { ...session.info, ...parseYfyBattery(new Uint8Array([0x0d, 0, ...frame])) };
    };
    const onlyRight = [80, 0xff, 0xff, 0x01];
    const both = [80, 78, 0xff, 0x05];

    // The left one was in the case while connecting and came out later.
    session.info = { ...session.info, peer: null };
    report(...onlyRight);
    expect(together(session)).toBe("left");
    report(...both);
    expect(together(session)).toBe("both");

    // Both were there, and one went back.
    session.info = { ...session.info, peer: (await tigerBuilderDemo()).session.info.peer };
    expect(session.info.peer).not.toBeNull();
    report(...both);
    expect(together(session)).toBe("both");
    report(...onlyRight);
    expect(together(session)).toBe("left");

    // Nothing reported yet makes no claim.
    const none = { batteryLeft: null, batteryRight: null, batteryAgent: null, batteryPartner: null, peer: null };
    session.info = { ...session.info, ...none };
    expect(together(session)).toBe("unknown");
  });

  it("does not guess on Bluetrum earbuds without the link that tells", async () => {
    const { session } = await bluetrumDemo();
    const seen = (fot: object | null, twsConnected: boolean) =>
      together({ ...session, info: { ...session.info, fot: fot as typeof session.info.fot, twsConnected } });
    expect(seen({}, true)).toBe("both");
    expect(seen({}, false)).toBe("one");
    for (const twsConnected of [true, false]) expect(seen(null, twsConnected)).toBe("unknown");
  });

  it("mentions a gap between left and right only while neither charges", async () => {
    const { session } = await huilianDemo();
    const gap = (batteryLeft: number, batteryRight: number, leftCharging: boolean | undefined) => {
      const s = { ...session, info: { ...session.info, batteryLeft, batteryRight, leftCharging, rightCharging: false } };
      return batteryGap(batteryParts(s, describeSession(s)));
    };
    expect(gap(80, 64, false)).toBe(16);
    expect(gap(64, 80, false)).toBe(16);
    expect(gap(80, 70, false)).toBeNull();
    expect(gap(80, 40, true)).toBeNull();
    expect(gap(80, 40, undefined)).toBeNull();
  });

  it("has a level for each part, and says which one is not known", async () => {
    const { session } = await huilianDemo();
    session.info = {
      ...session.info,
      batteryLeft: 15,
      batteryRight: 15,
      batteryCase: null,
      leftCharging: true,
      rightCharging: false,
      caseCharging: undefined,
    };
    expect(levels(session)).toEqual([
      ["left", 15, true],
      ["right", 15, false],
      ["case", null, null],
    ]);
    expect(batteryParts(session, describeSession(session)).filter(isLow).map((p) => p.id)).toEqual(["right"]);
    expect(historyReading(session, describeSession(session))).toMatchObject({ l: 15, r: 15, c: null, chL: true });
  });

  it("never has a level for Bluetrum, which does not report one here", async () => {
    const { session } = await bluetrumDemo();
    expect(levels(session)).toEqual([]);
    expect(historyReading(session, describeSession(session))).toBeNull();
  });

  it("is one thing for headphones", async () => {
    const { session } = await tigerBuilderDemo();
    session.settings = { ...session.settings, isAirPodsMax: true };
    session.info = { ...session.info, peer: null };
    expect(together(session)).toBe("single");
    expect(batteryParts(session, describeSession(session))).toHaveLength(1);
  });
});

describe("the earbuds on screen", () => {
  const html = (session: Session, items: ControlItem[] = []) =>
    renderToStaticMarkup(
      <I18nProvider initialLocale="en">
        <Stage session={session} noise={items.find((i) => i.id === "noise")} />
      </I18nProvider>,
    );

  it("show the missing one as an outline and the charging one with its sign", async () => {
    const { session } = await huilianDemo();
    session.info = { ...session.info, leftConnected: false, rightConnected: true, rightCharging: true };
    const out = html(session);
    expect(out.match(/data-missing="true"/g)).toHaveLength(1);
    expect(out.match(/data-charging="true"/g)).toHaveLength(1);
    // Demo pairs say "Demo" there; a real one says which side is missing.
    expect(html({ ...session, kind: "webserial" })).toContain(translate("en", "home.pair.leftMissing"));
  });

  it("say what the noise mode does, and make none up", async () => {
    const { session } = await hrDemo();
    const { api } = fakeStudio(session);
    expect(html(session, hrItems(api, session))).toContain(translate("en", "home.mode.ancBody"));
    session.settings = { ...session.settings, ancMode: null };
    const unread = html(session, hrItems(api, session));
    expect(unread).toContain(translate("en", "home.mode.unread"));
    expect(unread.split("battery-row")[0]).not.toContain('aria-checked="true"');
  });

  it("doesn't say that Adaptive follows the noise where it is a second Transparency", async () => {
    const { session } = await tigerBuilderDemo();
    session.settings = { ...session.settings, ancMode: "adaptive" };
    const shown = (firmwareVersion: string) => {
      session.info = { ...session.info, firmwareVersion };
      return html(session, yfyItems(fakeStudio(session).api, session));
    };
    const follows = translate("en", "home.mode.adaptiveBody");
    const fixed = translate("en", "home.mode.adaptiveFixed");
    expect(shown("31.6.505.190")).toContain(fixed);
    expect(shown("31.6.505.190")).not.toContain(follows);
    // The other board of the same model wasn't read, and neither were the rest.
    for (const other of ["130.6.52.128", "310.1.705.59"]) expect(shown(other), other).toContain(follows);
  });
});

describe("the tiles", () => {
  it("are the first four settings the pair has, and none that would guess", async () => {
    const ids = (items: ControlItem[]) => tileItems(items).map((i) => i.id);
    const tb = (await tigerBuilderDemo()).session;
    expect(ids(yfyItems(fakeStudio(tb).api, tb))).toEqual(["popup", "conversation", "inEar", "game"]);
    const hl = (await huilianDemo()).session;
    expect(ids(huilianItems(fakeStudio(hl).api, hl))).toHaveLength(4);
    // HR can't tell whether Conversation Awareness is on.
    const hr = (await hrDemo()).session;
    hr.settings = { ...hr.settings, conversationAwareness: null };
    expect(ids(hrItems(fakeStudio(hr).api, hr))).toEqual(["popup", "inEar", "game", "siri"]);
    const bt = (await bluetrumDemo()).session;
    expect(ids(bluetrumItems(fakeStudio(bt).api, bt))).toEqual([]);
  });
});

describe("the cards", () => {
  const t = fakeStudio({} as Session).api.t;
  const text = (firmware: FirmwareSummary | null, reported: string | null = null) => firmwareText(firmware, reported, t);

  it("repeat what the Firmware section found and conclude nothing", () => {
    expect(text(null, "865.8")).toEqual({ main: "Installed: 865.8" });
    expect(text(null)).toEqual({ main: translate("en", "home.firmware.notReported") });
    const update = { installed: "865.8", recommended: "ULTRA v1.7.0", state: "update" } as const;
    expect(text(update)).toEqual({ main: "ULTRA v1.7.0 is available", sub: "Installed: 865.8" });
    expect(text({ installed: "ULTRA v1.7.0", recommended: null, state: "latest" }).main).toBe(
      translate("en", "home.firmware.latest"),
    );
    for (const state of ["unknown", "none"] as const) {
      expect(text({ installed: "865.8", recommended: null, state })).toEqual({ main: "Installed: 865.8" });
    }
  });
});

describe("words", () => {
  it("tell the age of a reading in the language of the page", () => {
    const min = 60_000;
    expect(readingAge(4 * min, "en")).toBe("4 min. ago");
    expect(readingAge(20_000, "en")).toBe("1 min. ago");
    expect(readingAge(150 * min, "en")).toBe("2 hr. ago");
    expect(readingAge(4 * 1440 * min, "en")).toBe("4 days ago");
    expect(readingAge(4 * min, "zh")).toBe("4分钟前");
  });

  it("split a model's name into its product and its version", () => {
    const split = (name: string) => splitModelName(name, (key) => translate("en", key));
    expect(split("AirPods Pro 3 V7 TB")).toEqual({ title: "AirPods Pro 3", detail: "V7 TigerBuilder" });
    expect(split("AirPods Max V3 TB")).toEqual({ title: "AirPods Max", detail: "V3 TigerBuilder" });
    expect(split("AirPods 4 (Bluetrum)")).toEqual({ title: "AirPods 4", detail: "Bluetrum" });
    expect(split("Bluetrum earbuds")).toEqual({ title: "Bluetrum earbuds", detail: "" });
  });

  it("name the maker in the language of the page, for every model in the list", () => {
    const zh = (key: MessageKey) => translate("zh", key);
    const detail = (name: string) => splitModelName(name, zh).detail;
    expect(detail("AirPods Pro 3 V7 TB")).toBe("V7 悦虎");
    expect(detail("AirPods Pro 3 V7 / V6 Huilian")).toBe("V7 / V6 慧联");
    expect(detail("AirPods Pro 2 V5.3 / V5.2 HR")).toBe("V5.3 / V5.2 洛达 HR");
    expect(detail("AirPods 4 (Bluetrum)")).toBe("中科蓝讯");

    expect(modelChoice("AirPods Pro 3 V7 TB", zh)).toBe("AirPods Pro 3 V7 TB · 悦虎");
    expect(modelChoice("AirPods Pro 3 V7 / V6 Huilian", (key) => translate("en", key))).toBe("AirPods Pro 3 V7 / V6 Huilian");
    for (const { name } of SUPPORTED_MODELS) expect(modelChoice(name, zh)).toMatch(/ · (悦虎|慧联|洛达 HR|中科蓝讯)$/);
  });

  it("come from the board where the earbuds report no model number, and stay no answer about firmware", async () => {
    const { session } = await tigerBuilderDemo();
    const seen = (firmwareVersion: string, locale: "en" | "zh" = "en") => {
      const info = { ...session.info, firmwareVersion, fotaCompany: null, modelNumber: null };
      const view = describeSession({ ...session, info });
      expect(view.model, firmwareVersion).toBeNull();
      return productName(view, (key, params) => translate(locale, key, params));
    };
    expect(seen("130.6.52.29")).toEqual({ title: "AirPods Pro 2", detail: "V5.2 TigerBuilder" });
    expect(seen("130.6.30.3")).toEqual({ title: "TigerBuilder earbuds", detail: "" });
    expect(seen("130.6.30.3", "zh")).toEqual({ title: "悦虎耳机", detail: "" });
  });
});
