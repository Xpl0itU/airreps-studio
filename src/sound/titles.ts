import type { MessageKey } from "../i18n";
import { HUILIAN_EQ_CUSTOM_ID } from "../lib/huilian";
import type { PresetId } from "../lib/peq";
import type { Session } from "../session";
import { isUntouched, type Draft } from "./draft";
import type { EarbudSound } from "./earbudSounds";
import { gallerySound } from "./gallery";
import type { PairMemory } from "./pairMemory";
import type { Playing } from "./playing";

export type Translate = (key: MessageKey, params?: Record<string, string | number>) => string;

/** With the earbuds' own sound underneath, "no change" is that sound and not a flat curve. */
export const galleryTitle = (t: Translate, id: PresetId, onTop: boolean) =>
  t(id === "flat" && onTop ? "sound.preset.original" : `sound.preset.${id}`);

export const galleryAbout = (t: Translate, id: PresetId, onTop: boolean) =>
  t(id === "flat" && onTop ? "sound.presetDesc.original" : `sound.presetDesc.${id}`);

/** The owner's name for the curve in the editor, else one that says where it came from. */
export function draftTitle(t: Translate, draft: Draft, onTop: boolean): string {
  if (draft.name) return draft.name;
  const origin = gallerySound(draft.origin);
  if (origin && isUntouched(draft)) return galleryTitle(t, origin.id, onTop);
  if (!origin || origin.id === "flat") return t("sound.ownCurve");
  return t("sound.myVersion", { name: t(`sound.preset.${origin.id}`) });
}

/** The name of an entry of the list on the earbuds. Slots have no name of their own there. */
export function soundTitle(t: Translate, sound: EarbudSound, memory: PairMemory): string {
  if (sound.builtIn) return t("sound.builtIn", { n: sound.builtIn });
  const kept = sound.slot && memory.slots[sound.slot];
  return (kept && kept.sig === sound.sig && kept.name) || t("sound.ownCurve");
}

const HR_STYLES = [0, 1, 2, 3, 4, 5, 6] as const;
const HUILIAN_STYLES = [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 14, 15, 16, 17, 18, 19, HUILIAN_EQ_CUSTOM_ID] as const;

/** The maker's name for a style, or its number when Studio does not know it. */
export function styleTitle(t: Translate, chipset: Session["chipset"], id: number): string {
  const hr = chipset === "hr" ? HR_STYLES.find((x) => x === id) : undefined;
  if (hr !== undefined) return t(`sound.hrStyle.${hr}`);
  const huilian = chipset === "huilian" ? HUILIAN_STYLES.find((x) => x === id) : undefined;
  if (huilian !== undefined) return t(`sound.hlStyle.${huilian}`);
  return t("sound.styleN", { n: id });
}

/** The name of what the earbuds play, or null when Studio can't tell. */
export function playingTitle(
  t: Translate,
  chipset: Session["chipset"],
  playing: Playing | null,
  memory: PairMemory,
): string | null {
  if (playing?.kind === "style") return styleTitle(t, chipset, playing.id);
  if (playing?.kind !== "curve") return null;
  const { sound, temporary, name } = playing;
  return sound && !temporary ? soundTitle(t, sound, memory) : name || t("sound.ownCurve");
}
