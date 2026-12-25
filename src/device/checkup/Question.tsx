import { useEffect, useRef, useState } from "react";
import { ChevronLeft, CircleOff, Headphones, Play, Square, Undo2 } from "lucide-react";
import { Button, Spinner } from "../../components/ui";
import { useI18n, type MessageKey } from "../../i18n";
import { AudioBench } from "../../lib/audioBench";
import { stableDeviceKey } from "../../lib/deviceKey";
import { useSession, type Session } from "../../session";
import { cx } from "../../util";
import { useNoiseSwitch } from "./changes";
import { readLink } from "./facts";
import { answersFor, SKIP, type Facts, type StepId } from "./rules";
import { PHONE_BALANCE_HELP, SOUNDS, STEP_VIEW, type SoundId } from "./steps";
import { useStartHere } from "./useStartHere";

/** One question at a time: what to do, the sound or switch it needs, and the possible answers. */
export function Question({
  session,
  step,
  number,
  facts,
  onAnswer,
  onBack,
  onEnd,
}: {
  session: Session;
  step: StepId;
  number: number;
  facts: Facts;
  onAnswer: (value: string) => void;
  /** Null at the first question. */
  onBack: (() => void) | null;
  onEnd: () => void;
}) {
  const { host } = useSession();
  const { t } = useI18n();
  const view = STEP_VIEW[step];
  const headsetSwap = facts.headset && step === "swap";
  const body = headsetSwap
    ? "check.q.swapHeadsetBody"
    : ((step === "phone-balance" && PHONE_BALANCE_HELP[host.os]) || (!facts.tips && view.noTips) || view.body);
  const options = view.options as Record<string, MessageKey>;
  const heading = useStartHere();
  // Answering a question about a sound nobody played would only look like a test.
  const [ready, setReady] = useState(!view.sound && step !== "noise");
  const [looking, setLooking] = useState(false);
  const [stillGone, setStillGone] = useState(false);
  const open = useRef(false);
  useEffect(() => {
    open.current = true;
    return () => {
      open.current = false;
    };
  }, []);

  const answer = async (value: string) => {
    if (looking) return;
    if (step !== "partner-case" || value !== "back") return onAnswer(value);
    // Studio can see this one for itself.
    setLooking(true);
    const both = await readLink(session);
    // Skipped or left while it looked: then this is no answer any more.
    if (!open.current) return;
    setLooking(false);
    if (both) onAnswer(value);
    else setStillGone(true);
  };

  return (
    <section className="card p-4 sm:p-6">
      <div className="-mt-2 -me-2 flex min-h-10 items-center justify-between gap-3">
        <p className="text-[13px] text-ink-3">{t("check.question", { n: number })}</p>
        <Button variant="ghost" onClick={onEnd}>
          {t("check.end")}
        </Button>
      </div>
      <h2
        ref={heading}
        tabIndex={-1}
        className="mt-1 scroll-mt-32 text-[19px] leading-snug font-semibold tracking-[-0.02em] !outline-none"
      >
        {t(headsetSwap ? "check.q.swapHeadset" : view.title)}
      </h2>
      <p className="mt-2 text-[14.5px] leading-relaxed text-ink-2">{t(body)}</p>
      {view.dropsLink && (
        <p className="mt-2 text-[13.5px] leading-relaxed text-ink-3">
          {t(stableDeviceKey(session) === null ? "check.linkLost" : "check.linkLostKept")}
        </p>
      )}

      {view.sound && <SoundButton sound={view.sound} onPlayed={() => setReady(true)} />}
      {step === "noise" && <NoiseCompare session={session} onReady={() => setReady(true)} />}
      {stillGone && <p className="notice notice-warn mt-4">{t("check.stillGone")}</p>}

      <div className="mt-5 grid gap-2" role="group" aria-label={t("check.answers")}>
        {answersFor(step, facts).map((value) => (
          <button
            key={value}
            type="button"
            className="flex min-h-12 items-center gap-3 rounded-[14px] border border-line-strong bg-raised px-4 py-2.5 text-start text-[15px] leading-snug text-ink transition-colors hover:bg-white/[0.07] disabled:opacity-45 aria-disabled:opacity-45"
            disabled={!ready}
            // Only dimmed while it looks: a disabled button would lose the keyboard focus.
            aria-disabled={looking || undefined}
            onClick={() => void answer(value)}
          >
            {looking && value === "back" && <Spinner size={16} />}
            {t(options[value])}
          </button>
        ))}
      </div>
      {!ready && (
        <p className="mt-3 text-[13px] text-ink-3">{t(view.sound ? "check.playFirst" : "check.switchFirst")}</p>
      )}

      <div className="mt-4 flex flex-wrap justify-between gap-2 border-t border-line pt-3">
        {onBack && (
          <Button variant="ghost" icon={ChevronLeft} className="-ms-2" onClick={onBack}>
            {t("check.previous")}
          </Button>
        )}
        <Button variant="ghost" className="-me-2 ms-auto" onClick={() => onAnswer(SKIP)}>
          {t("check.skip")}
        </Button>
      </div>
    </section>
  );
}

/** The second tap of a double tap would stop the sound before anybody heard it. */
const STOP_AFTER_MS = 500;

/** Plays a test sound through whatever this phone or computer plays to. */
function SoundButton({ sound, onPlayed }: { sound: SoundId; onPlayed: () => void }) {
  const { t } = useI18n();
  const bench = useRef<AudioBench | null>(null);
  const startedAt = useRef(0);
  const [playing, setPlaying] = useState(false);
  const [failed, setFailed] = useState(false);
  useEffect(
    () => () => {
      bench.current?.dispose();
      bench.current = null;
    },
    [],
  );

  const toggle = () => {
    if (playing) {
      if (performance.now() - startedAt.current > STOP_AFTER_MS) bench.current?.stop();
      return;
    }
    try {
      if (!bench.current) {
        bench.current = new AudioBench({ browserEqEnabled: false });
        bench.current.subscribe((snap) => setPlaying(snap.mode !== "idle"));
      }
      SOUNDS[sound](bench.current);
      startedAt.current = performance.now();
      onPlayed();
    } catch {
      setFailed(true);
    }
  };
  return (
    <div className="mt-4">
      <button
        type="button"
        className={cx(
          "flex w-full items-center gap-4 rounded-[18px] border px-4 py-3.5 text-start transition-colors",
          playing ? "border-coral/50 bg-coral/10" : "border-line-strong bg-well hover:bg-white/[0.05]",
        )}
        onClick={toggle}
      >
        <span className="grid size-12 flex-none place-items-center rounded-full bg-coral text-[#1a0f0e]">
          {playing ? <Square size={18} fill="currentColor" /> : <Play size={20} fill="currentColor" className="ms-0.5" />}
        </span>
        <span className="text-[16px] font-medium">{t(playing ? "check.stopSound" : "check.playSound")}</span>
        {playing && (
          <span aria-hidden className="eq-bars ms-auto text-coral">
            <i />
            <i />
            <i />
          </span>
        )}
      </button>
      {failed && <p className="notice notice-warn mt-3">{t("check.soundFailed")}</p>}
    </div>
  );
}

/** Noise cancelling off and on, side by side. The owner's own mode comes back afterwards. */
function NoiseCompare({ session, onReady }: { session: Session; onReady: () => void }) {
  const { act, toast } = useSession();
  const { t } = useI18n();
  const noise = useNoiseSwitch(session);
  const [tried, setTried] = useState<readonly ("on" | "off")[]>([]);
  const [now, setNow] = useState<"on" | "off" | null>(null);
  const [busy, setBusy] = useState(false);

  const switchTo = async (mode: "on" | "off") => {
    if (busy) return;
    setBusy(true);
    const ok = await act("check", async () => {
      await noise.to(mode);
      return true;
    }, { errorTitle: t("check.fixFailed") });
    setBusy(false);
    if (!ok) return;
    setNow(mode);
    const next = [...new Set([...tried, mode])];
    setTried(next);
    if (next.length === 2) onReady();
  };

  const notRestored = useRef(() => {});
  notRestored.current = () => toast({ tone: "warning", title: t("check.restoreFailed"), body: t("check.restoreFailedBody") });
  // Also when a switch still runs or just failed: nobody may be left without their own mode.
  useEffect(() => () => void noise.leave().catch(() => notRestored.current()), [noise]);

  return (
    <div className="mt-4">
      <div className="grid grid-cols-2 gap-2">
        {(["off", "on"] as const).map((mode) => (
          <button
            key={mode}
            type="button"
            aria-pressed={now === mode}
            aria-disabled={busy || undefined}
            className={cx(
              "grid min-h-18 place-items-center content-center gap-1.5 rounded-[16px] border px-2 py-3 text-[14px] leading-tight font-medium transition-[background-color,border-color,opacity] aria-disabled:opacity-60",
              now === mode ? "border-coral/60 bg-coral/12 text-ink" : "border-line-strong bg-well text-ink-2 hover:bg-white/[0.05]",
            )}
            onClick={() => void switchTo(mode)}
          >
            {mode === "off" ? <CircleOff size={18} /> : <Headphones size={18} />}
            {t(mode === "off" ? "check.noiseOff" : "check.noiseOn")}
          </button>
        ))}
      </div>
      <p className="mt-2.5 flex gap-2 text-[13px] leading-snug text-ink-3">
        <Undo2 size={14} aria-hidden className="mt-0.5 flex-none" />
        {t(noise.restores ? "check.noiseRestore" : "check.noiseStays")}
      </p>
    </div>
  );
}
