import { useEffect, useId, useRef, useState } from "react";
import { MessageSquarePlus, Trash2, Undo2, WifiOff } from "lucide-react";
import { Button, Spinner } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";
import { localeInfo } from "../i18n/locales";
import { cx } from "../util";
import { CATEGORY_UI } from "./categories";
import { APP_VERSION } from "../platform/version";
import { REPORT_ENDPOINT } from "./config";
import {
  checkMyReports,
  forgetReport,
  hasVersion,
  markNewsSeen,
  restoreReport,
  useMyReports,
  type MyReport,
  type MyReportState,
} from "./myReports";
import { REPORT_RETENTION_DAYS } from "./schema";
import { SenderQuestions } from "./SenderQuestions";
import { openReport } from "./store";

interface StateUi {
  badge: string;
  label: MessageKey;
  body: MessageKey;
}

const STATE_UI: Record<MyReportState, StateUi> = {
  received: { badge: "", label: "reports2.state.received", body: "reports2.state.receivedBody" },
  looking: { badge: "badge-teal", label: "reports2.state.looking", body: "reports2.state.lookingBody" },
  "needs-answer": { badge: "badge-warn", label: "reports2.state.needsAnswer", body: "reports2.state.needsAnswerBody" },
  fixed: { badge: "badge-ok", label: "reports2.state.fixed", body: "reports2.state.fixedLaterBody" },
  closed: { badge: "", label: "reports2.state.closed", body: "reports2.state.closedBody" },
  gone: { badge: "", label: "reports2.state.gone", body: "reports2.state.goneBody" },
};

function uiFor({ state, fixedIn, answered }: MyReport): StateUi {
  const ui = STATE_UI[state];
  if (state === "needs-answer" && answered) {
    return { badge: "badge-teal", label: "reports2.state.answered", body: "reports2.state.answeredBody" };
  }
  if (state === "fixed" && fixedIn && hasVersion(APP_VERSION, fixedIn)) {
    return { ...ui, body: "reports2.state.fixedHereBody" };
  }
  return ui;
}

function ReportItem({ report, onRemove }: { report: MyReport; onRemove: () => void }) {
  const { t, locale } = useI18n();
  const { id, category, sentAt, state, news } = report;
  const ui = uiFor(report);
  const waitsForAnswer = state === "needs-answer" && !report.answered;
  const date = new Date(sentAt).toLocaleDateString(localeInfo(locale).htmlLang, { dateStyle: "medium" });
  return (
    <li className="report-mine">
      <div className="flex items-start gap-3">
        <div className="min-w-0 flex-1">
          <p className="flex flex-wrap items-center gap-x-3 gap-y-1 text-[12.5px]">
            <span className={cx("badge", ui.badge)}>{t(ui.label)}</span>
            {news && <span className="report-news">{t("reports2.mine.new")}</span>}
          </p>
          <p className="mt-2 text-[15px] leading-tight font-medium">{t(CATEGORY_UI[category].title)}</p>
          <p className="mt-1 flex flex-wrap gap-x-2 text-[12.5px] text-ink-3">
            <span className="font-mono select-all">{id}</span>
            <span>{t("reports2.mine.sentOn", { date })}</span>
          </p>
        </div>
        <button
          type="button"
          className="icon-btn !size-10 -me-2 -mt-1.5 flex-none"
          aria-label={t("reports2.mine.remove", { id })}
          title={t("reports2.mine.remove", { id })}
          onClick={onRemove}
        >
          <Trash2 size={16} />
        </button>
      </div>
      <p className="mt-2.5 text-[13.5px] leading-relaxed text-ink-2">
        {t(ui.body, { version: report.fixedIn ?? "" })}
      </p>
      {waitsForAnswer && (
        <>
          <SenderQuestions questions={report.questions} />
          <Button
            icon={MessageSquarePlus}
            className="mt-3"
            onClick={() => openReport({ source: "follow-up", category, message: id })}
          >
            {t("reports2.mine.moreDetails")}
          </Button>
        </>
      )}
    </li>
  );
}

/** Stands in for a removed report until the page is left, so that a slip can be undone. */
function RemovedItem({ id, onUndo }: { id: string; onUndo: () => void }) {
  const { t } = useI18n();
  const textId = useId();
  const undoRef = useRef<HTMLButtonElement>(null);
  // The bin that was pressed is gone.
  useEffect(() => undoRef.current?.focus(), []);
  return (
    <li className="report-mine flex items-center justify-between gap-3 !py-1.5 text-[13.5px] text-ink-2">
      <span id={textId}>{t("reports2.mine.removed", { id })}</span>
      <button ref={undoRef} type="button" className="report-link flex-none" aria-describedby={textId} onClick={onUndo}>
        <Undo2 size={15} aria-hidden className="rtl:-scale-x-100" /> {t("reports2.mine.undo")}
      </button>
    </li>
  );
}

/** What became of the reports sent from this browser. */
export function YourReports() {
  const { t } = useI18n();
  const reports = useMyReports();
  /** Taken out since this page was opened. */
  const [removed, setRemoved] = useState<MyReport[]>([]);
  const listRef = useRef<HTMLDivElement>(null);
  const [check, setCheck] = useState<"running" | "done" | "failed">("running");

  useEffect(() => {
    listRef.current?.focus({ preventScroll: true });
    let gone = false;
    void checkMyReports(REPORT_ENDPOINT).then((ok) => {
      if (!gone) setCheck(ok ? "done" : "failed");
    });
    return () => {
      gone = true;
      markNewsSeen();
    };
  }, []);

  const remove = (report: MyReport) => {
    forgetReport(report.id);
    setRemoved((list) => [...list, report]);
  };
  const undo = (report: MyReport) => {
    restoreReport(report);
    setRemoved((list) => list.filter((r) => r !== report));
    listRef.current?.focus({ preventScroll: true });
  };
  const rows = [...reports, ...removed].sort((a, b) => b.sentAt - a.sentAt);

  return (
    <div ref={listRef} tabIndex={-1} className="report-body scroll-thin outline-none">
      <p className="text-[13px] text-ink-3">{t("reports2.mine.intro", { days: REPORT_RETENTION_DAYS })}</p>
      <div aria-live="polite" className="text-[13px] text-ink-3">
        {check === "running" && (
          <p className="mt-2 flex items-center gap-2">
            <Spinner size={14} /> {t("reports2.mine.checking")}
          </p>
        )}
        {check === "failed" && (
          <p className="mt-2 flex items-start gap-2 text-[#f3d9a6]">
            <WifiOff size={15} className="mt-0.5 flex-none" aria-hidden /> {t("reports2.mine.checkFailed")}
          </p>
        )}
      </div>
      {rows.length === 0 ? (
        <p className="mt-6 text-[14px] text-ink-2">{t("reports2.mine.empty")}</p>
      ) : (
        <ul className="mt-4 grid gap-3">
          {rows.map((report) =>
            removed.includes(report) ? (
              <RemovedItem key={report.id} id={report.id} onUndo={() => undo(report)} />
            ) : (
              <ReportItem key={report.id} report={report} onRemove={() => remove(report)} />
            ),
          )}
        </ul>
      )}
    </div>
  );
}
