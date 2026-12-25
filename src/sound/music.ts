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

type Side = "a" | "b";
interface Music {
  state: "off" | "loading" | "playing";
  side: Side;
}

const OFF: Music = { state: "off", side: "b" };
const music = createStore<Music>(() => OFF);
let player: AbPlayer | null = null;
let hasLoop = false;

export const useMusic = () => music.use();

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

export async function playMusic(bands: EqBand[] | null, side: Side = "b"): Promise<void> {
  const p = getPlayer();
  // Browsers let sound start only right after a tap, so the player wakes up before the wait.
  const { sampleRate } = p.context;
  setMusicCurve(bands);
  p.select(side);
  music.set({ state: "loading", side });
  if (!hasLoop) {
    const loop = await renderReferenceLoop(2, sampleRate).catch(() => null);
    if (!loop) {
      music.set(OFF);
      throw new StudioError("sound.errNoAudio");
    }
    p.setBuffer(loop);
    hasLoop = true;
    // Stopped while it was still being made.
    if (music.get().state === "off") return;
  }
  if (!p.playing) p.play();
  music.set({ ...music.get(), state: "playing" });
}

/** Switches between the original and the curve while the music plays. */
export function listenTo(side: Side): void {
  if (music.get().state === "off") return;
  player?.select(side);
  music.set({ ...music.get(), side });
}

export function stopMusic(): void {
  player?.stop();
  music.set(OFF);
}
