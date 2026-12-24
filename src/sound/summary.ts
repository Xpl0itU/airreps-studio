import { useI18n } from "../i18n";
import { useSession } from "../session";
import { useEarbudState } from "./earbudSounds";
import { usePairMemory } from "./pairMemory";
import { gainsOf, playingOn, soundGains, useReadPlaying } from "./playing";
import { soundTitle, styleTitle } from "./titles";

/** What the Home screen shows about the sound. Filled by the Sound section. */
export interface SoundSummary {
  /** Name of the preset or the owner's own curve. */
  name: string;
  /** Gains in dB from low to high for the small curve; null when the curve isn't known. */
  gains: number[] | null;
  /**
   * `saved`: stored on the earbuds and playing. `trying`: playing until the earbuds restart.
   * `draft`: only in this browser. `unknown`: Studio can't tell.
   */
  state: "saved" | "trying" | "draft" | "unknown";
}

/** What the connected earbuds play; null without earbuds and while Studio is still reading. */
export function useSoundSummary(): SoundSummary | null {
  const { session } = useSession();
  const { t } = useI18n();
  const state = useEarbudState(session);
  const memory = usePairMemory(session?.chipset === "yfy" ? session : null);
  useReadPlaying(session, "playing");
  if (!session) return null;
  const playing = playingOn(session, state);
  switch (playing.kind) {
    case "checking":
      return null;
    case "unknown":
      return { name: t("sound.unknownSound"), gains: null, state: "unknown" };
    case "style":
      return { name: styleTitle(t, session.chipset, playing.id), gains: null, state: "saved" };
    case "curve": {
      const { sound, curve, temporary, name } = playing;
      if (sound && !temporary) return { name: soundTitle(t, sound, memory), gains: soundGains(sound, memory), state: "saved" };
      return {
        name: name || t("sound.ownCurve"),
        gains: curve && gainsOf(curve.bands),
        state: temporary ? "trying" : "saved",
      };
    }
  }
}
