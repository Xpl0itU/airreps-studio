import { renderToStaticMarkup } from "react-dom/server";
import { describe, expect, it, vi } from "vitest";
import { bluetrumItems } from "../controls/bluetrum";
import { hrItems } from "../controls/hr";
import { huilianItems } from "../controls/huilian";
import type { ControlItem } from "../controls/types";
import { yfyItems } from "../controls/yfy";
import { describeSession } from "../deviceView";
import type { FirmwareSummary } from "../firmware/summary";
import { I18nProvider, translate } from "../i18n";
import { splitModelName } from "../productName";
import type { Session } from "../session";
import { bluetrumDemo, fakeStudio, hrDemo, huilianDemo, tigerBuilderDemo } from "../testing/demo";
import { readingAge } from "./Battery";
import { firmwareText } from "./cards";
import { batteryParts, earbudsTogether, historyReading, isLow } from "./pair";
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
    expect(splitModelName("AirPods Pro 3 V7 TB")).toEqual({ title: "AirPods Pro 3", detail: "V7 TigerBuilder" });
    expect(splitModelName("AirPods Max V3 TB")).toEqual({ title: "AirPods Max", detail: "V3 TigerBuilder" });
    expect(splitModelName("AirPods 4 (Bluetrum)")).toEqual({ title: "AirPods 4", detail: "Bluetrum" });
    expect(splitModelName("Bluetrum earbuds")).toEqual({ title: "Bluetrum earbuds", detail: "" });
  });
});
