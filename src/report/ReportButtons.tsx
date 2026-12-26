import { LifeBuoy } from "lucide-react";
import { Button } from "../components/ui";
import { useI18n } from "../i18n";
import { cx } from "../util";
import { useMyReports } from "./myReports";
import { openReport, type ReportOpenRequest } from "./store";

// The buttons are on every page, so nothing of the form behind them is imported here.

/**
 * Header entry point: one click from anywhere, connected or not. Its words wait for 1280 px:
 * below that, the sections and the name of the earbuds need the room.
 */
export function ReportHeaderButton() {
  const { t } = useI18n();
  const news = useMyReports().some((r) => r.news);
  const label = t(news ? "reports2.mine.newsButton" : "report.open");
  return (
    <button
      type="button"
      className="btn btn-ghost btn-sm relative -ms-1.5 !h-10 min-w-10 !px-2 sm:ms-0 lg:!px-[11px]"
      aria-haspopup="dialog"
      aria-label={label}
      title={label}
      onClick={() => openReport({ source: "header" })}
    >
      <LifeBuoy size={15} />
      <span className="hidden xl:inline">{t("report.open")}</span>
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
