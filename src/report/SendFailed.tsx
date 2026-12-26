import { useEffect, useRef } from "react";
import { Check, Copy, Download, TriangleAlert } from "lucide-react";
import { Button } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";
import { useSession } from "../session";
import { copyText, withGap } from "../util";
import type { ReportPayload } from "./schema";
import { fallbackFileName, serializeReportForFallback, type SubmitFailureReason } from "./submit";
import { useCopied } from "./useCopied";

const FAILURE_KEYS: Record<SubmitFailureReason, MessageKey> = {
  offline: "report.failed.offline",
  network: "report.failed.network",
  "rate-limited": "report.failed.rateLimited",
  "daily-limit": "reports2.failed.dailyLimit",
  "inbox-full": "reports2.failed.inboxFull",
  "too-large": "report.failed.tooLarge",
  rejected: "report.failed.rejected",
  server: "report.failed.server",
};

/** Trying again helps only tomorrow, and by then the page is closed. */
const NOT_TODAY: readonly SubmitFailureReason[] = ["daily-limit", "inbox-full"];

/** The report could not be sent: its text to copy or save, so the work is not lost. */
export function SendFailed({ reason, payload }: { reason: SubmitFailureReason; payload: ReportPayload }) {
  const { t } = useI18n();
  const { toast } = useSession();
  const [copied, flashCopied] = useCopied();
  const boxRef = useRef<HTMLDivElement>(null);
  // "Send" was disabled while it was sending, and lost the focus by that.
  useEffect(() => {
    boxRef.current?.focus();
  }, []);

  const copy = async () => {
    if (await copyText(serializeReportForFallback(payload))) flashCopied();
    else toast({ tone: "warning", title: t("common.clipboardBlocked") });
  };
  const download = () => {
    const url = URL.createObjectURL(
      new Blob([serializeReportForFallback(payload)], { type: "application/json" }),
    );
    const a = document.createElement("a");
    a.href = url;
    a.download = fallbackFileName(payload);
    document.body.appendChild(a);
    a.click();
    a.remove();
    window.setTimeout(() => URL.revokeObjectURL(url), 2000);
  };

  return (
    <div ref={boxRef} tabIndex={-1} className="notice notice-bad mt-5 outline-none" role="alert">
      <TriangleAlert size={17} className="mt-0.5 flex-none" aria-hidden />
      <div className="min-w-0 flex-1">
        <div className="font-medium">{t("report.failedTitle")}</div>
        <p className="mt-0.5 text-[13px]">
          {withGap(t(FAILURE_KEYS[reason]))}
          {t(NOT_TODAY.includes(reason) ? "reports2.failed.keepCopy" : "report.failedKept")}
        </p>
        <div className="wrap-buttons mt-3 flex flex-wrap gap-2">
          <Button icon={copied ? Check : Copy} onClick={() => void copy()}>
            {copied ? t("report.reportCopied") : t("report.copyReport")}
          </Button>
          <Button icon={Download} onClick={download}>
            {t("report.downloadReport")}
          </Button>
        </div>
      </div>
    </div>
  );
}
