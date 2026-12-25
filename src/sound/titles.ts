import type { MessageKey } from "../i18n";
import { HUILIAN_EQ_CUSTOM_ID } from "../lib/huilian";
import type { PresetId } from "../lib/peq";
import type { Session } from "../session";
import type { NamedCurve } from "./curve";
import { isUntouched, type Draft, type SoundSource } from "./draft";
import type { EarbudSound } from "./earbudSounds";
import { gallerySound } from "./gallery";
import type { KeptSlot, PairMemory } from "./pairMemory";
import type { Playing } from "./playing";
import { NO_TONE } from "./tone";

export type Translate = (key: MessageKey, params?: Record<string, string | number>) => string;

/** What is added to every curve for the person and the earbuds. */
export interface Layers {
  /** The earbuds' own sound underneath. With it, "no change" is that sound and not a flat curve. */
  onTop: boolean;
  /** Tune to my hearing is on, so even "no change" is one. */
  tuned: boolean;
}

export const galleryTitle = (t: Translate, id: PresetId, onTop: boolean) =>
  t(id === "flat" && onTop ? "sound.preset.original" : `sound.preset.${id}`);

export function galleryAbout(t: Translate, id: PresetId, { onTop, tuned }: Layers): string {
  if (id === "flat" && tuned) return t("sound.aboutTunedOnly");
  return t(id === "flat" && onTop ? "sound.presetDesc.original" : `sound.presetDesc.${id}`);
}

export const UNNAMED = { link: "sound.incomingNoName", file: "sound.loadedNoName" } as const satisfies Record<SoundSource, MessageKey>;

/** The owner's name for the curve in the editor, else one that says where it came from. */
export function draftTitle(t: Translate, draft: Draft, onTop: boolean): string {
  if (draft.name) return draft.name;
  const origin = gallerySound(draft.origin);
  if (origin && isUntouched(draft)) return galleryTitle(t, origin.id, onTop);
  if (draft.from) return t(UNNAMED[draft.from]);
  if (!origin || origin.id === "flat") return t("sound.ownCurve");
  return t("sound.myVersion", { name: t(`sound.preset.${origin.id}`) });
}

/** The title of a curve that Studio sent or stored. */
export function curveTitle(t: Translate, sound: Omit<NamedCurve, "curve"> | KeptSlot): string {
  const { name, origin = null, from = null, bands, base } = sound;
  const onTop = base !== null;
  return draftTitle(t, { name, origin, from, bands: bands ?? [], tone: NO_TONE, onTop }, onTop);
}

/** One line under the name: what the ready-made sound does, or whose curve it is. */
export function draftAbout(t: Translate, draft: Draft, layers: Layers): string {
  const origin = gallerySound(draft.origin);
  if (origin && isUntouched(draft)) return galleryAbout(t, origin.id, layers);
  if (draft.from) return t(draft.from === "link" ? "sound.aboutShared" : "sound.aboutFile");
  return t(layers.onTop ? "sound.aboutOnTop" : "sound.aboutOwn");
}

/** The name of an entry of the list on the earbuds. Slots have no name of their own there. */
export function soundTitle(t: Translate, sound: EarbudSound, memory: PairMemory): string {
  if (sound.builtIn) return t("sound.builtIn", { n: sound.builtIn });
  const kept = sound.slot && memory.slots[sound.slot];
  if (kept && kept.sig === sound.sig) return curveTitle(t, kept);
  if (sound.curve === undefined) return t("sound.state.checking");
  return t(sound.curve ? "sound.ownCurve" : "sound.slotUnread");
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
  const { sound, temporary, sent } = playing;
  if (sound && !temporary) return soundTitle(t, sound, memory);
  return sent ? curveTitle(t, sent) : t("sound.ownCurve");
}
