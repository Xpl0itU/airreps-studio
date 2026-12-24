import { useEffect } from "react";
import { LifeBuoy } from "lucide-react";
import { Button } from "../components/ui";
import { useI18n } from "../i18n";
import { useSession } from "../session";
import { cx } from "../util";
import { REPORT_ENDPOINT } from "./config";
import { sessionIdentifiers } from "./diagnostics";
import { checkMyReports, isCheckDue, useMyReports } from "./myReports";
import { ReportPanel } from "./ReportPanel";
import { REPORT_CATEGORIES, type ReportCategory } from "./schema";
import { installGlobalErrorCapture, reportLog } from "./sessionLog";
import { openReport, useReportUi, type ReportOpenRequest } from "./store";

/** Records session identifiers and uncaught errors for later reports. Renders nothing. */
function ReportRecorder() {
  const { session } = useSession();
  useEffect(() => installGlobalErrorCapture(), []);
  useEffect(() => {
    reportLog.noteIdentifiers(sessionIdentifiers(session));
  }, [session]);
  return null;
}

/** Header entry point: one click from anywhere, connected or not. */
export function ReportHeaderButton() {
  const { t } = useI18n();
  const news = useMyReports().some((r) => r.news);
  const label = t(news ? "reports2.mine.newsButton" : "report.open");
  return (
    <button
      type="button"
      className="btn btn-ghost btn-sm relative -ms-1.5 !h-10 !px-2 sm:ms-0 lg:!px-[11px]"
      aria-haspopup="dialog"
      aria-label={label}
      title={label}
      onClick={() => openReport({ source: "header" })}
    >
      <LifeBuoy size={15} />
      <span className="hidden lg:inline">{t("report.open")}</span>
      {news && (
        <span aria-hidden className="absolute end-1 top-1.5 size-2 rounded-full bg-coral ring-2 ring-surface" />
      )}
    </button>
  );
}

/** Footer entry point. */
export function ReportFooterLink() {
  const { t } = useI18n();
  return (
    <button
      type="button"
      aria-haspopup="dialog"
      onClick={() => openReport({ source: "footer" })}
      className="inline-flex min-h-10 cursor-pointer items-center gap-1.5 text-ink-2 hover:text-ink"
    >
      <LifeBuoy size={12} /> {t("report.open")}
    </button>
  );
}

/** Contextual entry point shown next to an error. Carries the error text into the report. */
export function ReportThisButton({
  source,
  category,
  message,
  variant = "button",
  className,
  onOpen,
}: ReportOpenRequest & {
  variant?: "button" | "link";
  className?: string;
  onOpen?: () => void;
}) {
  const { t } = useI18n();
  const open = () => {
    openReport({ source, category, message });
    onOpen?.();
  };
  if (variant === "link") {
    return (
      <button
        type="button"
        aria-haspopup="dialog"
        onClick={open}
        className={cx(
          "inline-flex min-h-10 cursor-pointer items-center gap-1.5 text-[13px] font-medium text-ink-2 underline decoration-white/25 underline-offset-[3px] hover:text-ink",
          className,
        )}
      >
        <LifeBuoy size={12} /> {t("report.reportThis")}
      </button>
    );
  }
  return (
    <Button size="sm" variant="secondary" icon={LifeBuoy} aria-haspopup="dialog" onClick={open} className={className}>
      {t("report.reportThis")}
    </Button>
  );
}

/** Mount once near the app root: records context for reports and renders the dialog. */
export function ReportHost() {
  const ui = useReportUi();
  // Deep link for support replies and QA: `?report` opens the form on load.
  useEffect(() => {
    const param = new URLSearchParams(window.location.search).get("report");
    if (param === null) return;
    const category = (REPORT_CATEGORIES as readonly string[]).includes(param)
      ? (param as ReportCategory)
      : undefined;
    openReport({ source: "link", category });
  }, []);
  useEffect(() => {
    if (isCheckDue()) void checkMyReports(REPORT_ENDPOINT);
  }, []);
  return (
    <>
      <ReportRecorder />
      {ui.open && <ReportPanel key={ui.nonce} request={ui.request} />}
    </>
  );
}
