import { Check, MonitorSmartphone, PackageOpen, TriangleAlert, X } from "lucide-react";
import { useEffect, useState } from "react";
import { CountingText } from "../components/CountingText";
import { Button } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";
import { textOf, type Said } from "../lib/say";
import { useTechNames } from "../techNames";
import { cx } from "../util";
import { EarbudFill } from "./EarbudFill";
import { STEP, stopRun, type FlashRun, type Step } from "./run";
import { UpdateHeading } from "./UpdateHeading";

const STEPS: { step: Step; label: MessageKey }[] = [
  { step: STEP.check, label: "fw.step.check" },
  { step: STEP.prepare, label: "fw.step.prepare" },
  { step: STEP.copy, label: "fw.step.copy" },
  { step: STEP.compare, label: "fw.step.compare" },
  { step: STEP.restart, label: "fw.step.restart" },
];

/** The browser tab says how far the update is, for people who look at something else. */
function useTitlePercent(text: string) {
  const { t } = useI18n();
  useEffect(
    () => () => {
      document.title = t("app.title");
    },
    [t],
  );
  useEffect(() => {
    document.title = text;
  }, [text]);
}

function Steps({ current }: { current: Step }) {
  const { t } = useI18n();
  return (
    // Each column is as wide as its words need: "Подготовка" is twice as long as "Copy".
    <ol className="grid grid-cols-[repeat(5,auto)] gap-1">
      {STEPS.map(({ step, label }) => {
        const done = step < current;
        const now = step === current;
        return (
          <li
            key={step}
            aria-current={now ? "step" : undefined}
            className={cx(
              "grid content-start justify-items-center gap-2 text-center text-[12px] leading-tight [overflow-wrap:anywhere]",
              done ? "text-ok" : now ? "text-ink" : "text-ink-3",
            )}
          >
            <span className={cx("grid size-4 place-items-center rounded-full", now && "bg-warn/25")}>
              {done ? (
                <Check size={14} aria-hidden />
              ) : (
                <span className={cx("size-2 rounded-full", now ? "bg-warn" : "bg-white/20")} />
              )}
            </span>
            {t(label)}
          </li>
        );
      })}
    </ol>
  );
}

const TIME_LEFT = {
  whole: ["fw.install.lessThanMinute", "fw.install.oneMinute", "fw.install.minutes"],
  earbud: ["fw.install.lessThanMinuteEach", "fw.install.oneMinuteEach", "fw.install.minutesEach"],
} as const satisfies Record<string, readonly [MessageKey, MessageKey, MessageKey]>;

/** Which of the two earbuds this is, where each one needs an update of its own. */
function earbudNumber({ device, progress: { side }, otherSideDone }: FlashRun): 1 | 2 | null {
  if (device.units !== "one-by-one" || (side !== "left" && side !== "right")) return null;
  return otherSideDone && otherSideDone !== side ? 2 : 1;
}

function timeText(run: FlashRun): { key: MessageKey; params: { n: number } } | null {
  const n = run.timeLeft.minutes;
  if (n === null) return null;
  const words = TIME_LEFT[run.device.units === "one-by-one" && run.progress.side !== "both" ? "earbud" : "whole"];
  return { key: words[Math.min(n, 2)], params: { n } };
}

/** Huilian earbuds have no second copy: stopping halfway can leave one without firmware. */
const stoppingIsRisky = (run: FlashRun) => run.family === "huilian" && run.progress.step >= STEP.prepare;

function StopUpdate({ run }: { run: FlashRun }) {
  const { t } = useI18n();
  const [asking, setAsking] = useState(false);
  // Its place stays, so that nothing above it moves.
  if (run.installing) return <div aria-hidden className="h-12" />;
  if (!asking || run.stopping) {
    return (
      <Button
        variant="ghost"
        size="lg"
        className="justify-self-center"
        loading={run.stopping}
        onClick={() => (stoppingIsRisky(run) ? setAsking(true) : stopRun())}
      >
        {t(run.stopping ? "fw.install.stopping" : "fw.install.stop")}
      </Button>
    );
  }
  return (
    <div className="notice notice-bad text-[14px]" role="alertdialog" aria-labelledby="fw-stop">
      <TriangleAlert size={16} aria-hidden className="mt-0.5 flex-none" />
      <div>
        <p id="fw-stop" className="leading-relaxed text-ink">
          {t("fw.install.stopRisk")}
        </p>
        <div className="mt-3 flex flex-wrap gap-2.5">
          <Button variant="primary" autoFocus onClick={() => setAsking(false)}>
            {t("fw.install.keepGoing")}
          </Button>
          <Button variant="danger" icon={X} onClick={stopRun}>
            {t("fw.install.stopAnyway")}
          </Button>
        </div>
      </div>
    </div>
  );
}

/** What the engine is at, in words. Its page counter is for people who want the technical side. */
function SaysNow({ report, tech }: { report: unknown; tech: boolean }) {
  const { t } = useI18n();
  const text = (report as Partial<Said> | null | undefined)?.text;
  // What an engine says without a translation is for the log.
  if (!text) return tech && report ? textOf(t, report) : null;
  return tech || !/^flash\.(write|clear)\./.test(text.key) ? <CountingText text={text} /> : null;
}

/** From here on the time gets long enough to wonder, and Studio itself waits ten minutes. */
const LONG_WAIT_S = 60;

/** Whole seconds since the command that installs it. No earbud reports how far it is with that. */
function useSecondsInstalling({ installingSince }: FlashRun): number | null {
  const [now, setNow] = useState(Date.now);
  useEffect(() => {
    if (installingSince === null) return;
    setNow(Date.now());
    const timer = setInterval(() => setNow(Date.now()), 1000);
    return () => clearInterval(timer);
  }, [installingSince]);
  return installingSince === null ? null : Math.max(0, Math.round((now - installingSince) / 1000));
}

const asClock = (seconds: number) => `${Math.floor(seconds / 60)}:${String(seconds % 60).padStart(2, "0")}`;

/** The update while it runs: how far, which earbud, how long, and what not to do. */
export function InstallingScreen({ run }: { run: FlashRun }) {
  const { t } = useI18n();
  const tech = useTechNames();
  const { step, report } = run.progress;
  const percent = Math.min(100, Math.floor(run.progress.percent));
  const title = t("fw.install.title", { name: run.build.name });
  useTitlePercent(`${percent}% · ${title}`);
  const installing = useSecondsInstalling(run);
  const time =
    installing === null
      ? timeText(run)
      : { key: "fw.install.elapsed" as const, params: { time: asClock(installing) } };
  const longWait = installing !== null && installing >= LONG_WAIT_S;
  const which = earbudNumber(run);
  const headset = run.device.units === "headset";
  return (
    <div className="grid gap-6">
      <div className="text-center">
        <UpdateHeading className="font-mono text-[14px] [overflow-wrap:anywhere] text-ink-2">{title}</UpdateHeading>
        {which && <p className="mt-1.5 text-[15px] font-medium text-ink">{t("fw.install.which", { n: which })}</p>}
      </div>
      <EarbudFill run={run} />
      <div className="text-center">
        <p translate="no" className="font-mono text-[64px] leading-none tracking-[-0.06em] text-ink">
          {percent}
          <span className="ms-1 text-[28px] tracking-normal text-ink-3">%</span>
        </p>
        <p className="mt-3 min-h-[1.5em] text-[15px] text-ink-2">{time && <CountingText text={time} />}</p>
        <p className="mt-1 min-h-[2.8em] text-[13px] leading-snug text-ink-3">
          <SaysNow report={report} tech={tech} />
        </p>
        {longWait && <p className="mt-1 text-[13px] leading-snug text-ink-2">{t("fw.install.longWait")}</p>}
      </div>
      <div className="grid gap-4">
        <div
          role="progressbar"
          aria-label={title}
          aria-valuemin={0}
          aria-valuemax={100}
          aria-valuenow={percent}
          className="update-bar h-2 overflow-hidden rounded-full bg-white/10"
        >
          <span className="block h-full rounded-full" style={{ width: `${percent}%` }} />
        </div>
        <Steps current={step} />
      </div>
      <p className="sr-only" role="status">
        {longWait
          ? t("fw.install.longWait")
          : t("fw.install.spoken", { step: t(STEPS[step].label), percent: Math.floor(percent / 10) * 10 })}
      </p>
      <ul className="grid gap-2.5 rounded-2xl border border-warn/30 bg-warn/[0.07] px-4 py-3.5 text-[14px] leading-snug text-[#f6d48f]">
        <li className="flex items-center gap-3">
          <PackageOpen size={18} aria-hidden className="flex-none" />
          {t(headset ? "fw.install.keepNear" : "fw.install.keepOut")}
        </li>
        <li className="flex items-center gap-3">
          <MonitorSmartphone size={18} aria-hidden className="flex-none" />
          {t("fw.install.keepOpen")}
        </li>
      </ul>
      <StopUpdate run={run} />
    </div>
  );
}
