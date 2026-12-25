import type { ReactNode } from "react";
import { Ear, Hand, Headphones, Phone, SlidersVertical, Smartphone, Waves } from "lucide-react";
import type { IconType, SegOption } from "../components/ui";
import type { MessageKey } from "../i18n";
import type { TabId } from "../navigation";
import type { Holding } from "./holdings";

/** The pages of Controls, in the order of the list. The id is the `?section=` in the address. */
export const CONTROL_GROUPS = [
  { id: "noise", icon: Waves, titleKey: "controls.noiseControl", introKey: null },
  { id: "touch", icon: Hand, titleKey: "controls2.group.touch", introKey: null },
  { id: "calls", icon: Phone, titleKey: "controls2.group.calls", introKey: null },
  { id: "devices", icon: Smartphone, titleKey: "controls2.group.devices", introKey: null },
  { id: "wear", icon: Headphones, titleKey: "controls2.group.wear", introKey: null },
  { id: "hearing", icon: Ear, titleKey: "controls2.group.hearing", introKey: "controls2.group.hearingIntro" },
  { id: "expert", icon: SlidersVertical, titleKey: "controls2.group.expert", introKey: "controls2.group.expertIntro" },
] as const satisfies ReadonlyArray<{
  id: string;
  icon: IconType;
  titleKey: MessageKey;
  introKey: MessageKey | null;
}>;

export type ControlGroup = (typeof CONTROL_GROUPS)[number];
export type ControlGroupId = ControlGroup["id"];

/** How a setting is changed. `set` resolves to true unless the earbuds kept the old value. */
export type Control =
  | { kind: "switch"; checked: boolean | null; set: (next: boolean) => Promise<boolean> }
  | {
      kind: "choice";
      options: SegOption<string | number>[];
      value: string | number | null;
      set: (next: string | number) => Promise<boolean>;
      /** Icons above the words: for the noise mode. */
      tall?: boolean;
      /** A list to pick from instead of buttons side by side. */
      list?: boolean;
    }
  /** Has its own drawing, underneath the title; `bare` when that includes the title. */
  | { kind: "custom"; body: ReactNode; bare?: boolean }
  /** Nothing to change, only something to know. */
  | { kind: "note"; badge?: ReactNode };

/**
 * One setting, described once. The tiles on Home, the pages of Controls and the search all read
 * this, so a setting can't exist in one place and be missing in another.
 */
export interface ControlItem {
  /** Its place in the page and in search. The same setting has the same id in every family. */
  id: string;
  /** Its name in the session's `pending` and in the marks. */
  key: string;
  group: ControlGroupId;
  icon: IconType;
  titleKey: MessageKey;
  help?: ReactNode;
  /** The words people use for it, searched in English and in the current language. */
  keywordsKey?: MessageKey;
  /** Setting number or command, for "Show technical names". */
  tech?: string;
  /** What it is set to, in words. Null: the earbuds have not said. */
  value: string | null;
  control: Control;
  /** The earbuds never tell what it is set to, so it can be changed without knowing. */
  writeOnly?: boolean;
  /** Can't be used right now, for a reason the help gives. */
  disabled?: boolean;
  /** Another key whose write keeps this control waiting. */
  busyWith?: string;
  /** Gets a card to itself. */
  card?: boolean;
  /** Belongs to the setting above it: not named on its own in the list of pages. */
  minor?: boolean;
  /** More about it, under its row: a warning, the next step, a picture. */
  below?: ReactNode;
  /** For Home when the setting itself is a choice: what the tile's switch does. */
  tile?: { checked: boolean | null; set: (next: boolean) => void };
  /**
   * The same as plain values, for setups. Only for a control with its own drawing, or when the
   * number of a choice means something else on another pair. Empty: these earbuds ignore it.
   */
  holds?: Holding[];
  /** Can't work until something else is done: what Home says, and where to do it. */
  blocked?: { state: string; open: TabId };
}

/** True when a setting should be known but the earbuds have not answered. */
export const isUnread = (item: ControlItem) => item.value === null && !item.writeOnly;

type Choice = Extract<Control, { kind: "choice" }>;

/** `SegOption<T>` with its value type erased, for `Control`. */
export function choice<T extends string | number>(
  options: SegOption<T>[],
  value: T | null,
  set: (next: T) => Promise<boolean>,
  look: Pick<Choice, "tall" | "list"> = {},
): Choice {
  return { kind: "choice", options, value, set: (v) => set(v as T), ...look };
}

export const labelOf = <T extends string | number>(
  options: ReadonlyArray<{ value: T; label: string }>,
  value: T | null,
): string | null => options.find((o) => o.value === value)?.label ?? null;
