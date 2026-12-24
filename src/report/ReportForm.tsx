import { useEffect, useMemo, useRef, useState, type FormEvent } from "react";
import { Check, Copy, Download, TriangleAlert } from "lucide-react";
import { Button, ProgressBar, Select } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";
import { localeInfo } from "../i18n/locales";
import { SUPPORTED_MODELS } from "../lib/models";
import { useSession } from "../session";
import { clearTesterResult } from "../testerResultStore";
import { copyText, cx, formatBytes } from "../util";
import { bootDumpNote, bootDumpPreset, readBootDump } from "./bootDump";
import { CATEGORY_UI } from "./categories";
import { REPORT_ENDPOINT, TURNSTILE_SITE_KEY } from "./config";
import { saveDraft, startDraft, type Draft } from "./draft";
import { IncludedData } from "./IncludedData";
import { KnownProblemAnswer } from "./KnownProblemAnswer";
import { findKnownProblem } from "./knownProblems";
import { rememberReport } from "./myReports";
import {
  REPORT_CATEGORIES,
  REPORT_LIMITS,
  REPORT_RETENTION_DAYS,
  type ReportCategory,
  type ReportDiagnostics,
  type ReportPayload,
} from "./schema";
import { ScreenshotField } from "./ScreenshotField";
import type { SentReport } from "./SentView";
import { reportLog } from "./sessionLog";
import type { ReportOpenRequest } from "./store";
import {
  buildReportPayload,
  fallbackFileName,
  serializeReportForFallback,
  submitReport,
  type ReportAttachment,
  type SubmitFailureReason,
} from "./submit";
import { useTurnstile } from "./turnstile";
import { useCopied } from "./useCopied";
import { useReportDiagnostics } from "./useReportDiagnostics";

const FAILURE_KEYS: Record<SubmitFailureReason, MessageKey> = {
  offline: "report.failed.offline",
  network: "report.failed.network",
  "rate-limited": "report.failed.rateLimited",
  "inbox-full": "reports2.failed.inboxFull",
  "too-large": "report.failed.tooLarge",
  rejected: "report.failed.rejected",
  server: "report.failed.server",
};

/** We asked for these reports, or their sender has just read the answer on the page. */
const WITHOUT_ANSWER = ["tester-result", "follow-up", "identity-check"];

/** Answers someone went past with "Send anyway". They are not shown again until a reload. */
const passedAnswers = new Set<string>();

function CategoryPicker({
  value,
  onChange,
  missing,
  disabled,
}: {
  value: ReportCategory | null;
  onChange: (category: ReportCategory) => void;
  missing: boolean;
  disabled: boolean;
}) {
  const { t } = useI18n();
  return (
    <fieldset disabled={disabled}>
      <legend className="report-label mb-2.5">{t("report.categoryLabel")}</legend>
      <div className="report-cats" aria-invalid={missing || undefined}>
        {REPORT_CATEGORIES.map((id) => {
          const { icon: Icon, title, hint } = CATEGORY_UI[id];
          const checked = value === id;
          return (
            <label key={id} className="report-cat">
              <input
                type="radio"
                name="report-category"
                value={id}
                checked={checked}
                data-autofocus={checked || (!value && id === REPORT_CATEGORIES[0]) || undefined}
                onChange={() => onChange(id)}
              />
              <span className="report-cat-icon">
                <Icon size={16} />
              </span>
              <span className="min-w-0">
                <span className="report-cat-title block">{t(title)}</span>
                <span className="report-cat-hint">{t(hint)}</span>
              </span>
            </label>
          );
        })}
      </div>
      {missing && (
        <p className="report-error" role="alert">
          {t("report.needCategory")}
        </p>
      )}
    </fieldset>
  );
}

/** The report could not be sent: its text to copy or save, so the work is not lost. */
function SendFailed({ reason, payload }: { reason: SubmitFailureReason; payload: ReportPayload }) {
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
          {t(FAILURE_KEYS[reason])} {t("report.failedKept")}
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

export function ReportForm({
  request,
  onSending,
  onSent,
  onClose,
}: {
  request: ReportOpenRequest | null;
  /** The form is sending, so the dialog has to stay open. */
  onSending: (sending: boolean) => void;
  onSent: (sent: SentReport) => void;
  onClose: () => void;
}) {
  const { t, locale } = useI18n();
  const { session, host, fotaLock, toast } = useSession();
  const { diagnostics, redactor } = useReportDiagnostics();
  const [draft, setDraft] = useState<Draft>(() => startDraft(request));
  const [honeypot, setHoneypot] = useState("");
  const [screenshot, setScreenshot] = useState<Blob | null>(null);
  const [includeDump, setIncludeDump] = useState(false);
  const [showErrors, setShowErrors] = useState(false);
  /** Set while sending: what is happening, and how far it is when that is known. */
  const [progress, setProgress] = useState<{ step: "dump" | "upload"; percent: number } | null>(null);
  const [failure, setFailure] = useState<{ reason: SubmitFailureReason; payload: ReportPayload } | null>(null);
  const [, setPassed] = useState(0);
  const formRef = useRef<HTMLFormElement>(null);
  const abortRef = useRef<AbortController | null>(null);
  const turnstile = useTurnstile(TURNSTILE_SITE_KEY, true, localeInfo(locale).htmlLang);

  const patch = (change: Partial<Draft>) => setDraft((d) => ({ ...d, ...change }));
  const { category, description, contact, model } = draft;
  const sending = progress !== null;
  const dumpPreset = bootDumpPreset(session);
  const sendDump = includeDump && dumpPreset !== null && !fotaLock;

  const known = useMemo(
    () =>
      category && !WITHOUT_ANSWER.includes(request?.source ?? "")
        ? findKnownProblem({ os: host.os, category, diagnostics })
        : null,
    [category, diagnostics, host.os, request],
  );
  const answer = known && !passedAnswers.has(known.id) ? known : null;
  // Earbuds that are connected name themselves.
  const askModel = category !== "app" && (!diagnostics.device || diagnostics.connection.demo);

  useEffect(() => saveDraft(draft), [draft]);
  useEffect(() => () => abortRef.current?.abort(), []);

  const build = (attachments: ReportAttachment[], extraErrors: ReportDiagnostics["errors"] = []) =>
    buildReportPayload({
      category: category ?? "other",
      description,
      contact,
      locale,
      context: request,
      diagnostics: {
        ...diagnostics,
        ...(askModel && model ? { saidModel: model } : {}),
        ...(known ? { answerShown: known.id } : {}),
        errors: [...diagnostics.errors, ...extraErrors].slice(-REPORT_LIMITS.errorsMaxEntries),
      },
      redactor,
      attachments,
    });
  const files: ReportAttachment[] = screenshot ? [{ kind: "screenshot", blob: screenshot }] : [];
  const preview = build(files);
  if (sendDump) {
    // Read when the report is sent; listed here so the preview stays honest.
    preview.attachments.push({
      kind: "bootdump",
      contentType: "application/octet-stream",
      size: dumpPreset.length,
      note: bootDumpNote(dumpPreset),
    });
  }

  const descriptionOk = description.trim().length >= REPORT_LIMITS.descriptionMin;
  const missing = {
    category: showErrors && !category,
    description: showErrors && !descriptionOk,
  };
  const focus = (selector: string) => formRef.current?.querySelector<HTMLElement>(selector)?.focus();

  const stop = () => {
    abortRef.current = null;
    setProgress(null);
    onSending(false);
  };

  const send = async () => {
    if (sending) return;
    if (!category || !descriptionOk) {
      setShowErrors(true);
      focus(category ? "textarea" : "input[type=radio]");
      return;
    }
    const controller = new AbortController();
    const { signal } = controller;
    abortRef.current = controller;
    setFailure(null);
    setProgress({ step: "upload", percent: 0 });
    onSending(true);

    const attachments = [...files];
    let dumpError: string | null = null;
    if (sendDump) {
      try {
        setProgress({ step: "dump", percent: 0 });
        const dump = await readBootDump(session, signal, (percent) => setProgress({ step: "dump", percent }));
        if (dump) attachments.push(dump);
      } catch (e) {
        dumpError = e instanceof Error ? e.message : String(e);
      }
      // Also when it was cancelled just as the read finished: nothing may be sent after a cancel.
      if (signal.aborted) return stop();
      setProgress({ step: "upload", percent: 0 });
    }

    const payload = build(
      attachments,
      dumpError
        ? [{ ago: 0, source: "report.bootdump", message: redactor.text(dumpError).slice(0, 400) }]
        : [],
    );
    const result = await submitReport(payload, attachments, {
      endpoint: REPORT_ENDPOINT,
      turnstileToken: turnstile.takeToken(),
      honeypot,
      signal,
      online: navigator.onLine,
    });
    stop();
    if (result.ok) {
      const { id, statusKey, dropped } = result;
      reportLog.event("report.sent", id);
      saveDraft(null);
      if (request?.source === "tester-result") clearTesterResult();
      const remembered = statusKey !== null && rememberReport({ id, key: statusKey, category });
      onSent({ id, category, remembered, dropped, dumpError });
      return;
    }
    if (signal.aborted) return;
    reportLog.event("report.failed", `${result.reason}${result.status ? ` ${result.status}` : ""}`);
    turnstile.refresh();
    setFailure({ reason: result.reason, payload });
  };

  const sendAnyway = () => {
    if (!answer) return;
    passedAnswers.add(answer.id);
    setPassed(passedAnswers.size);
    // The button that was pressed is gone, and writing comes next.
    requestAnimationFrame(() => focus("textarea"));
  };
  const solved = () => {
    saveDraft(null);
    toast({ tone: "success", title: t("reports2.known.solvedToast") });
    onClose();
  };

  return (
    <form
      ref={formRef}
      className="flex min-h-0 flex-1 flex-col"
      noValidate
      onSubmit={(e: FormEvent) => {
        e.preventDefault();
        if (!answer) void send();
      }}
    >
      <div className="report-body scroll-thin">
        <CategoryPicker
          value={category}
          onChange={(next) => patch({ category: next })}
          missing={missing.category}
          disabled={sending}
        />
        <div aria-live="polite">{answer && <KnownProblemAnswer problem={answer} />}</div>
        {!answer && (
          <>
            <div className="mt-6">
              <label htmlFor="report-description" className="report-label mb-2">
                {t("report.descLabel")}
              </label>
              <textarea
                id="report-description"
                className="input"
                rows={4}
                maxLength={REPORT_LIMITS.descriptionMax}
                value={description}
                disabled={sending}
                aria-invalid={missing.description || undefined}
                aria-describedby="report-description-hint"
                placeholder={t(CATEGORY_UI[category ?? "other"].placeholder)}
                onChange={(e) => patch({ description: e.target.value })}
              />
              <p
                id="report-description-hint"
                className={missing.description ? "report-error" : "report-hint"}
                role={missing.description ? "alert" : undefined}
              >
                {t(missing.description ? "report.needDescription" : "report.descHint")}
              </p>
            </div>

            {askModel && (
              <div className="mt-6">
                <label htmlFor="report-model" className="report-label mb-2">
                  {t("reports2.model.label")} <small>{t("report.optional")}</small>
                </label>
                <Select
                  id="report-model"
                  label={t("reports2.model.label")}
                  value={model}
                  disabled={sending}
                  options={[
                    { value: "", label: t("reports2.model.unsure") },
                    ...SUPPORTED_MODELS.map(({ name }) => ({ value: name, label: name })),
                  ]}
                  onChange={(next) => patch({ model: next })}
                />
              </div>
            )}

            <ScreenshotField value={screenshot} onChange={setScreenshot} disabled={sending} />

            {dumpPreset && (
              <label className={cx("report-option mt-6", (fotaLock || sending) && "report-option-off")}>
                <input
                  type="checkbox"
                  checked={sendDump}
                  disabled={fotaLock || sending}
                  aria-describedby="report-dump-hint"
                  onChange={(e) => setIncludeDump(e.target.checked)}
                />
                <span className="min-w-0 flex-1">
                  <span className="block text-[14px] font-medium">{t("report.dumpLabel")}</span>
                  <span id="report-dump-hint" className="report-hint !mt-1 block">
                    {fotaLock
                      ? t("report.dumpLocked")
                      : t("report.dumpHint", { size: formatBytes(dumpPreset.length) })}
                  </span>
                </span>
              </label>
            )}

            <div className="mt-6">
              <label htmlFor="report-contact" className="report-label mb-2">
                {t("report.contactLabel")} <small>{t("report.optional")}</small>
              </label>
              <input
                id="report-contact"
                type="text"
                className="input"
                maxLength={REPORT_LIMITS.contactMax}
                value={contact}
                disabled={sending}
                autoComplete="off"
                autoCapitalize="off"
                spellCheck={false}
                aria-describedby="report-contact-hint"
                placeholder={t("report.contactPlaceholder")}
                onChange={(e) => patch({ contact: e.target.value })}
              />
              <p id="report-contact-hint" className="report-hint">
                {t("report.contactHint")}
              </p>
            </div>

            <IncludedData payload={preview} />

            <p className="mt-5 text-[13px] leading-relaxed text-ink-3">
              {t("report.privacy", { days: REPORT_RETENTION_DAYS })}
            </p>
            {failure && <SendFailed reason={failure.reason} payload={failure.payload} />}
          </>
        )}

        <div className="report-hp" aria-hidden="true">
          <label>
            Website
            <input
              type="text"
              name="website"
              tabIndex={-1}
              autoComplete="off"
              value={honeypot}
              onChange={(e) => setHoneypot(e.target.value)}
            />
          </label>
        </div>
        <div ref={turnstile.containerRef} className="mt-2 empty:hidden" />
      </div>

      {answer ? (
        <div className="report-footer">
          <p className="report-hint !mt-0 basis-full">{t("reports2.known.notHelped")}</p>
          <Button variant="ghost" onClick={sendAnyway}>
            {t("reports2.known.sendAnyway")}
          </Button>
          <Button variant="primary" onClick={solved}>
            {t("reports2.known.solved")}
          </Button>
        </div>
      ) : (
        <div className="report-footer">
          {progress?.step === "dump" && (
            <div className="me-auto min-w-[150px] flex-1" aria-live="polite">
              <p className="mb-1.5 text-[12.5px] text-ink-2">
                {t("report.readingDump", { percent: progress.percent })}
              </p>
              <ProgressBar percent={progress.percent} label={t("report.dumpLabel")} animated />
            </div>
          )}
          <Button variant="ghost" onClick={sending ? () => abortRef.current?.abort() : onClose}>
            {t("common.cancel")}
          </Button>
          <Button type="submit" variant="primary" loading={sending}>
            {sending ? t("report.sending") : failure ? t("report.retry") : t("report.send")}
          </Button>
        </div>
      )}
    </form>
  );
}
