import { Bluetooth, ChevronRight, RotateCw } from "lucide-react";
import { useEffect, useState } from "react";
import { ConnectFailureNotice } from "../components/ConnectHelp";
import { Button } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";
import { MaxCaseStep } from "./MaxCaseStep";
import type { FlashRun } from "./run";
import { useReconnect } from "./useReconnect";

/** How long earbuds take to restart. The demo ones are only pretending. */
const RESTART_MS = 15_000;
const DEMO_RESTART_MS = 2_000;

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
        <span className="font-mono text-[26px] text-ink">{seconds}</span>
      ) : (
        <RotateCw size={28} className="text-teal" />
      )}
    </span>
  );
}

/** One thing to try at a time, instead of a list nobody reads. */
function Help({ steps }: { steps: MessageKey[] }) {
  const { t } = useI18n();
  const [at, setAt] = useState(0);
  return (
    <section className="card grid gap-3 p-4" aria-live="polite">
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
export function RestartScreen({ run, onLeave }: { run: FlashRun; onLeave: () => void }) {
  const { t } = useI18n();
  const seconds = useSecondsLeft(run);
  const { reconnect, connecting, tries } = useReconnect(run);
  const [stuck, setStuck] = useState(false);
  const headset = run.device.units === "headset";
  const next = run.result?.nextSide;
  const ready = seconds === 0;
  return (
    <div className="grid gap-5">
      <div className="grid justify-items-center gap-5 text-center">
        <Ring seconds={seconds} total={run.link.kind === "demo" ? DEMO_RESTART_MS : RESTART_MS} />
        <div role="status">
          <h1 tabIndex={-1} data-autofocus className="text-[26px] leading-tight font-semibold tracking-[-0.03em] outline-none">
            {t(headset ? "fw.restart.headset" : next ? "fw.restart.oneEarbud" : "fw.restart.title")}
          </h1>
          <p className="mx-auto mt-2.5 max-w-[42ch] text-[15px] leading-relaxed text-ink-2">
            {next
              ? t(next === "left" ? "fw.restart.nextLeft" : "fw.restart.nextRight")
              : t(run.result?.restartConfirmed ? "fw.restart.sent" : "fw.restart.unconfirmed", { name: run.build.name })}
          </p>
          {run.family === "huilian" && !next && (
            <p className="mx-auto mt-2 max-w-[42ch] text-[15px] leading-relaxed text-ink-2">
              {t("postFlash.huilianCase")}
            </p>
          )}
        </div>
      </div>
      {headset && <MaxCaseStep />}
      <Button
        variant="primary"
        size="lg"
        icon={Bluetooth}
        className="w-full"
        loading={connecting}
        disabled={!ready || connecting}
        onClick={() => void reconnect()}
      >
        {t(connecting ? "common.connecting" : "fw.restart.connect")}
      </Button>
      {tries > 0 && !connecting && <ConnectFailureNotice />}
      {(stuck || tries > 0) && !connecting ? (
        <Help steps={restartHelp(run)} />
      ) : (
        ready &&
        !connecting && (
          <Button variant="ghost" className="justify-self-center" onClick={() => setStuck(true)}>
            {t("fw.restart.stuck")}
          </Button>
        )
      )}
      {ready && !connecting && (stuck || tries > 0) && (
        <Button variant="ghost" className="justify-self-center" onClick={onLeave}>
          {t("fw.restart.later")}
        </Button>
      )}
    </div>
  );
}
