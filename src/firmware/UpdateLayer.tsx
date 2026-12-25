import { useEffect, useRef } from "react";
import { useDialog } from "../components/useDialog";
import { useKeepFocus } from "../controls/keepFocus";
import { useI18n } from "../i18n";
import type { Session } from "../session";
import { FailedScreen } from "./FailedScreen";
import "./firmware.css";
import { InstallingScreen } from "./InstallingScreen";
import { ReceiptScreen } from "./ReceiptScreen";
import { RestartScreen } from "./RestartScreen";
import { hideRun, type FlashRun } from "./run";

/**
 * An update has the whole screen, from the first page to the receipt. While firmware is
 * written nothing closes it: not Escape, not Back. Afterwards closing only puts it aside; the
 * status page brings it back, because the earbuds are still restarting or waiting for a retry.
 */
export function UpdateLayer({
  run,
  session,
  reading,
  onAgain,
  onAnyway,
  onOtherVersion,
  onNextEarbud,
  onStatus,
  onDevice,
  onDone,
}: {
  run: FlashRun;
  session: Session | null;
  /** The earbuds are connected again, and what they run is not known yet. */
  reading: boolean;
  /** Back to the checks, with the same file. */
  onAgain: () => void;
  onAnyway: () => void;
  onOtherVersion: () => void;
  onNextEarbud: () => void;
  /** The first page of the section, which shows what the earbuds run. */
  onStatus: () => void;
  onDevice: () => void;
  onDone: () => void;
}) {
  const { t } = useI18n();
  const panel = useRef<HTMLDivElement>(null);
  const { phase } = run;
  const close = () => {
    if (phase === "writing") return;
    // Nothing goes on after a build that the earbuds do not take.
    if (phase === "back" || run.failure?.refused) onDone();
    else hideRun();
  };
  useDialog(panel, true, close);
  useKeepFocus("[data-update]");
  // The next screen is read out from its heading on.
  useEffect(() => {
    panel.current?.querySelector<HTMLElement>("[data-autofocus]")?.focus({ preventScroll: true });
    panel.current?.scrollTo({ top: 0 });
  }, [phase]);

  return (
    <div
      ref={panel}
      tabIndex={-1}
      role="dialog"
      aria-modal="true"
      aria-label={t("fw.install.title", { name: run.build.name })}
      data-update={phase}
      className="update-layer scroll-thin outline-none"
    >
      <div className="mx-auto grid min-h-full w-full max-w-[430px] grid-cols-1 content-center px-5 py-8">
        <div key={phase} className="update-screen">
          {phase === "writing" ? (
            <InstallingScreen run={run} />
          ) : phase === "restarting" ? (
            <RestartScreen run={run} reading={reading} onLeave={hideRun} />
          ) : phase === "failed" ? (
            <FailedScreen
              run={run}
              session={session}
              onAgain={onAgain}
              onAnyway={onAnyway}
              onOtherVersion={onOtherVersion}
              onStatus={onStatus}
              onDone={close}
            />
          ) : (
            <ReceiptScreen
              run={run}
              session={session}
              onDone={onDone}
              onDevice={onDevice}
              onNextEarbud={onNextEarbud}
              onTryAgain={onAgain}
            />
          )}
        </div>
      </div>
    </div>
  );
}
