import { useCallback, useRef, useState, type DragEvent } from "react";
import {
  Bluetooth,
  Check,
  ChevronRight,
  CircleCheck,
  CloudDownload,
  Copy,
  Cpu,
  Download,
  ExternalLink,
  FileUp,
  FlaskConical,
  GitPullRequest,
  HardDriveDownload,
  Layers,
  RefreshCw,
  ShieldAlert,
  ShieldCheck,
  Sparkles,
  TriangleAlert,
  X,
} from "lucide-react";
import { BluetrumFotaCard } from "../components/BluetrumFotaCard";
import { ChipBadge, ModelIcon } from "../components/Chipset";
import { HrFotaCard } from "../components/HrFotaCard";
import { HuilianFotaCard } from "../components/HuilianFotaCard";
import { PostFlashChecklist } from "../components/PostFlashChecklist";
import { PostFlashRestore } from "../components/PostFlashRestore";
import { SettingsBackupCard } from "../components/SettingsBackupCard";
import { Button, Card, CheckItem, ProgressBar } from "../components/ui";
import { buildDemoFotaPackage } from "../demoFota";
import {
  MIN_BATTERY,
  modelName,
  modelOf,
  splitVersion,
  TESTER_ISSUE_URL,
} from "../firmware/builds";
import { ChimeAudition } from "../firmware/ChimeAudition";
import { FirmwareAdvisories } from "../firmware/FirmwareAdvisories";
import { MaxOverrideCard } from "../firmware/MaxOverrideCard";
import { useTbFlasher } from "../firmware/useTbFlasher";
import { useI18n, type MessageKey } from "../i18n";
import { budsChargingInCase } from "../lib/battery";
import type { FotaProgress } from "../lib/fota";
import { canContinueLater } from "../lib/fotaResume";
import { H23_OFFICIAL_50, hasNewerIosUpdate } from "../lib/maxLayout";
import {
  INFO_FIRMWARE_ADVISORIES,
  OFFERED_FIRMWARES,
  shownVersionAfterUpdate,
  type CommunityFirmwareEntry,
} from "../lib/models";
import { ReportThisButton } from "../report/ReportDialog";
import { openReport } from "../report/store";
import { useSession } from "../session";
import { useChimePlayer } from "../useChimePlayer";
import { copyText, cx, formatBytes, hex32 } from "../util";

const STEPS: Array<{ labelKey: MessageKey; stages: FotaProgress["stage"][] }> = [
  {
    labelKey: "firmware.stepVerify",
    stages: ["preflight", "query-partition", "start-transaction"],
  },
  { labelKey: "firmware.stepErase", stages: ["erase"] },
  { labelKey: "firmware.stepWrite", stages: ["program"] },
  { labelKey: "firmware.stepIntegrity", stages: ["integrity-check"] },
  { labelKey: "firmware.stepCommit", stages: ["ready-to-commit", "committing", "complete"] },
];

function stepIndex(stage: FotaProgress["stage"]): number {
  return STEPS.findIndex((s) => s.stages.includes(stage));
}

function RecommendedBadge() {
  const { t } = useI18n();
  return (
    <span className="badge badge-rec">
      <Sparkles size={11} /> {t("firmware.recommended")}
    </span>
  );
}

export function FirmwareTab() {
  const { toast } = useSession();
  const { t } = useI18n();
  const {
    abortRef,
    ack,
    activeMaxTarget,
    allOk,
    batteryDetail,
    batteryOk,
    bleOnIos,
    bluetrum,
    busy,
    cancelStaged,
    catalogEntry,
    catalogLocked,
    catalogOk,
    chipOk,
    clearFile,
    commitNow,
    confirming,
    connectedFilterLabel,
    connectedProject,
    doneRef,
    downloadMaxOverride,
    downloadOfficialFlycc,
    dualSideData,
    fetching,
    file,
    flash,
    flashPlan,
    flashPlanMessage,
    flashRef,
    guardTarget,
    hasBundledBinary,
    hostOs,
    hr,
    hrCatalogPkg,
    huilian,
    huilianCatalogPkg,
    info,
    isDeviceAb1562,
    isEntryCompatible,
    isMaxHeadset,
    layoutChecking,
    layoutError,
    layoutGuardOk,
    layoutGuardRequired,
    layoutResult,
    linked,
    loadFile,
    loadFromCatalog,
    locked,
    maxOptIn,
    maxOverrideCandidate,
    otaChecking,
    otaDownloading,
    otaError,
    otaResult,
    packageLoading,
    parseError,
    parsing,
    pkg,
    projectMatch,
    projectOk,
    recoveryModelName,
    recoveryText,
    recoveryToken,
    runFlyccOtaCheck,
    runMaxLayoutCheck,
    runVerifyInstalled,
    session,
    setAckFor,
    setFlash,
    setHrCatalogPkg,
    setHuilianCatalogPkg,
    setMaxOptIn,
    setRecoveryText,
    setTesterAckFor,
    shaOk,
    startFlash,
    testerAck,
    testerAckKey,
    testerBaseOk,
    testerBuild,
    testerChange,
    testerVersionMessage,
    testerVersions,
    urls,
    verifyError,
    verifyResult,
    verifying,
    view,
    yfy,
  } = useTbFlasher();
  const [dragOver, setDragOver] = useState(false);
  const [modelFilter, setModelFilter] = useState<string>("all");
  const [expandedFwIds, setExpandedFwIds] = useState<Record<string, boolean>>(
    {},
  );
  const toggleFwExpanded = (id: string) =>
    setExpandedFwIds((prev) => ({ ...prev, [id]: !prev[id] }));
  const [copiedHash, setCopiedHash] = useState<string | null>(null);
  const inputRef = useRef<HTMLInputElement>(null);
  const onChimeError = useCallback(
    (msg: string) =>
      toast({ tone: "warning", title: t("firmware.toastChimeFailed"), body: msg }),
    [toast, t],
  );
  const chimes = useChimePlayer(onChimeError);  const catalogModels = Array.from(
    new Set(OFFERED_FIRMWARES.map((f) => f.modelId)),
  );
  const visibleCatalog = OFFERED_FIRMWARES.filter((fw) => {
    if (connectedFilterLabel && modelFilter === "all")
      return isEntryCompatible(fw);
    if (modelFilter !== "all") return fw.modelId === modelFilter;
    return true;
  });
  const otherModelCount = connectedFilterLabel
    ? OFFERED_FIRMWARES.filter((fw) => !isEntryCompatible(fw)).length
    : 0;
  const recommendedCatalog = visibleCatalog.filter((fw) => fw.recommended);
  const officialCatalog = visibleCatalog.filter(
    (fw) => !fw.recommended && fw.channel === "official",
  );
  const otherModCatalog = visibleCatalog.filter(
    (fw) => !fw.recommended && fw.channel !== "official" && !fw.tester,
  );
  const testerCatalog = visibleCatalog.filter((fw) => fw.tester);
  const copyHash = async (label: string, hash: string) => {
    const ok = await copyText(hash);
    if (ok) {
      setCopiedHash(label);
      window.setTimeout(() => setCopiedHash((prev) => (prev === label ? null : prev)), 1800);
      toast({ tone: "success", title: t("firmware.toastHashCopied", { label }) });
    }
  };

  const onDrop = (e: DragEvent) => {
    e.preventDefault();
    setDragOver(false);
    const f = e.dataTransfer.files?.[0];
    if (f) void loadFile(f);
  };

  const progress = flash.phase === "idle" ? null : flash.progress;
  const curStep = progress ? stepIndex(progress.stage) : -1;

  const loadButton = (
    entry: CommunityFirmwareEntry,
    size?: "sm" | "lg",
    className?: string,
  ) => {
    const mine = fetching?.id === entry.id;
    const loaded = hr
      ? hrCatalogPkg?.entry.id === entry.id
      : huilian
        ? huilianCatalogPkg?.entry.id === entry.id
        : catalogEntry?.id === entry.id && pkg !== null;
    const compatible = isEntryCompatible(entry);
    const entryTarget =
      entry.hrDeviceType ??
      entry.huilianProductMode ??
      entry.targetProject ??
      modelOf(entry.modelId)?.yfyProject;
    const pct =
      mine && fetching.total > 0
        ? Math.round((fetching.loaded / fetching.total) * 100)
        : null;
    if (!compatible) {
      return (
        <span
          className={cx("badge badge-warn", className)}
          title={`This build targets ${entryTarget ?? entry.modelId}, while your earbuds are ${connectedFilterLabel ?? "another chipset"}. Cross-model flashing is blocked for safety.`}
        >
          <ShieldAlert size={12} />{" "}
          {t("firmware.forOtherModel", {
            model: entry.hrDeviceType
              ? entry.hrDeviceType
              : entry.huilianProductMode
                ? `Huilian ${entry.huilianProductMode}`
                : `${modelName(entry.modelId).replace(/^AirPods /, "")}${entryTarget ? ` (${entryTarget})` : ""}`,
          })}
        </span>
      );
    }
    return (
      <Button
        variant={loaded || !entry.recommended ? "secondary" : "primary"}
        size={size}
        icon={loaded ? CircleCheck : CloudDownload}
        loading={mine || (parsing && catalogEntry?.id === entry.id)}
        disabled={(!loaded && catalogLocked) || (fetching !== null && !mine)}
        className={className}
        onClick={() =>
          loaded
            ? flashRef.current?.scrollIntoView({
                behavior: "smooth",
                block: "start",
              })
            : void loadFromCatalog(entry)
        }
      >
        {mine
          ? t("firmware.loadingPct", { pct: pct !== null ? ` ${pct}%` : "…" })
          : loaded
            ? t("firmware.loadedGoToFlash")
            : t("firmware.loadAndVerify")}
      </Button>
    );
  };

  return (
    <div className="grid grid-cols-1 gap-6">
      <PostFlashRestore />
      {hostOs === "ios" && !(yfy?.kind === "webbluetooth" && bleOnIos) && (
        <div
          className="notice notice-warn text-[12.5px]"
          role="status"
          data-ios-firmware-notice
        >
          <Bluetooth size={15} className="mt-0.5 flex-none" />
          <span>{t("firmware.gateBleIos")}</span>
        </div>
      )}
      {info?.isUnpatched86510 && (
        <div className="notice notice-warn">
          <TriangleAlert size={17} className="mt-0.5 flex-none" />
          <div>
            <div className="font-medium text-[#f6d48f]">
              {t("firmware.unpatchedTitle")}
            </div>
            <div className="mt-0.5 opacity-85">
              {t("firmware.unpatchedBody")}
            </div>
          </div>
        </div>
      )}

      {bluetrum && (
        <div ref={flashRef} className="scroll-mt-24">
          <BluetrumFotaCard />
        </div>
      )}

      {huilian && (
        <div ref={flashRef} className="scroll-mt-24">
          <HuilianFotaCard
            catalogLoading={Boolean(fetching)}
            catalogPackage={huilianCatalogPkg}
            onClearCatalogPackage={() => setHuilianCatalogPkg(null)}
          />
        </div>
      )}

      <div className="grid grid-cols-1 gap-6 lg:grid-cols-[minmax(0,1fr)_minmax(0,1.4fr)]">
        {/* Installed */}
        <Card
          icon={Cpu}
          eyebrow={t("firmware.installedEyebrow")}
          title={t("firmware.currentFirmware")}
          className="self-start lg:sticky lg:top-[88px]"
        >
          {view ? (
            <>
              <div className="flex items-center gap-4">
                <ModelIcon
                  glyph={view.iconSvg}
                  family={view.family}
                  size={64}
                  logo
                />
                <div className="min-w-0">
                  <div className="text-[13px] text-ink-3">{view.modelName}</div>
                  <div className="mt-1 font-mono text-[24px] leading-none tracking-[-0.01em] break-all">
                    {view.firmware ?? "unknown"}
                  </div>
                </div>
              </div>
              <dl className="kv mt-5">
                {huilian ? (
                  <>
                    <dt>{t("firmware.chip")}</dt>
                    <dd>{huilian.info.chipModel}</dd>
                    <dt>{t("firmware.product")}</dt>
                    <dd>{huilian.info.productModel}</dd>
                    <dt>{t("firmware.protocol")}</dt>
                    <dd>StarFun 0xC0 · SPP 0x1101</dd>
                  </>
                ) : hr ? (
                  <>
                    <dt>{t("firmware.chip")}</dt>
                    <dd>{hr.info.chipModel}</dd>
                    {hr.info.hardwareVersion && (
                      <>
                        <dt>{t("firmware.hardware")}</dt>
                        <dd>{hr.info.hardwareVersion}</dd>
                      </>
                    )}
                    {hr.info.otaVersion && (
                      <>
                        <dt>{t("firmware.otaVersion")}</dt>
                        <dd>{hr.info.otaVersion}</dd>
                      </>
                    )}
                    <dt>{t("firmware.protocol")}</dt>
                    <dd>BullSuper AT · SPP 0x1101</dd>
                  </>
                ) : bluetrum ? (
                  <>
                    <dt>{t("firmware.chip")}</dt>
                    <dd>{bluetrum.info.chipModel}</dd>
                    {bluetrum.info.fotVersionCode !== null && (
                      <>
                        <dt>{t("firmware.otaVersion")}</dt>
                        <dd>
                          0x{bluetrum.info.fotVersionCode.toString(16).padStart(4, "0").toUpperCase()}
                        </dd>
                      </>
                    )}
                    <dt>{t("btFota.dualBudOta")}</dt>
                    <dd>
                      {bluetrum.info.fot?.superTws
                        ? "FOT_SUPER_TWS"
                        : t("common.notReported")}
                    </dd>
                    <dt>{t("firmware.protocol")}</dt>
                    <dd>Bluetrum FOT · SPP 0x1101</dd>
                  </>
                ) : (
                  <>
                    <dt>{t("firmware.project")}</dt>
                    <dd>{urls?.project ?? "—"}</dd>
                    <dt>{t("firmware.chip")}</dt>
                    <dd>{urls?.chip ?? "—"}</dd>
                    <dt>{t("firmware.sdk")}</dt>
                    <dd>{info?.sdkVersion ?? "—"}</dd>
                    {info && info.buildInfo.length > 0 && (
                      <>
                        <dt>{t("firmware.build")}</dt>
                        <dd>{info.buildInfo.join(" · ")}</dd>
                      </>
                    )}
                    {urls && (
                      <>
                        <dt>{t("firmware.flyccFeed")}</dt>
                        <dd className="!text-[11.5px] text-ink-2">
                          {urls.manifestUrl}
                        </dd>
                      </>
                    )}
                  </>
                )}
              </dl>

              {yfy && info?.firmwareVersion && (
                <div className="mt-5 border-t border-line pt-4">
                  <div className="flex items-center justify-between gap-3">
                    <div className="eyebrow flex items-center gap-1.5">
                      <CloudDownload size={12} /> {t("firmware.officialFlyccOta")}
                    </div>
                    <Button
                      size="sm"
                      variant="secondary"
                      icon={otaResult ? RefreshCw : CloudDownload}
                      loading={otaChecking}
                      disabled={locked || otaChecking || Boolean(otaDownloading)}
                      onClick={() => void runFlyccOtaCheck()}
                    >
                      {otaChecking
                        ? t("common.checking")
                        : otaResult
                          ? t("common.recheck")
                          : t("firmware.checkOfficialUpdate")}
                    </Button>
                  </div>

                  {!otaResult && !otaError && (
                    <p className="mt-2 text-[12.5px] leading-relaxed text-ink-3">
                      {t("firmware.officialCheckHint", {
                        project: urls?.project ?? info.firmwareVersion,
                      })}
                    </p>
                  )}

                  {!otaResult && hasNewerIosUpdate(urls?.project, info.firmwareVersion) && (
                    <p className="mt-2 text-[12.5px] leading-relaxed text-ink">
                      {t("firmware.officialNewerIosHint")}
                    </p>
                  )}

                  {otaError && (
                    <div className="notice notice-bad mt-3 text-[12.5px]">
                      <TriangleAlert size={15} className="mt-0.5 flex-none" />
                      <span>{otaError}</span>
                    </div>
                  )}

                  {otaResult && (
                    <div className="mt-3 rounded-xl border border-line bg-well px-3 py-2.5 text-[12.5px]">
                      <div className="flex flex-wrap items-center justify-between gap-2">
                        <div className="font-medium text-ink">
                          {otaResult.isUpdateAvailable
                            ? t("firmware.officialUpdateAvailable")
                            : t("firmware.officialServerChecked")}
                        </div>
                        <span
                          className={cx(
                            "badge",
                            otaResult.isUpdateAvailable ? "badge-teal" : "badge-ok",
                          )}
                        >
                          {otaResult.latestVersion ?? t("firmware.upToDate")}
                        </span>
                      </div>
                      <div className="mt-1 text-[12px] text-ink-3">
                        {t("firmware.project")}{" "}
                        <span className="font-mono text-ink-2">{otaResult.project}</span>
                        {" · "}
                        {otaResult.mode === "dual-lr"
                          ? t("firmware.pkgDualLr")
                          : otaResult.mode === "single-rofs"
                            ? t("firmware.pkgSingleRofs")
                            : t("firmware.pkgUnifiedTws")}
                        {otaResult.releaseNotes ? ` · ${otaResult.releaseNotes}` : ""}
                      </div>
                      {otaResult.isUpdateAvailable && shownVersionAfterUpdate(otaResult.latestVersion) && (
                        <p className="mt-1 text-[12px] text-ink-3">
                          {t("firmware.officialShownAs", {
                            version: shownVersionAfterUpdate(otaResult.latestVersion) ?? "",
                          })}
                        </p>
                      )}
                      {otaResult.files.length > 0 && (
                        <div className="mt-2.5">
                          <Button
                            size="sm"
                            variant={otaResult.isUpdateAvailable ? "primary" : "secondary"}
                            icon={CloudDownload}
                            loading={Boolean(otaDownloading)}
                            disabled={locked || Boolean(fetching) || Boolean(otaDownloading)}
                            onClick={() => void downloadOfficialFlycc(otaResult)}
                          >
                            {otaDownloading
                              ? t("firmware.downloading", {
                                  label: otaDownloading.label,
                                  pct:
                                    otaDownloading.total > 0
                                      ? ` ${Math.round((otaDownloading.loaded / otaDownloading.total) * 100)}%`
                                      : "…",
                                })
                              : otaResult.mode === "dual-lr"
                                ? t("firmware.downloadOfficialLr")
                                : t("firmware.downloadOfficialSingle")}
                          </Button>
                        </div>
                      )}
                      {otaDownloading && (
                        <ProgressBar
                          className="mt-2.5 !h-1.5"
                          percent={
                            otaDownloading.total > 0
                              ? (otaDownloading.loaded / otaDownloading.total) * 100
                              : 10
                          }
                          animated
                        />
                      )}
                    </div>
                  )}

                  {maxOverrideCandidate && (
                    <MaxOverrideCard
                      target={activeMaxTarget ?? undefined}
                      current={info.firmwareVersion}
                      locked={locked}
                      checking={layoutChecking}
                      verdict={layoutResult}
                      error={layoutError}
                      optIn={maxOptIn}
                      onOptIn={setMaxOptIn}
                      downloading={otaDownloading}
                      fetching={Boolean(fetching)}
                      onCheck={() => void runMaxLayoutCheck()}
                      onDownload={() => void downloadMaxOverride()}
                    />
                  )}
                </div>
              )}

              {yfy && (
                <div className="mt-5 border-t border-line pt-4">
                  <div className="flex items-center justify-between gap-3">
                    <div className="eyebrow flex items-center gap-1.5">
                      <ShieldCheck size={12} /> {t("firmware.onBudSha256")}
                    </div>
                    <Button
                      size="sm"
                      variant="secondary"
                      icon={verifyResult ? RefreshCw : ShieldCheck}
                      loading={verifying}
                      disabled={locked || verifying}
                      onClick={() => void runVerifyInstalled()}
                    >
                      {verifying
                        ? t("firmware.hashingFlash")
                        : verifyResult
                          ? t("firmware.reverify")
                          : t("firmware.verifySha256")}
                    </Button>
                  </div>

                  {!verifyResult && !verifyError && (
                    <p className="mt-2 text-[12.5px] leading-relaxed text-ink-3">
                      {t("firmware.verifyHint")}
                    </p>
                  )}

                  {verifyError && (
                    <div className="notice notice-bad mt-3 text-[12.5px]">
                      <TriangleAlert size={15} className="mt-0.5 flex-none" />
                      <span>{verifyError}</span>
                    </div>
                  )}

                  {verifyResult && (
                    <div className="mt-3 space-y-2.5">
                      <div
                        className={cx(
                          "rounded-xl border px-3 py-2.5 text-[12.5px] leading-snug",
                          verifyResult.status === "latest"
                            ? "border-ok/35 bg-ok/10 text-ink"
                            : verifyResult.status === "outdated-community" ||
                                verifyResult.status === "unrecognized"
                              ? "border-warn/35 bg-warn/10 text-ink"
                              : "border-line bg-well text-ink-2",
                        )}
                      >
                        <div className="flex items-start gap-2">
                          {verifyResult.status === "latest" ? (
                            <ShieldCheck
                              size={16}
                              className="mt-0.5 flex-none text-ok"
                            />
                          ) : verifyResult.status === "stock" || verifyResult.status === "tester-build" ? (
                            <CircleCheck
                              size={16}
                              className="mt-0.5 flex-none text-teal"
                            />
                          ) : verifyResult.status === "unsupported" ? (
                            <ShieldAlert
                              size={16}
                              className="mt-0.5 flex-none text-ink-3"
                            />
                          ) : (
                            <TriangleAlert
                              size={16}
                              className="mt-0.5 flex-none text-warn"
                            />
                          )}
                          <div className="min-w-0 flex-1">
                            <div className="font-medium text-ink">
                              {verifyResult.status === "latest"
                                ? t("firmware.statusLatest")
                                : verifyResult.status === "outdated-community"
                                  ? t("firmware.statusOutdated")
                                  : verifyResult.status === "stock"
                                    ? t("firmware.statusStock")
                                    : verifyResult.status === "tester-build"
                                      ? t("firmware.statusTester")
                                      : verifyResult.status === "unrecognized"
                                        ? t("firmware.statusUnrecognized")
                                        : t("firmware.statusUnsupported")}
                            </div>
                            <div className="mt-0.5 text-ink-2">
                              {verifyResult.detail}
                            </div>
                            {verifyResult.partnerMatchesAgent !== null && (
                              <div
                                className={cx(
                                  "mt-1.5 inline-flex items-center gap-1.5 rounded-full border px-2 py-0.5 text-[11px] font-medium",
                                  verifyResult.partnerMatchesAgent
                                    ? "border-ok/35 bg-ok/10 text-ok"
                                    : "border-warn/40 bg-warn/15 text-warn",
                                )}
                              >
                                {verifyResult.partnerMatchesAgent ? (
                                  <>
                                    <Check size={11} /> {t("firmware.bothBudsMatch")}
                                  </>
                                ) : (
                                  <>
                                    <TriangleAlert size={11} /> Partner bud
                                    mismatch
                                  </>
                                )}
                              </div>
                            )}
                            {verifyResult.status !== "latest" &&
                              verifyResult.status !== "tester-build" &&
                              verifyResult.latestRecommended?.bundledUrl && (
                                <div className="mt-2.5">
                                  <Button
                                    size="sm"
                                    variant="primary"
                                    icon={Sparkles}
                                    disabled={catalogLocked || Boolean(fetching)}
                                    onClick={() =>
                                      void loadFromCatalog(
                                        verifyResult.latestRecommended!,
                                      )
                                    }
                                  >
                                    Load latest{" "}
                                    {
                                      splitVersion(
                                        verifyResult.latestRecommended.version,
                                      ).code
                                    }
                                  </Button>
                                </div>
                              )}
                          </div>
                        </div>
                      </div>

                      {(verifyResult.cm4Sha256 || verifyResult.rofsSha256) && (
                        <details className="rounded-xl border border-line bg-well px-3 py-2 text-[12px]">
                          <summary className="cursor-pointer select-none font-medium text-ink-2">
                            {t("firmware.partitionDigests")}
                          </summary>
                          <div className="mt-2 space-y-1.5 font-mono text-[11.5px]">
                            {verifyResult.cm4Sha256 && (
                              <div className="flex items-center justify-between gap-2">
                                <span className="text-ink-3">CM4</span>
                                <span className="truncate text-ink-2">
                                  {verifyResult.cm4Sha256.slice(0, 12)}…
                                  {verifyResult.cm4Sha256.slice(-8)}
                                </span>
                                <button
                                  type="button"
                                  className="inline-flex items-center gap-1 rounded-md border border-line px-1.5 py-0.5 text-[11px] text-ink-3 hover:text-ink"
                                  onClick={() =>
                                    void copyHash("CM4", verifyResult.cm4Sha256!)
                                  }
                                >
                                  {copiedHash === "CM4" ? (
                                    <Check size={11} className="text-ok" />
                                  ) : (
                                    <Copy size={11} />
                                  )}
                                  Copy
                                </button>
                              </div>
                            )}
                            {verifyResult.rofsSha256 && (
                              <div className="flex items-center justify-between gap-2">
                                <span className="text-ink-3">ROFS</span>
                                <span className="truncate text-ink-2">
                                  {verifyResult.rofsSha256.slice(0, 12)}…
                                  {verifyResult.rofsSha256.slice(-8)}
                                </span>
                                <button
                                  type="button"
                                  className="inline-flex items-center gap-1 rounded-md border border-line px-1.5 py-0.5 text-[11px] text-ink-3 hover:text-ink"
                                  onClick={() =>
                                    void copyHash(
                                      "ROFS",
                                      verifyResult.rofsSha256!,
                                    )
                                  }
                                >
                                  {copiedHash === "ROFS" ? (
                                    <Check size={11} className="text-ok" />
                                  ) : (
                                    <Copy size={11} />
                                  )}
                                  Copy
                                </button>
                              </div>
                            )}
                          </div>
                        </details>
                      )}
                    </div>
                  )}
                </div>
              )}

              {yfy?.kind === "webbluetooth" && bleOnIos && (
                <div className="notice notice-warn mt-4 text-[12.5px]">
                  <Bluetooth size={15} className="mt-0.5 flex-none" />
                  <span>{t("firmware.gateBleIos")}</span>
                </div>
              )}
              {yfy?.kind === "webbluetooth" && !bleOnIos && (
                <div className="notice notice-warn mt-4 text-[12.5px]">
                  <Bluetooth size={15} className="mt-0.5 flex-none" />
                  <span>
                    Connected over <strong>BLE GATT (Beta)</strong>. Settings,
                    EQ, and SHA-256 verification work over BLE; for full 1.6 MB
                    firmware flashing, use standard Bluetooth RFCOMM when
                    available.
                  </span>
                </div>
              )}
            </>
          ) : (
            <p className="text-[13.5px] text-ink-3">
              {t("firmware.offlineHint")}
            </p>
          )}
        </Card>

        {/* Catalog */}
        <Card
          icon={Layers}
          eyebrow={
            connectedFilterLabel
              ? t("firmware.catalogMatchedEyebrow", { target: connectedFilterLabel })
              : t("firmware.catalogEyebrow")
          }
          title={t("firmware.catalogTitle")}
          actions={
            <span className="badge font-mono text-[11px]">
              {visibleCatalog.length}{" "}
              {visibleCatalog.length === 1 ? "build" : "builds"}
            </span>
          }
        >
          {catalogModels.length > 1 && (
            <div className="scroll-row mb-3.5 flex items-center gap-1.5 border-b border-line pb-3.5 sm:flex-wrap">
              <button
                type="button"
                onClick={() => setModelFilter("all")}
                className={cx(
                  "rounded-full border px-2.5 py-1 text-[11.5px] font-medium transition-colors",
                  modelFilter === "all"
                    ? "border-coral/50 bg-coral/15 text-ink"
                    : "border-line bg-well text-ink-3 hover:text-ink-2",
                )}
              >
                {connectedFilterLabel
                  ? t("firmware.forMyBuds", { target: connectedFilterLabel })
                  : t("firmware.allModels")}
              </button>
              {catalogModels.map((mid) => {
                const m = modelOf(mid);
                const label = (m?.name ?? mid).replace(/^AirPods /, "");
                return (
                  <button
                    key={mid}
                    type="button"
                    onClick={() => setModelFilter(mid)}
                    className={cx(
                      "rounded-full border px-2.5 py-1 text-[11.5px] font-medium transition-colors",
                      modelFilter === mid
                        ? "border-coral/50 bg-coral/15 text-ink"
                        : "border-line bg-well text-ink-3 hover:text-ink-2",
                    )}
                  >
                    {label}
                  </button>
                );
              })}
            </div>
          )}
          {visibleCatalog.length === 0 ? (
            <div className="notice notice-info">
              <ShieldAlert size={16} className="mt-0.5 flex-none" />
              <span>
                No catalog builds match{" "}
                <strong className="font-mono text-ink">
                  {connectedFilterLabel}
                </strong>{" "}
                yet. Builds for other chipsets or models are hidden to prevent
                accidental cross-model flashing.
              </span>
            </div>
          ) : (
          <div className="max-h-[540px] space-y-4 overflow-y-auto overscroll-contain pr-2">
            {(
              [
                {
                  key: "recommended",
                  label: t("firmware.recommended"),
                  items: recommendedCatalog,
                  accent: true,
                },
                {
                  key: "official",
                  label: t("firmware.officialStockRevert"),
                  items: officialCatalog,
                  accent: false,
                },
                {
                  key: "other",
                  label: t("firmware.otherCommunityMods"),
                  items: otherModCatalog,
                  accent: false,
                },
                {
                  key: "tester",
                  label: t("firmware.testerBuilds"),
                  items: testerCatalog,
                  accent: false,
                },
              ] as const
            )
              .filter((group) => group.items.length > 0)
              .map((group) => (
                <div key={group.key} className="space-y-1.5">
                  <div className="eyebrow">{group.label}</div>
                  <div
                    className={cx(
                      "overflow-hidden rounded-xl border",
                      group.accent
                        ? "border-coral/35 bg-gradient-to-br from-coral/[0.06] via-well to-teal/[0.04]"
                        : "border-line bg-well",
                    )}
                  >
                    {group.items.map((fw, idx) => {
                      const model = modelOf(fw.modelId);
                      const { code, subtitle } = splitVersion(fw.version);
                      const open = Boolean(expandedFwIds[fw.id]);
                      return (
                        <div
                          key={fw.id}
                          className={cx(
                            idx > 0 &&
                              (group.accent
                                ? "border-t border-coral/20"
                                : "border-t border-line"),
                          )}
                        >
                          <div
                            role="button"
                            tabIndex={0}
                            aria-expanded={open}
                            onClick={() => toggleFwExpanded(fw.id)}
                            onKeyDown={(e) => {
                              if (e.key === "Enter" || e.key === " ") {
                                e.preventDefault();
                                toggleFwExpanded(fw.id);
                              }
                            }}
                            className="flex cursor-pointer flex-col gap-2 px-3 py-2.5 transition-colors hover:bg-white/[0.03] sm:flex-row sm:items-center"
                          >
                            <div className="flex min-w-0 flex-1 items-start gap-2">
                              <ChevronRight
                                size={15}
                                className={cx(
                                  "mt-0.5 flex-none text-ink-3 transition-transform duration-150",
                                  open && "rotate-90 text-ink",
                                )}
                              />
                              <div className="min-w-0 flex-1">
                                <div className="flex flex-wrap items-center gap-1.5">
                                  <span className="font-mono text-[13px] font-medium text-ink">
                                    {code}
                                  </span>
                                  {fw.recommended && <RecommendedBadge />}
                                  <span
                                    className={cx(
                                      "badge",
                                      fw.channel === "official"
                                        ? "badge-teal"
                                        : "badge-coral",
                                    )}
                                  >
                                    {fw.channel === "official"
                                      ? t("firmware.badgeOfficial")
                                      : t("firmware.badgeMod")}
                                  </span>
                                  {fw.experimental && (
                                    <span className="badge badge-warn">
                                      {t("firmware.badgeBeta")}
                                    </span>
                                  )}
                                  {model && (
                                    <ChipBadge
                                      family={model.chipset}
                                      label={model.name.replace(/^AirPods /, "")}
                                    />
                                  )}
                                </div>
                                <div className="mt-0.5 truncate text-[12px] text-ink-3">
                                  {subtitle ?? fw.notes}
                                </div>
                                <FirmwareAdvisories
                                  advisories={fw.advisories}
                                  className="mt-1.5"
                                />
                              </div>
                            </div>
                            <div
                              className="flex flex-none items-center gap-1.5 pl-6 sm:pl-0"
                              onClick={(e) => e.stopPropagation()}
                              onKeyDown={(e) => e.stopPropagation()}
                            >
                              {hasBundledBinary(fw) ? (
                                loadButton(fw, "sm")
                              ) : (
                                <Button
                                  size="sm"
                                  icon={FileUp}
                                  onClick={() =>
                                    flashRef.current?.scrollIntoView({
                                      behavior: "smooth",
                                      block: "start",
                                    })
                                  }
                                >
                                  {t("firmware.useCustomUploader")}
                                </Button>
                              )}
                            </div>
                          </div>

                          {fetching?.id === fw.id && (
                            <div className="px-3 pb-2.5">
                              <ProgressBar
                                className="!h-1.5"
                                percent={
                                  fetching.total
                                    ? (fetching.loaded / fetching.total) * 100
                                    : 8
                                }
                                animated
                              />
                            </div>
                          )}

                          {open && (
                            <div className="border-t border-line/60 bg-black/20 px-4 py-3 text-[12.5px]">
                              <p className="leading-relaxed text-ink-3">
                                {fw.notes}
                              </p>
                              {fw.features.length > 0 && (
                                <div className="mt-2.5 flex flex-wrap gap-x-3 gap-y-1">
                                  {fw.features.map((f) => (
                                    <span
                                      key={f}
                                      className="text-[11.5px] text-ink-2 before:mr-1.5 before:text-ink-3 before:content-['·']"
                                    >
                                      {f}
                                    </span>
                                  ))}
                                </div>
                              )}
                              {fw.releaseNotes &&
                                fw.releaseNotes.length > 0 && (
                                  <div className="mt-3 space-y-2 rounded-lg border border-line bg-well px-3 py-2.5">
                                    {fw.releaseNotes.map((sec) => (
                                      <div key={sec.title}>
                                        <div className="text-[11px] font-semibold uppercase tracking-[0.06em] text-ink-3">
                                          {sec.title}
                                        </div>
                                        <ul className="mt-1 space-y-0.5">
                                          {sec.items.map((it) => (
                                            <li
                                              key={it}
                                              className="text-[12px] leading-relaxed text-ink-2 before:mr-1.5 before:text-ink-3 before:content-['·']"
                                            >
                                              {it}
                                            </li>
                                          ))}
                                        </ul>
                                      </div>
                                    ))}
                                  </div>
                                )}
                              {fw.chimePreviews &&
                                fw.chimePreviews.length > 0 && (
                                  <ChimeAudition
                                    previews={fw.chimePreviews}
                                    player={chimes}
                                  />
                                )}
                              <div className="mt-3 flex flex-wrap items-center gap-2">
                                {fw.sha256 && (
                                  <Button
                                    size="sm"
                                    variant="ghost"
                                    icon={Copy}
                                    title={fw.sha256}
                                    onClick={async () => {
                                      if (await copyText(fw.sha256!))
                                        toast({
                                          tone: "info",
                                          title: t("firmware.toastShaCopied"),
                                        });
                                    }}
                                  >
                                    SHA-256 {fw.sha256.slice(0, 8)}…
                                  </Button>
                                )}
                                {fw.officialUrl && (
                                  <a
                                    className="btn btn-ghost btn-sm"
                                    href={fw.officialUrl}
                                    target="_blank"
                                    rel="noreferrer"
                                  >
                                    {fw.channel === "official" ? (
                                      <>
                                        <Download size={13} /> Vendor mirror
                                      </>
                                    ) : (
                                      <>
                                        <ExternalLink size={13} /> Source repo
                                      </>
                                    )}
                                  </a>
                                )}
                              </div>
                            </div>
                          )}
                        </div>
                      );
                    })}
                  </div>
                </div>
              ))}
          </div>
          )}
          {connectedFilterLabel && modelFilter === "all" && otherModelCount > 0 && (
            <div className="mt-3 text-[12px] text-ink-3">
              Showing builds matched to{" "}
              <span className="font-mono text-ink-2">
                {connectedFilterLabel}
              </span>{" "}
              only ({otherModelCount} build{otherModelCount === 1 ? "" : "s"} for
              other models hidden to prevent cross-model flashing).
            </div>
          )}
          <div className="mt-4 flex items-start gap-2.5 text-[12.5px] leading-relaxed text-ink-3">
            <GitPullRequest size={15} className="mt-0.5 flex-none text-ink-2" />
            <span>
              Builds are added by pull request to{" "}
              <code className="font-mono text-ink-2">
                src/lib/models.ts
              </code>{" "}
              with the version, target chip and SHA-256.{" "}
              <a
                href="https://github.com/airpodsreplicas/airreps-studio/pulls"
                target="_blank"
                rel="noreferrer"
                className="inline-flex items-center gap-1 text-teal hover:underline"
              >
                {t("firmware.openPrs")} <ExternalLink size={12} />
              </a>
            </span>
          </div>
        </Card>
      </div>

      {/* HR (BullSuper) Dual-Bud FOTA */}
      {hr && (
        <div ref={flashRef} className="scroll-mt-24">
          <HrFotaCard
            catalogLoading={Boolean(fetching)}
            catalogPackage={hrCatalogPkg}
            onClearCatalogPackage={() => setHrCatalogPkg(null)}
          />
        </div>
      )}

      {/* Flash workflow (Airoha / TigerBuilder) */}
      {!huilian && !hr && !bluetrum && (
      <div ref={flashRef} className="scroll-mt-24">
        <Card
          icon={HardDriveDownload}
          eyebrow={
            isMaxHeadset
              ? t("firmware.eyebrowMax")
              : isDeviceAb1562
                ? t("firmware.eyebrowAb1562")
                : t("firmware.eyebrowTws")
          }
          title={t("firmware.updateFirmware")}
        >
          <div className="grid grid-cols-1 gap-8 lg:grid-cols-[minmax(0,1.25fr)_minmax(0,1fr)]">
            {/* 1. Package */}
            <div>
              <div className="eyebrow mb-3">{t("firmware.stepPackage")}</div>
              {!file ? (
                <div className="grid gap-3">
                  <div
                    onDragOver={(e) => {
                      e.preventDefault();
                      setDragOver(true);
                    }}
                    onDragLeave={() => setDragOver(false)}
                    onDrop={onDrop}
                    className={cx(
                      "grid place-items-center rounded-2xl border border-dashed px-6 py-7 text-center transition-colors",
                      dragOver
                        ? "border-teal bg-teal/[0.06]"
                        : "border-line-strong bg-well",
                    )}
                  >
                    <span className="mb-2.5 grid size-10 place-items-center rounded-xl border border-line bg-raised text-ink-2">
                      <FileUp size={18} />
                    </span>
                    <div className="text-[14px] font-medium">
                      {t("firmware.dropOrPickTitle")}
                    </div>
                    <div className="mt-1 text-[12.5px] text-ink-3">
                      {t("firmware.dropOrPickDesc")}
                    </div>
                    <div className="mt-3.5 flex flex-wrap justify-center gap-2">
                      <Button
                        size="sm"
                        icon={FileUp}
                        onClick={() => inputRef.current?.click()}
                      >
                        {t("firmware.chooseFile")}
                      </Button>
                      {session?.kind === "demo" && yfy && (
                        <Button
                          size="sm"
                          variant="teal"
                          icon={FlaskConical}
                          onClick={async () => {
                            const f = await buildDemoFotaPackage();
                            void loadFile(f);
                          }}
                        >
                          {t("firmware.useDemoPkg")}
                        </Button>
                      )}
                    </div>
                    <input
                      ref={inputRef}
                      type="file"
                      accept=".bin,application/octet-stream"
                      className="hidden"
                      onChange={(e) => {
                        const f = e.target.files?.[0];
                        if (f) void loadFile(f);
                        e.target.value = "";
                      }}
                    />
                  </div>
                </div>
              ) : (
                <div className="well p-4">
                  <div className="flex items-start gap-3">
                    <span
                      className={cx(
                        "grid size-10 flex-none place-items-center rounded-xl",
                        parseError || (pkg && (!pkg.sha256Valid || !catalogOk))
                          ? "bg-bad/12 text-bad"
                          : pkg
                            ? "bg-ok/12 text-ok"
                            : "bg-white/5 text-ink-3",
                      )}
                    >
                      {parseError ||
                      (pkg && (!pkg.sha256Valid || !catalogOk)) ? (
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
                        {catalogEntry && (
                          <span className="badge badge-teal !font-sans">
                            {t("firmware.fromCatalog")}
                          </span>
                        )}
                        {dualSideData && (
                          <span className="badge badge-teal !font-sans">
                            {t("firmware.dualLrPaired")}
                          </span>
                        )}
                      </div>
                    </div>
                    <button
                      type="button"
                      className="icon-btn"
                      aria-label="Remove package"
                      onClick={clearFile}
                      disabled={busy}
                    >
                      <X size={15} />
                    </button>
                  </div>

                  {parsing && (
                    <div className="mt-4 text-[13px] text-ink-3">
                      {t("firmware.hashingParsing")}
                    </div>
                  )}
                  {parseError && (
                    <div className="notice notice-bad mt-4">{parseError}</div>
                  )}

                  {pkg && (
                    <>
                      <div
                        className={cx(
                          "mt-4 rounded-xl border px-3.5 py-3",
                          pkg.sha256Valid && catalogOk
                            ? "border-ok/30 bg-ok/[0.06]"
                            : "border-bad/35 bg-bad/[0.07]",
                        )}
                      >
                        <div
                          className={cx(
                            "flex items-center gap-2 text-[13px] font-medium",
                            pkg.sha256Valid && catalogOk
                              ? "text-ok"
                              : "text-bad",
                          )}
                        >
                          {pkg.sha256Valid && catalogOk ? (
                            <CircleCheck size={15} />
                          ) : (
                            <ShieldAlert size={15} />
                          )}
                          {!pkg.sha256Valid
                            ? t("firmware.shaMismatch")
                            : !catalogOk
                              ? t("firmware.shaCatalogMismatch")
                              : catalogEntry?.sha256
                                ? t("firmware.shaVerifiedCatalog")
                                : t("firmware.shaVerified")}
                        </div>
                        <div className="mt-1.5 grid gap-0.5 font-mono text-[11px] break-all text-ink-3">
                          <span>
                            <span className="text-ink-3/70">header </span>
                            {pkg.headerSha256}
                          </span>
                          {!pkg.sha256Valid && (
                            <span>
                              <span className="text-ink-3/70">actual </span>
                              {pkg.computedSha256}
                            </span>
                          )}
                        </div>
                      </div>
                      <dl className="kv mt-4">
                        <dt>{t("firmware.version")}</dt>
                        <dd>{pkg.version ?? "—"}</dd>
                        <dt>{t("firmware.targetChip")}</dt>
                        <dd
                          className={
                            (session ? chipOk : pkg.isAirohaFotaCompatible)
                              ? ""
                              : "!text-bad"
                          }
                        >
                          {pkg.targetChip ?? "unknown"}
                        </dd>
                        <dt>{t("firmware.board")}</dt>
                        <dd>{pkg.targetBoard ?? "—"}</dd>
                        <dt>{t("firmware.compression")}</dt>
                        <dd>
                          {pkg.compressionType < 0
                            ? "—"
                            : `type ${pkg.compressionType}`}
                        </dd>
                        <dt>{t("firmware.regionHashes")}</dt>
                        <dd>{pkg.regionShaCount}</dd>
                      </dl>
                      {pkg.movers.length > 0 && (
                        <div className="mt-4 overflow-x-auto">
                          <table className="w-full font-mono text-[11.5px]">
                            <thead>
                              <tr className="text-left text-ink-3">
                                <th className="pb-1.5 font-normal">#</th>
                                <th className="pb-1.5 font-normal">{t("firmware.colSource")}</th>
                                <th className="pb-1.5 font-normal">{t("firmware.colLength")}</th>
                                <th className="pb-1.5 font-normal">
                                  {t("firmware.colDestination")}
                                </th>
                              </tr>
                            </thead>
                            <tbody className="text-ink-2">
                              {pkg.movers.map((m, i) => (
                                <tr key={i} className="border-t border-line">
                                  <td className="py-1.5 text-ink-3">{i + 1}</td>
                                  <td>{hex32(m.srcOffset)}</td>
                                  <td>{formatBytes(m.length)}</td>
                                  <td>{hex32(m.dstAddress)}</td>
                                </tr>
                              ))}
                            </tbody>
                          </table>
                        </div>
                      )}
                      {pkg.nvdmIncompatible && (
                        <div className="notice notice-warn mt-4">
                          <TriangleAlert
                            size={16}
                            className="mt-0.5 flex-none"
                          />
                          <span>{t("firmware.nvdmWarning")}</span>
                        </div>
                      )}
                    </>
                  )}
                </div>
              )}
            </div>

            {/* 2. Pre-flight + 3. Flash */}
            <div>
              <div className="eyebrow mb-1">{t("firmware.stepPreflight")}</div>
              <ul className="divide-y divide-line">
                <CheckItem
                  ok={Boolean(yfy) && (isMaxHeadset || linked)}
                  waiting={!session}
                  title={
                    isMaxHeadset
                      ? t("firmware.checkMaxReady")
                      : t("firmware.checkBothBudsLinked")
                  }
                  detail={
                    !session
                      ? t("firmware.connectFirst")
                      : !yfy
                        ? t("firmware.needsTbConnection")
                        : isMaxHeadset
                          ? t("firmware.singleUnitActive")
                          : linked
                            ? t("firmware.partnerRelayUp")
                            : t("firmware.partnerNotAnswering")
                  }
                />
                <CheckItem
                  ok={Boolean(yfy) && batteryOk}
                  waiting={!session}
                  title={
                    isMaxHeadset
                      ? t("firmware.checkBatteryMax", { min: MIN_BATTERY })
                      : t("firmware.checkBatteryBoth", { min: MIN_BATTERY })
                  }
                  detail={batteryDetail}
                />
                <CheckItem
                  ok={chipOk}
                  waiting={!pkg}
                  title={
                    isDeviceAb1562
                      ? t("firmware.checkChipAb1562")
                      : isMaxHeadset
                        ? t("firmware.checkChipMax")
                        : t("firmware.checkChipAb1571")
                  }
                  detail={
                    pkg
                      ? (pkg.targetChip ?? t("firmware.noChipTag"))
                      : t("firmware.choosePackage")
                  }
                />
                <CheckItem
                  ok={Boolean(yfy) && projectOk}
                  waiting={!pkg || !yfy}
                  title={
                    connectedProject
                      ? t("firmware.checkProjectMatches", {
                          project: connectedProject,
                        })
                      : t("firmware.checkProjectConfirmed")
                  }
                  detail={
                    !pkg
                      ? t("firmware.choosePackage")
                      : !yfy
                        ? t("firmware.projectNeedsDevice")
                        : projectMatch?.viaRecoveryOverride
                          ? t("firmware.recoveryActive", {
                              project: projectMatch.pkgProject ?? "",
                            })
                          : projectMatch?.ok
                            ? t("firmware.projectMatchDetail", {
                                project: projectMatch.pkgProject ?? "",
                              })
                            : recoveryToken
                              ? t("firmware.projectUnknownDevice", {
                                  project: recoveryToken,
                                })
                              : (projectMatch?.reason ??
                                t("firmware.projectMismatch"))
                  }
                />
                {bleOnIos && (
                  <CheckItem
                    ok={false}
                    waiting={false}
                    title={t("firmware.checkTransport")}
                    detail={t("firmware.transportBleIosDetail")}
                  />
                )}
                {(dualSideData || isDeviceAb1562 || flashPlan.dualCup) && testerBaseOk !== false && (
                  <CheckItem
                    ok={Boolean(yfy) && Boolean(pkg) && flashPlan.ok}
                    waiting={!pkg || !yfy}
                    title={t("firmware.checkSideLayout")}
                    detail={
                      !pkg
                        ? t("firmware.choosePackage")
                        : !yfy
                          ? t("firmware.connectFirst")
                          : flashPlan.ok
                            ? flashPlan.route === "left-right-pair"
                              ? t("firmware.sideLayoutPair")
                              : t("firmware.sideLayoutSingle")
                            : flashPlanMessage
                    }
                  />
                )}
                {testerBuild && (
                  <CheckItem
                    ok={testerBaseOk === true}
                    waiting={!yfy}
                    title={t("firmware.checkTesterVersion", { version: testerVersions })}
                    detail={
                      yfy && !testerBaseOk ? testerVersionMessage : undefined
                    }
                  />
                )}
                {layoutGuardRequired && (
                  <CheckItem
                    ok={layoutGuardOk}
                    waiting={!yfy}
                    title={t("firmware.checkMaxLayout", {
                      version: (guardTarget ?? H23_OFFICIAL_50).toVersion,
                    })}
                    detail={
                      !maxOverrideCandidate || guardTarget?.id !== activeMaxTarget?.id
                        ? t("firmware.maxLayoutNeedsTester")
                        : !layoutResult?.ok
                          ? t("firmware.maxLayoutNeedsCheck")
                          : !maxOptIn
                            ? t("firmware.maxLayoutNeedsOptIn")
                            : t("firmware.maxLayoutReady")
                    }
                  />
                )}
                <CheckItem
                  ok={shaOk && catalogOk}
                  waiting={!pkg}
                  title={
                    catalogEntry?.sha256
                      ? t("firmware.checkShaCatalog")
                      : t("firmware.checkSha")
                  }
                  detail={pkg ? undefined : t("firmware.choosePackage")}
                />
              </ul>

              {/* The relay also answers from inside the case, so the first check passes there. */}
              {!isMaxHeadset && !locked && budsChargingInCase(info?.batteryCharging) && (
                <div className="notice notice-warn mt-3" role="status">
                  <TriangleAlert size={16} className="mt-0.5 flex-none" />
                  <span>{t("firmware.budsInCase")}</span>
                </div>
              )}

              {pkg &&
                !locked &&
                (catalogEntry ?? testerBuild)?.advisories?.some(
                  (a) => !INFO_FIRMWARE_ADVISORIES.has(a),
                ) && (
                  <div className="notice notice-warn mt-3 block">
                    <div className="text-[12.5px] font-medium text-[#f6d48f]">
                      {t("firmware.advisoryBeforeFlash")}
                    </div>
                    <FirmwareAdvisories
                      advisories={(catalogEntry ?? testerBuild)?.advisories?.filter(
                        (a) => !INFO_FIRMWARE_ADVISORIES.has(a),
                      )}
                      className="mt-1.5"
                    />
                  </div>
                )}

              {testerChange && !locked && (
                <div className="notice notice-warn mt-3">
                  <TriangleAlert size={16} className="mt-0.5 flex-none" />
                  <span>
                    {t("firmware.testerVersionChange", testerChange)}{" "}
                    <a
                      href={TESTER_ISSUE_URL}
                      target="_blank"
                      rel="noreferrer"
                      className="text-teal hover:underline"
                    >
                      {t("firmware.testerVersionChangeLink")}
                    </a>
                  </span>
                </div>
              )}

              {recoveryToken && pkg && !locked && (
                <div className="notice notice-warn mt-3 block">
                  <div className="flex items-start gap-2.5">
                    <TriangleAlert size={16} className="mt-0.5 flex-none" />
                    <div className="min-w-0">
                      <div className="font-medium text-[#f6d48f]">
                        {t("firmware.recoveryTitle")}
                      </div>
                      <p className="mt-1 text-[12.5px] leading-relaxed">
                        {t("firmware.recoveryBody", {
                          project: recoveryToken,
                          model: recoveryModelName
                            ? ` (${recoveryModelName})`
                            : "",
                        })}
                      </p>
                      <label className="mt-2.5 block text-[12.5px] font-medium">
                        {t("firmware.recoveryPrompt", { project: recoveryToken })}
                        <input
                          className="input mt-1.5 !w-[160px] font-mono uppercase"
                          value={recoveryText}
                          spellCheck={false}
                          autoComplete="off"
                          aria-label={t("firmware.recoveryInputLabel")}
                          disabled={packageLoading}
                          onChange={(e) => {
                            setRecoveryText(e.target.value);
                            setAckFor(null);
                            setTesterAckFor(null);
                          }}
                        />
                      </label>
                    </div>
                  </div>
                </div>
              )}

              <label className="mt-3 flex cursor-pointer items-start gap-3 rounded-xl border border-line bg-well px-3.5 py-3 text-[13px] text-ink-2">
                <input
                  type="checkbox"
                  className="mt-0.5 size-4 flex-none accent-[#ec645d]"
                  checked={ack}
                  disabled={locked || packageLoading}
                  onChange={(e) => setAckFor(e.target.checked ? confirming : null)}
                />
                <span>{t("firmware.ackText")}</span>
              </label>

              {testerBuild && (
                <label className="mt-2 flex cursor-pointer items-start gap-3 rounded-xl border border-[#f6d48f]/35 bg-well px-3.5 py-3 text-[13px] text-ink-2">
                  <input
                    type="checkbox"
                    className="mt-0.5 size-4 flex-none accent-[#ec645d]"
                    checked={testerAck}
                    disabled={locked || packageLoading}
                    onChange={(e) => setTesterAckFor(e.target.checked ? confirming : null)}
                  />
                  <span>
                    {t(testerAckKey)}
                  </span>
                </label>
              )}

              <div className="eyebrow mt-6 mb-3">{t("firmware.stepFlash")}</div>
              {flash.phase === "idle" && (
                <Button
                  variant="primary"
                  size="lg"
                  icon={HardDriveDownload}
                  className="w-full"
                  disabled={!allOk || !ack || Boolean(testerBuild && !testerAck)}
                  onClick={() => void startFlash()}
                >
                  {isMaxHeadset
                    ? t("firmware.flashRebootHeadset")
                    : t("firmware.flashRebootBoth")}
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
                    animated={
                      flash.phase === "flashing" || flash.phase === "committing"
                    }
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
                                      (flash.phase === "flashing" ||
                                        flash.phase === "committing") &&
                                        "step-active",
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
                  {progress.pagesTotal !== undefined &&
                    flash.phase === "flashing" && (
                      <div className="mt-2 font-mono text-[11.5px] text-ink-3">
                        {progress.pagesWritten}/{progress.pagesTotal} page
                        writes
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
                  Cancel
                </Button>
              )}

              {flash.phase === "staged" && (
                <div className="mt-4 grid gap-2">
                  <div className="notice notice-ok">
                    <CircleCheck size={16} className="mt-0.5 flex-none" />
                    <span>{t("firmware.stagedNotice")}</span>
                  </div>
                  <div className="flex gap-2">
                    <Button
                      variant="ghost"
                      className="flex-1"
                      onClick={() => void cancelStaged()}
                    >
                      {t("firmware.discard")}
                    </Button>
                    <Button
                      variant="primary"
                      className="flex-[2]"
                      icon={HardDriveDownload}
                      onClick={() => void commitNow()}
                    >
                      {t("firmware.commitReboot")}
                    </Button>
                  </div>
                </div>
              )}

              {flash.phase === "done" && (
                <div ref={doneRef} className="mt-4 grid scroll-my-24 gap-2.5">
                  <div className="notice notice-ok">
                    <CircleCheck size={16} className="mt-0.5 flex-none" />
                    <span>{flash.progress.message}</span>
                  </div>
                  <PostFlashChecklist
                    family="yfy"
                    headset={flash.after.headset}
                    chimePackOnly={flash.after.chimePackOnly}
                    settingsSaved={flash.after.settingsSaved}
                    shownVersion={flash.after.shownVersion}
                  />
                  {testerBuild && (
                    <div className="notice notice-info block">
                      <p>{t("firmware.testerDone")}</p>
                      <Button
                        size="sm"
                        variant="secondary"
                        className="mt-2"
                        onClick={() =>
                          openReport({
                            source: "tester-result",
                            category: "firmware",
                            message: testerBuild.id,
                          })
                        }
                      >
                        {t("firmware.testerSendResult")}
                      </Button>
                    </div>
                  )}
                </div>
              )}

              {flash.phase === "error" && (
                <div className="mt-4 grid gap-2">
                  <div className="notice notice-bad">
                    <ShieldAlert size={16} className="mt-0.5 flex-none" />
                    <span>
                      {flash.message}
                      {canContinueLater(flash.progress) && ` ${t("firmware.continueHint")}`}
                    </span>
                  </div>
                  <Button
                    variant="secondary"
                    onClick={() => setFlash({ phase: "idle" })}
                  >
                    {t(canContinueLater(flash.progress) ? "guide.tryAgain" : "common.startOver")}
                  </Button>
                  <ReportThisButton
                    source="flash-error"
                    category="firmware"
                    message={flash.message}
                  />
                </div>
              )}
            </div>
          </div>
        </Card>
      </div>
      )}

      {yfy && <SettingsBackupCard />}
    </div>
  );
}
