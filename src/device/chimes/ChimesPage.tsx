import {
  CircleHelp,
  Headphones,
  RotateCcw,
  ScanSearch,
  Send,
  ShieldCheck,
  SlidersHorizontal,
  TriangleAlert,
  X,
} from "lucide-react";
import type { ReactNode } from "react";
import { DoubleTapGuard } from "../../components/DoubleTapGuard";
import { Button, ProgressBar, type IconType } from "../../components/ui";
import { useI18n, type MessageKey } from "../../i18n";
import { textOf } from "../../lib/say";
import { soundCheckLines } from "../../lib/soundRestore";
import { ReportThisButton } from "../../report/ReportButtons";
import { openReport } from "../../report/store";
import { useSession, type YfySession } from "../../session";
import { errorKey, isRunning, startChimeCheck, stopChimeCheck, useChimeCheck } from "./check";
import { Outcome, Result } from "./Result";
import { titleOf, verdictOf, worthAnotherTry } from "./verdict";

/** The engine's own texts for these speak of a repair that was cut off. */
const FAILED: Partial<Record<MessageKey, MessageKey>> = {
  "sounds.err.linkDropped": "sounds.check.err.linkDropped",
  "sounds.err.silent": "sounds.check.err.silent",
  "sounds.err.otherSilent": "sounds.check.err.otherSilent",
  "sounds.err.refused": "sounds.check.err.refused",
};
/** The owner can put these right alone, and the text says how. */
const NO_REPORT: readonly MessageKey[] = ["sounds.err.linkDropped", "sounds.err.needBoth", "sounds.err.download"];

/** For the report: English, with the step or value that was the reason. */
const messageOf = (error: unknown) => (error instanceof Error ? error.message : String(error));

/** Opens the report form with the result already in it. */
function SendButton({ title, message, primary }: { title: MessageKey; message: string; primary: boolean }) {
  const { t } = useI18n();
  return (
    <Button
      variant={primary ? "primary" : "secondary"}
      icon={Send}
      aria-haspopup="dialog"
      onClick={() =>
        openReport({
          source: "sound-check",
          category: "sound",
          description: t("sounds.check.report", { result: t(title) }),
          message,
        })
      }
    >
      {t("sounds.check.send")}
    </Button>
  );
}

function BeforeStart({ stopped }: { stopped: boolean }) {
  const { t } = useI18n();
  return (
    <div className="grid gap-3 text-[14.5px] leading-relaxed text-ink-2">
      {stopped && <p className="font-medium text-ink">{t("sounds.check.stopped")}</p>}
      <p className="flex items-start gap-3">
        <Headphones size={18} aria-hidden className="mt-0.5 flex-none text-ink-3" />
        {t("sounds.check.takeOut")}
      </p>
      <p className="flex items-start gap-3">
        <ShieldCheck size={18} aria-hidden className="mt-0.5 flex-none text-teal" />
        {t("sounds.check.readsOnly")}
      </p>
    </div>
  );
}

function Progress({ label, percent }: { label: string; percent: number }) {
  const { t } = useI18n();
  return (
    <div className="grid gap-2.5">
      <div className="flex items-baseline justify-between gap-3 text-[15px]">
        <span className="font-medium">{label}</span>
        <span aria-hidden className="flex-none font-mono text-[14px] text-ink-2">
          {percent}%
        </span>
      </div>
      <ProgressBar percent={Math.max(percent, 2)} label={label} animated />
      <p className="text-[13px] leading-snug text-ink-3">{t("sounds.check.wait")}</p>
    </div>
  );
}

function Failure({ error }: { error: unknown }) {
  const { t } = useI18n();
  const key = errorKey(error);
  const own = key && FAILED[key];
  return (
    <Outcome icon={TriangleAlert} tone="bad" title="sounds.check.failed">
      <p>{own ? t(own) : textOf(t, error)}</p>
      {!(key && NO_REPORT.includes(key)) && (
        <ReportThisButton
          source="sound-check"
          category="sound"
          message={messageOf(error)}
          variant="link"
          className="justify-self-start"
        />
      )}
    </Outcome>
  );
}

/** "Chimes missing?": looks for the sounds on both earbuds and changes nothing on them. */
export function ChimesPage({ session }: { session: YfySession }) {
  const { fotaLock, setTab } = useSession();
  const { t } = useI18n();
  const check = useChimeCheck(session);
  const running = isRunning(check);

  let content = <BeforeStart stopped={check?.state === "stopped"} />;
  /** What can be done with the result. */
  let next: ReactNode = null;
  /** Whether running the check is the thing to do now. */
  let toRun = !running;
  let button: { label: MessageKey; icon: IconType } = { label: "sounds.check.start", icon: ScanSearch };
  if (check?.state === "done" || check?.state === "failed") button = { label: "sounds.check.again", icon: RotateCcw };

  if (running) {
    button = { label: "sounds.check.stop", icon: X };
    content =
      check.state === "reading" ? (
        <Progress label={t("sounds.check.reading", { bud: check.bud })} percent={check.percent} />
      ) : (
        <Progress label={t("sounds.check.download")} percent={0} />
      );
  } else if (check?.state === "done") {
    const { result } = check;
    const fine = verdictOf(result) === "present";
    // Sounds that are all there need nothing at all.
    toRun = worthAnotherTry(result);
    content = <Result result={result} caseSwitch={session.settings.caseChimeSupported} />;
    next = (
      <>
        {fine && (
          <Button icon={SlidersHorizontal} onClick={() => setTab("controls", "wear")}>
            {t("help.do.controls")}
          </Button>
        )}
        {(!fine || result.refusal) && (
          <SendButton
            title={titleOf(result)}
            message={soundCheckLines(result).join("\n")}
            primary={!fine && !toRun}
          />
        )}
      </>
    );
  } else if (check?.state === "failed" && errorKey(check.error) === "sounds.refuse.model") {
    // They are not what they said they are. Another try would end the same.
    toRun = false;
    content = (
      <Outcome icon={CircleHelp} tone="open" title="sounds.check.unsure">
        <p>{t("sounds.check.why.model")}</p>
        <p>{t("sounds.check.sendWhy")}</p>
      </Outcome>
    );
    next = <SendButton title="sounds.check.unsure" message={messageOf(check.error)} primary />;
  } else if (check?.state === "failed") {
    content = <Failure error={check.error} />;
  }

  return (
    <DoubleTapGuard screen={running ? "running" : (check?.state ?? "new")}>
      <section className="card grid gap-5 p-5 sm:p-7">
        <div aria-live="polite" className="grid gap-5">
          {content}
        </div>
        <div className="flex flex-wrap gap-2.5 max-sm:flex-col">
          {!toRun && next}
          {/* The same button all along, so the keyboard stays where it was pressed. */}
          <Button
            key="check"
            variant={toRun ? "primary" : "secondary"}
            icon={button.icon}
            disabled={fotaLock}
            onClick={() => (running ? stopChimeCheck() : void startChimeCheck(session))}
          >
            {t(button.label)}
          </Button>
          {toRun && next}
        </div>
      </section>
    </DoubleTapGuard>
  );
}
