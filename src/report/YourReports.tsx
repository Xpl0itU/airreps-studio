import { useEffect, useRef, useState } from "react";
import { MessageSquarePlus, Trash2, WifiOff } from "lucide-react";
import { Button, Spinner } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";
import { localeInfo } from "../i18n/locales";
import { cx } from "../util";
import { CATEGORY_UI } from "./categories";
import { APP_VERSION, REPORT_ENDPOINT } from "./config";
import {
  checkMyReports,
  forgetReport,
  hasVersion,
  markNewsSeen,
  useMyReports,
  type MyReport,
  type MyReportState,
} from "./myReports";
import { REPORT_RETENTION_DAYS } from "./schema";
import { openReport } from "./store";

const STATE_UI: Record<MyReportState, { badge: string; label: MessageKey; body: MessageKey }> = {
  received: { badge: "", label: "reports2.state.received", body: "reports2.state.receivedBody" },
  looking: { badge: "badge-teal", label: "reports2.state.looking", body: "reports2.state.lookingBody" },
  "needs-answer": { badge: "badge-warn", label: "reports2.state.needsAnswer", body: "reports2.state.needsAnswerBody" },
  fixed: { badge: "badge-ok", label: "reports2.state.fixed", body: "reports2.state.fixedLaterBody" },
  closed: { badge: "", label: "reports2.state.closed", body: "reports2.state.closedBody" },
  gone: { badge: "", label: "reports2.state.gone", body: "reports2.state.goneBody" },
};

function bodyFor({ state, fixedIn }: MyReport): MessageKey {
  if (state === "fixed" && fixedIn && hasVersion(APP_VERSION, fixedIn)) return "reports2.state.fixedHereBody";
  return STATE_UI[state].body;
}

function ReportItem({ report, onRemove }: { report: MyReport; onRemove: () => void }) {
  const { t, locale } = useI18n();
  const { id, category, sentAt, state, news } = report;
  const ui = STATE_UI[state];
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
        {t(bodyFor(report), { version: report.fixedIn ?? "" })}
      </p>
      {state === "needs-answer" && (
        <Button
          icon={MessageSquarePlus}
          className="mt-3"
          onClick={() =>
            openReport({ source: "follow-up", category, description: t("reports2.mine.prefill", { id }) })
          }
        >
          {t("reports2.mine.moreDetails")}
        </Button>
      )}
    </li>
  );
}

/** What became of the reports sent from this browser. */
export function YourReports() {
  const { t } = useI18n();
  const reports = useMyReports();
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

  const remove = (id: string) => {
    forgetReport(id);
    listRef.current?.focus({ preventScroll: true });
  };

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
      {reports.length === 0 ? (
        <p className="mt-6 text-[14px] text-ink-2">{t("reports2.mine.empty")}</p>
      ) : (
        <ul className="mt-4 grid gap-3">
          {reports.map((report) => (
            <ReportItem key={report.id} report={report} onRemove={() => remove(report.id)} />
          ))}
        </ul>
      )}
    </div>
  );
}
