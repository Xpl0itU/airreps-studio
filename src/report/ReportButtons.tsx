import { LifeBuoy } from "lucide-react";
import { Button } from "../components/ui";
import { useI18n } from "../i18n";
import { cx } from "../util";
import { openReport, type ReportOpenRequest } from "./store";

// The buttons are everywhere, the form behind them is not: it loads when it is opened.

/** Header entry point: one click from anywhere, connected or not. */
export function ReportHeaderButton() {
  const { t } = useI18n();
  return (
    <button
      type="button"
      className="btn btn-ghost btn-sm -ml-1.5 !px-2 sm:ml-0 lg:!px-[11px] !h-10"
      aria-haspopup="dialog"
      aria-label={t("report.open")}
      title={t("report.open")}
      onClick={() => openReport({ source: "header" })}
    >
      <LifeBuoy size={15} />
      <span className="hidden lg:inline">{t("report.open")}</span>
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
      className="inline-flex cursor-pointer items-center gap-1.5 text-ink-2 hover:text-ink"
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
          "inline-flex cursor-pointer items-center gap-1.5 text-[12.5px] font-medium text-ink-2 underline decoration-white/25 underline-offset-[3px] hover:text-ink",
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
