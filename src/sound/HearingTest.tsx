import { useEffect, useMemo, useRef, useState } from "react";
import { Ear, Play, RotateCcw } from "lucide-react";
import { MiniCurve } from "../components/EqGraph";
import { Button, ProgressBar, RangeSlider, Switch } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";
import { TonePlayer, audioSupported } from "../lib/listeningAudio";
import { createDefaultBands } from "../lib/peq";
import {
  MAX_BOOST_DB,
  createStaircase,
  emptyThresholds,
  hasUsableMeasurements,
  recordThreshold,
  stepStaircase,
  thresholdsToCurve,
  tuningTracks,
  type Staircase,
  type TuningThresholds,
} from "../lib/personalTuning";
import { cx, formatDb } from "../util";
import { useAskBeforeClosing } from "./dialogs";
import type { Tuning } from "./tuning";

const TRACKS = tuningTracks();
const SAMPLE_LEVEL_DB = -25;
/** The answer buttons unlock once the first pulse of a tone has played. */
const ANSWER_UNLOCK_MS = 400;

type Phase = "idle" | "volume" | "test";

const NOT_KEPT = {
  unnamed: "sound.hearing.notKept",
  refused: "sound.hearing.notStored",
} as const satisfies Record<NonNullable<Tuning["notKept"]>, MessageKey>;

/**
 * "Tune to my hearing": a short listening test whose result is a gentle boost on top of any
 * curve. `tuning` is null without earbuds, because the result belongs to a pair.
 */
export function HearingTest({ tuning }: { tuning: Tuning | null }) {
  const { t, locale } = useI18n();
  const supported = useMemo(() => audioSupported(), []);
  const result = tuning?.result ?? null;
  const player = useRef<TonePlayer | null>(null);
  const [phase, setPhase] = useState<Phase>("idle");
  const [trackIndex, setTrackIndex] = useState(0);
  const [stair, setStair] = useState<Staircase>(() => createStaircase());
  const [thr, setThr] = useState<TuningThresholds>(emptyThresholds);
  const [toneOn, setToneOn] = useState(false);
  /** The current presentation has actually played, so an answer refers to a real tone. */
  const [presented, setPresented] = useState(false);
  const [noResult, setNoResult] = useState(false);
  /** While the slider moves; the earbuds get the value when it is let go. */
  const [shownAmount, setShownAmount] = useState<number | null>(null);
  const timers = useRef(new Set<number>());

  const getPlayer = () => (player.current ??= new TonePlayer());

  const later = (fn: () => void, ms: number) => {
    const id = window.setTimeout(() => {
      timers.current.delete(id);
      fn();
    }, ms);
    timers.current.add(id);
  };
  const clearTimers = () => {
    timers.current.forEach((id) => window.clearTimeout(id));
    timers.current.clear();
  };

  /** Stop sound and timers and invalidate the current presentation. */
  const halt = () => {
    clearTimers();
    player.current?.stop();
    setToneOn(false);
    setPresented(false);
  };

  useEffect(
    () => () => {
      timers.current.forEach((id) => window.clearTimeout(id));
      player.current?.dispose();
    },
    [],
  );

  const cancel = () => {
    halt();
    setPhase("idle");
  };

  // Another pair (or none) in the middle of a test: its result would be about both.
  useEffect(() => cancel, [tuning?.scope]);

  const track = TRACKS[trackIndex];
  const asking = useAskBeforeClosing(phase === "test" && (trackIndex > 0 || stair.trials > 0) ? "answers" : null);

  const playTrial = () => {
    if (!track) return;
    halt();
    const secs = getPlayer().play(track.freq, stair.level, track.ear === "left" ? -1 : 1);
    setToneOn(true);
    later(() => setPresented(true), ANSWER_UNLOCK_MS);
    later(() => setToneOn(false), secs * 1000);
  };

  // Each new presentation plays automatically after a short, slightly random pause so
  // the timing does not give the answer away.
  useEffect(() => {
    if (phase !== "test") return;
    halt();
    if (!asking) later(playTrial, 450 + Math.random() * 500);
  }, [phase, trackIndex, stair.trials, asking]);

  const finish = (final: TuningThresholds) => {
    halt();
    setPhase("idle");
    // Nothing heard at all: keep any earlier result rather than saving a flat guess.
    if (!hasUsableMeasurements(final)) {
      setNoResult(true);
      return;
    }
    tuning?.set({
      v: 1,
      measuredAt: Date.now(),
      thresholds: final,
      curve: thresholdsToCurve(final),
      enabled: true,
      amount: result?.amount ?? 1,
    });
  };

  const answer = (heard: boolean) => {
    if (!track || !presented) return;
    halt();
    const next = stepStaircase(stair, heard);
    if (!next.done) {
      setStair(next);
      return;
    }
    const nextThr = recordThreshold(thr, track, next.threshold);
    setThr(nextThr);
    if (trackIndex + 1 >= TRACKS.length) {
      finish(nextThr);
      return;
    }
    setTrackIndex(trackIndex + 1);
    setStair(createStaircase());
  };

  const begin = () => {
    halt();
    setNoResult(false);
    setThr(emptyThresholds());
    setTrackIndex(0);
    setStair(createStaircase());
    setPhase("test");
  };

  const amount = shownAmount ?? result?.amount ?? 1;
  const curve = useMemo(() => (result?.curve ?? []).map((g) => g * amount), [result, amount]);
  const canTest = supported && tuning !== null;
  const start = (
    <Button variant={result ? "secondary" : "primary"} className="mt-5 !h-12 w-full" disabled={!canTest} onClick={() => setPhase("volume")}>
      {t(result ? "sound.hearing.again" : "sound.hearing.start")}
    </Button>
  );

  if (phase === "volume") {
    return (
      <>
        <h3 className="text-[16px] font-semibold">{t("sound.hearing.volumeTitle")}</h3>
        <p className="mt-2 text-[14px] leading-relaxed text-ink-2">{t("sound.hearing.volumeBody")}</p>
        <p className="mt-2 text-[14px] leading-relaxed text-ink-2">{t("sound.hearing.how")}</p>
        <div className="mt-6 grid gap-2">
          <Button icon={Play} className="!h-12" onClick={() => getPlayer().play(1000, SAMPLE_LEVEL_DB, 0)}>
            {t("sound.hearing.sample")}
          </Button>
          <Button variant="primary" className="!h-12" onClick={begin}>
            {t("sound.hearing.ready")}
          </Button>
        </div>
      </>
    );
  }

  if (phase === "test" && track) {
    return (
      <>
        <ProgressBar percent={(trackIndex / TRACKS.length) * 100} label={t("sound.hearing.progressLabel")} />
        <p className="mt-2 text-[13px] text-ink-3">{t("sound.hearing.progress", { n: trackIndex + 1, total: TRACKS.length })}</p>
        <div className="flex flex-1 flex-col items-center justify-center py-10 text-center">
          <span
            className={cx(
              "mb-4 grid size-20 place-items-center rounded-full border transition-colors",
              toneOn ? "border-teal/60 bg-teal/15 text-teal" : "border-line-strong text-ink-3",
            )}
          >
            <Ear size={32} className={track.ear === "left" ? "" : "-scale-x-100"} />
          </span>
          <div className="text-[18px] font-semibold">{t(track.ear === "left" ? "sound.hearing.left" : "sound.hearing.right")}</div>
          <p className="mt-1 text-[14px] text-ink-2" role="status">
            {t(toneOn ? "sound.hearing.playing" : "sound.hearing.question")}
          </p>
        </div>
        <div className="grid grid-cols-2 gap-2">
          <Button className="btn-wrap !min-h-14 !text-[15px]" disabled={!presented} onClick={() => answer(false)}>
            {t("sound.hearing.no")}
          </Button>
          <Button variant="primary" className="btn-wrap !min-h-14 !text-[15px]" disabled={!presented} onClick={() => answer(true)}>
            {t("sound.hearing.yes")}
          </Button>
        </div>
        <Button variant="ghost" icon={RotateCcw} className="mt-2 !h-11" onClick={playTrial}>
          {t("sound.hearing.repeat")}
        </Button>
      </>
    );
  }

  return (
    <>
      <p className="text-[14px] leading-relaxed text-ink-2">{t("sound.hearing.intro")}</p>
      {!supported && <p className="notice notice-warn mt-4">{t("sound.errNoAudio")}</p>}
      {tuning === null && <p className="notice notice-info mt-4">{t("sound.hearing.connectFirst")}</p>}
      {tuning?.notKept && <p className="notice notice-info mt-4">{t(NOT_KEPT[tuning.notKept])}</p>}
      {noResult && (
        <p className="notice notice-warn mt-4" role="status">
          {t("sound.hearing.noResult")}
        </p>
      )}
      {result && tuning && (
        <div className="well mt-4 px-4 py-4">
          <div className="flex items-center gap-4">
            <MiniCurve bands={createDefaultBands(curve)} width={110} height={44} className="flex-none" />
            <div className="min-w-0 text-[13.5px] leading-snug">
              {t("sound.hearing.result", { db: formatDb(Math.max(0, ...curve)) })}
              <span className="mt-0.5 block text-[12.5px] text-ink-3">
                {t("sound.hearing.measured", { date: new Date(result.measuredAt).toLocaleDateString(locale) })}
              </span>
            </div>
          </div>
          <div className="mt-3 flex min-h-11 items-center gap-4 border-t border-line pt-3">
            <span className="min-w-0 flex-1 text-[14px] font-medium">{t("sound.hearing.use")}</span>
            <Switch
              label={t("sound.hearing.use")}
              checked={result.enabled}
              onChange={(enabled) => tuning.adjust({ enabled })}
            />
          </div>
          <div className="mt-2 flex min-h-11 items-center gap-3 text-[13.5px]">
            <span className="flex-none">{t("sound.hearing.amount")}</span>
            <RangeSlider
              label={t("sound.hearing.amount")}
              valueText={`${Math.round(amount * 100)}%`}
              min={0}
              max={100}
              step={5}
              value={Math.round(amount * 100)}
              disabled={!result.enabled}
              onChange={(v) => setShownAmount(v / 100)}
              onCommit={(v) => {
                setShownAmount(null);
                tuning.adjust({ amount: v / 100 });
              }}
            />
            <span className="w-11 flex-none text-end font-mono tabular-nums">{Math.round(amount * 100)}%</span>
          </div>
        </div>
      )}
      {start}
      <p className="mt-4 text-[12.5px] leading-snug text-ink-3">{t("sound.hearing.disclaimer", { max: MAX_BOOST_DB })}</p>
    </>
  );
}
