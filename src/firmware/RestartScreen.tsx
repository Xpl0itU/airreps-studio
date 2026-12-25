import { Bluetooth, ChevronRight } from "lucide-react";
import { useEffect, useRef, useState } from "react";
import { ConnectFailureNotice } from "../components/ConnectHelp";
import { Button } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";
import { useSession } from "../session";
import { cx } from "../util";
import { MaxCaseStep } from "./MaxCaseStep";
import type { FlashRun, NextEarbud } from "./run";
import { useReconnect } from "./useReconnect";

/** How long earbuds take to restart. The demo ones are only pretending. */
const RESTART_MS = 15_000;
const DEMO_RESTART_MS = 2_000;

/** Huilian earbuds find each other again in the case, once both are updated. */
const CASE_STEPS: MessageKey[] = ["fw.restart.caseIn", "fw.restart.caseOut", "fw.restart.thenConnect"];

const NEXT: Record<NextEarbud, MessageKey> = {
  left: "fw.restart.nextLeft",
  right: "fw.restart.nextRight",
  other: "fw.restart.nextOther",
};

/** What helps when they do not come back, in the order to try it. */
export function restartHelp(run: Pick<FlashRun, "family" | "device" | "result">): MessageKey[] {
  if (run.device.units === "headset") return ["postFlash.repair"];
  // Halfway, only the earbud that is done has restarted. The case would restart the other one too.
  if (run.result?.nextSide) return ["fw.restart.helpOut", "postFlash.repair"];
  return ["fw.restart.helpOut", "postFlash.yfyCase", "postFlash.repair"];
}

/** Whole seconds until the earbuds should be there again. */
function useSecondsLeft(run: FlashRun): number {
  const total = run.link.kind === "demo" ? DEMO_RESTART_MS : RESTART_MS;
  const [now, setNow] = useState(Date.now);
  const left = Math.max(0, Math.ceil(((run.restartedAt ?? 0) + total - now) / 1000));
  const counting = left > 0;
  useEffect(() => {
    if (!counting) return;
    const timer = setInterval(() => setNow(Date.now()), 250);
    return () => clearInterval(timer);
  }, [counting]);
  return left;
}

function Ring({ seconds, total }: { seconds: number; total: number }) {
  return (
    <span className="relative grid size-24 place-items-center" aria-hidden>
      <svg viewBox="0 0 96 96" className="absolute inset-0 -rotate-90">
        <circle cx="48" cy="48" r="44" fill="none" strokeWidth="5" className="stroke-white/10" />
        {seconds > 0 && (
          <circle
            cx="48"
            cy="48"
            r="44"
            fill="none"
            strokeWidth="5"
            strokeLinecap="round"
            pathLength={1}
            strokeDasharray="1"
            className="restart-ring stroke-teal"
            style={{ animationDuration: `${total}ms` }}
          />
        )}
      </svg>
      {seconds > 0 ? (
        <span translate="no" className="font-mono text-[26px] text-ink">
          {seconds}
        </span>
      ) : (
        <Bluetooth size={30} className="text-teal" />
      )}
    </span>
  );
}

/** One thing to try at a time, instead of a list nobody reads. */
function Help({ steps }: { steps: MessageKey[] }) {
  const { t } = useI18n();
  const [at, setAt] = useState(0);
  const place = useRef<HTMLElement>(null);
  // The button that opened this is gone, or the text above the one that was pressed is new.
  useEffect(() => place.current?.focus({ preventScroll: true }), [at]);
  return (
    <section ref={place} tabIndex={-1} className="card grid gap-3 p-4 outline-none">
      <p className="text-[13px] text-ink-3">{t("fw.restart.helpStep", { n: at + 1, total: steps.length })}</p>
      <p className="text-[14px] leading-relaxed text-ink-2">{t(steps[at])}</p>
      {at < steps.length - 1 && (
        <Button variant="ghost" className="-ms-3 justify-self-start" onClick={() => setAt(at + 1)}>
          {t("fw.restart.helpNext")} <ChevronRight size={15} aria-hidden className="rtl:rotate-180" />
        </Button>
      )}
    </section>
  );
}

/** The update is sent. Nothing is claimed before the earbuds are back and say what they run. */
export function RestartScreen({
  run,
  reading,
  onLeave,
}: {
  run: FlashRun;
  /** They are connected again, and their version is being read. */
  reading: boolean;
  onLeave: () => void;
}) {
  const { t } = useI18n();
  const seconds = useSecondsLeft(run);
  const { connectFailure } = useSession();
  const { reconnect, connecting: opening, tries } = useReconnect(run);
  const connecting = opening || reading;
  const [stuck, setStuck] = useState(false);
  const headset = run.device.units === "headset";
  const next = run.result?.nextSide;
  const ready = seconds === 0;
  const waiting = !ready || connecting;
  /** This try did not work, and Studio knows why: that explanation takes the place of the general help. */
  const failed = tries > 0 && !connecting && Boolean(connectFailure);
  const titles: MessageKey[] = [
    headset ? "fw.restart.headset" : next ? "fw.restart.oneEarbud" : "fw.restart.title",
    "fw.restart.ready",
  ];
  if (ready) titles.reverse();
  return (
    <div className="grid gap-5">
      <div className="grid justify-items-center gap-5 text-center">
        <Ring seconds={seconds} total={run.link.kind === "demo" ? DEMO_RESTART_MS : RESTART_MS} />
        <div role="status">
          <h1 tabIndex={-1} data-autofocus className="text-[26px] leading-tight font-semibold tracking-[-0.03em] outline-none">
            {/* Both titles take up their room, so the button below stays put when they change. */}
            <span className="grid">
              <span className="col-start-1 row-start-1">{t(titles[0])}</span>
              <span className="invisible col-start-1 row-start-1" aria-hidden>
                {t(titles[1])}
              </span>
            </span>
          </h1>
          <p className="mx-auto mt-2.5 max-w-[42ch] text-[15px] leading-relaxed text-ink-2">
            {next
              ? t(NEXT[next])
              : t(run.result?.restartConfirmed ? "fw.restart.sent" : "fw.restart.unconfirmed", { name: run.build.name })}
          </p>
        </div>
      </div>
      {headset && <MaxCaseStep />}
      {run.family === "huilian" && !next && (
        <ol className="card grid gap-2.5 p-4 text-[15px] leading-snug text-ink">
          {CASE_STEPS.map((step, i) => (
            <li key={step} className="flex items-start gap-3">
              <span className="font-mono text-ink-3">{i + 1}.</span>
              {t(step)}
            </li>
          ))}
        </ol>
      )}
      <Button
        variant="primary"
        size="lg"
        icon={Bluetooth}
        className="w-full"
        loading={connecting}
        disabled={!ready}
        onClick={() => void reconnect()}
      >
        {t(connecting ? "common.connecting" : "fw.restart.connect")}
      </Button>
      {failed ? (
        <div>
          {!headset && <p className="text-[14px] leading-relaxed text-ink-2">{t("fw.restart.helpOut")}</p>}
          <ConnectFailureNotice duringUpdate />
        </div>
      ) : stuck || (tries > 0 && !connecting) ? (
        <Help steps={restartHelp(run)} />
      ) : (
        <Button
          variant="ghost"
          className={cx("justify-self-center", waiting && "invisible")}
          disabled={waiting}
          onClick={() => setStuck(true)}
        >
          {t("fw.restart.stuck")}
        </Button>
      )}
      {!waiting && (stuck || tries > 0) && (
        <Button variant="ghost" className="justify-self-center" onClick={onLeave}>
          {t("fw.restart.later")}
        </Button>
      )}
    </div>
  );
}
