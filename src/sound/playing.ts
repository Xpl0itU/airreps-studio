import { useEffect } from "react";
import { HUILIAN_EQ_CUSTOM_ID } from "../lib/huilian";
import { DEFAULT_FREQUENCIES, computeFrequencyResponse, type EqBand } from "../lib/peq";
import type { StoredCurve } from "../lib/peqDecode";
import type { Session } from "../session";
import type { SendableCurve } from "./curve";
import { readEarbudSounds, readHuilianEq, readHuilianOwn, type EarbudSound, type EarbudState, type LiveCurve } from "./earbudSounds";
import type { PairMemory } from "./pairMemory";

/** What the earbuds play, as far as Studio has read it or sent it itself. */
export type Playing =
  | { kind: "checking" }
  /** These earbuds can't be asked, and nothing was sent since they connected. */
  | { kind: "unknown" }
  | {
      kind: "curve";
      /** Null when Studio could not read or understand it. */
      curve: SendableCurve | null;
      temporary: boolean;
      /** The entry of the list on the earbuds that is chosen. */
      sound: EarbudSound | null;
      /** The curve as Studio sent it; null for one that was only read. */
      sent: LiveCurve | null;
    }
  /** A sound style of the maker, of which only the number is known. */
  | { kind: "style"; id: number };

const playingLive = (live: LiveCurve, sound: EarbudSound | null = null): Playing => ({
  kind: "curve",
  curve: live.curve,
  temporary: !live.kept && sound?.sig !== live.curve.sig,
  sound,
  sent: live,
});

export function playingOn(s: Session, { sounds, huilian, live }: EarbudState): Playing {
  switch (s.chipset) {
    case "yfy": {
      const index = s.settings.eqPresetIndex;
      const sound = (Array.isArray(sounds) && sounds.find((x) => x.presetIndex === index)) || null;
      // A saved curve is judged by what the slot holds, as soon as that was read back.
      if (live?.presetIndex === index && !(live.kept && sound?.sig)) return playingLive(live, sound);
      if (sounds === null || sounds === "reading" || (sound && sound.curve === undefined)) return { kind: "checking" };
      if (!sound) return { kind: "unknown" };
      const { curve: stored, sig } = sound;
      const curve = stored && sig ? { bands: stored.bands, coefs: stored.coefs, sig } : null;
      return { kind: "curve", curve, temporary: false, sound, sent: null };
    }
    case "huilian": {
      if (!huilian || huilian === "reading") return { kind: "checking" };
      const { presets, saved } = huilian;
      if (presets && presets.current !== HUILIAN_EQ_CUSTOM_ID) return { kind: "style", id: presets.current };
      if (live && !(live.kept && saved)) return playingLive({ ...live, kept: live.kept || saved?.sig === live.curve.sig });
      // Without the list of styles nobody knows whether one of them plays instead.
      return saved && (presets || live)
        ? { kind: "curve", curve: saved, temporary: false, sound: null, sent: live?.curve.sig === saved.sig ? live : null }
        : { kind: "unknown" };
    }
    case "hr":
      return s.settings.eqPreset === null ? { kind: "unknown" } : { kind: "style", id: s.settings.eqPreset };
    case "bluetrum":
      return live ? playingLive(live) : { kind: "unknown" };
  }
}

/**
 * Where the curve in the editor is, compared with what plays. `original`: "Hold for original"
 * is on. `browser`: these earbuds take no curve, so only the browser plays it.
 */
export type CurveState =
  | "saved"
  | "oneSide"
  | "trying"
  | "original"
  | "draft"
  | "checking"
  | "notSent"
  | "browser"
  | "offline";

export function curveState(playing: Playing | null, sig: string, memory?: PairMemory): CurveState {
  if (!playing) return "offline";
  if (playing.kind === "checking") return "checking";
  if (playing.kind === "unknown") return "notSent";
  if (playing.kind === "style" || playing.curve?.sig !== sig) return "draft";
  if (playing.temporary) return "trying";
  return playing.sound?.slot && memory?.oneSided[playing.sound.slot] ? "oneSide" : "saved";
}

/** Ten gains from low to high for a small picture. */
export const gainsOf = (bands: readonly EqBand[]) => computeFrequencyResponse(bands, DEFAULT_FREQUENCIES);

export type Response = (freqs: readonly number[]) => number[];

/** A maker's own curve, drawn around its average so that its shape shows. */
export const centered = ({ responseDb }: StoredCurve): Response => (freqs) => {
  const db = responseDb(freqs);
  const mean = db.reduce((a, b) => a + b, 0) / db.length;
  return db.map((v) => v - mean);
};

/** The picture of a stored sound: what the owner drew when that is known, else the whole curve. */
export function soundPicture({ slot, sig, curve }: EarbudSound, memory: PairMemory): Response | null {
  const kept = slot && memory.slots[slot];
  const drawn = kept && kept.sig === sig ? kept.bands : null;
  if (drawn) return (freqs) => computeFrequencyResponse(drawn, freqs);
  return curve ? centered(curve) : null;
}

/** Reads what a page needs to say what plays. Safe to call from several pages. */
export function useReadPlaying(session: Session | null, scope: "playing" | "all"): void {
  const index = session?.chipset === "yfy" ? session.settings.eqPresetIndex : null;
  useEffect(() => {
    if (session?.chipset === "yfy") void readEarbudSounds(session, scope);
    if (session?.chipset === "huilian") {
      void readHuilianEq(session);
      if (scope === "all") void readHuilianOwn(session);
    }
    // Not on every settings change: only another connection or another sound needs a look.
  }, [session?.id, index, scope]);
}
