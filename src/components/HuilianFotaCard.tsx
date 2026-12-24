import { useRef, useState, type DragEvent } from "react";
import {
  ChevronDown,
  ChevronRight,
  CircleCheck,
  CloudDownload,
  Copy,
  Database,
  Download,
  FileUp,
  FlaskConical,
  HardDriveDownload,
  History,
  RefreshCw,
  ShieldAlert,
  ShieldCheck,
  TriangleAlert,
  X,
} from "lucide-react";
import { useHuilianFlasher, type HuilianCatalogPackage } from "../firmware/useHuilianFlasher";
import { useI18n, type MessageKey } from "../i18n";
import {
  buildDemoHuilianUpPackage,
  HUILIAN_MIN_BATTERY_PERCENT,
  normalizeHuilianProductMode,
  type HuilianDumpMode,
  type HuilianOtaProgress,
} from "../lib/huilianFota";
import { copyText, cx, formatBytes, hex16, hex32 } from "../util";
import { PostFlashChecklist } from "./PostFlashChecklist";
import { Button, Card, CheckItem, ProgressBar, Spinner } from "./ui";

const STEPS: Array<{ labelKey: MessageKey; stages: HuilianOtaProgress["stage"][] }> = [
  { labelKey: "huilianFota.stepPreflight", stages: ["preflight", "enter-ota"] },
  { labelKey: "huilianFota.stepPrepare", stages: ["prepare", "metadata"] },
  { labelKey: "huilianFota.stepTransfer", stages: ["transfer"] },
  { labelKey: "huilianFota.stepVerify", stages: ["verify"] },
  { labelKey: "huilianFota.stepReboot", stages: ["reboot", "complete"] },
];

function stepIndex(stage: HuilianOtaProgress["stage"]): number {
  return STEPS.findIndex((s) => s.stages.includes(stage));
}

export function HuilianFotaCard({
  catalogPackage,
  catalogLoading = false,
  onClearCatalogPackage,
}: {
  catalogLoading?: boolean;
  catalogPackage?: HuilianCatalogPackage | null;
  onClearCatalogPackage?: () => void;
} = {}) {
  const { t } = useI18n();
  const {
    abortRef,
    ack,
    allOk,
    batteryDetail,
    batteryOk,
    bothConnected,
    busy,
    checkStarfunOta,
    checkingPreflight,
    clearFile,
    downloadOfficialStarfun,
    dumpAbortRef,
    dumpDeviceId,
    dumpError,
    dumpOpen,
    dumpProgress,
    dumpResult,
    dumpResumeNote,
    dumping,
    file,
    flash,
    huilian,
    imageOk,
    liveTable,
    liveTableError,
    loadFile,
    loadedCatalogEntry,
    modelChipLockOk,
    otaChecking,
    otaDownloading,
    otaError,
    otaFlagOk,
    otaResult,
    packageLoading,
    parseError,
    parsing,
    partialDump,
    partitionLockOk,
    pkg,
    preflight,
    preflightError,
    preserveLiveEq2p,
    runPreflightCheck,
    safetyGates,
    setAck,
    setDumpOpen,
    setFlash,
    setPreserveLiveEq2p,
    startDump,
    startFlash,
    toast,
    versionDateOk,
  } = useHuilianFlasher({ catalogPackage, catalogLoading, onClearCatalogPackage });
  const [dragOver, setDragOver] = useState(false);
  const inputRef = useRef<HTMLInputElement>(null);

  const onDrop = (e: DragEvent) => {
    e.preventDefault();
    setDragOver(false);
    const f = e.dataTransfer.files?.[0];
    if (f) void loadFile(f);
  };

  const progress = flash.phase === "idle" ? null : flash.progress;
  const curStep = progress ? stepIndex(progress.stage) : -1;

  return (
    <Card
      icon={HardDriveDownload}
      eyebrow={t("huilianFota.eyebrow")}
      title={t("huilianFota.title")}
      actions={
        <span className="badge badge-warn">
          <TriangleAlert size={11} /> {t("huilianFota.discretionBadge")}
        </span>
      }
    >
      {/* Prominent Discretion Advised safety banner */}
      <div className="notice notice-warn mb-6">
        <TriangleAlert size={18} className="mt-0.5 flex-none" />
        <div className="min-w-0 space-y-1">
          <div className="font-semibold text-[#f6d48f]">
            {t("huilianFota.bannerTitle")}
          </div>
          <p className="text-[12.5px] leading-relaxed opacity-90">
            {t("huilianFota.bannerBody")}
          </p>
          <p className="text-[12px] opacity-80">
            {t("huilianFota.bannerTip")}
          </p>
        </div>
      </div>

      <div className="grid grid-cols-1 gap-8 lg:grid-cols-[minmax(0,1.25fr)_minmax(0,1fr)]">
        {/* 1. Huilian .up Package */}
        <div>
          <div className="eyebrow mb-3">{t("huilianFota.step1")}</div>

          {huilian && (
            <div className="mb-3 rounded-xl border border-line bg-well px-3.5 py-3 text-[12px]">
              <div className="flex flex-wrap items-center justify-between gap-2">
                <div className="min-w-0">
                  <div className="font-medium text-ink">
                    {t("huilianFota.officialServer")}
                  </div>
                  <div className="mt-0.5 truncate font-mono text-[11px] text-ink-3">
                    model={huilian.info.productModel || huilian.info.chipModel} · fw=
                    {huilian.info.firmwareVersion || "—"}
                  </div>
                </div>
                <Button
                  size="sm"
                  variant="secondary"
                  icon={otaResult ? RefreshCw : CloudDownload}
                  loading={otaChecking}
                  disabled={busy || otaChecking || Boolean(otaDownloading)}
                  onClick={() => void checkStarfunOta()}
                >
                  {otaChecking
                    ? t("common.checking")
                    : otaResult
                      ? t("common.recheck")
                      : t("huilianFota.checkOfficial")}
                </Button>
              </div>

              {otaError && (
                <div className="notice notice-bad mt-2.5 text-[12px]">
                  <TriangleAlert size={14} className="mt-0.5 flex-none" />
                  <span>{otaError}</span>
                </div>
              )}

              {otaResult && (
                <div className="mt-2.5 border-t border-line pt-2.5">
                  <div className="flex flex-wrap items-center justify-between gap-2">
                    <span className="font-medium text-ink">
                      {otaResult.isUpdateAvailable && otaResult.file
                        ? t("huilianFota.updateAvailable")
                        : t("huilianFota.alreadyLatest")}
                    </span>
                    <span
                      className={cx(
                        "badge",
                        otaResult.isUpdateAvailable && otaResult.file
                          ? "badge-teal"
                          : "badge-ok",
                      )}
                    >
                      {otaResult.latestVersion ?? otaResult.currentVersion}
                    </span>
                  </div>
                  {otaResult.comment && (
                    <p className="mt-1 text-ink-3">{otaResult.comment}</p>
                  )}
                  {otaResult.file && (
                    <div className="mt-2">
                      <Button
                        size="sm"
                        variant="primary"
                        icon={CloudDownload}
                        loading={Boolean(otaDownloading)}
                        disabled={busy || Boolean(otaDownloading)}
                        onClick={() => void downloadOfficialStarfun(otaResult)}
                      >
                        {otaDownloading
                          ? t("huilianFota.downloading", {
                              pct:
                                otaDownloading.total > 0
                                  ? ` ${Math.round((otaDownloading.loaded / otaDownloading.total) * 100)}%`
                                  : "…",
                            })
                          : t("huilianFota.downloadLoad", {
                              name: otaResult.file.filename,
                            })}
                      </Button>
                    </div>
                  )}
                  {otaDownloading && (
                    <ProgressBar
                      className="mt-2 !h-1.5"
                      percent={
                        otaDownloading.total > 0
                          ? (otaDownloading.loaded / otaDownloading.total) * 100
                          : 12
                      }
                      animated
                    />
                  )}
                </div>
              )}
            </div>
          )}

          {!file ? (
            <div
              onDragOver={(e) => {
                e.preventDefault();
                setDragOver(true);
              }}
              onDragLeave={() => setDragOver(false)}
              onDrop={onDrop}
              className={cx(
                "grid place-items-center rounded-2xl border border-dashed px-6 py-8 text-center transition-colors",
                dragOver
                  ? "border-teal bg-teal/[0.06]"
                  : "border-line-strong bg-well",
              )}
            >
              <span className="mb-2.5 grid size-10 place-items-center rounded-xl border border-line bg-raised text-ink-2">
                <FileUp size={18} />
              </span>
              <div className="text-[14px] font-medium">
                {t("huilianFota.dropTitle")}
              </div>
              <div className="mt-1 text-[12.5px] text-ink-3">
                {t("huilianFota.dropDesc")}
              </div>
              <div className="mt-4 flex flex-wrap justify-center gap-2">
                <Button
                  size="sm"
                  icon={FileUp}
                  onClick={() => inputRef.current?.click()}
                >
                  {t("huilianFota.chooseUp")}
                </Button>
                {huilian?.kind === "demo" && (
                  <Button
                    size="sm"
                    variant="teal"
                    icon={FlaskConical}
                    onClick={async () => {
                      const f = await buildDemoHuilianUpPackage({
                        version: 261212,
                        firmwareKb: 8,
                        productMode: huilian.info.productModel || "H2S Ultra",
                        includePsmp: Boolean(liveTable?.psmp),
                        otaPosition: liveTable?.otap?.offset,
                        psmpPosition: liveTable?.psmp?.offset,
                      });
                      void loadFile(f);
                    }}
                  >
                    {t("huilianFota.useDemoUp")}
                  </Button>
                )}
              </div>
              <input
                ref={inputRef}
                type="file"
                accept=".up,.bin,application/octet-stream"
                className="hidden"
                onChange={(e) => {
                  const f = e.target.files?.[0];
                  if (f) void loadFile(f);
                  e.target.value = "";
                }}
              />
            </div>
          ) : (
            <div className="well p-4">
              <div className="flex items-start gap-3">
                <span
                  className={cx(
                    "grid size-10 flex-none place-items-center rounded-xl",
                    parseError
                      ? "bg-bad/12 text-bad"
                      : pkg
                        ? "bg-ok/12 text-ok"
                        : "bg-white/5 text-ink-3",
                  )}
                >
                  {parseError ? (
                    <ShieldAlert size={18} />
                  ) : (
                    <ShieldCheck size={18} />
                  )}
                </span>
                <div className="min-w-0 flex-1">
                  <div className="truncate text-[14px] font-medium">
                    {file.name}
                  </div>
                  <div className="flex flex-wrap items-center gap-2 font-mono text-[12px] text-ink-3">
                    {formatBytes(file.size)}
                    {pkg && (
                      <>
                        <span className="badge badge-hl !font-sans">
                          Huilian .up · v{pkg.version}
                        </span>
                        <span className="badge badge-neutral !font-sans">
                          {pkg.chipId || "?"} · {pkg.productMode || "Unknown mode"} · {pkg.flashSizeMb} MB
                        </span>
                      </>
                    )}
                    {loadedCatalogEntry && (
                      <span className="badge badge-teal !font-sans">
                        AirReps Catalog
                      </span>
                    )}
                  </div>
                </div>
                <button
                  type="button"
                  className="icon-btn"
                  aria-label={t("firmware.removePackage")}
                  onClick={clearFile}
                  disabled={busy}
                >
                  <X size={15} />
                </button>
              </div>

              {parsing && (
                <div className="mt-4 flex items-center gap-2 text-[13px] text-ink-3">
                  <Spinner size={14} /> {t("huilianFota.parsing")}
                </div>
              )}

              {parseError && (
                <div className="notice notice-bad mt-4">
                  <ShieldAlert size={16} className="mt-0.5 flex-none" />
                  <span>{parseError}</span>
                </div>
              )}

              {pkg && (
                <>
                  <div className="mt-4 rounded-xl border border-ok/30 bg-ok/[0.06] px-3.5 py-3">
                    <div className="flex items-center justify-between gap-2">
                      <div className="flex items-center gap-2 text-[13px] font-medium text-ok">
                        <CircleCheck size={15} />
                        {t("huilianFota.validImage", { magic: pkg.magic })}
                      </div>
                      <Button
                        size="sm"
                        variant="ghost"
                        icon={Copy}
                        title={pkg.sha256}
                        onClick={async () => {
                          if (await copyText(pkg.sha256)) {
                            toast({
                              tone: "info",
                              title: t("huilianFota.shaCopied"),
                            });
                          }
                        }}
                      >
                        {t("huilianFota.copySha256")}
                      </Button>
                    </div>
                    <div className="mt-1.5 grid gap-0.5 font-mono text-[11px] break-all text-ink-3">
                      <span>
                        <span className="text-ink-3/70">sha-256 </span>
                        {pkg.sha256}
                      </span>
                      <span>
                        <span className="text-ink-3/70">crc-16/ccitt </span>
                        {hex16(pkg.crc16Ccitt)} ({formatBytes(pkg.transferRegionLength)})
                      </span>
                    </div>
                  </div>

                  <dl className="kv mt-4">
                    <dt>{t("huilianFota.imageVersion")}</dt>
                    <dd>v{pkg.version}</dd>
                    <dt>Chip / Mode</dt>
                    <dd>
                      {pkg.chipId || "—"} · {pkg.productMode ?? "—"} ({pkg.flashSizeMb} MB)
                    </dd>
                    <dt>{t("huilianFota.fileSize")}</dt>
                    <dd>{formatBytes(pkg.fileSize)}</dd>
                    <dt>{t("huilianFota.otaPayload")}</dt>
                    <dd>
                      {formatBytes(pkg.dataRegionLength)} +{" "}
                      {pkg.indexLength} B index
                    </dd>
                    <dt>{t("huilianFota.transferChunks")}</dt>
                    <dd>{pkg.chunkCount}</dd>
                    <dt>OTAP / PSMP</dt>
                    <dd className="!text-[11.5px]">
                      {hex32(pkg.otaPosition)} ·{" "}
                      {pkg.psmpPosition !== null
                        ? hex32(pkg.psmpPosition)
                        : "—"}
                    </dd>
                  </dl>

                  {pkg.partitions.length > 0 && (
                    <div className="mt-4 overflow-x-auto">
                      <table className="w-full font-mono text-[11.5px]">
                        <thead>
                          <tr className="text-left text-ink-3">
                            <th className="pb-1.5 font-normal">#</th>
                            <th className="pb-1.5 font-normal">
                              {t("huilianFota.colPartition")}
                            </th>
                            <th className="pb-1.5 font-normal">
                              {t("huilianFota.colOffset")}
                            </th>
                            <th className="pb-1.5 font-normal">
                              {t("huilianFota.colLength")}
                            </th>
                            <th className="pb-1.5 font-normal">
                              {t("huilianFota.colCrc")}
                            </th>
                          </tr>
                        </thead>
                        <tbody className="text-ink-2">
                          {pkg.partitions.map((p, i) => (
                            <tr key={`${p.tag}-${i}`} className="border-t border-line">
                              <td className="py-1.5 text-ink-3">{i + 1}</td>
                              <td className="font-semibold text-ink">{p.tag}</td>
                              <td>{hex32(p.offset)}</td>
                              <td>{formatBytes(p.length)}</td>
                              <td className="text-ink-3">{hex32(p.crc)}</td>
                            </tr>
                          ))}
                        </tbody>
                      </table>
                    </div>
                  )}
                </>
              )}
            </div>
          )}
        </div>

        {/* 2. Pre-flight + 3. Flash */}
        <div>
          <div className="mb-1 flex items-center justify-between gap-2">
            <div className="eyebrow">{t("huilianFota.step2")}</div>
            {huilian && !busy && (
              <button
                type="button"
                className="inline-flex items-center gap-1 text-[12px] font-medium text-teal hover:underline disabled:opacity-60"
                disabled={checkingPreflight}
                onClick={() => void runPreflightCheck()}
              >
                <RefreshCw
                  size={12}
                  className={checkingPreflight ? "spin" : undefined}
                />
                {checkingPreflight
                  ? t("common.checking")
                  : t("huilianFota.recheckEarbuds")}
              </button>
            )}
          </div>

          {preflightError && (
            <div className="notice notice-bad mb-3 text-[12.5px]">
              <ShieldAlert size={15} className="mt-0.5 flex-none" />
              <span>{preflightError}</span>
            </div>
          )}

          {preflight?.versionMismatch && (
            <div className="notice notice-warn mb-3 text-[12.5px]">
              <TriangleAlert size={15} className="mt-0.5 flex-none" />
              <span>{t("huilianFota.versionMismatch")}</span>
            </div>
          )}

          <ul className="divide-y divide-line">
            <CheckItem
              ok={bothConnected}
              waiting={!huilian || (checkingPreflight && !preflight)}
              title={t("huilianFota.checkBothTitle")}
              detail={
                !huilian
                  ? t("huilianFota.connectFirst")
                  : preflight?.singleBudOnly
                    ? t("huilianFota.singleBudReported")
                    : bothConnected
                      ? t("huilianFota.bothDetected")
                      : t("huilianFota.onlyOneBud")
              }
            />
            <CheckItem
              ok={batteryOk}
              waiting={!huilian || (checkingPreflight && !preflight)}
              title={t("huilianFota.checkBatteryTitle", {
                min: HUILIAN_MIN_BATTERY_PERCENT,
              })}
              detail={batteryDetail}
            />
            <CheckItem
              ok={otaFlagOk}
              waiting={!huilian || (checkingPreflight && !preflight)}
              title={t("huilianFota.checkOtaTitle")}
              detail={
                !huilian
                  ? t("firmware.connectFirst")
                  : preflight === null
                    ? t("common.checking")
                    : otaFlagOk
                      ? `${t("common.supported")} (C013 = 0x${(preflight.otaSupportRaw ?? 1).toString(16).toUpperCase().padStart(2, "0")})`
                      : preflight.otaSupported === false
                        ? `${t("common.notSupported")} (C013 = 0x${(preflight.otaSupportRaw ?? 0).toString(16).toUpperCase().padStart(2, "0")})`
                        : "C013 —"
              }
            />
            <CheckItem
              ok={versionDateOk}
              waiting={!huilian}
              title="StarFun OTA version floor (isVersionDateOk)"
              detail={
                !huilian
                  ? t("huilianFota.connectFirst")
                  : versionDateOk
                    ? `v${huilian.info.firmwareVersion} (${normalizeHuilianProductMode(huilian.info.productModel) === "a10" ? "> 220411" : "> 220408"} OK)`
                    : `v${huilian.info.firmwareVersion || "unknown"} fails StarFun date floor (${normalizeHuilianProductMode(huilian.info.productModel) === "a10" ? "> 220411" : "> 220408"}).`
              }
            />
            <CheckItem
              ok={imageOk}
              waiting={!file}
              title={t("huilianFota.checkImageTitle")}
              detail={
                pkg
                  ? `${safetyGates?.crcIntegrityDetail ?? `v${pkg.version}`} · CRC-16 ${hex16(pkg.crc16Ccitt)}`
                  : parseError
                    ? t("huilianFota.validationFailed")
                    : t("huilianFota.chooseUpHint")
              }
            />
            <CheckItem
              ok={partitionLockOk}
              waiting={!huilian || (!pkg && checkingPreflight)}
              title="On-chip OTAP / PSMP partition lock (C0 83)"
              detail={
                !huilian
                  ? t("huilianFota.connectFirst")
                  : checkingPreflight && !liveTable && !liveTableError
                    ? "Reading live partition table at 0x3000…"
                    : safetyGates
                      ? safetyGates.partitionLockDetail
                      : liveTable
                        ? `Live ${liveTable.flashSizeMb ?? "?"} MB · OTAP ${liveTable.otap ? hex32(liveTable.otap.offset) : "—"}${liveTable.psmp ? ` · PSMP ${hex32(liveTable.psmp.offset)}` : ""}`
                        : liveTableError
                          ? `C0 83 read failed: ${liveTableError}`
                          : "Choose a .up image to verify against live flash."
              }
            />
            <CheckItem
              ok={modelChipLockOk}
              waiting={!huilian || !pkg}
              title="Strict product_mode & SL6801 chip lock"
              detail={
                !huilian
                  ? t("huilianFota.connectFirst")
                  : !pkg
                    ? `Device: ${huilian.info.productModel || "—"} (${huilian.info.chipModel || "—"})`
                    : safetyGates
                      ? !safetyGates.chipLockOk
                        ? safetyGates.chipLockDetail
                        : !safetyGates.productModeOk
                          ? safetyGates.productModeDetail
                          : `${safetyGates.productModeDetail} · ${safetyGates.chipLockDetail}`
                      : "—"
              }
            />
          </ul>

          {/* Preserve live EQ2P calibration toggle (default ON) */}
          <label className="mt-3 flex cursor-pointer items-start gap-3 rounded-xl border border-line bg-well px-3.5 py-2.5 text-[12.5px] leading-relaxed text-ink-2">
            <input
              type="checkbox"
              className="mt-0.5 size-4 flex-none accent-[#47c1bf]"
              checked={preserveLiveEq2p}
              disabled={busy}
              onChange={(e) => setPreserveLiveEq2p(e.target.checked)}
            />
            <span>
              <strong className="font-medium text-ink">
                Preserve live EQ2P calibration via C0 83
              </strong>{" "}
              <span className="text-ink-3">
                (recommended — backs up your earbuds’ current EQ2P partition and
                splices it into the .up image before flashing)
              </span>
            </span>
          </label>

          {/* Mandatory Discretion Advised acknowledgment checkbox */}
          <label
            className={cx(
              "mt-3 flex cursor-pointer items-start gap-3 rounded-xl border px-3.5 py-3 text-[12.5px] leading-relaxed transition-colors",
              ack
                ? "border-warn/45 bg-warn/[0.08] text-ink"
                : "border-warn/30 bg-well text-ink-2",
            )}
          >
            <input
              type="checkbox"
              className="mt-0.5 size-4 flex-none accent-[#f0b44c]"
              checked={ack}
              disabled={busy || packageLoading}
              onChange={(e) => setAck(e.target.checked)}
            />
            <span>
              <strong className="font-semibold text-[#f6d48f]">
                {t("huilianFota.ackPrefix")}
              </strong>{" "}
              {t("huilianFota.ackBody")}
            </span>
          </label>

          <div className="eyebrow mt-6 mb-3">{t("huilianFota.step3")}</div>
          {flash.phase === "idle" && (
            <Button
              variant="primary"
              size="lg"
              icon={HardDriveDownload}
              className="w-full"
              disabled={!allOk || !ack}
              onClick={() => void startFlash()}
            >
              {t("huilianFota.flashBtn")}
            </Button>
          )}

          {progress && (
            <div>
              <div className="mb-2 flex items-baseline justify-between gap-3">
                <span className="text-[13px] text-ink-2">
                  {progress.message}
                </span>
                <span className="font-mono text-[13px] tabular-nums">
                  {progress.percent}%
                </span>
              </div>
              <ProgressBar
                percent={progress.percent}
                tone={
                  flash.phase === "error"
                    ? "bad"
                    : flash.phase === "done"
                      ? "ok"
                      : "brand"
                }
                animated={flash.phase === "flashing"}
              />
              <ol className="mt-3 grid grid-cols-5 gap-1">
                {STEPS.map((s, i) => (
                  <li
                    key={s.labelKey}
                    className="flex flex-col items-center gap-1.5 text-center"
                  >
                    <span
                      className={cx(
                        "h-1 w-full rounded-full",
                        i < curStep || flash.phase === "done"
                          ? "bg-ok"
                          : i === curStep
                            ? flash.phase === "error"
                              ? "bg-bad"
                              : cx(
                                  "bg-warn",
                                  flash.phase === "flashing" && "step-active",
                                )
                            : "bg-white/10",
                      )}
                    />
                    <span
                      className={cx(
                        "text-[10.5px] leading-tight",
                        i === curStep && flash.phase !== "done"
                          ? flash.phase === "error"
                            ? "text-bad"
                            : "text-warn"
                          : i < curStep || flash.phase === "done"
                            ? "text-ink-2"
                            : "text-ink-3",
                      )}
                    >
                      {t(s.labelKey)}
                    </span>
                  </li>
                ))}
              </ol>

              {(progress.sideLabel || progress.chunksTotal !== undefined) && (
                <div className="mt-2.5 flex flex-wrap items-center justify-between gap-2 font-mono text-[11.5px] text-ink-3">
                  {progress.sideLabel && (
                    <span className="badge badge-hl !font-sans">
                      {progress.sideLabel}
                      {progress.activeSide !== undefined
                        ? ` (0x${progress.activeSide.toString(16).toUpperCase().padStart(2, "0")})`
                        : ""}
                    </span>
                  )}
                  {progress.chunksTotal !== undefined && (
                    <span>
                      {progress.chunksSent ?? 0}/{progress.chunksTotal}
                      {progress.bytesTotal !== undefined
                        ? ` · ${formatBytes(progress.bytesSent ?? 0)} / ${formatBytes(progress.bytesTotal)}`
                        : ""}
                    </span>
                  )}
                </div>
              )}
            </div>
          )}

          {flash.phase === "flashing" && (
            <Button
              variant="danger"
              icon={X}
              className="mt-4 w-full"
              onClick={() => abortRef.current?.abort()}
            >
              {t("huilianFota.abortTransfer")}
            </Button>
          )}

          {flash.phase === "done" && (
            <div className="mt-4 grid gap-2.5">
              <div className="notice notice-ok">
                <CircleCheck size={16} className="mt-0.5 flex-none" />
                <span>{flash.progress.message}</span>
              </div>
              {flash.result.needsSecondBudPass && (
                <div className="notice notice-warn text-[12.5px]">
                  <TriangleAlert size={15} className="mt-0.5 flex-none" />
                  <span>
                    {t("huilianFota.secondBudNotice", {
                      side: flash.result.sideLabel,
                    })}
                  </span>
                </div>
              )}
              <PostFlashChecklist family="huilian" />
              <Button
                variant="secondary"
                onClick={() => {
                  setFlash({ phase: "idle" });
                  void runPreflightCheck();
                }}
              >
                {t("huilianFota.flashAnother")}
              </Button>
            </div>
          )}

          {flash.phase === "error" && (
            <div className="mt-4 grid gap-2">
              <div className="notice notice-bad">
                <ShieldAlert size={16} className="mt-0.5 flex-none" />
                <span>{flash.message}</span>
              </div>
              <Button
                variant="secondary"
                onClick={() => {
                  setFlash({ phase: "idle" });
                  void runPreflightCheck();
                }}
              >
                {t("common.startOver")}
              </Button>
            </div>
          )}
        </div>
      </div>

      {/* Advanced / Community Dump collapsible section (read-only C0 83) */}
      {huilian && (
        <div className="mt-6 border-t border-line pt-4">
          <button
            type="button"
            className="flex w-full items-center justify-between gap-3 text-left"
            onClick={() => setDumpOpen((v) => !v)}
          >
            <div className="flex items-center gap-2">
              {dumpOpen ? (
                <ChevronDown size={15} className="text-ink-3" />
              ) : (
                <ChevronRight size={15} className="text-ink-3" />
              )}
              <Database size={14} className="text-teal" />
              <span className="text-[13px] font-medium text-ink">
                Advanced · Dump Huilian Firmware (C0 83)
              </span>
              <span className="badge badge-neutral">Read-Only</span>
              {partialDump && !dumping && (
                <span className="badge badge-warn" data-partial-dump>
                  {t("huilianDump.partialBadge")}
                </span>
              )}
            </div>
            <span className="text-[11.5px] text-ink-3">
              {dumpOpen ? "Hide" : "For Pro 3 V7 / 377H3 & community modding"}
            </span>
          </button>

          {dumpOpen && (
            <div className="mt-3 rounded-xl border border-line bg-well p-4 text-[12.5px]">
              <p className="leading-relaxed text-ink-2">
                Safely read your earbuds’ stock partition table and SPI flash
                using StarFun’s read-only{" "}
                <code className="font-mono text-ink">C0 83</code> command —
                nothing is written or erased. Ideal for Pro 3 V7 / Pro 2 V5.4 /
                AirPods 4 Huilian (<code className="font-mono text-ink">377H3</code>)
                owners sharing stock firmware dumps for community chime packs.
              </p>

              {liveTable && (
                <div className="mt-3 rounded-lg border border-line bg-raised px-3 py-2 font-mono text-[11.5px] text-ink-2">
                  <div className="flex flex-wrap items-center justify-between gap-2 text-ink">
                    <span>
                      Live flash: {liveTable.flashSizeMb ?? "?"} MB · v
                      {liveTable.version} · {liveTable.partitionCount} partitions
                    </span>
                    <span className="text-ink-3">
                      OTAP {liveTable.otap ? hex32(liveTable.otap.offset) : "—"}
                      {liveTable.psmp
                        ? ` · PSMP ${hex32(liveTable.psmp.offset)}`
                        : ""}
                    </span>
                  </div>
                  <div className="mt-1 flex flex-wrap gap-x-3 gap-y-0.5 text-[11px] text-ink-3">
                    {liveTable.partitions.map((p) => (
                      <span key={`${p.tag}-${p.offset}`}>
                        <strong className="text-ink-2">{p.tag}</strong>@
                        {hex32(p.offset)} ({formatBytes(p.length)})
                      </span>
                    ))}
                  </div>
                </div>
              )}

              <div className="mt-3 flex flex-wrap gap-2">
                <Button
                  size="sm"
                  variant="secondary"
                  icon={Download}
                  disabled={busy}
                  onClick={() => void startDump("partition-table")}
                >
                  Dump Partition Table (0x3000)
                </Button>
                <Button
                  size="sm"
                  variant="secondary"
                  icon={Download}
                  disabled={busy}
                  onClick={() => void startDump("tone-eq")}
                >
                  Dump TONE + EQ2P
                </Button>
                <Button
                  size="sm"
                  variant="teal"
                  icon={Download}
                  disabled={busy}
                  onClick={() => void startDump("full-flash")}
                >
                  Dump Huilian Firmware (C0 83)
                </Button>
              </div>

              {partialDump && !dumping && (
                <div
                  className="notice notice-warn mt-3 text-[12px]"
                  data-partial-dump-panel
                >
                  <History size={14} className="mt-0.5 flex-none" />
                  <div className="min-w-0 flex-1">
                    <div className="font-medium text-ink">
                      {t("huilianDump.partialTitle", {
                        percent: Math.floor((partialDump.done / partialDump.total) * 100),
                      })}
                    </div>
                    <p className="mt-0.5 leading-relaxed">
                      {t("huilianDump.partialBody", {
                        region: t(
                          partialDump.mode === "tone-eq"
                            ? "huilianDump.regionToneEq"
                            : "huilianDump.regionFull",
                        ),
                        bytes: formatBytes(partialDump.done),
                      })}
                    </p>
                    <div className="mt-2 flex flex-wrap gap-2">
                      <Button
                        size="sm"
                        variant="teal"
                        icon={History}
                        disabled={busy}
                        onClick={() =>
                          void startDump(partialDump.mode as HuilianDumpMode, true)
                        }
                      >
                        {t("huilianDump.resume")}
                      </Button>
                      <Button
                        size="sm"
                        variant="ghost"
                        icon={RefreshCw}
                        disabled={busy}
                        onClick={() =>
                          void startDump(partialDump.mode as HuilianDumpMode, false)
                        }
                      >
                        {t("huilianDump.startOver")}
                      </Button>
                    </div>
                  </div>
                </div>
              )}

              {dumpResumeNote && (dumping || dumpResult) && (
                <div
                  className="mt-3 text-[12px] text-ink-2"
                  data-dump-resume-note
                >
                  {dumpResumeNote}
                </div>
              )}

              {dumping && dumpProgress && (
                <div className="mt-3 space-y-2">
                  <div className="flex items-baseline justify-between gap-2 text-[12px] text-ink-2">
                    <span className="truncate">{dumpProgress.label}</span>
                    <span className="font-mono tabular-nums text-ink">
                      {dumpProgress.percent}%
                      {dumpProgress.etaSeconds !== null
                        ? ` · ~${dumpProgress.etaSeconds}s`
                        : ""}
                    </span>
                  </div>
                  <ProgressBar percent={dumpProgress.percent} animated />
                  <div className="flex items-center justify-between gap-2 text-[11.5px] text-ink-3">
                    <span className="font-mono">
                      {formatBytes(dumpProgress.bytesRead)} /{" "}
                      {formatBytes(dumpProgress.bytesTotal)}
                    </span>
                    <Button
                      size="sm"
                      variant="danger"
                      icon={X}
                      onClick={() => dumpAbortRef.current?.abort()}
                    >
                      Cancel dump
                    </Button>
                  </div>
                </div>
              )}

              {dumpError && (
                <div className="notice notice-bad mt-3 text-[12px]">
                  <ShieldAlert size={14} className="mt-0.5 flex-none" />
                  <span>
                    {dumpError}
                    {!dumpDeviceId && (
                      <> {t("huilianDump.noResumeHint")}</>
                    )}
                  </span>
                </div>
              )}

              {dumpResult && !dumping && (
                <div className="mt-3 rounded-lg border border-ok/30 bg-ok/[0.06] px-3 py-2.5">
                  <div className="flex flex-wrap items-center justify-between gap-2">
                    <div className="flex items-center gap-1.5 font-medium text-ok">
                      <CircleCheck size={14} />
                      <span>
                        Saved {dumpResult.suggestedFileName} (
                        {formatBytes(dumpResult.bytes.length)})
                      </span>
                    </div>
                    <Button
                      size="sm"
                      variant="ghost"
                      icon={Copy}
                      onClick={async () => {
                        if (await copyText(dumpResult.sha256)) {
                          toast({
                            tone: "info",
                            title: "Dump SHA-256 copied",
                          });
                        }
                      }}
                    >
                      Copy SHA-256
                    </Button>
                  </div>
                  <div className="mt-1 font-mono text-[11px] break-all text-ink-3">
                    sha-256 {dumpResult.sha256}
                  </div>
                </div>
              )}
            </div>
          )}
        </div>
      )}
    </Card>
  );
}
