import { Bluetooth, CircleCheck, TriangleAlert } from "lucide-react";
import { useId } from "react";
import { ConnectFailureNotice } from "../components/ConnectHelp";
import { Button } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";
import { asksToReconnect } from "../lib/flashText";
import { textKey, textOf } from "../lib/say";
import { ReportThisButton } from "../report/ReportButtons";
import type { Session } from "../session";
import { shortVersion } from "./builds";
import { MAY_NOT_START } from "./pausedUpdate";
import type { Aftermath, FlashRun, RunFailure } from "./run";
import type { Side } from "./secondEarbud";
import { UpdateHeading } from "./UpdateHeading";
import { useReconnect } from "./useReconnect";

/** What is certain about the earbuds now. Good news only when the last step proves it. */
const AFTERMATH: Record<Exclude<Aftermath, "partly-written">, { text: MessageKey; good: boolean }> = {
  "nothing-written": { text: "fw.fail.nothingWritten", good: true },
  "old-version-runs": { text: "fw.fail.oldVersionRuns", good: true },
  "update-mode": { text: "fw.fail.updateMode", good: true },
  incomplete: { text: "fw.fail.incomplete", good: false },
  "one-of-two": { text: "fw.fail.oneOfTwo", good: false },
  unknown: { text: "fw.fail.unknown", good: false },
};

/** The same earbud answered twice. Once there is a new connection, it can be the other one. */
const SAME_SIDE: Record<Side, { again: MessageKey; back: MessageKey }> = {
  left: { again: "fw.fail.sameLeft", back: "fw.fail.sameLeftBack" },
  right: { again: "fw.fail.sameRight", back: "fw.fail.sameRightBack" },
};

const RESTART_FAILED = /^flash\.hl\.notRestarted\./;

/** Whether the error on the screen already says which earbuds must stay out of the case. */
function namesHalfWritten(said: string, { halfWritten }: RunFailure): boolean {
  const earbud = halfWritten === "one" ? "connected" : halfWritten;
  // `otherLow.connected`: without sides, "leave both out of the case" is wrong for the whole one.
  return said === "flash.hl.finishLow" || new RegExp(`^flash\\.hl\\.(partway|checkFailed|otherLow)\\.${earbud}$`).test(said);
}

export function FailedScreen({
  run,
  session,
  onAgain,
  onAnyway,
  onOtherVersion,
  onStatus,
  onDone,
}: {
  run: FlashRun;
  session: Session | null;
  /** Back to the checks, with the same file. */
  onAgain: () => void;
  /** The same, for the Huilian earbud that already has this update. */
  onAnyway: () => void;
  /** To the versions to choose from, or to a file of one's own where there are none. */
  onOtherVersion: () => void;
  /** To the page that shows what the earbuds run. */
  onStatus: () => void;
  onDone: () => void;
}) {
  const { t } = useI18n();
  const { reconnect, connecting, tries } = useReconnect(run);
  const id = useId();
  const { failure } = run;
  if (!failure) return null;
  const { sameSide, aftermath, refused, halfWritten } = failure;
  const errorKey = textKey(failure.error) ?? "";
  // Stopping halfway leaves something to do, and only the engine knows what.
  const explains = !sameSide && (!failure.stopped || aftermath === "incomplete" || RESTART_FAILED.test(errorKey));
  const said = explains ? errorKey : "";
  const connected = session?.chipset === run.family;
  // The other earbud, or the version after a restart, only shows on a new connection. And earbuds
  // that went quiet may not answer again on this one, although it still looks open.
  const needsNewLink =
    Boolean(sameSide) ||
    aftermath === "unknown" ||
    aftermath === "incomplete" ||
    (!failure.stopped && asksToReconnect(failure.error));
  const goOn = connected && !(needsNewLink && session.id === run.link.sessionId);
  // Which version is on it is known when only the restart failed: it needs the update once more.
  const showVersion = aftermath === "unknown" && !RESTART_FAILED.test(errorKey);
  const reported = run.after?.version;
  const statement = (text: MessageKey) => {
    if (aftermath !== "unknown" || !goOn) return t(text);
    return reported ? t("fw.fail.nowReports", { version: shortVersion(reported) }) : t("fw.fail.askVersion");
  };
  /** What is certain, and which earbud may not start. Not once more what the error says already. */
  const notices: { text: string; good: boolean }[] = [];
  const otherNow = sameSide && goOn;
  if (aftermath !== "partly-written" && !RESTART_FAILED.test(said) && !otherNow) {
    const { text, good } = AFTERMATH[aftermath];
    notices.push({ text: statement(text), good });
  }
  if (halfWritten && !namesHalfWritten(said, failure)) notices.push({ text: t(MAY_NOT_START[halfWritten]), good: false });
  const title: MessageKey = otherNow
    ? "fw.fail.sameBack"
    : sameSide
      ? "fw.fail.sameSide"
      : failure.stopped
        ? "fw.fail.stopped"
        : "fw.fail.title";
  const explanation = sameSide ? t(SAME_SIDE[sameSide][otherNow ? "back" : "again"]) : explains ? textOf(t, failure.error) : null;
  // The heading has the focus, and what matters most stands below it.
  const describedBy = [explanation !== null && `${id}-why`, ...notices.map((_, i) => `${id}-${i}`)].filter(Boolean).join(" ");
  return (
    <div className="grid gap-5">
      <div className="grid justify-items-center gap-5 text-center">
        <span className="grid size-[76px] place-items-center rounded-full bg-warn/20 text-warn" aria-hidden>
          <TriangleAlert size={32} />
        </span>
        <div role="alert">
          <UpdateHeading describedBy={describedBy}>{t(title)}</UpdateHeading>
          {explanation !== null && (
            <p
              id={`${id}-why`}
              className="mx-auto mt-2.5 max-w-[46ch] text-[15px] leading-relaxed [overflow-wrap:anywhere] text-ink-2"
            >
              {explanation}
            </p>
          )}
        </div>
      </div>
      {notices.map(({ text, good }, i) => {
        const Icon = good ? CircleCheck : TriangleAlert;
        return (
          <div
            key={text}
            id={`${id}-${i}`}
            className={`notice text-[14px] ${good ? "notice-ok" : "notice-warn"}`}
            data-aftermath={aftermath}
          >
            <Icon size={17} aria-hidden className="mt-0.5 flex-none" />
            <div className="leading-relaxed text-ink">
              <p>{text}</p>
              {failure.canContinue && <p className="mt-1 text-ink-2">{t("firmware.continueHint")}</p>}
            </div>
          </div>
        );
      })}
      {!connected && !refused && tries > 0 && !connecting && <ConnectFailureNotice duringUpdate />}
      <div className="grid gap-2.5">
        {refused ? (
          <Button variant="primary" size="lg" className="w-full" onClick={onOtherVersion}>
            {/* The makers of these earbuds publish no versions to choose from. */}
            {t(run.family === "bluetrum" ? "fw.fail.otherFile" : "fw.ready.otherVersion")}
          </Button>
        ) : goOn ? (
          <Button variant="primary" size="lg" className="w-full" onClick={showVersion ? onStatus : onAgain}>
            {t(showVersion ? "fw.fail.showVersion" : failure.canContinue || sameSide ? "fw.continue" : "common.tryAgain")}
          </Button>
        ) : (
          <Button
            variant="primary"
            size="lg"
            icon={Bluetooth}
            className="w-full"
            loading={connecting}
            onClick={() => void reconnect()}
          >
            {t(connecting ? "common.connecting" : "common.connectAgain")}
          </Button>
        )}
        {connected && sameSide && !otherNow && (
          <Button variant="ghost" size="lg" className="w-full" onClick={onAnyway}>
            {t("fw.fail.anyway")}
          </Button>
        )}
        <Button variant="ghost" size="lg" className="w-full" onClick={onDone}>
          {t("common.close")}
        </Button>
      </div>
      {!failure.stopped && !sameSide && (
        <ReportThisButton
          source="flash-error"
          category="firmware"
          message={textOf(t, failure.error)}
          variant="link"
          className="min-h-10 justify-self-center"
        />
      )}
    </div>
  );
}
