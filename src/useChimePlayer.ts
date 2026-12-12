import { useCallback, useEffect, useRef, useState } from "react";

export interface ChimePlayer {
  playing: string | null;
  toggle(url: string): void;
  stop(): void;
}

/** One shared <audio> for the player, so only one chime plays at a time. */
export function useChimePlayer(onError: (msg: string) => void): ChimePlayer {
  const audioRef = useRef<HTMLAudioElement | null>(null);
  const tokenRef = useRef(0);
  const [playing, setPlaying] = useState<string | null>(null);

  const stop = useCallback(() => {
    tokenRef.current++;
    const a = audioRef.current;
    if (a) {
      a.pause();
      a.currentTime = 0;
    }
    setPlaying(null);
  }, []);

  const toggle = useCallback(
    (url: string) => {
      if (playing === url) {
        stop();
        return;
      }
      let a = audioRef.current;
      if (!a) {
        a = new Audio();
        a.preload = "auto";
        a.addEventListener("ended", () => setPlaying(null));
        audioRef.current = a;
      }
      const token = ++tokenRef.current;
      a.pause();
      a.src = url;
      a.currentTime = 0;
      setPlaying(url);
      a.play().catch((e: unknown) => {
        // A newer play()/stop() superseded this one: not an error.
        if (token !== tokenRef.current) return;
        setPlaying(null);
        if (!(e instanceof DOMException && e.name === "AbortError")) {
          onError(e instanceof Error ? e.message : String(e));
        }
      });
    },
    [onError, playing, stop],
  );

  useEffect(
    () => () => {
      tokenRef.current++;
      audioRef.current?.pause();
      audioRef.current = null;
    },
    [],
  );

  return { playing, toggle, stop };
}
