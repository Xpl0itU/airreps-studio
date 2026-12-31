import { useEffect, useMemo, useRef, useState, type FormEvent } from "react";
import { CountingText } from "../components/CountingText";
import { Button, ProgressBar, Select } from "../components/ui";
import { useI18n } from "../i18n";
import { localeInfo } from "../i18n/locales";
import { SUPPORTED_MODELS } from "../lib/models";
import { keepScreenAwake } from "../lib/wakeLock";
import { modelChoice } from "../productName";
import { useSession } from "../session";
import { clearTesterResult } from "../testerResultStore";
import { cx, formatBytes } from "../util";
import { DUMP_TEXT, bootDumpNote, bootDumpPreset, readBootDump, type ReportDump } from "./bootDump";
import { CATEGORY_UI } from "./categories";
import { CategoryPicker } from "./CategoryPicker";
import { REPORT_ENDPOINT, TURNSTILE_SITE_KEY } from "./config";
import { saveDraft, startDraft, type Draft } from "./draft";
import { IncludedData } from "./IncludedData";
import { KnownProblemAnswer } from "./KnownProblemAnswer";
import { findKnownProblem } from "./knownProblems";
import { MeasurementField } from "./MeasurementField";
import { markAnswered, rememberReport, useMyReports } from "./myReports";
import { MODEL_UNLISTED, MODEL_UNSURE, REPORT_LIMITS, REPORT_RETENTION_DAYS, type ReportDiagnostics, type ReportPayload } from "./schema";
import { ScreenshotField } from "./ScreenshotField";
import { SenderQuestions } from "./SenderQuestions";
import { SendFailed } from "./SendFailed";
import type { SentReport } from "./SentView";
import { reportLog } from "./sessionLog";
import { takeMeasurement, type ReportOpenRequest } from "./store";
import { buildReportPayload, submitReport, type ReportAttachment, type SubmitFailureReason } from "./submit";
import { useTurnstile } from "./turnstile";
import { useReportDiagnostics } from "./useReportDiagnostics";

/** Answers someone went past with "Send anyway". They are not shown again until a reload. */
const passedAnswers = new Set<string>();

const STOPPED = {
  startup: "reports2.stopped.nothing",
  upload: "reports2.stopped.maybe",
  firmware: "report.codeStopped",
} as const;

/** The second tap of a double tap lands on whatever button has taken the place of the first one. */
const DOUBLE_TAP_MS = 400;

/** Written by hand, so it must never disappear behind an answer. */
const hasContent = ({ description, contact, image }: Draft) => Boolean(description.trim() || contact.trim() || image);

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
  /** Something was written before the kind of problem was chosen: an answer then goes above it. */
  const [writing, setWriting] = useState(() => hasContent(draft));
  const [honeypot, setHoneypot] = useState("");
  const [includeDump, setIncludeDump] = useState(false);
  /** As it was when the form opened. What can be read there is what is sent. */
  const [measured] = useState(() => {
    const measurement = takeMeasurement();
    return measurement && { measurement, blob: new Blob([measurement.text], { type: "text/plain" }) };
  });
  const [includeMeasured, setIncludeMeasured] = useState(true);
  const [showErrors, setShowErrors] = useState(false);
  /** Set while sending: what is happening, and how far it is when that is known. */
  const [progress, setProgress] = useState<{ step: ReportDump["part"] | "upload"; percent: number } | null>(null);
  const [failure, setFailure] = useState<{ reason: SubmitFailureReason; payload: ReportPayload } | null>(null);
  /** What was going on when "Cancel" stopped it. Also `firmware` when that could not be read to the end. */
  const [stopped, setStopped] = useState<keyof typeof STOPPED | null>(null);
  const [, setPassed] = useState(0);
  const footerChangedAt = useRef(-Infinity);
  const formRef = useRef<HTMLFormElement>(null);
  const abortRef = useRef<AbortController | null>(null);
  const turnstile = useTurnstile(TURNSTILE_SITE_KEY, true, localeInfo(locale).htmlLang);

  const patch = (change: Partial<Draft>) => setDraft((d) => ({ ...d, ...change }));
  const { category, description, contact, model, shopName, image } = draft;
  /** The earlier report this one adds to. */
  const answers = request?.source === "follow-up" ? request.message : undefined;
  const questions = useMyReports().find((r) => r.id === answers)?.questions;
  const words = answers
    ? ({ label: "reports2.more.label", hint: "reports2.more.hint", missing: "reports2.more.need" } as const)
    : ({ label: "report.descLabel", hint: "report.descHint", missing: "report.needDescription" } as const);
  const sending = progress !== null;
  const dumpPreset = bootDumpPreset(session);
  const dumpPart = dumpPreset?.part ?? "startup";
  const sendDump = includeDump && dumpPreset !== null && !fotaLock;

  const source = request?.source ?? "header";
  const known = useMemo(
    () => category && findKnownProblem({ source, os: host.os, category, diagnostics }),
    [category, diagnostics, host.os, source],
  );
  const answer = known && !passedAnswers.has(known.id) ? known : null;
  /** The answer comes first, the form only after "Send anyway". */
  const answerFirst = answer !== null && !writing;
  const fromConnecting = source === "connect-error" || source === "connect-hint";
  // Earbuds that are connected name themselves.
  const askModel = (category !== "app" || fromConnecting) && (!diagnostics.device || diagnostics.connection.demo);
  /** Without the model nobody can say why earbuds don't connect. "I'm not sure" is an answer too. */
  const needModel = askModel && !answers && (category === "connect" || fromConnecting);
  const askShopName = askModel && (model === MODEL_UNSURE || model === MODEL_UNLISTED);

  useEffect(() => saveDraft(request, draft), [request, draft]);
  useEffect(() => () => abortRef.current?.abort(), []);

  const build = (attachments: ReportAttachment[], extraErrors: ReportDiagnostics["errors"] = []) =>
    buildReportPayload({
      category: category ?? "other",
      description,
      contact,
      ...(askShopName ? { shopName } : {}),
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
  const files: ReportAttachment[] = image ? [{ kind: "screenshot", blob: image }] : [];
  if (measured && includeMeasured) {
    files.push({ kind: "measurement", blob: measured.blob, note: measured.measurement.note });
  }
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
    model: showErrors && needModel && !model,
  };
  const focus = (selector: string) => formRef.current?.querySelector<HTMLElement>(selector)?.focus();

  const footerChanged = () => {
    footerChangedAt.current = performance.now();
  };
  const isSecondTap = () => performance.now() - footerChangedAt.current < DOUBLE_TAP_MS;

  const stop = () => {
    abortRef.current = null;
    setProgress(null);
    onSending(false);
  };

  const send = async () => {
    if (sending) return;
    if (!category || !descriptionOk || (needModel && !model)) {
      setShowErrors(true);
      focus(!category ? "input[type=radio]" : !descriptionOk ? "textarea" : "#report-model");
      // It is only drawn after this, and could be below the edge of a small screen.
      requestAnimationFrame(() =>
        formRef.current?.querySelector(".report-error")?.scrollIntoView({ block: "nearest" }),
      );
      return;
    }
    const controller = new AbortController();
    const { signal } = controller;
    abortRef.current = controller;
    setFailure(null);
    setStopped(null);
    setProgress({ step: "upload", percent: 0 });
    onSending(true);

    const attachments = [...files];
    let dumpError: string | null = null;
    if (sendDump) {
      const letScreenSleep = keepScreenAwake();
      try {
        setProgress({ step: dumpPart, percent: 0 });
        const dump = await readBootDump(session, signal, (percent) => setProgress({ step: dumpPart, percent }));
        if (dump) attachments.push(dump);
      } catch (e) {
        dumpError = e instanceof Error ? e.message : String(e);
      } finally {
        letScreenSleep();
      }
      // Also when it was cancelled just as the read finished: nothing may be sent after a cancel.
      if (signal.aborted) return stop();
      if (dumpError && dumpPart === "firmware") {
        // It is what this report is about, and the next try goes on where this one stopped.
        reportLog.event("report.failed", dumpError);
        setStopped("firmware");
        return stop();
      }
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
      saveDraft(request, null);
      if (request?.source === "tester-result") clearTesterResult();
      // Without the firmware they were asked for, they can try again from the same place.
      if (answers && !(dumpPart === "firmware" && dropped.includes("bootdump"))) markAnswered(answers);
      const remembered = statusKey !== null && rememberReport({ id, key: statusKey, category });
      request?.onSent?.(id);
      onSent({ id, category, remembered, dropped, dumped: dumpPart, dumpFailed: dumpError !== null });
      return;
    }
    turnstile.refresh();
    if (signal.aborted) return;
    reportLog.event("report.failed", `${result.reason}${result.status ? ` ${result.status}` : ""}`);
    setFailure({ reason: result.reason, payload });
  };

  const cancel = () => {
    if (isSecondTap()) return;
    if (!progress) return onClose();
    setStopped(progress.step);
    footerChanged();
    abortRef.current?.abort();
  };

  const sendAnyway = () => {
    if (!answer) return;
    passedAnswers.add(answer.id);
    setPassed(passedAnswers.size);
    footerChanged();
    // The button that was pressed is gone, and writing comes next.
    requestAnimationFrame(() => focus("textarea"));
  };
  const solved = () => {
    // The next problem is another one.
    saveDraft(request, { ...draft, category: null });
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
        if (!answerFirst && !isSecondTap()) void send();
      }}
    >
      <div className="report-body scroll-thin">
        {answers ? (
          <>
            <p className="text-[14px] text-ink-2">{t("reports2.more.about", { id: answers })}</p>
            <SenderQuestions id="report-questions" questions={questions} />
          </>
        ) : (
          <CategoryPicker
            value={category}
            onChange={(next) => {
              patch({ category: next });
              setWriting(hasContent(draft));
            }}
            missing={missing.category}
            disabled={sending}
          />
        )}
        <div aria-live="polite">{answer && <KnownProblemAnswer problem={answer} />}</div>
        {!answerFirst && (
          <>
            <div className="mt-6">
              <label htmlFor="report-description" className="report-label mb-2">
                {t(words.label)}
              </label>
              <textarea
                id="report-description"
                className="input"
                rows={4}
                maxLength={REPORT_LIMITS.descriptionMax}
                value={description}
                disabled={sending}
                data-autofocus={answers ? true : undefined}
                aria-invalid={missing.description || undefined}
                aria-describedby={cx(questions && "report-questions", "report-description-hint")}
                placeholder={answers ? undefined : t(CATEGORY_UI[category ?? "other"].placeholder)}
                onChange={(e) => patch({ description: e.target.value })}
              />
              <p
                id="report-description-hint"
                className={missing.description ? "report-error" : "report-hint"}
                role={missing.description ? "alert" : undefined}
              >
                {t(missing.description ? words.missing : words.hint)}
              </p>
            </div>

            {askModel && (
              <div className="mt-6">
                <label htmlFor="report-model" className="report-label mb-2">
                  {t("reports2.model.label")} {!needModel && <small>{t("report.optional")}</small>}
                </label>
                <Select
                  id="report-model"
                  label={t("reports2.model.label")}
                  value={model}
                  disabled={sending}
                  required={needModel}
                  invalid={missing.model}
                  describedBy={missing.model ? "report-model-missing" : undefined}
                  options={[
                    { value: "", label: t("reports2.model.choose") },
                    ...SUPPORTED_MODELS.map(({ name }) => ({ value: name, label: modelChoice(name, t) })),
                    { value: MODEL_UNLISTED, label: t("reports2.model.unlisted") },
                    { value: MODEL_UNSURE, label: t("reports2.model.unsure") },
                  ]}
                  onChange={(next) => patch({ model: next })}
                />
                {missing.model && (
                  <p id="report-model-missing" className="report-error" role="alert">
                    {t("reports2.model.need")}
                  </p>
                )}
              </div>
            )}
            {askShopName && (
              <div className="mt-4">
                <label htmlFor="report-shop-name" className="report-label mb-2">
                  {t("reports2.model.shopName")} <small>{t("report.optional")}</small>
                </label>
                <input
                  id="report-shop-name"
                  type="text"
                  className="input"
                  maxLength={REPORT_LIMITS.modelNameMax}
                  value={shopName}
                  disabled={sending}
                  autoComplete="off"
                  spellCheck={false}
                  aria-describedby={model === MODEL_UNLISTED ? "report-other-brand" : undefined}
                  onChange={(e) => patch({ shopName: e.target.value })}
                />
                {model === MODEL_UNLISTED && (
                  <p id="report-other-brand" className="report-hint">
                    {t("reports2.model.otherBrand")}
                  </p>
                )}
              </div>
            )}

            <ScreenshotField value={image} onChange={(next) => patch({ image: next })} disabled={sending} />

            {measured && (
              <MeasurementField
                measurement={measured.measurement}
                size={measured.blob.size}
                included={includeMeasured}
                disabled={sending}
                onChange={setIncludeMeasured}
              />
            )}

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
                  <span className="block text-[14px] font-medium">{t(DUMP_TEXT[dumpPart].label)}</span>
                  <span id="report-dump-hint" className="report-hint !mt-1 block">
                    {fotaLock
                      ? t("report.dumpLocked")
                      : t(DUMP_TEXT[dumpPart].hint, { size: formatBytes(dumpPreset.length) })}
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

      {answerFirst ? (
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
          {progress && progress.step !== "upload" && (
            <div className="me-auto min-w-[150px] flex-1" aria-live="polite">
              <p className="mb-1.5 text-[12.5px] text-ink-2">
                <CountingText text={{ key: DUMP_TEXT[progress.step].reading, params: { percent: progress.percent } }} />
              </p>
              <ProgressBar percent={progress.percent} label={t(DUMP_TEXT[progress.step].label)} animated />
            </div>
          )}
          {stopped && !sending && (
            <p role="status" className="basis-full text-[13px] text-ink-2">
              {t(STOPPED[stopped])}
            </p>
          )}
          <Button variant="ghost" onClick={cancel}>
            {t("common.cancel")}
          </Button>
          <Button type="submit" variant="primary" loading={sending}>
            {sending ? t("report.sending") : failure ? t("common.tryAgain") : t("report.send")}
          </Button>
        </div>
      )}
    </form>
  );
}
