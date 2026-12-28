import { useEffect, useId, useRef } from "react";
import { Check, CircleCheck, Copy, TriangleAlert } from "lucide-react";
import { Button } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";
import { useSession } from "../session";
import { copyText } from "../util";
import { DUMP_TEXT, type ReportDump } from "./bootDump";
import { CATEGORY_UI } from "./categories";
import { REPORT_RETENTION_DAYS, type AttachmentKind, type ReportCategory } from "./schema";
import { useCopied } from "./useCopied";

export interface SentReport {
  id: string;
  category: ReportCategory;
  /** This browser can show what becomes of it. */
  remembered: boolean;
  /** Files the server had no room for. */
  dropped: AttachmentKind[];
  /** What was read from the earbuds for it. */
  dumped: ReportDump["part"];
  /** The start-up data could not be read from the earbuds. The report itself says why. */
  dumpFailed: boolean;
}

const DROPPED: Record<Exclude<AttachmentKind, "bootdump">, MessageKey> = {
  screenshot: "reports2.sent.noScreenshot",
  measurement: "reports2.sent.noMeasurement",
};

export function SentView({
  titleId,
  sent,
  onAnother,
  onClose,
}: {
  /** The heading of the dialog, which says that the report was sent. */
  titleId: string;
  sent: SentReport;
  onAnother: () => void;
  onClose: () => void;
}) {
  const { t } = useI18n();
  const { toast } = useSession();
  const copyRef = useRef<HTMLButtonElement>(null);
  const bodyId = useId();
  const warningsId = useId();
  const [copied, flashCopied] = useCopied();
  // The button that was pressed is gone; keep the keyboard inside the dialog.
  useEffect(() => {
    copyRef.current?.focus({ preventScroll: true });
  }, []);

  const copyId = async () => {
    if (await copyText(sent.id)) flashCopied();
    else toast({ tone: "warning", title: t("common.clipboardBlocked") });
  };
  const warnings = [
    ...sent.dropped.map((kind) => t(kind === "bootdump" ? DUMP_TEXT[sent.dumped].noRoom : DROPPED[kind])),
    ...(sent.dumpFailed ? [t("report.dumpFailedNote")] : []),
  ];

  return (
    <>
      <div className="report-body scroll-thin">
        <div className="flex items-start gap-3">
          <span className="mt-0.5 grid size-8 flex-none place-items-center rounded-full bg-ok/15 text-ok">
            <CircleCheck size={18} aria-hidden />
          </span>
          <p id={bodyId} className="text-[14px] leading-relaxed text-ink-2">
            {t("report.sentBody")}
          </p>
        </div>
        <div className="report-ticket mt-5" role="group" aria-label={t("report.idLabel")}>
          <div className="report-ticket-main">
            <div className="text-[12.5px] text-ink-3">{t("report.idLabel")}</div>
            <div className="mt-2 flex flex-wrap items-end justify-between gap-x-4 gap-y-3">
              <span className="report-ticket-id">{sent.id}</span>
              <button
                ref={copyRef}
                type="button"
                className="btn btn-primary"
                // It gets the focus, so with this a screen reader says what happened.
                aria-describedby={`${titleId} ${bodyId} ${warningsId}`}
                onClick={() => void copyId()}
              >
                {copied ? <Check size={16} /> : <Copy size={16} />}
                {copied ? t("common.copied") : t("report.copyId")}
              </button>
            </div>
          </div>
          <div className="report-ticket-tear" aria-hidden />
          <div className="report-ticket-stub">
            <span>{t(CATEGORY_UI[sent.category].title)}</span>
            <span>{t("report.sentKept", { days: REPORT_RETENTION_DAYS })}</span>
          </div>
        </div>
        <div id={warningsId}>
          {warnings.map((text) => (
            <div key={text} className="notice notice-warn mt-4 !text-[13px]">
              <TriangleAlert size={16} className="mt-0.5 flex-none" aria-hidden />
              <span>{text}</span>
            </div>
          ))}
        </div>
        {sent.remembered && (
          <p className="mt-4 text-[13.5px] leading-relaxed text-ink-2">{t("reports2.sent.remembered")}</p>
        )}
        <p className="mt-3 text-[13px] leading-relaxed text-ink-3">{t("report.sentNoReply")}</p>
      </div>
      <div className="report-footer">
        <Button variant="ghost" onClick={onAnother}>
          {t("report.another")}
        </Button>
        <Button onClick={onClose}>{t("common.done")}</Button>
      </div>
    </>
  );
}
