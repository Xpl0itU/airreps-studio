import { Bluetooth, RotateCw, TriangleAlert, X } from "lucide-react";
import { ConnectFailureNotice } from "../components/ConnectHelp";
import { Button } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";
import { useSession } from "../session";
import { withGap } from "../util";
import { longDate } from "./dates";
import { CUT_OFF, pausedUpdateText } from "./pausedUpdate";
import { clearRun, showRun, type FlashRun, type NextEarbud } from "./run";
import { nextEarbud, replaceNote, type HalfDone } from "./secondEarbud";
import { useReconnect } from "./useReconnect";

/** Brings back an update that was put aside while the earbuds restart, or after it failed. */
export function PausedUpdate({ run }: { run: FlashRun }) {
  const { t } = useI18n();
  const { session } = useSession();
  const { reconnect, connecting, tries } = useReconnect(run);
  const failed = run.phase === "failed";
  const Icon = failed ? TriangleAlert : RotateCw;
  const { title, body } = pausedUpdateText(run);
  const params = { name: run.build.name };
  // Nothing goes on without the earbuds, so that is the one thing to ask for.
  const waits = !session || (!failed && session.id === run.link.sessionId);
  return (
    <>
      <div className={`notice ${failed ? "notice-warn" : "notice-info"}`} role="status" data-paused-update={run.phase}>
        <Icon size={16} aria-hidden className="mt-0.5 flex-none" />
        <div className="min-w-0 flex-1 text-[13px]">
          <div className="text-[14px] font-medium text-ink">{t(title, params)}</div>
          <p className="mt-0.5 leading-relaxed">{t(body, params)}</p>
          <div className="mt-2.5 flex flex-wrap gap-2">
            {waits ? (
              <>
                <Button variant="primary" icon={Bluetooth} loading={connecting} onClick={() => void reconnect()}>
                  {t(connecting ? "common.connecting" : "common.connectAgain")}
                </Button>
                <Button variant="ghost" onClick={showRun}>
                  {t("fw.paused.help")}
                </Button>
              </>
            ) : (
              <Button variant="primary" onClick={showRun}>
                {t("fw.continue")}
              </Button>
            )}
            <Button variant="ghost" icon={X} onClick={clearRun}>
              {t("common.dismiss")}
            </Button>
          </div>
        </div>
      </div>
      {tries > 0 && !connecting && <ConnectFailureNotice duringUpdate />}
    </>
  );
}

const WAITS: Record<NextEarbud, { title: MessageKey; button: MessageKey }> = {
  left: { title: "fw.second.leftWaits", button: "fw.second.left" },
  right: { title: "fw.second.rightWaits", button: "fw.second.right" },
  other: { title: "fw.second.otherWaits", button: "fw.second.other" },
};

/** Huilian earbuds are updated one by one: one of them still waits for its turn. */
export function SecondEarbudNote({
  note,
  locked,
  onFinish,
}: {
  note: HalfDone;
  locked: boolean;
  /** Leave out where the owner has to choose the file first. */
  onFinish?: () => void;
}) {
  const { t, locale } = useI18n();
  const { cutOff } = note;
  const { title, button } = cutOff
    ? { title: CUT_OFF[cutOff], button: "fw.second.finish" as const }
    : WAITS[nextEarbud(note) ?? "other"];
  const body = !cutOff ? "fw.second.waitsBody" : cutOff === "both" ? "fw.second.cutOffBothBody" : "fw.second.cutOffBody";
  return (
    <div className="notice notice-warn" role="status" data-half-done={cutOff ? "cut-off" : "other-left"}>
      <TriangleAlert size={16} aria-hidden className="mt-0.5 flex-none" />
      <div className="min-w-0 flex-1 text-[13px]">
        <div className="text-[14px] font-medium text-ink">{t(title)}</div>
        <p className="mt-0.5 leading-relaxed">
          {withGap(t(body, { name: note.name, date: longDate(note.at, locale) }))}
          {!note.entryId && t("fw.second.chooseFile", { file: note.fileName })}
        </p>
        <div className="mt-2.5 flex flex-wrap gap-2">
          {onFinish && (
            <Button variant="primary" disabled={locked} onClick={onFinish}>
              {t(button)}
            </Button>
          )}
          <Button variant="ghost" icon={X} disabled={locked} onClick={() => replaceNote(note, null)}>
            {t("common.dismiss")}
          </Button>
        </div>
      </div>
    </div>
  );
}
