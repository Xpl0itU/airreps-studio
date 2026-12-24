/**
 * The built-in piece of music to judge a curve with. Side "a" is the original, side "b" has
 * the curve and is as loud, so the louder one can't win.
 */
import { renderReferenceLoop } from "../lib/audioBench";
import { loudnessMatchDb } from "../lib/findMySound";
import { AbPlayer, audioSupported } from "../lib/listeningAudio";
import { createDefaultBands, type EqBand } from "../lib/peq";
import { StudioError } from "../lib/say";
import { createStore } from "./store";

export type MusicState = "off" | "loading" | "playing";

const state = createStore<MusicState>(() => "off");
let player: AbPlayer | null = null;
let hasLoop = false;

export const useMusic = () => state.use();

function getPlayer(): AbPlayer {
  if (!audioSupported()) throw new StudioError("sound.errNoAudio");
  return (player ??= new AbPlayer());
}

/** `bands` is null while the earbuds apply the curve themselves: then nothing is added here. */
export function setMusicCurve(bands: EqBand[] | null): void {
  if (!player) return;
  const curve = bands ?? createDefaultBands();
  player.setVariant("b", curve, loudnessMatchDb(curve));
}

/** Starts the music, or only switches between the original and the curve. */
export async function playMusic(bands: EqBand[] | null, side: "a" | "b" = "b"): Promise<void> {
  const p = getPlayer();
  // Browsers let sound start only right after a tap, so the player wakes up before the wait.
  const { sampleRate } = p.context;
  setMusicCurve(bands);
  p.select(side);
  if (p.playing) return;
  if (!hasLoop) {
    state.set("loading");
    const loop = await renderReferenceLoop(2, sampleRate).catch(() => null);
    if (!loop) {
      state.set("off");
      throw new StudioError("sound.errNoAudio");
    }
    p.setBuffer(loop);
    hasLoop = true;
    // Stopped while it was still being made.
    if (state.get() !== "loading") return;
  }
  p.play();
  state.set("playing");
}

export function listenTo(side: "a" | "b"): void {
  player?.select(side);
}

export function stopMusic(): void {
  player?.stop();
  state.set("off");
}
