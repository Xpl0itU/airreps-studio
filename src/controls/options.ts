import { CircleOff, Ear, Headphones, Sparkles, Wind } from "lucide-react";
import type { MessageKey } from "../i18n";
import type { SegOption } from "../components/ui";
import type { ControlsApi } from "./writers";

/** The noise modes under one name and one picture, whichever family has them. */
const NOISE_MODES = {
  off: ["controls.ancOff", CircleOff],
  wind: ["controls.wind", Wind],
  anc: ["controls.ancOn", Headphones],
  transparency: ["controls.transparency", Ear],
  adaptive: ["controls.adaptive", Sparkles],
} as const;
export type NoiseMode = keyof typeof NOISE_MODES;

export const noiseModes = <M extends NoiseMode>(t: ControlsApi["t"], modes: readonly M[]): SegOption<M>[] =>
  modes.map((value) => ({ value, label: t(NOISE_MODES[value][0]), icon: NOISE_MODES[value][1] }));

/** Options from a table of value and text. */
export const options = <T extends string | number>(
  t: ControlsApi["t"],
  table: ReadonlyArray<readonly [T, MessageKey]>,
): SegOption<T>[] => table.map(([value, key]) => ({ value, label: t(key) }));

export const onOff = (t: ControlsApi["t"], on: boolean | null): string | null =>
  on === null ? null : t(on ? "controls2.on" : "common.off");

/** What both earbuds are set to, or each of them when they differ. */
export const bothSides = (t: ControlsApi["t"], left: number, right: number, format: (v: number) => string): string =>
  left === right ? format(left) : t("controls2.pair.values", { left: format(left), right: format(right) });
