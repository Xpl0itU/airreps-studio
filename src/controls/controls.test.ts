import { createElement, type ReactElement } from "react";
import { renderToStaticMarkup } from "react-dom/server";
import { beforeEach, describe, expect, it, vi } from "vitest";
import { I18nProvider, translate, type Locale, type MessageKey } from "../i18n";
import type { HrSettings } from "../lib/hr";
import { HUILIAN_HEARING_TUNES } from "../lib/huilian";
import { YFY_SETTING_ID, type YfySettings } from "../lib/yfy";
import type { Session, YfySession } from "../session";
import { bluetrumDemo, fakeStudio, hrDemo, huilianDemo, tigerBuilderDemo } from "../testing/demo";
import { formatTrimDb } from "./bluetrum";
import type { Gesture } from "./GestureMap";
import { asOne, earsDiffer, hearingProfile } from "./HearingHelp";
import { OTHER_SECTIONS, missingFeatures, searchControls } from "./search";
import type { SideChange } from "./SidePair";
import { CONTROL_GROUPS, isUnread, type ControlItem } from "./types";
import { controlItems } from "./useControlItems";

const marked = vi.hoisted(() => [] as Array<[key: string, mark: string | null]>);
vi.mock("./marks", async (load) => ({
  ...(await load<typeof import("./marks")>()),
  setMark: (key: string, mark: string | null) => void marked.push([key, mark]),
}));
beforeEach(() => void marked.splice(0));

const list = (session: Session, locale: Locale = "en") => controlItems(fakeStudio(session, locale).api, session);

function get(items: ControlItem[], id: string): ControlItem {
  const item = items.find((i) => i.id === id);
  if (!item) throw new Error(`There is no setting "${id}"`);
  return item;
}

const gesturesOf = (items: ControlItem[]) =>
  (get(items, "gestures").control as { body: ReactElement<{ gestures: Gesture<string | number>[] }> }).body.props.gestures;
const presses = (items: ControlItem[]) => gesturesOf(items).map((g) => g.id);

/** Changes a setting as its control does. Resolves to what the control then shows, and the toasts. */
async function change(session: Session, id: string, value: boolean | string | number) {
  const { api, toasts } = fakeStudio(session);
  const { control, key } = get(controlItems(api, session), id);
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
    expect(get(list(session), "headsetStyle").value).toBe("Blue, 2024");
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

  });

  it("leaves out what TigerBuilder firmware says it does not have", async () => {
    const { session } = await tigerBuilderDemo();
    const without = (...ids: number[]) => {
      const raw = session.settings.raw.slice();
      ids.forEach((id) => (raw[id] = 0xff));
      return list({ ...session, settings: { ...session.settings, adaptiveAnc: false, raw } });
    };
    const ids = (items: ControlItem[]) => items.map((i) => i.id);
    expect(ids(without())).toEqual(expect.arrayContaining(["noise", "ancType", "gestures"]));
    expect(ids(without(9))).not.toContain("noise");
    expect(ids(without(YFY_SETTING_ID.ANC_FILTER))).not.toContain("ancType");
    // One press less, and no setting at all without any.
    expect(presses(without(12, 13))).toEqual(["double", "hold", "five"]);
    expect(ids(without(4, 5, 6, 7, 12, 13, 14, 15))).not.toContain("gestures");
    expect(without(9, 12).filter(isUnread)).toEqual([]);
  });

  it("offers on Huilian what a long press can do on this pair", async () => {
    const { session } = await huilianDemo();
    const longPress = (supportsAdaptive: boolean, supportsSpatial: boolean) => {
      const items = list({ ...session, info: { ...session.info, supportsAdaptive, supportsSpatial } });
      return gesturesOf(items).find((g) => g.id === "hold")!.options.map((o) => o.label);
    };
    const words = (...keys: MessageKey[]) => keys.map((k) => translate("en", k));
    expect(longPress(true, true)).toEqual(
      words("controls.actVoiceControl", "controls.actCycleAll4", "controls2.gesture.hlSpatial"),
    );
    expect(longPress(false, false)).toEqual(
      words("controls.actVoiceControl", "controls2.gesture.allThree", "controls.actToggleGameMode"),
    );
  });

  it("offers no noise mode for a long press on Huilian earbuds without any, unless it is set", async () => {
    const { session } = await huilianDemo();
    const codes = (longPressRight: string) => {
      const items = list({
        ...session,
        info: { ...session.info, supportsAnc: false },
        settings: { ...session.settings, longPressLeft: "01", longPressRight },
      });
      return gesturesOf(items).find((g) => g.id === "hold")!.options.map((o) => o.value);
    };
    expect(codes("03")).toEqual(["01", "03"]);
    expect(codes("02")).toEqual(["01", "02", "03"]);
  });

  it("offers hearing help only on Huilian earbuds that have it", async () => {
    const { session } = await huilianDemo();
    const has = (supportsHearing: boolean) =>
      list({ ...session, info: { ...session.info, supportsHearing } }).some((i) => i.id === "hearing");
    expect([has(true), has(false)]).toEqual([true, false]);
  });

  it("names both sides when they are set differently", async () => {
    const tb = (await tigerBuilderDemo()).session;
    tb.settings = { ...tb.settings, pressSensitivityL: 40, pressSensitivityR: 75, inEarSensitivityL: 30, inEarSensitivityR: 30 };
    expect(get(list(tb), "pressStrength").value).toBe("Left 40%, right 75%");
    expect(get(list(tb), "earSensor").value).toBe("30%");
    const hr = (await hrDemo()).session;
    hr.settings = { ...hr.settings, pressSensitivityLeft: 10, pressSensitivityRight: 20 };
    expect(get(list(hr, "zh"), "pressStrength").value).toBe("左 10%，右 20%");
  });

  it("shows the code of a press it has no name for", async () => {
    const { session } = await tigerBuilderDemo();
    const html = (code: number) => {
      const settings = { ...session.settings, doubleTapR: session.settings.doubleTapL, pressL: code, pressR: code };
      const { control } = get(list({ ...session, settings }), "gestures");
      const { body } = control as { body: ReactElement };
      return renderToStaticMarkup(createElement(I18nProvider, { initialLocale: "en", children: body }));
    };
    expect(html(9)).toContain("Custom (9)");
    expect(html(9)).not.toContain(translate("en", "controls2.gesture.differ"));
    expect(html(1)).not.toContain("Custom");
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

  it("shows no fine level on Bluetrum until one was sent", async () => {
    const { session } = await bluetrumDemo();
    const levels = () => ["outerMics", "innerMics"].map((id) => get(list(session), id));
    for (const item of levels()) {
      expect([item.value, item.control.kind, isUnread(item)]).toEqual([null, "note", false]);
    }
    // They go out together with the mode.
    await change(session, "noise", "anc");
    for (const item of levels()) expect([item.value, item.control.kind]).toEqual(["0.0 dB", "custom"]);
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

  it("blames the 865.10 only on that version when the popup stays as it was", async () => {
    for (const profile of ["705.59", "865.10-ultra", "865.10"] as const) {
      const { session } = await tigerBuilderDemo(profile);
      session.yfy.setPopup = async () => ({ settings: session.settings }) as never;
      const { mark, toasts } = await change(session, "popup", !session.settings.popupEnabled);
      expect(mark).toBe("refused");
      expect(toasts[0].body, profile).toBe(
        translate("en", profile === "865.10" ? "controls.popupUnpatchedBody" : "controls2.keptBody"),
      );
    }
  });

  it("names the earbud that did not take a press", async () => {
    const tb = (await tigerBuilderDemo()).session;
    tb.yfy.setSetting = async () => tb.settings;
    const { session: hr, transport } = await hrDemo();
    transport.dropReplyFor = "AT+CI=";
    for (const session of [tb, hr]) {
      const { api, toasts } = fakeStudio(session);
      const press = gesturesOf(controlItems(api, session))[0];
      const other = press.options.find((o) => o.value !== press.right)!.value;
      expect(await press.set("R", other)).toBe(false);
      expect(toasts).toMatchObject([
        { title: "Right: the press setting did not change", body: translate("en", "controls2.keptBody") },
      ]);
    }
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
    // The title holds a mark where the long word may break.
    expect(found("Konversationserkennung", "de")[0]).toBe("conversation");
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

describe("search with other names", () => {
  const finder = async () => {
    const { session } = await tigerBuilderDemo("865.10-ultra");
    return (query: string, locale: Locale) =>
      searchControls([...OTHER_SECTIONS, ...list(session, locale)], query, locale).map((i) => i.id);
  };

  it("finds the settings of Studio 1 by the names they had there", async () => {
    const found = await finder();
    for (const [name, id] of [
      ["Stem Controls & Remapper", "gestures"],
      ["Five taps", "gestures"],
      ["Press Sensitivity & Timing", "pressStrength"],
      ["Press-and-hold duration", "holdTime"],
      ["Touch Only When Worn", "touchWorn"],
      ["Auto-Switch L/R", "eitherLeads"],
      ["In-Ear Detection Sensitivity", "earSensor"],
      ["Wind sensitivity", "windStrength"],
      ["Hey Siri (Voice Control)", "siri"],
      ["End call gesture", "endCall"],
      ["Head Gestures", "headAnswer"],
      ["Global Chime & Prompt Volume", "chimeVolume"],
      ["A2DP Audio Latency Tuner", "soundDelay"],
      ["Smart EMP", "switching"],
      ["iOS Connect Popup", "popup"],
      ["Settings Backup & Restore", "identity"],
      ["Find My Buds", "home"],
    ]) {
      expect(found(name, "en"), name).toContain(id);
    }
  });

  it("finds a setting by the Chinese words people type for it", async () => {
    const found = await finder();
    for (const [query, id] of [
      ["充电盒", "caseSound"], ["充电仓", "caseSound"], ["充电盒提示音", "caseSound"],
      ["嘿siri", "siri"], ["触控", "gestures"], ["按压灵敏度", "pressStrength"],
      ["防风", "wind"], ["接电话", "headAnswer"], ["双设备", "twoDevices"], ["低延时", "soundDelay"],
    ]) {
      expect(found(query, "zh"), query).toContain(id);
    }
  });
});

describe("search for more than settings", () => {
  it("finds pages by their name and what has a section of its own", async () => {
    const { session } = await huilianDemo();
    const found = (query: string, locale: Locale = "en") => {
      const items = list(session, locale);
      const pages = CONTROL_GROUPS.filter((g) => items.some((i) => i.group === g.id));
      return searchControls([...pages, ...OTHER_SECTIONS, ...items], query, locale).map((f) => translate(locale, f.titleKey));
    };
    expect(found("hearing")[0]).toBe("Hearing help");
    for (const query of ["bass", "equalizer", "EQ", "treble"]) expect(found(query)[0], query).toBe("Sound");
    for (const query of ["update", "version", "firmware"]) expect(found(query)[0], query).toBe("Firmware");
    for (const query of ["rename", "serial", "battery"]) expect(found(query)[0], query).toBe("Device");
    for (const [query, title] of [["均衡", "声音"], ["固件", "固件"], ["更新", "固件"], ["序列号", "设备"], ["名称", "设备"]]) {
      expect(found(query, "zh")[0], query).toBe(title);
    }
  });
});

describe("search for iPhone features the earbuds don't have", () => {
  it("finds them on the models they are known to be missing on, and never before a setting", async () => {
    const found = async (profile: Parameters<typeof tigerBuilderDemo>[0], query: string, locale: Locale = "en") => {
      const { session } = await tigerBuilderDemo(profile);
      const all = [...list(session, locale), ...missingFeatures(session)];
      return searchControls(all, query, locale).map((f) => translate(locale, f.titleKey));
    };
    for (const profile of ["705.59-ultra", "865.10-ultra"] as const) {
      expect(await found(profile, "hearing"), profile).toContain("Hearing Test");
      expect(await found(profile, "sleep"), profile).toContain("Pause Media When Falling Asleep");
      expect(await found(profile, "personalized volume"), profile).toContain("Personalized Volume");
      expect((await found(profile, "tip")).at(-1), profile).toBe("Ear Tip Fit Test");
      expect(await found(profile, "听力", "zh"), profile).toContain("听力测试");
    }
    expect(await found("505.190", "sleep")).toEqual([]);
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

  it("shows both ears when one row of sliders can't say it, and makes them one without a surprise", async () => {
    const { session } = await huilianDemo();
    const h = (await session.hl.readHearing())!;
    const same = { ...h, aGain: 0.2, bGain: 0.6, bTone: h.aTone, bAmbientNr: h.aAmbientNr, bConvBoost: h.aConvBoost };
    expect(earsDiffer(same)).toBe(false);
    // Balance keeps them apart.
    expect({ ...same, ...asOne(same) }.bGain).toBeCloseTo(0.6);
    for (const other of [{ bTone: same.aTone + 0.3 }, { bAmbientNr: same.aAmbientNr + 0.3 }, { bConvBoost: !same.aConvBoost }, { aGain: -0.5, bGain: 0.9 }]) {
      const apart = { ...same, ...other };
      expect(earsDiffer(apart)).toBe(true);
      expect(earsDiffer({ ...apart, ...asOne(apart) })).toBe(false);
    }
  });
});
