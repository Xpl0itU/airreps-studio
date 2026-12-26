import { useCallback, useEffect, useId, useRef, useState } from "react";
import { ArrowLeft, ChevronRight, Inbox, X } from "lucide-react";
import { useDialog } from "../components/useDialog";
import { useI18n } from "../i18n";
import { useMyReports } from "./myReports";
import "./report.css";
import { ReportForm } from "./ReportForm";
import { SentView, type SentReport } from "./SentView";
import { closeReport, type ReportOpenRequest, type ReportUiState } from "./store";
import { YourReports } from "./YourReports";

/** The way into "Your reports", there once a report was sent from this browser. */
function YourReportsLink({ disabled, onClick }: { disabled: boolean; onClick: () => void }) {
  const { t } = useI18n();
  const reports = useMyReports();
  if (reports.length === 0) return null;
  const news = reports.some((r) => r.news);
  return (
    <button type="button" className="report-mine-link" disabled={disabled} onClick={onClick}>
      <Inbox size={17} aria-hidden className="flex-none text-ink-3" />
      <span className="min-w-0 flex-1 text-start">
        <span className="font-medium text-ink">{t("reports2.mine.title")}</span>
        <span className={news ? "report-news" : "text-ink-3"}>
          {t(news ? "reports2.mine.news" : "reports2.mine.open")}
        </span>
      </span>
      <ChevronRight size={16} aria-hidden className="flex-none text-ink-3 rtl:rotate-180" />
    </button>
  );
}

export function ReportPanel({ request, start }: { request: ReportOpenRequest | null; start: ReportUiState["view"] }) {
  const { t } = useI18n();
  const titleId = useId();
  const panelRef = useRef<HTMLDivElement>(null);
  const [view, setView] = useState(start);
  const [sent, setSent] = useState<SentReport | null>(null);
  /** What opened the dialog. It says nothing about a second report. */
  const [opening, setOpening] = useState(request);
  const [sending, setSending] = useState(false);

  const close = useCallback(() => {
    if (!sending) closeReport();
  }, [sending]);

  // The page behind must not scroll along.
  useEffect(() => {
    const { overflow } = document.body.style;
    document.body.style.overflow = "hidden";
    return () => {
      document.body.style.overflow = overflow;
    };
  }, []);

  /** The button that was pressed is gone with its page, and would take the focus along. */
  const focusOn = (selector: string) =>
    requestAnimationFrame(() =>
      (panelRef.current?.querySelector<HTMLElement>(selector) ?? panelRef.current)?.focus(),
    );
  const openMine = () => {
    setView("mine");
    focusOn(".report-body");
  };
  const backToForm = () => {
    setView("form");
    focusOn(".report-mine-link");
  };
  const reportAnother = () => {
    setOpening(null);
    setSent(null);
    focusOn("[data-autofocus]");
  };

  const mine = view === "mine";
  /** "Your reports" was opened from the form, and leads back there. */
  const overForm = mine && start === "form";
  // Escape and the browser's Back button leave "Your reports" first, like the arrow does.
  useDialog(panelRef, true, overForm ? backToForm : close);
  const title = mine
    ? "reports2.mine.title"
    : sent
      ? "report.sentTitle"
      : opening?.source === "follow-up"
        ? "reports2.mine.moreDetails"
        : "report.open";
  return (
    <div className="report-overlay" role="presentation">
      <div className="report-backdrop" onClick={close} />
      <div
        ref={panelRef}
        tabIndex={-1}
        role="dialog"
        aria-modal="true"
        aria-labelledby={titleId}
        className="report-panel"
      >
        <div className="report-head">
          {overForm && (
            <button
              type="button"
              className="icon-btn !size-10 -ms-2 flex-none"
              aria-label={t("common.back")}
              onClick={backToForm}
            >
              <ArrowLeft size={18} className="rtl:rotate-180" />
            </button>
          )}
          <h2 id={titleId} className="min-w-0 flex-1 text-[18px] font-semibold tracking-[-0.02em]">
            {t(title)}
          </h2>
          <button
            type="button"
            className="icon-btn !size-10 -me-2 flex-none"
            onClick={close}
            disabled={sending}
            aria-label={t("common.close")}
          >
            <X size={18} />
          </button>
        </div>

        {mine && <YourReports />}
        {!mine && sent && <SentView titleId={titleId} sent={sent} onAnother={reportAnother} onClose={closeReport} />}
        {!sent && start === "form" && (
          // Hidden, not removed, behind "Your reports": a chosen image would be lost.
          <div className={mine ? "hidden" : "flex min-h-0 flex-1 flex-col"}>
            <YourReportsLink disabled={sending} onClick={openMine} />
            <ReportForm request={opening} onSending={setSending} onSent={setSent} onClose={closeReport} />
          </div>
        )}
      </div>
    </div>
  );
}
