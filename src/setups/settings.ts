import { holdingsOf, type Holding, type Plain } from "../controls/holdings";
import { NOISE_ACTION } from "../controls/hr";
import type { ControlItem } from "../controls/types";
import { controlItems } from "../controls/useControlItems";
import type { ControlsApi } from "../controls/writers";
import type { MessageKey } from "../i18n";
import type { Session } from "../session";

type Translate = ControlsApi["t"];

interface Kind {
  /** What it is called where the pair can't say, such as in a setup from other earbuds. */
  titleKey: MessageKey;
  type: "switch" | "level" | "name";
  /** What it belongs to, and how that has to be for this to work. One earbud is enough. */
  needs?: readonly [id: string, value: Plain];
}

/**
 * What a setup may hold: everything that suits one situation and not the next. The iPhone popup,
 * two devices and the look of a headset are not here on purpose. They belong to the pair, and
 * nobody expects them to change on the way to the gym. The ids are in saved and shared setups, so
 * they stay the same for good.
 */
const SETTINGS = {
  noise: { titleKey: "controls.noiseControlMode", type: "name" },
  adaptiveAnc: { titleKey: "controls.adaptiveAnc", type: "switch" },
  vivid: { titleKey: "controls.vividTransparency", type: "switch" },
  wind: { titleKey: "controls.windNoise", type: "switch" },
  windStrength: { titleKey: "controls.windSensitivity", type: "level", needs: ["wind", true] },
  ancType: { titleKey: "controls.ancScene", type: "name", needs: ["adaptiveAnc", false] },
  ancStrength: { titleKey: "extras.hrAncStrength", type: "level" },
  transStrength: { titleKey: "extras.hrTransLevel", type: "level" },
  conversation: { titleKey: "controls.conversationAwareness", type: "switch" },
  personalVolume: { titleKey: "controls.personalizedVolume", type: "switch" },
  loudSound: { titleKey: "controls.loudSoundReduction", type: "switch" },
  "press.2": { titleKey: "controls.doubleTap", type: "name" },
  "press.3": { titleKey: "controls.tripleTap", type: "name" },
  "press.5": { titleKey: "controls.fiveTaps", type: "name" },
  "press.hold": { titleKey: "controls.pressHold", type: "name" },
  holdCycle: { titleKey: "extras.hrCycleModes", type: "level", needs: ["press.hold", "noiseMode"] },
  pressStrength: { titleKey: "controls.pressSensTiming", type: "level" },
  pressSpeed: { titleKey: "controls.pressSpeed", type: "level" },
  holdTime: { titleKey: "controls.pressHoldDuration", type: "level" },
  touchWorn: { titleKey: "controls.touchOnlyWhenWorn", type: "switch" },
  headGestures: { titleKey: "controls.headGestures", type: "switch" },
  headAnswer: { titleKey: "controls.answerCallsWith", type: "name", needs: ["headGestures", true] },
  endCall: { titleKey: "extras.endCallGesture", type: "level" },
  siri: { titleKey: "controls.heySiri", type: "switch" },
  spatial: { titleKey: "controls.spatialAudio", type: "name" },
  game: { titleKey: "controls.gameMode", type: "switch" },
  inEar: { titleKey: "controls.inEarDetection", type: "switch" },
  earSensor: { titleKey: "extras.inEarSensTitle", type: "level" },
  caseSound: { titleKey: "controls.caseChime", type: "switch" },
  chimeVolume: { titleKey: "dsp.chimeTitle", type: "level" },
  eitherLeads: { titleKey: "controls.autoSwitchLr", type: "switch" },
  crown: { titleKey: "extras.crownEyebrow", type: "level" },
  noiseButton: { titleKey: "extras.ancBtnEyebrow", type: "level" },
} as const satisfies Record<string, Kind>;

export type SettingId = keyof typeof SETTINGS;

export const isSettingId = (id: string): id is SettingId => Object.hasOwn(SETTINGS, id);
export const kindOf = (id: SettingId): Kind & { needs?: readonly [SettingId, Plain] } => SETTINGS[id];

/** What a setup sets: one value for each setting, or left and right. */
export type Values = Partial<Record<SettingId, Plain[]>>;

export const idsOf = (values: Values) => Object.keys(values) as SettingId[];

const LEVEL_MAX = 255;

/** Whether a value from outside can be one of this setting. Which ones a pair has is its own matter. */
export function isPlain(id: SettingId, value: unknown): value is Plain {
  switch (kindOf(id).type) {
    case "switch":
      return typeof value === "boolean";
    case "level":
      return typeof value === "number" && Number.isInteger(value) && value >= 0 && value <= LEVEL_MAX;
    case "name":
      return typeof value === "string" && /^[a-zA-Z0-9-]{1,24}$/.test(value);
  }
}

/** A setting of the connected pair that setups may change. */
export interface Setting extends Holding {
  id: SettingId;
  /** Its name in the marks. */
  key: string;
  writeOnly: boolean;
}

const plain = (t: Translate, items: ControlItem[]): Setting[] =>
  items.flatMap((item) =>
    holdingsOf(t, item).flatMap((h) =>
      isSettingId(h.id) ? [{ ...h, id: h.id, key: item.key, writeOnly: item.writeOnly ?? false }] : [],
    ),
  );

/**
 * Two settings are not on the page while another one is in their way. A setup may move that one
 * first, so it has to know them all the same. Null: nothing is left out like this.
 */
function withAllSettings(session: Session): Session | null {
  if (session.chipset === "yfy" && session.settings.adaptiveAnc) {
    return { ...session, settings: { ...session.settings, adaptiveAnc: false } };
  }
  if (session.chipset === "hr" && session.settings.keyLeft !== null) {
    return { ...session, settings: { ...session.settings, keyLeft: NOISE_ACTION } };
  }
  return null;
}

/** In the order of the pages of Controls. `api` is where they write to. */
export function settingsOf(api: ControlsApi, session: Session): Setting[] {
  const shown = plain(api.t, controlItems(api, session));
  const all = withAllSettings(session);
  if (!all) return shown;
  // Of a session that is only imagined, nothing but what is missing.
  return plain(api.t, controlItems(api, all)).map((s) => find(shown, s.id) ?? s);
}

/** Also asks for what the list of settings leaves out. */
export const readAll = (settings: Setting[]): Promise<Setting[]> =>
  Promise.all(
    settings.map(async (s) => {
      if (!s.read) return s;
      const now = await s.read();
      return { ...s, now, silent: now === null };
    }),
  );

export const find = (settings: readonly Setting[], id: SettingId) => settings.find((s) => s.id === id);

/** What has to change before this setting does something, or null. */
export function missing(id: SettingId, settings: readonly Setting[]): readonly [SettingId, Plain] | null {
  const { needs } = kindOf(id);
  const now = needs && find(settings, needs[0])?.now;
  return now && !now.includes(needs[1]) ? needs : null;
}

export const equal = (a: readonly Plain[] | null, b: readonly Plain[]) =>
  a !== null && a.length === b.length && a.every((v, i) => v === b[i]);

/** Values in the words of the Controls page. */
export function inWords(t: Translate, { words }: Setting, values: readonly Plain[]): string {
  const [left, right = left] = values.map((v) => words(v) ?? t("common.unknownChoice", { value: String(v) }));
  return left === right ? left : t("controls2.pair.values", { left, right });
}

/** Which end of its scale is which, for a level that is only a number. */
export const scaleOf = (t: Translate, { scale }: Setting): string | null =>
  scale ? t("setups.scale", { min: scale.min, max: scale.max, low: scale.ends[0], high: scale.ends[1] }) : null;

/** From what to what, once for both earbuds or for each one that changes. */
export interface Line {
  side: "left" | "right" | null;
  /** Null: these earbuds never say. */
  from: string | null;
  to: string;
}

export function linesOf(t: Translate, setting: Setting, from: readonly Plain[] | null, to: readonly Plain[]): Line[] {
  const word = (value: Plain) => inWords(t, setting, [value]);
  const same = (sides: readonly Plain[]) => sides.every((v) => v === sides[0]);
  if (same(to) && (!from || same(from))) return [{ side: null, from: from && word(from[0]), to: word(to[0]) }];
  return to.flatMap((value, i): Line[] =>
    from?.[i] === value ? [] : [{ side: i === 0 ? "left" : "right", from: from && word(from[i]), to: word(value) }],
  );
}

/** How the pair is set, for keeping: without what it did not say and what does nothing right now. */
export function valuesOf(settings: readonly Setting[]): Values {
  const values: Values = {};
  for (const { id, now, words } of settings) {
    if (now && !missing(id, settings) && now.every((v) => words(v) !== null)) values[id] = now;
  }
  return values;
}
