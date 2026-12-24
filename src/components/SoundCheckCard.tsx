import { useEffect, useRef, useState, type ReactNode } from "react";
import { Square, Volume2 } from "lucide-react";
import { useI18n, type MessageKey } from "../i18n";
import {
  AudioBench,
  DEFAULT_VOLUME,
  DISCRETE_TEST_FREQS,
  type BenchSnapshot,
  type NoiseProfile,
  type StereoChannel,
} from "../lib/audioBench";
import { cx } from "../util";
import { Button, Card, ProgressBar, RangeSlider } from "./ui";

const CHANNELS: ReadonlyArray<{ id: StereoChannel; label: MessageKey }> = [
  { id: "left", label: "common.left" },
  { id: "center", label: "check.a.both" },
  { id: "right", label: "common.right" },
];
const NOISES: ReadonlyArray<{ id: NoiseProfile; label: MessageKey }> = [
  { id: "cabin", label: "testSound.rumble" },
  { id: "cafe", label: "testSound.cafe" },
  { id: "white", label: "testSound.hiss" },
];

const hertz = (hz: number) => (hz >= 1000 ? `${Math.round(hz / 100) / 10} kHz` : `${Math.round(hz)} Hz`);

/** Every test sound to play freely, for people who know what they are listening for. */
export function SoundCheckCard() {
  const { t } = useI18n();
  const benchRef = useRef<AudioBench | null>(null);
  const [snap, setSnap] = useState<BenchSnapshot | null>(null);
  const [failed, setFailed] = useState(false);

  useEffect(() => {
    // Phones keep playing a page that is no longer visible.
    const stop = () => benchRef.current?.stop();
    window.addEventListener("pagehide", stop);
    return () => {
      window.removeEventListener("pagehide", stop);
      benchRef.current?.dispose();
      benchRef.current = null;
    };
  }, []);

  /** Made on the first tap: browsers only allow sound after one. */
  const bench = () => {
    if (!benchRef.current) {
      benchRef.current = new AudioBench({ browserEqEnabled: false });
      benchRef.current.subscribe(setSnap);
    }
    return benchRef.current;
  };
  const toggle = (playing: boolean, play: (b: AudioBench) => void) => {
    try {
      if (playing) bench().stop();
      else play(bench());
    } catch {
      setFailed(true);
    }
  };
  const mode = snap?.mode ?? "idle";
  const volume = Math.round((snap?.volume ?? DEFAULT_VOLUME) * 100);

  return (
    <Card title={t("testSound.title")} bodyClassName="grid gap-5">
      <p className="text-[13.5px] leading-relaxed text-ink-3">{t("testSound.desc")}</p>
      {failed && <p className="notice notice-warn">{t("check.soundFailed")}</p>}

      <Group title={t("testSound.sides")} help={t("testSound.sidesHelp")}>
        {CHANNELS.map(({ id, label }) => {
          const on = mode === "chime" && snap?.chimeChannel === id;
          return (
            <SoundButton key={id} on={on} onClick={() => toggle(on, (b) => b.playStereoChime(id))}>
              {t(label)}
            </SoundButton>
          );
        })}
      </Group>

      <Group title={t("testSound.sweep")} help={t("testSound.sweepHelp")}>
        <SoundButton on={mode === "sweep"} onClick={() => toggle(mode === "sweep", (b) => b.startSweep())}>
          {mode === "sweep" ? (
            <span className="inline-flex items-center gap-2">
              <Square size={13} fill="currentColor" aria-hidden />
              <span className="min-w-16 text-start tabular-nums">{hertz(snap!.sweepHz)}</span>
            </span>
          ) : (
            t("testSound.sweepPlay")
          )}
        </SoundButton>
        {mode === "sweep" && (
          <ProgressBar className="min-w-40 flex-1 self-center" percent={snap!.sweepProgress * 100} label={t("testSound.sweep")} />
        )}
      </Group>

      <Group title={t("testSound.steady")} help={t("testSound.steadyHelp")}>
        {NOISES.map(({ id, label }) => {
          const on = mode === "noise" && snap?.noiseProfile === id;
          return (
            <SoundButton key={id} on={on} onClick={() => toggle(on, (b) => b.startNoise(id))}>
              {t(label)}
            </SoundButton>
          );
        })}
      </Group>

      <Group title={t("testSound.tones")} help={t("testSound.tonesHelp")}>
        {DISCRETE_TEST_FREQS.map(({ hz }) => {
          const on = mode === "tone" && snap?.toneHz === hz;
          return (
            <SoundButton key={hz} on={on} onClick={() => toggle(on, (b) => b.startDiscreteTone(hz))}>
              {hertz(hz)}
            </SoundButton>
          );
        })}
      </Group>

      <div className="flex items-center gap-4">
        <Volume2 size={18} aria-hidden className="flex-none text-ink-3" />
        <div className="min-w-0 flex-1">
          <RangeSlider
            label={t("testSound.volume")}
            min={5}
            max={100}
            step={5}
            value={volume}
            valueText={`${volume} %`}
            onChange={(v) => bench().setVolume(v / 100)}
          />
        </div>
      </div>
    </Card>
  );
}

function Group({ title, help, children }: { title: string; help: string; children: ReactNode }) {
  return (
    <div role="group" aria-label={title}>
      <div className="text-[15px] leading-tight font-medium">{title}</div>
      <p className="mt-1 text-[13px] leading-snug text-ink-3">{help}</p>
      <div className="mt-2.5 flex flex-wrap gap-2">{children}</div>
    </div>
  );
}

function SoundButton({ on, onClick, children }: { on: boolean; onClick: () => void; children: ReactNode }) {
  return (
    <Button aria-pressed={on} className={cx("!h-11", on && "!border-coral/60 !bg-coral/15")} onClick={onClick}>
      {children}
    </Button>
  );
}
