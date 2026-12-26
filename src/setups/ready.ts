import { Armchair, Dumbbell, MoonStar, PhoneCall, TrainFront } from "lucide-react";
import type { IconType } from "../components/ui";
import type { Plain } from "../controls/holdings";
import type { MessageKey } from "../i18n";
import { find, type Setting, type SettingId, type Values } from "./settings";

interface Wish {
  id: SettingId;
  /** For both earbuds. `atMost` leaves a value that is lower already. */
  to: Plain | { atMost: number };
  whyKey: MessageKey;
  /** Not needed on a pair that has this other setting. */
  insteadOf?: SettingId;
}

interface ReadySetup {
  id: "commute" | "gym" | "sleep" | "calls" | "home";
  icon: IconType;
  titleKey: MessageKey;
  aboutKey: MessageKey;
  wishes: readonly Wish[];
}

/** Setups for everybody. A pair gets the part of one that it supports. */
export const READY: readonly ReadySetup[] = [
  {
    id: "commute",
    icon: TrainFront,
    titleKey: "setups.commute",
    aboutKey: "setups.commute.about",
    wishes: [
      { id: "noise", to: "anc", whyKey: "setups.commute.noise" },
      { id: "ancStrength", to: 100, whyKey: "setups.commute.strength" },
      { id: "wind", to: true, whyKey: "setups.commute.wind" },
      { id: "loudSound", to: true, whyKey: "setups.commute.loudSound" },
      { id: "touchWorn", to: true, whyKey: "setups.commute.touchWorn" },
      { id: "inEar", to: true, whyKey: "setups.commute.inEar" },
    ],
  },
  {
    id: "gym",
    icon: Dumbbell,
    titleKey: "setups.gym",
    aboutKey: "setups.gym.about",
    wishes: [
      { id: "noise", to: "transparency", whyKey: "setups.gym.noise" },
      { id: "conversation", to: false, whyKey: "setups.gym.conversation" },
      { id: "pressStrength", to: { atMost: 40 }, whyKey: "setups.gym.pressStrength" },
      { id: "inEar", to: false, whyKey: "setups.gym.inEar" },
    ],
  },
  {
    id: "sleep",
    icon: MoonStar,
    titleKey: "setups.sleep",
    aboutKey: "setups.sleep.about",
    wishes: [
      { id: "noise", to: "anc", whyKey: "setups.sleep.noise" },
      { id: "conversation", to: false, whyKey: "setups.sleep.conversation" },
      { id: "pressStrength", to: { atMost: 10 }, whyKey: "setups.sleep.pressStrength" },
      { id: "press.2", to: "nothing", whyKey: "setups.sleep.press", insteadOf: "pressStrength" },
      { id: "touchWorn", to: true, whyKey: "setups.sleep.touchWorn" },
      { id: "headGestures", to: false, whyKey: "setups.sleep.headGestures" },
      { id: "siri", to: false, whyKey: "setups.sleep.siri" },
      { id: "caseSound", to: false, whyKey: "setups.sleep.caseSound" },
      { id: "chimeVolume", to: { atMost: 3 }, whyKey: "setups.sleep.chimeVolume" },
      { id: "inEar", to: true, whyKey: "setups.sleep.inEar" },
    ],
  },
  {
    id: "calls",
    icon: PhoneCall,
    titleKey: "setups.calls",
    aboutKey: "setups.calls.about",
    wishes: [
      { id: "noise", to: "transparency", whyKey: "setups.calls.noise" },
      { id: "wind", to: true, whyKey: "setups.calls.wind" },
      { id: "conversation", to: false, whyKey: "setups.calls.conversation" },
      { id: "headGestures", to: true, whyKey: "setups.calls.headGestures" },
      { id: "headAnswer", to: "nod", whyKey: "setups.calls.headAnswer" },
      { id: "endCall", to: 1, whyKey: "setups.calls.endCall" },
      { id: "siri", to: true, whyKey: "setups.calls.siri" },
    ],
  },
  {
    id: "home",
    icon: Armchair,
    titleKey: "setups.home",
    aboutKey: "setups.home.about",
    wishes: [
      { id: "noise", to: "transparency", whyKey: "setups.home.noise" },
      { id: "wind", to: false, whyKey: "setups.home.wind" },
      { id: "conversation", to: true, whyKey: "setups.home.conversation" },
      { id: "personalVolume", to: true, whyKey: "setups.home.personalVolume" },
      { id: "caseSound", to: false, whyKey: "setups.home.caseSound" },
      { id: "chimeVolume", to: { atMost: 6 }, whyKey: "setups.home.chimeVolume" },
      { id: "inEar", to: true, whyKey: "setups.home.inEar" },
    ],
  },
];

export type ReadyId = ReadySetup["id"];

export const readyById = (id: ReadyId) => READY.find((r) => r.id === id)!;

/** The part of a ready-made setup that this pair supports. */
export function readyValues({ wishes }: ReadySetup, settings: readonly Setting[]): Values {
  const values: Values = {};
  for (const { id, to, insteadOf } of wishes) {
    const setting = find(settings, id);
    if (!setting || setting.silent || (insteadOf && find(settings, insteadOf))) continue;
    if (typeof to === "object") {
      values[id] = setting.now?.map((v) => Math.min(v as number, to.atMost)) ?? [to.atMost];
    } else if (setting.words(to) !== null) {
      values[id] = [to];
    }
  }
  return values;
}

/** A setup that comes down to a single setting is not one: that is what Controls is for. */
const FEWEST = 2;
export const readyFor = (settings: readonly Setting[]): ReadySetup[] =>
  READY.filter((r) => Object.keys(readyValues(r, settings)).length >= FEWEST);
