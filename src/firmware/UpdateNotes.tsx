import { RotateCw, TriangleAlert, X } from "lucide-react";
import { Button } from "../components/ui";
import { useI18n } from "../i18n";
import { longDate } from "./dates";
import { clearRun, showRun, useFlashRun } from "./run";
import { clearHalfDone, type HalfDone } from "./secondEarbud";

/** Brings back an update that was put aside while the earbuds restart, or after it failed. */
export function PausedUpdate() {
  const { t } = useI18n();
  const run = useFlashRun();
  if (!run || run.open) return null;
  const failed = run.phase === "failed";
  const Icon = failed ? TriangleAlert : RotateCw;
  return (
    <div className={`notice ${failed ? "notice-warn" : "notice-info"}`} role="status">
      <Icon size={16} aria-hidden className="mt-0.5 flex-none" />
      <div className="min-w-0 flex-1 text-[13px]">
        <div className="text-[14px] font-medium text-ink">
          {t(failed ? "fw.fail.title" : "fw.paused.sent", { name: run.build.name })}
        </div>
        <p className="mt-0.5 leading-relaxed">{t(failed ? "fw.paused.failedBody" : "fw.paused.sentBody", { name: run.build.name })}</p>
        <div className="mt-2.5 flex flex-wrap gap-2">
          <Button variant="primary" onClick={showRun}>
            {t("fw.continue")}
          </Button>
          <Button variant="ghost" icon={X} onClick={clearRun}>
            {t("common.dismiss")}
          </Button>
        </div>
      </div>
    </div>
  );
}

/** Huilian earbuds are updated one by one: one of them still waits for its turn. */
export function SecondEarbudNote({ note, locked, onFinish }: { note: HalfDone; locked: boolean; onFinish: () => void }) {
  const { t, locale } = useI18n();
  const left = note.side === "left";
  const cutOff = note.state === "cut-off";
  return (
    <div className="notice notice-warn" role="status" data-half-done={note.state}>
      <TriangleAlert size={16} aria-hidden className="mt-0.5 flex-none" />
      <div className="min-w-0 flex-1 text-[13px]">
        <div className="text-[14px] font-medium text-ink">
          {cutOff
            ? t(left ? "fw.second.cutOffLeft" : "fw.second.cutOffRight")
            : t(left ? "fw.second.rightWaits" : "fw.second.leftWaits")}
        </div>
        <p className="mt-0.5 leading-relaxed">
          {t(cutOff ? "fw.second.cutOffBody" : "fw.second.waitsBody", { name: note.name, date: longDate(note.at, locale) })}
          {!note.entryId && ` ${t("fw.second.chooseFile", { file: note.fileName })}`}
        </p>
        <div className="mt-2.5 flex flex-wrap gap-2">
          <Button variant="primary" disabled={locked} onClick={onFinish}>
            {t(cutOff ? "fw.second.finish" : left ? "fw.second.right" : "fw.second.left")}
          </Button>
          <Button variant="ghost" icon={X} disabled={locked} onClick={clearHalfDone}>
            {t("common.dismiss")}
          </Button>
        </div>
      </div>
    </div>
  );
}
