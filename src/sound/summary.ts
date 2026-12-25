import { useI18n } from "../i18n";
import { DEFAULT_FREQUENCIES } from "../lib/peq";
import { useMark } from "../controls/marks";
import { useSession } from "../session";
import { useEarbudState } from "./earbudSounds";
import { usePairMemory } from "./pairMemory";
import { gainsOf, playingOn, soundPicture, useReadPlaying } from "./playing";
import { playingTitle } from "./titles";

/** What the Home screen shows about the sound. Filled by the Sound section. */
export interface SoundSummary {
  /** Name of the preset or the owner's own curve. */
  name: string;
  /** Gains in dB from low to high for the small curve; null when the curve isn't known. */
  gains: number[] | null;
  /**
   * `saved`: stored on the earbuds and playing. `trying`: playing until the earbuds restart.
   * `draft`: only in this browser. `unconfirmed`: sent, and the earbuds did not answer.
   * `unknown`: Studio can't tell.
   */
  state: "saved" | "trying" | "draft" | "unconfirmed" | "unknown";
}

/** What the connected earbuds play; null without earbuds and while Studio is still reading. */
export function useSoundSummary(): SoundSummary | null {
  const { session } = useSession();
  const { t } = useI18n();
  const state = useEarbudState(session);
  const memory = usePairMemory(session?.chipset === "yfy" ? session : null);
  const unconfirmed = useMark("hrEq") === "sent" && session?.chipset === "hr";
  useReadPlaying(session, "playing");
  if (!session) return null;
  const playing = playingOn(session, state);
  if (playing.kind === "checking") return null;
  if (state.original) return { name: t("sound.state.original"), gains: null, state: "trying" };
  const name = playingTitle(t, session.chipset, playing, memory);
  if (name === null) return { name: t("sound.unknownSound"), gains: null, state: "unknown" };
  if (playing.kind !== "curve") return { name, gains: null, state: unconfirmed ? "unconfirmed" : "saved" };
  const { sound, curve, temporary } = playing;
  if (sound && !temporary) return { name, gains: soundPicture(sound, memory)?.(DEFAULT_FREQUENCIES) ?? null, state: "saved" };
  return { name, gains: curve && gainsOf(curve.bands), state: temporary ? "trying" : "saved" };
}
