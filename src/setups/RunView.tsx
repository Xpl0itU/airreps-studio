import { useEffect, useRef } from "react";
import { Check, CircleCheck, Info, Minus, TriangleAlert, Undo2, X } from "lucide-react";
import { Button, Spinner, type IconType } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";
import { ReportThisButton } from "../report/ReportButtons";
import { useSession } from "../session";
import { cx } from "../util";
import { ChangeText } from "./ChangeText";
import { outcomeOf, type Outcome } from "./outcome";
import { resume, undo } from "./run";
import { SheetFooter } from "./SheetFooter";
import { closeSetup, isBusy, stopRun, undos, type Run, type Stays, type Step, type StepState } from "./state";
import { useEarbuds } from "./useSetups";

const ICON: Partial<Record<StepState, readonly [IconType, string]>> = {
  done: [Check, "bg-ok/15 text-ok"],
  sent: [Check, "bg-warn/15 text-warn"],
  failed: [X, "bg-bad/15 text-bad"],
  unsure: [X, "bg-warn/15 text-warn"],
  skipped: [Minus, "bg-white/5 text-ink-3"],
};

/** What the picture says, for those who can't see it, and what it does not say. */
const STATE: Partial<Record<StepState, MessageKey>> = {
  sent: "setups.step.sent",
  skipped: "setups.step.skipped",
  unsure: "setups.step.unsure",
};

function StepRow({ step, resting }: { step: Step; resting: boolean }) {
  const { t } = useI18n();
  const row = useRef<HTMLLIElement>(null);
  const { state, reason } = step;
  const [Icon, look] = ICON[state] ?? [null, "border border-line-strong text-ink-3"];
  useEffect(() => {
    if (state === "writing") row.current?.scrollIntoView({ block: "nearest" });
  }, [state]);
  const said = STATE[state] ?? (state === "waiting" && resting ? "setups.step.waiting" : null);
  return (
    <li ref={row} data-state={state} className="flex items-start gap-3 py-3">
      <span className={cx("grid size-5 flex-none place-items-center rounded-full", look)}>
        {state === "writing" ? <Spinner size={12} /> : Icon && <Icon size={12} strokeWidth={3} aria-hidden />}
        {state === "done" && <span className="sr-only">{t("setups.step.done")}</span>}
      </span>
      <div className="min-w-0 flex-1">
        <div className="text-[14.5px] leading-tight font-medium">{step.title}</div>
        <ChangeText lines={step.lines} scale={step.scale} />
        {said && <p className="mt-1 text-[13px] leading-snug text-ink-3">{t(said)}</p>}
        {reason && (
          <div className="mt-1.5 text-[13px] leading-snug text-ink-2">
            <p className="font-medium text-ink">{reason.title}</p>
            {reason.body && <p className="mt-0.5">{reason.body}</p>}
          </div>
        )}
        {step.says && <p className="mt-1 text-[13px] leading-snug text-warn">{step.says}</p>}
        {step.then && <p className="mt-1 text-[13px] leading-snug text-ink-3">{step.then}</p>}
      </div>
    </li>
  );
}

const TONE = {
  ok: <CircleCheck size={19} className="text-ok" />,
  info: <Info size={19} className="text-teal" />,
  warn: <TriangleAlert size={19} className="text-warn" />,
} as const satisfies Record<Outcome["tone"], unknown>;

const STAYS: Record<Stays["why"], MessageKey> = {
  unknown: "setups.stays.unknown",
  changed: "setups.stays.changed",
  silent: "setups.stays.silent",
};

/** One setup being written, or written back: each setting with what became of it. */
export function RunView({ run }: { run: Run }) {
  const { t } = useI18n();
  const { session } = useSession();
  const earbuds = useEarbuds();
  const all = undos.use();
  const heading = useRef<HTMLHeadingElement>(null);
  const gone = run.state === "lost" || session?.id !== run.session;
  const busy = isBusy(run) && !gone;
  const outcome = busy ? null : outcomeOf(t, run, gone);
  const body = outcome ? outcome.body : t("setups.busyBody");
  // The button that was pressed is gone, and this is the news.
  useEffect(() => heading.current?.focus(), [busy]);

  const failed = run.steps.find((s) => s.state === "failed");
  const waits = run.steps.some((s) => s.state === "waiting");
  const back = all.find((u) => u.run === (run.undoes ?? run.id));
  /** An undo can be repeated for what the earbuds did not answer. */
  const undoAgain = run.state === "done" && run.undoes !== null;
  const wide = "btn-wrap !min-h-12 w-full";
  return (
    <div className="flex min-h-full flex-col">
      <div role="status" className="flex items-start gap-3">
        <span aria-hidden className="mt-0.5 flex-none">
          {outcome ? TONE[outcome.tone] : <Spinner size={18} />}
        </span>
        <div className="min-w-0">
          <h3 ref={heading} tabIndex={-1} className="text-[15px] leading-snug font-semibold !outline-none">
            {outcome?.title ?? t(run.undoes === null ? "setups.busy" : "setups.undoBusy")}
          </h3>
          {body && <p className="mt-1 text-[13.5px] leading-relaxed text-ink-2">{body}</p>}
        </div>
      </div>
      <ul className="mt-3 divide-y divide-line">
        {run.steps.map((s) => (
          <StepRow key={s.id} step={s} resting={!busy} />
        ))}
      </ul>
      {!busy && run.undoes !== null && run.stays.length > 0 && (
        <ul className="mt-2 grid gap-1.5 text-[13px] leading-snug text-ink-3">
          {run.stays.map((s) => (
            <li key={s.id}>{t(STAYS[s.why], { setting: s.title })}</li>
          ))}
        </ul>
      )}
      {!busy && run.kept && <p className="mt-2 text-[13px] leading-snug text-ink-3">{t("setups.usualKept", { name: run.kept })}</p>}
      {failed?.reason?.error && !gone && (
        <ReportThisButton
          variant="link"
          className="mt-1 self-start"
          source="setups"
          message={[failed.title, failed.reason.title, failed.reason.body].filter(Boolean).join(": ")}
        />
      )}
      <div className="h-5" />
      <SheetFooter>
        {busy ? (
          <Button className={wide} disabled={run.state === "stopping"} onClick={stopRun}>
            {t(run.state === "stopping" ? "setups.stopping" : "common.stop")}
          </Button>
        ) : (
          <div className="grid gap-2 sm:grid-flow-col sm:auto-cols-fr">
            {earbuds && !gone && (
              <>
                {failed && (
                  <Button variant="primary" className={wide} onClick={() => void resume(earbuds, "again")}>
                    {t("common.tryAgain")}
                  </Button>
                )}
                {waits && (
                  <Button variant={failed ? "secondary" : "primary"} className={wide} onClick={() => void resume(earbuds, failed ? "skip" : "on")}>
                    {t(failed ? "setups.skip" : "setups.goOn")}
                  </Button>
                )}
                {back && (run.undoes === null || undoAgain) && (
                  <Button icon={Undo2} className={wide} onClick={() => void undo(earbuds, back)}>
                    {t(undoAgain ? "common.tryAgain" : "common.undo")}
                  </Button>
                )}
              </>
            )}
            {(!failed || gone) && (
              <Button variant={waits && !gone ? "secondary" : "primary"} className={wide} onClick={closeSetup}>
                {t("common.done")}
              </Button>
            )}
          </div>
        )}
      </SheetFooter>
    </div>
  );
}
