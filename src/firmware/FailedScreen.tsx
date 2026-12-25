import { Bluetooth, CircleCheck, TriangleAlert } from "lucide-react";
import { ConnectFailureNotice } from "../components/ConnectHelp";
import { Button } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";
import { textOf } from "../lib/say";
import { ReportThisButton } from "../report/ReportDialog";
import type { Session } from "../session";
import type { Aftermath, FlashRun } from "./run";
import { useReconnect } from "./useReconnect";

/** What is certain about the earbuds now. Good news only when the last step proves it. */
const AFTERMATH: Record<Aftermath, { text: MessageKey; good: boolean }> = {
  "nothing-written": { text: "fw.fail.nothingWritten", good: true },
  "old-version-runs": { text: "fw.fail.oldVersionRuns", good: true },
  "partly-written": { text: "fw.fail.partlyWritten", good: false },
  unknown: { text: "fw.fail.unknown", good: false },
};

export function FailedScreen({
  run,
  session,
  onAgain,
  onAnyway,
  onDone,
}: {
  run: FlashRun;
  session: Session | null;
  /** Back to the checks, with the same file. */
  onAgain: () => void;
  onAnyway: () => void;
  onDone: () => void;
}) {
  const { t } = useI18n();
  const { reconnect, connecting, tries } = useReconnect(run);
  const { failure } = run;
  if (!failure) return null;
  const { sameSide } = failure;
  const { text, good } = AFTERMATH[failure.aftermath];
  const Icon = good ? CircleCheck : TriangleAlert;
  const connected = session?.chipset === run.family;
  const title: MessageKey = sameSide
    ? "fw.fail.sameSide"
    : failure.stopped
      ? "fw.fail.stopped"
      : "fw.fail.title";
  return (
    <div className="grid gap-5">
      <div className="grid justify-items-center gap-5 text-center">
        <span className="grid size-[76px] place-items-center rounded-full bg-warn/20 text-warn" aria-hidden>
          <TriangleAlert size={32} />
        </span>
        <div role="alert">
          <h1 tabIndex={-1} data-autofocus className="text-[26px] leading-tight font-semibold tracking-[-0.03em] outline-none">
            {t(title)}
          </h1>
          {sameSide ? (
            <p className="mx-auto mt-2.5 max-w-[42ch] text-[15px] leading-relaxed text-ink-2">
              {t(sameSide === "left" ? "fw.fail.sameLeft" : "fw.fail.sameRight")}
            </p>
          ) : (
            !failure.stopped && (
              <p className="mx-auto mt-2.5 max-w-[46ch] text-[15px] leading-relaxed [overflow-wrap:anywhere] text-ink-2">
                {textOf(t, failure.error)}
              </p>
            )
          )}
        </div>
      </div>
      <div className={`notice text-[14px] ${good ? "notice-ok" : "notice-warn"}`} data-aftermath={failure.aftermath}>
        <Icon size={17} aria-hidden className="mt-0.5 flex-none" />
        <div className="leading-relaxed text-ink">
          <p>{t(text)}</p>
          {failure.canContinue && <p className="mt-1 text-ink-2">{t("firmware.continueHint")}</p>}
        </div>
      </div>
      {!connected && tries > 0 && !connecting && <ConnectFailureNotice />}
      <div className="grid gap-2.5">
        {connected && !sameSide ? (
          <Button variant="primary" size="lg" className="w-full" onClick={onAgain}>
            {t(failure.canContinue ? "fw.continue" : "fw.fail.again")}
          </Button>
        ) : (
          <Button
            variant="primary"
            size="lg"
            icon={Bluetooth}
            className="w-full"
            loading={connecting}
            disabled={connecting}
            onClick={() => void reconnect()}
          >
            {t(connecting ? "common.connecting" : "fw.restart.connect")}
          </Button>
        )}
        {connected && sameSide && (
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
