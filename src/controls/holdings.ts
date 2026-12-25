import type { MessageKey } from "../i18n";
import type { Gesture, Side } from "./GestureMap";
import { onOff, type KeyedOption } from "./options";
import type { SideChange } from "./SidePair";
import { labelOf, type ControlItem } from "./types";
import type { ControlsApi } from "./writers";

/** On or off, a level, or the name of a choice. */
export type Plain = boolean | number | string;

/**
 * What a setting holds, as plain values. Setups read many settings this way, save them, and
 * write them back to this pair or to a different one.
 */
export interface Holding {
  /** Part of saved and shared setups, so it stays the same for good. */
  id: string;
  title: string;
  /** One value, or left and right. Null: the earbuds did not say. */
  now: Plain[] | null;
  /** For what the settings leave out: asks the earbuds for `now`. */
  read?: () => Promise<Plain[] | null>;
  /** That was asked, and there was no answer. Firmware without the setting does the same. */
  silent?: boolean;
  /** Where a bare number does not say which way is more: the two ends of the scale, in words. */
  scale?: { min: string; max: string; ends: readonly [string, string] };
  /** A value in the words of its control; null when this pair does not have it. */
  words: (value: Plain) => string | null;
  /** Writes the sides that change. Resolves to true unless the earbuds kept an old value. */
  set: (next: Plain[]) => Promise<boolean>;
}

type Translate = ControlsApi["t"];

/**
 * Names for choices whose number means something else in another family. They are part of
 * saved and shared setups: add new ones, never change one.
 */
const NAMES: Partial<Record<MessageKey, string>> = {
  "controls.actVoiceControl": "siri",
  "controls.actPlayPause": "playPause",
  "controls.actNextTrack": "next",
  "controls.actPrevTrack": "previous",
  "controls.actAncTrans": "ancTransparency",
  "controls.actAncOffTrans": "ancOffTransparency",
  "controls.actOffTransAdaptive": "offTransparencyAdaptive",
  "controls.actCycleAll4": "allFour",
  "controls.actToggleGameMode": "gameMode",
  "controls2.gesture.nothing": "nothing",
  "controls2.gesture.changeNoise": "noiseMode",
  "controls2.gesture.allThree": "allThree",
  "controls2.gesture.hlSpatial": "spatialAndGame",
  "controls.ancSceneDefault": "standard",
  "controls.ancSceneDeep": "deep",
  "controls.ancSceneBalanced": "balanced",
  "controls.ancSceneMild": "mild",
  "controls.ancSceneIndoor": "indoor",
  "controls.ancSceneOutdoor": "outdoor",
};

/** A choice by its name, for one value or for left and right. */
export function namedChoice<T extends string | number>(
  about: Pick<Holding, "id" | "title">,
  options: ReadonlyArray<KeyedOption<T>>,
  held: ReadonlyArray<T | null>,
  write: (side: Side, value: T) => Promise<boolean>,
): Holding {
  const named = options.map((o) => ({ ...o, name: NAMES[o.key] ?? o.value }));
  // A code without a name stays as it is, so that it can be put back.
  const now = held.map((code) => named.find((o) => o.value === code)?.name ?? code);
  return {
    ...about,
    now: now.includes(null) ? null : (now as Plain[]),
    words: (name) => named.find((o) => o.name === name)?.label ?? null,
    set: async (next) => {
      // The same once more: the first time nobody answered.
      const again = next.every((name, at) => name === now[at]);
      for (const [at, name] of next.entries()) {
        if (name === now[at] && !again) continue;
        const code = named.find((o) => o.name === name)?.value ?? (name as T);
        if (!(await write(at === 0 ? "L" : "R", code))) return false;
      }
      return true;
    },
  };
}

/** What each press does, one entry per kind of press. */
export const gestureHoldings = <T extends string | number>(gestures: ReadonlyArray<Gesture<T>>): Holding[] =>
  gestures.map((g) => namedChoice({ id: `press.${g.pattern}`, title: g.title }, g.options, [g.left, g.right], g.set));

/** A level on a slider, or one for each earbud. Where there is only one, it is the left one. */
export function levels(
  about: Pick<Holding, "id" | "title">,
  now: number[] | null,
  { min, max, format, ends }: { min: number; max: number; format: (v: number) => string; ends?: readonly [string, string] },
  write: (change: SideChange) => Promise<boolean>,
): Holding {
  return {
    ...about,
    now,
    scale: ends && { min: format(min), max: format(max), ends },
    words: (v) => (typeof v === "number" && Number.isInteger(v) && v >= min && v <= max ? format(v) : null),
    set: (next) => {
      const again = next.every((v, at) => v === now?.[at]);
      const [left, right] = next.map((v, at) => (v === now?.[at] && !again ? undefined : (v as number)));
      return write({ left, right });
    },
  };
}

/** The plain values of a setting. A switch and a choice are that already. */
export function holdingsOf(t: Translate, item: ControlItem): Holding[] {
  if (item.holds) return item.holds;
  const { control } = item;
  const about = { id: item.id, title: t(item.titleKey) };
  if (control.kind === "switch") {
    return [
      {
        ...about,
        now: control.checked === null ? null : [control.checked],
        words: (v) => (typeof v === "boolean" ? onOff(t, v) : null),
        set: ([on]) => control.set(on as boolean),
      },
    ];
  }
  if (control.kind === "choice") {
    return [
      {
        ...about,
        now: control.value === null ? null : [control.value],
        words: (v) => labelOf(control.options, v as string | number),
        set: ([v]) => control.set(v as string | number),
      },
    ];
  }
  return [];
}
