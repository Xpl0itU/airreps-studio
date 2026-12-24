import { useRef, useState, type DragEvent, type ReactNode } from "react";
import {
  CircleCheck,
  CircleX,
  Copy,
  FileUp,
  FlaskConical,
  HardDriveDownload,
  Link2,
  RefreshCw,
  ShieldAlert,
  TriangleAlert,
  X,
} from "lucide-react";
import { buildDemoBluetrumFot } from "../demoFota";
import { useBluetrumFlasher } from "../firmware/useBluetrumFlasher";
import { useI18n } from "../i18n";
import { copyText, cx } from "../util";
import { BLUETRUM_DOCS_URL } from "./BluetrumExtras";
import { Button, Card, ProgressBar } from "./ui";

const formatBytes = (n: number) =>
  n >= 1024 * 1024 ? `${(n / 1024 / 1024).toFixed(2)} MB` : `${(n / 1024).toFixed(1)} KB`;

function StatusRow({
  ok,
  label,
  value,
  warn = false,
}: {
  ok: boolean;
  label: string;
  value: ReactNode;
  warn?: boolean;
}) {
  return (
    <div className="flex items-center gap-3 py-2.5">
      {ok ? (
        <CircleCheck size={15} className="flex-none text-ok" />
      ) : (
        <CircleX size={15} className={cx("flex-none", warn ? "text-warn" : "text-bad")} />
      )}
      <span className="min-w-0 flex-1 text-[13px] text-ink-2">{label}</span>
      <span className="truncate font-mono text-[12.5px] text-ink">{value}</span>
    </div>
  );
}

export function BluetrumFotaCard() {
  const { t } = useI18n();
  const flasher = useBluetrumFlasher();
  const [dragOver, setDragOver] = useState(false);
  const inputRef = useRef<HTMLInputElement>(null);
  if (!flasher) return null;
  const {
    abortRef,
    ack,
    blockers,
    busy,
    canFlash,
    clear,
    file,
    flash,
    fot,
    info,
    loadBytes,
    loadError,
    loadFile,
    parsing,
    pending,
    pkg,
    recheck,
    session,
    setAck,
    start,
    toast,
  } = flasher;

  const onDrop = (e: DragEvent) => {
    e.preventDefault();
    setDragOver(false);
    void loadFile(e.dataTransfer.files?.[0]);
  };

  const progress = flash.phase === "flashing" ? flash.progress : null;
  const pct =
    flash.phase === "done" ? 100 : progress ? progress.percent : 0;

  return (
    <Card
      icon={HardDriveDownload}
      eyebrow={t("btFota.eyebrow")}
      title={t("btFota.title")}
      actions={
        <span className="badge badge-bt hidden sm:inline-flex">{t("models.statusBeta")}</span>
      }
    >
      <div className="grid grid-cols-1 gap-8 lg:grid-cols-[minmax(0,1fr)_minmax(0,1.3fr)]">
        {/* Device status */}
        <div className="min-w-0">
          <div className="mb-2 flex items-center justify-between gap-2">
            <div className="eyebrow">{t("btFota.statusEyebrow")}</div>
            <Button
              size="sm"
              variant="ghost"
              icon={RefreshCw}
              loading={pending.btRecheck}
              disabled={busy}
              onClick={() => void recheck()}
            >
              {t("common.recheck")}
            </Button>
          </div>
          <div className="well divide-y divide-line px-4 py-1">
            <StatusRow
              ok={fot !== null}
              warn
              label={t("btFota.installed")}
              value={fot ? fot.versionLabel : info.firmwareVersion}
            />
            <StatusRow
              ok={Boolean(fot?.superTws)}
              warn
              label={t("btFota.dualBudOta")}
              value={fot?.superTws ? "FOT_SUPER_TWS" : t("common.notReported")}
            />
            <StatusRow
              ok={info.twsConnected}
              label={t("btFota.bothLinked")}
              value={
                <span className="inline-flex items-center gap-1">
                  <Link2 size={12} />
                  {info.twsConnected ? t("bt.twsLinked") : t("bt.twsNotLinked")}
                </span>
              }
            />
          </div>

          <div className="notice notice-warn mt-4">
            <TriangleAlert size={16} className="mt-0.5 flex-none" />
            <div className="min-w-0 text-[12.5px] leading-snug">
              <div className="font-medium text-[#f6d48f]">{t("btFota.riskTitle")}</div>
              <ul className="mt-1.5 list-disc space-y-1 pl-4 opacity-90">
                <li>{t("btFota.riskNoRollback")}</li>
                <li>{t("btFota.riskWriteOnly")}</li>
                <li>{t("btFota.riskKeepLinked")}</li>
              </ul>
              <a
                href={BLUETRUM_DOCS_URL}
                target="_blank"
                rel="noreferrer"
                className="mt-2 inline-block text-teal hover:underline"
              >
                {t("bt.idDocsLink")}
              </a>
            </div>
          </div>
        </div>

        {/* Package + flash */}
        <div className="min-w-0">
          <div className="eyebrow mb-3">{t("btFota.step1")}</div>
          <input
            ref={inputRef}
            type="file"
            accept=".fot,application/octet-stream"
            className="hidden"
            onChange={(e) => {
              const f = e.target.files?.[0];
              e.target.value = "";
              void loadFile(f);
            }}
          />
          {!file ? (
            <div
              onDragOver={(e) => {
                e.preventDefault();
                setDragOver(true);
              }}
              onDragLeave={() => setDragOver(false)}
              onDrop={onDrop}
              className={cx(
                "grid place-items-center rounded-2xl border border-dashed px-6 py-7 text-center transition-colors",
                dragOver ? "border-bt bg-bt/[0.07]" : "border-line-strong bg-well",
              )}
            >
              <span className="mb-2.5 grid size-10 place-items-center rounded-xl border border-line bg-raised text-ink-2">
                <FileUp size={18} />
              </span>
              <div className="text-[14px] font-medium">{t("btFota.dropTitle")}</div>
              <div className="mt-1 text-[12.5px] text-ink-3">{t("btFota.dropDesc")}</div>
              <div className="mt-3.5 flex flex-wrap justify-center gap-2">
                <Button size="sm" icon={FileUp} onClick={() => inputRef.current?.click()}>
                  {t("btFota.chooseFile")}
                </Button>
                {session?.kind === "demo" && (
                  <Button
                    size="sm"
                    variant="ghost"
                    icon={FlaskConical}
                    onClick={() => void loadBytes("demo-pro3-se.fot", buildDemoBluetrumFot())}
                  >
                    {t("btFota.loadDemo")}
                  </Button>
                )}
              </div>
              {loadError && <p className="mt-3 text-[12.5px] text-bad">{loadError}</p>}
            </div>
          ) : (
            <div className="well px-4 py-3.5" data-bt-fot-package>
              <div className="flex items-start gap-3">
                <div className="min-w-0 flex-1">
                  <div className="truncate text-[14px] font-medium">{file.name}</div>
                  <div className="mt-0.5 font-mono text-[12px] text-ink-3">
                    {formatBytes(file.bytes.length)}
                  </div>
                </div>
                {pkg && (
                  <span className={cx("badge", pkg.valid ? "badge-ok" : "badge-bad")}>
                    {pkg.valid ? t("btFota.valid") : t("btFota.invalid")}
                  </span>
                )}
                <button
                  type="button"
                  className="icon-btn"
                  aria-label={t("btFota.clear")}
                  title={t("btFota.clear")}
                  disabled={busy}
                  onClick={clear}
                >
                  <X size={14} />
                </button>
              </div>
              {parsing && <p className="mt-3 text-[12.5px] text-ink-3">{t("common.checking")}</p>}
              {loadError && <p className="mt-3 text-[12.5px] text-bad">{loadError}</p>}
              {pkg && (
                <>
                  <dl className="kv mt-3.5">
                    <dt>{t("btFota.chipMagic")}</dt>
                    <dd>{pkg.chipMagic ?? "—"}</dd>
                    <dt>{t("btFota.headerCrc")}</dt>
                    <dd className={pkg.headerCrcValid ? "!text-ok" : "!text-bad"}>
                      {pkg.headerCrcValid ? t("btFota.crcOk") : t("btFota.crcBad")}
                    </dd>
                    <dt>{t("btFota.macTable")}</dt>
                    <dd className={pkg.macChecksumValid ? undefined : "!text-bad"}>
                      {pkg.macTableEnabled
                        ? pkg.macChecksumValid
                          ? t("btFota.macOk", { n: pkg.macCount })
                          : t("btFota.macBad")
                        : t("btFota.macDisabled")}
                    </dd>
                    {pkg.dataLength !== null && (
                      <>
                        <dt>{t("btFota.payload")}</dt>
                        <dd>{formatBytes(pkg.dataLength)}</dd>
                      </>
                    )}
                    <dt>SHA-256</dt>
                    <dd className="flex min-w-0 items-center gap-1.5">
                      <span className="truncate" title={pkg.sha256}>
                        {pkg.sha256}
                      </span>
                      <button
                        type="button"
                        className="icon-btn flex-none"
                        aria-label={`${t("common.copy")} SHA-256`}
                        onClick={async () => {
                          const ok = await copyText(pkg.sha256);
                          toast(
                            ok
                              ? { tone: "info", title: t("common.copied") }
                              : { tone: "error", title: t("common.clipboardBlocked") },
                          );
                        }}
                      >
                        <Copy size={13} />
                      </button>
                    </dd>
                  </dl>
                  {pkg.errors.length > 0 && (
                    <div className="notice notice-bad mt-3.5" role="alert">
                      <ShieldAlert size={16} className="mt-0.5 flex-none" />
                      <ul className="min-w-0 space-y-0.5 text-[12.5px]">
                        {pkg.errors.map((err) => (
                          <li key={err}>{err}</li>
                        ))}
                      </ul>
                    </div>
                  )}
                </>
              )}
            </div>
          )}

          <div className="eyebrow mt-6 mb-3">{t("btFota.step2")}</div>
          <label
            className={cx(
              "flex cursor-pointer items-start gap-3 rounded-xl border px-3.5 py-3 text-[12.5px] leading-snug transition-colors",
              ack ? "border-warn/45 bg-warn/[0.07] text-ink" : "border-line bg-well text-ink-2",
              (busy || !pkg?.valid) && "cursor-not-allowed opacity-60",
            )}
          >
            <input
              type="checkbox"
              className="mt-0.5 size-4 flex-none accent-[#f0b44c]"
              checked={ack}
              disabled={busy || !pkg?.valid}
              onChange={(e) => setAck(e.target.checked)}
            />
            <span>{t("btFota.ack")}</span>
          </label>

          {!busy && flash.phase !== "done" && blockers.length > 0 && pkg && (
            <ul className="mt-3 space-y-1 text-[12px] text-ink-3" aria-live="polite">
              {blockers.map((b) => (
                <li key={b} className="flex items-start gap-1.5">
                  <CircleX size={13} className="mt-px flex-none text-warn" />
                  {b}
                </li>
              ))}
            </ul>
          )}

          {(busy || flash.phase === "done") && (
            <div className="mt-4" aria-live="polite">
              <ProgressBar
                percent={pct}
                tone={flash.phase === "done" ? "ok" : "brand"}
                animated={busy}
              />
              <div className="mt-2 flex items-center justify-between gap-2 text-[12px] text-ink-3">
                <span className="truncate">
                  {flash.phase === "done"
                    ? flash.rebooting
                      ? t("btFota.doneReboot")
                      : t("btFota.doneNoReboot")
                    : (progress?.message ?? t("btFota.starting"))}
                </span>
                <span className="font-mono tabular-nums">{Math.round(pct)}%</span>
              </div>
            </div>
          )}

          {flash.phase === "error" && (
            <div className="notice notice-bad mt-4" role="alert">
              <ShieldAlert size={16} className="mt-0.5 flex-none" />
              <span className="min-w-0 break-words text-[12.5px]">{flash.message}</span>
            </div>
          )}

          <div className="mt-4 flex flex-wrap gap-2">
            {busy ? (
              <Button variant="secondary" icon={X} onClick={() => abortRef.current?.abort()}>
                {t("btFota.cancel")}
              </Button>
            ) : (
              <Button
                variant="primary"
                icon={HardDriveDownload}
                className="btn-wrap flex-1"
                disabled={!canFlash}
                onClick={() => void start()}
              >
                {t("btFota.flashBtn")}
              </Button>
            )}
          </div>
          {busy && <p className="mt-2 text-[12px] text-warn">{t("btFota.keepOpen")}</p>}
        </div>
      </div>
    </Card>
  );
}
