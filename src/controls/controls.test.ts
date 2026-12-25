import type { ReactElement } from "react";
import { beforeEach, describe, expect, it, vi } from "vitest";
import { translate, type Locale } from "../i18n";
import type { HrSettings } from "../lib/hr";
import { HUILIAN_HEARING_TUNES } from "../lib/huilian";
import type { YfySettings } from "../lib/yfy";
import type { Session, YfySession } from "../session";
import { bluetrumDemo, fakeStudio, hrDemo, huilianDemo, tigerBuilderDemo } from "../testing/demo";
import { bluetrumItems, formatTrimDb } from "./bluetrum";
import { hearingProfile } from "./HearingHelp";
import { hrItems } from "./hr";
import { huilianItems } from "./huilian";
import { searchControls } from "./search";
import type { SideChange } from "./SidePair";
import { CONTROL_GROUPS, isUnread, type ControlItem } from "./types";
import type { ControlsApi } from "./writers";
import { yfyItems } from "./yfy";

const marked = vi.hoisted(() => [] as Array<[key: string, mark: string | null]>);
vi.mock("./marks", async (load) => ({
  ...(await load<typeof import("./marks")>()),
  setMark: (key: string, mark: string | null) => void marked.push([key, mark]),
}));
beforeEach(() => void marked.splice(0));

function itemsOf(api: ControlsApi, session: Session): ControlItem[] {
  switch (session.chipset) {
    case "yfy":
      return yfyItems(api, session);
    case "huilian":
      return huilianItems(api, session);
    case "hr":
      return hrItems(api, session);
    case "bluetrum":
      return bluetrumItems(api, session);
  }
}
const list = (session: Session, locale: Locale = "en") => itemsOf(fakeStudio(session, locale).api, session);

function get(items: ControlItem[], id: string): ControlItem {
  const item = items.find((i) => i.id === id);
  if (!item) throw new Error(`There is no setting "${id}"`);
  return item;
}

/** Changes a setting as its control does. Resolves to what the control then shows, and the toasts. */
async function change(session: Session, id: string, value: boolean | string | number) {
  const { api, toasts } = fakeStudio(session);
  const { control, key } = get(itemsOf(api, session), id);
  if (control.kind === "switch") control.set(value as boolean);
  else if (control.kind === "choice") control.set(value as string | number);
  else throw new Error(`"${id}" has a control of its own`);
  const mark = await vi.waitFor(
    () => {
      const last = marked.filter(([k]) => k === key).at(-1)?.[1];
      if (!last && !toasts.length) throw new Error("No answer yet");
      return last ?? null;
    },
    { timeout: 20_000 },
  );
  return { mark, toasts, item: get(list(session), id) };
}

/** Headphones have a few settings of their own. */
async function maxSession(): Promise<YfySession> {
  const { session } = await tigerBuilderDemo();
  session.settings = {
    ...session.settings,
    isAirPodsMax: true,
    digitalCrownSupported: true,
    ancButtonSupported: true,
    maxColorSupported: true,
    maxColorIsGen2: true,
    maxColor: 7,
  };
  return session;
}

describe("the list of settings", () => {
  it.each([
    ["TigerBuilder", async () => (await tigerBuilderDemo()).session],
    ["AirPods Max", maxSession],
    ["Huilian", async () => (await huilianDemo()).session],
    ["HR", async () => (await hrDemo()).session],
    ["Bluetrum", async () => (await bluetrumDemo()).session],
  ] as const)("has every setting of %s once, in the order of the pages, in plain words", async (_, open) => {
    const session = await open();
    const pages = CONTROL_GROUPS.map((g) => g.id);
    for (const locale of ["en", "zh"] as const) {
      const items = list(session, locale);
      expect(new Set(items.map((i) => i.id)).size).toBe(items.length);
      const order = items.map((i) => pages.indexOf(i.group));
      expect(order).toEqual([...order].sort((a, b) => a - b));
      for (const item of items) {
        const words = [translate(locale, item.titleKey), item.help, item.value].filter((s) => typeof s === "string");
        expect(words.join("\n"), item.id).not.toMatch(/0x[0-9A-F]{2,}|NVKEY|AT\+|RACE|[Ss]ettings? \d/);
      }
    }
  });

  it("offers the headset style by name, more of them on the second generation", async () => {
    const session = await maxSession();
    const styles = (s: YfySession) => {
      const { control } = get(list(s), "headsetStyle");
      return control.kind === "choice" ? control.options.length : 0;
    };
    expect(get(list(session), "headsetStyle").value).toBe("Blue (2024)");
    expect(styles(session)).toBe(10);
    expect(styles({ ...session, settings: { ...session.settings, maxColorIsGen2: false } })).toBe(5);
  });

  it("shows no value for a setting the earbuds did not answer", async () => {
    const { session } = await hrDemo();
    session.settings = {
      ...session.settings,
      ancMode: null,
      gameMode: null,
      keyLeft: null,
      pressSensitivityLeft: null,
      ancStrength: null,
    };
    const items = list(session);
    for (const id of ["noise", "game", "gestures", "pressStrength", "ancStrength"]) {
      expect(isUnread(get(items, id)), id).toBe(true);
    }
    // These can't be read on HR at all, which is not the same as no answer.
    for (const id of ["conversation", "headGestures"]) expect(isUnread(get(items, id)), id).toBe(false);

    const tb = (await tigerBuilderDemo()).session;
    const raw = tb.settings.raw.slice();
    raw[9] = 0xff;
    tb.settings = { ...tb.settings, raw };
    expect(isUnread(get(list(tb), "noise"))).toBe(true);
  });

  it("asks before the first change of noise mode on Bluetrum, which can't be read", async () => {
    const { session } = await bluetrumDemo();
    const noise = get(list(session), "noise");
    expect(noise.value).toBeNull();
    expect(noise.writeOnly).toBe(true);
    const { item, mark } = await change(session, "noise", "anc");
    expect(mark).toBe("done");
    expect(item.value).toBe(translate("en", "controls.ancOn"));
    expect(formatTrimDb(3)).toBe("+0.6 dB");
    expect(formatTrimDb(-30)).toBe("−6.0 dB");
    expect(formatTrimDb(0)).toBe("0.0 dB");
  });
});

describe("a change", () => {
  it("counts as done when TigerBuilder earbuds hold the new value", async () => {
    const { session } = await tigerBuilderDemo();
    const { mark, toasts, item } = await change(session, "game", true);
    expect(mark).toBe("done");
    expect(toasts).toEqual([]);
    expect(item.value).toBe("On");
  });

  it("goes back and says why when TigerBuilder firmware ignores it", async () => {
    const { session } = await tigerBuilderDemo("865.10");
    expect(session.settings.popupEnabled).toBe(true);
    const { mark, toasts, item } = await change(session, "popup", false);
    expect(mark).toBe("refused");
    expect(toasts).toHaveLength(1);
    expect(item.value).toBe("On");
    expect(item.blocked?.open).toBe("firmware");
  });

  it("on HR is done only when the earbuds say the new value", async () => {
    const { session, transport } = await hrDemo();
    expect((await change(session, "game", true)).mark).toBe("done");

    // Nothing comes back: shown, but never as done.
    transport.dropReplyFor = "AT+CK";
    const silent = await change(session, "siri", true);
    expect(silent.mark).toBe("sent");
    expect(silent.toasts).toEqual([]);

    // The write gets no echo and the read says the old value.
    transport.dropReplyFor = "AT+CD=";
    const { inEarDetection } = session.settings;
    const kept = await change(session, "inEar", !inEarDetection);
    expect(kept.mark).toBe("refused");
    expect(kept.toasts).toHaveLength(1);
    expect(session.settings.inEarDetection).toBe(inEarDetection);
  });

  it("to one earbud leaves the other as it is now, not as the page was drawn", async () => {
    for (const { session } of [await tigerBuilderDemo(), await hrDemo()]) {
      const { control } = get(list(session), "pressStrength");
      const { write } = (control as { body: ReactElement<{ write: (c: SideChange) => Promise<unknown> }> }).body.props;
      const sides = () => {
        const s = session.settings as Partial<YfySettings & HrSettings>;
        return [s.pressSensitivityL ?? s.pressSensitivityLeft, s.pressSensitivityR ?? s.pressSensitivityRight];
      };
      // All from one drawing of the page, as when somebody is faster than the earbuds.
      const [drawn] = sides() as number[];
      await write({ left: 41 });
      await write({ right: 62 });
      expect(sides()).toEqual([41, 62]);
      await write({ left: drawn, right: drawn });
      expect(sides()).toEqual([drawn, drawn]);
    }
  });

  it("on Huilian keeps the old value when the earbuds do not confirm", async () => {
    const { session, transport } = await huilianDemo();
    const { gameMode } = session.settings;
    expect((await change(session, "game", !gameMode)).mark).toBe("done");
    expect(session.settings.gameMode).toBe(!gameMode);

    for (let command = 0; command < 0x100; command++) transport.silentCommands.add(command);
    const { mark, toasts } = await change(session, "game", gameMode!);
    expect(mark).toBeNull();
    expect(toasts[0].tone).toBe("error");
    expect(session.settings.gameMode).toBe(!gameMode);
  });
});

describe("search", () => {
  it("finds a setting by the words people use, in both languages", async () => {
    const { session } = await tigerBuilderDemo();
    const found = (query: string, locale: Locale = "en") =>
      searchControls(list(session, locale), query, locale).map((i) => i.id);
    expect(found("siri")).toContain("siri");
    expect(found("delay")).toContain("soundDelay");
    expect(found("  ")).toEqual([]);
    expect(found("no such thing")).toEqual([]);
    // Every word has to match.
    expect(found("noise zebra")).toEqual([]);
    // The setting of that name comes before the ones that only mention it.
    expect(found("wind")[0]).toBe("wind");
    // Capitals and accents do not matter. English works in every language.
    expect(found("SÍRI")).toContain("siri");
    expect(found("delay", "zh")).toContain("soundDelay");
    expect(found("降噪", "zh")).toContain("noise");
  });

  it("does not find a setting by the middle of a word people use for it", async () => {
    const { session } = await tigerBuilderDemo();
    const found = (query: string) => searchControls(list(session), query, "en").map((i) => i.id);
    // "mulTIPoint"
    expect(found("tip")).toEqual(["fitTest"]);
    // The start of a word is enough, and in a title any part of it.
    expect(found("multi")).toContain("twoDevices");
    expect(found("phone")).toContain("popup");
  });
});

describe("hearing help", () => {
  it("names the stored profile, and none for a curve made elsewhere", () => {
    expect(hearingProfile([...HUILIAN_HEARING_TUNES["Volume · Strong"]])).toEqual({
      family: "Volume",
      strength: "Strong",
    });
    expect(hearingProfile([9, 9, 9])).toBeNull();
  });
});
