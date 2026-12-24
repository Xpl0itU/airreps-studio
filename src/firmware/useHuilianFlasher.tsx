import { useCallback, useEffect, useRef, useState, type ReactNode } from "react";
import { useI18n, type MessageKey } from "../i18n";
import {
  checkHuilianOtaPreflight,
  checkHuilianSafetyGates,
  dumpHuilianFirmware,
  flashHuilianOta,
  HUILIAN_MIN_BATTERY_PERCENT,
  HUILIAN_PARTIAL_DUMP_FAMILY,
  huilianDumpDeviceId,
  isHuilianVersionDateOk,
  normalizeHuilianProductMode,
  parseHuilianUpPackage,
  readHuilianLivePartitionTable,
  type HuilianDumpMode,
  type HuilianFirmwareDumpResult,
  type HuilianFlashReadProgress,
  type HuilianLivePartitionTable,
  type HuilianOtaPreflightResult,
  type HuilianOtaProgress,
  type HuilianOtaResult,
  type HuilianUpPackageInfo,
} from "../lib/huilianFota";
import type { CommunityFirmwareEntry } from "../lib/models";
import {
  checkStarfunOfficialOta,
  downloadOtaBinary,
  type StarfunOtaCheckResult,
} from "../lib/otaClient";
import { partialDumps, type ResumeEvent } from "../lib/partialDump";
import { errorMessage, useSession } from "../session";
import { formatBytes } from "../util";

export interface HuilianCatalogPackage {
  entry: CommunityFirmwareEntry;
  fileName: string;
  bytes: Uint8Array<ArrayBuffer>;
  loadedAt: number;
}

export type FlashState =
  | { phase: "idle" }
  | { phase: "flashing"; progress: HuilianOtaProgress }
  | { phase: "done"; progress: HuilianOtaProgress; result: HuilianOtaResult }
  | { phase: "error"; message: string; progress: HuilianOtaProgress | null };

function downloadBlob(bytes: Uint8Array, filename: string): void {
  const copy = new Uint8Array(bytes.byteLength);
  copy.set(bytes);
  const blob = new Blob([copy.buffer], { type: "application/octet-stream" });
  const url = URL.createObjectURL(blob);
  const a = document.createElement("a");
  a.href = url;
  a.download = filename;
  document.body.appendChild(a);
  a.click();
  a.remove();
  window.setTimeout(() => URL.revokeObjectURL(url), 1000);
}

/** Everything the Huilian update needs: the file, the live checks, gates, the run and the read-only dump. */
export function useHuilianFlasher({
  catalogPackage,
  catalogLoading = false,
  onClearCatalogPackage,
}: {
  catalogLoading?: boolean;
  catalogPackage?: HuilianCatalogPackage | null;
  onClearCatalogPackage?: () => void;
} = {}) {
  const { session, toast, setFotaLock, patchHlInfo, refreshBattery, pending } =
    useSession();
  const { t } = useI18n();
  const huilian = session?.chipset === "huilian" ? session : null;

  const [file, setFile] = useState<File | null>(null);
  const [pkg, setPkg] = useState<HuilianUpPackageInfo | null>(null);
  const [loadedCatalogEntry, setLoadedCatalogEntry] =
    useState<CommunityFirmwareEntry | null>(null);
  const [parsingFile, setParsingFile] = useState(false);
  const [parseError, setParseError] = useState<string | null>(null);
  const [ack, setAck] = useState(false);
  const [preserveLiveEq2p, setPreserveLiveEq2p] = useState(true);
  const [preflight, setPreflight] = useState<HuilianOtaPreflightResult | null>(
    null,
  );
  const [liveTable, setLiveTable] = useState<HuilianLivePartitionTable | null>(
    null,
  );
  const [liveTableError, setLiveTableError] = useState<string | null>(null);
  const [checkingPreflight, setCheckingPreflight] = useState(false);
  const [preflightError, setPreflightError] = useState<string | null>(null);
  const [otaChecking, setOtaChecking] = useState(false);
  const [otaResult, setOtaResult] = useState<StarfunOtaCheckResult | null>(
    null,
  );
  const [otaError, setOtaError] = useState<string | null>(null);
  const [otaDownloading, setOtaDownloading] = useState<{
    loaded: number;
    total: number;
  } | null>(null);
  const [flash, setFlash] = useState<FlashState>({ phase: "idle" });

  // Advanced read-only C0 83 firmware dumper
  const [dumpOpen, setDumpOpen] = useState(false);
  const [dumping, setDumping] = useState(false);
  const [dumpProgress, setDumpProgress] = useState<
    (HuilianFlashReadProgress & { label: string }) | null
  >(null);
  const [dumpResult, setDumpResult] =
    useState<HuilianFirmwareDumpResult | null>(null);
  const [dumpError, setDumpError] = useState<string | null>(null);
  // "Resumed at X %" or why a kept partial dump was thrown away.
  const [dumpResumeNote, setDumpResumeNote] = useState<string | null>(null);
  // Re-render after a dump so the kept partial dump (module state) is picked up.
  const [, setPartialTick] = useState(0);
  const dumpDeviceId = huilian ? huilianDumpDeviceId(huilian.info) : null;
  const partialDump = partialDumps.forDevice(HUILIAN_PARTIAL_DUMP_FAMILY, dumpDeviceId);

  const abortRef = useRef<AbortController | null>(null);
  const dumpAbortRef = useRef<AbortController | null>(null);
  const [appliedCatalogAt, setAppliedCatalogAt] = useState<number | null>(null);
  const catalogPending = Boolean(catalogPackage && appliedCatalogAt !== catalogPackage.loadedAt);
  const parsing = parsingFile || catalogPending;

  const busy = flash.phase === "flashing" || dumping;
  useEffect(() => {
    setFotaLock(busy);
  }, [busy, setFotaLock]);
  useEffect(() => () => setFotaLock(false), [setFotaLock]);

  const runPreflightCheck = useCallback(async () => {
    if (!huilian || busy) return;
    setCheckingPreflight(true);
    setPreflightError(null);
    setLiveTableError(null);
    try {
      const res = await checkHuilianOtaPreflight(huilian.hl, {
        minBatteryPercent: HUILIAN_MIN_BATTERY_PERCENT,
      });
      setPreflight(res);
      patchHlInfo({
        batteryLeft: res.leftBattery,
        batteryRight: res.rightBattery,
        batteryCase: res.caseBattery,
        leftConnected: res.leftConnected,
        rightConnected: res.rightConnected,
      });
      try {
        const table = await readHuilianLivePartitionTable(huilian.hl);
        setLiveTable(table);
        setLiveTableError(null);
      } catch (e) {
        setLiveTable(null);
        setLiveTableError(errorMessage(e));
      }
    } catch (e) {
      setPreflightError(errorMessage(e));
    } finally {
      setCheckingPreflight(false);
    }
  }, [huilian, busy, patchHlInfo]);

  const sessionId = huilian?.id ?? null;
  useEffect(() => {
    setOtaResult(null);
    setOtaError(null);
    setOtaChecking(false);
    setOtaDownloading(null);
    setLiveTable(null);
    setLiveTableError(null);
    setDumpResult(null);
    setDumpError(null);
    setDumpResumeNote(null);
    // Back after a disconnect with a cut-off dump: show Resume / Start over right away.
    if (partialDump) setDumpOpen(true);
    if (!sessionId) {
      setPreflight(null);
      return;
    }
    void runPreflightCheck();
    // Only auto-run once per Huilian connection
    // eslint-disable-next-line react-hooks/exhaustive-deps
  }, [sessionId]);

  // 1-click Load & Verify from the catalog in FirmwareTab
  const connectedProductModel = huilian?.info.productModel ?? null;
  useEffect(() => {
    if (!catalogPackage || !catalogPending || busy) return;
    let cancelled = false;
    void (async () => {
      setParseError(null);
      setFlash({ phase: "idle" });
      setAck(false);
      setPkg(null);
      setLoadedCatalogEntry(null);
      const nextFile = new File(
        [catalogPackage.bytes],
        catalogPackage.fileName,
        { type: "application/octet-stream" },
      );
      setFile(nextFile);
      try {
        if (
          catalogPackage.entry.huilianProductMode &&
          (!connectedProductModel ||
            normalizeHuilianProductMode(connectedProductModel) !==
              normalizeHuilianProductMode(
                catalogPackage.entry.huilianProductMode,
              ))
        ) {
          throw new Error(
            `Blocked: ${catalogPackage.entry.version} strictly targets "${catalogPackage.entry.huilianProductMode}", but your earbuds report "${connectedProductModel ?? "unknown"}".`,
          );
        }
        const parsed = await parseHuilianUpPackage(catalogPackage.bytes);
        if (
          catalogPackage.entry.sha256 &&
          parsed.sha256.toLowerCase() !==
            catalogPackage.entry.sha256.toLowerCase()
        ) {
          throw new Error(
            "Catalog Huilian .up image failed SHA-256 verification. Do not flash it.",
          );
        }
        if (cancelled) return;
        setPkg(parsed);
        setLoadedCatalogEntry(catalogPackage.entry);
      } catch (e) {
        if (!cancelled) {
          setParseError(errorMessage(e));
        }
      } finally {
        if (!cancelled) {
          setAppliedCatalogAt(catalogPackage.loadedAt);
        }
      }
    })();
    return () => {
      cancelled = true;
    };
  }, [catalogPackage, catalogPending, busy, connectedProductModel]);

  const checkStarfunOta = async () => {
    if (!huilian || busy || otaChecking) return;
    setOtaChecking(true);
    setOtaError(null);
    try {
      const res = await checkStarfunOfficialOta(
        huilian.info.productModel || huilian.info.chipModel || "h2sultra",
        huilian.info.firmwareVersion || "0",
        huilian.info.btAddress,
      );
      setOtaResult(res);
    } catch (e) {
      setOtaError(errorMessage(e));
    } finally {
      setOtaChecking(false);
    }
  };

  const downloadOfficialStarfun = async (res: StarfunOtaCheckResult) => {
    if (!res.file || busy || otaDownloading) return;
    setOtaDownloading({ loaded: 0, total: 0 });
    try {
      const bytes = await downloadOtaBinary(res.file.proxyPath, (loaded, total) =>
        setOtaDownloading({ loaded, total }),
      );
      const loaded = await loadFile(
        new File([bytes], res.file.filename, {
          type: "application/octet-stream",
        }),
      );
      if (!loaded) return;
      toast({
        tone: "success",
        title: `Official StarFun ${res.latestVersion ?? ""} .up loaded`,
        body: "The package passed local integrity checks.",
      });
    } catch (e) {
      toast({
        tone: "error",
        title: "StarFun download failed",
        body: errorMessage(e),
      });
    } finally {
      setOtaDownloading(null);
    }
  };

  const loadFile = async (f: File) => {
    if (busy) return;
    setFile(f);
    setPkg(null);
    setLoadedCatalogEntry(null);
    onClearCatalogPackage?.();
    setParseError(null);
    setFlash({ phase: "idle" });
    setAck(false);
    setParsingFile(true);
    try {
      const bytes = new Uint8Array(await f.arrayBuffer());
      const parsed = await parseHuilianUpPackage(bytes);
      setPkg(parsed);
      return parsed;
    } catch (e) {
      setParseError(errorMessage(e));
    } finally {
      setParsingFile(false);
    }
  };

  const clearFile = () => {
    if (busy) return;
    setFile(null);
    setPkg(null);
    setLoadedCatalogEntry(null);
    onClearCatalogPackage?.();
    setParseError(null);
    setFlash({ phase: "idle" });
    setAck(false);
  };

  const bothConnected =
    preflight !== null
      ? preflight.leftConnected &&
        preflight.rightConnected &&
        !preflight.singleBudOnly
      : Boolean(huilian?.info.leftConnected && huilian?.info.rightConnected);

  const batteryLeft = preflight
    ? preflight.leftBattery
    : (huilian?.info.batteryLeft ?? null);
  const batteryRight = preflight
    ? preflight.rightBattery
    : (huilian?.info.batteryRight ?? null);
  const isCharging = Boolean(
    preflight && (preflight.leftCharging || preflight.rightCharging),
  );
  const batteryOk =
    preflight !== null &&
    !isCharging &&
    batteryLeft !== null &&
    batteryRight !== null &&
    batteryLeft >= HUILIAN_MIN_BATTERY_PERCENT &&
    batteryRight >= HUILIAN_MIN_BATTERY_PERCENT;

  const otaFlagOk = preflight?.otaSupported === true;
  const versionDateOk = huilian
    ? isHuilianVersionDateOk(
        huilian.info.firmwareVersion,
        huilian.info.productModel,
      )
    : false;
  const safetyGates =
    huilian && pkg
      ? checkHuilianSafetyGates({
          pkg,
          livePartitionTable: liveTable,
          deviceProductModel: huilian.info.productModel,
          deviceChipModel: huilian.info.chipModel,
          deviceFirmwareVersion: huilian.info.firmwareVersion,
          isDemo: huilian.kind === "demo",
        })
      : null;
  const imageOk = pkg !== null && Boolean(safetyGates?.crcIntegrityOk);
  const partitionLockOk = Boolean(safetyGates?.partitionLockOk);
  const modelChipLockOk = Boolean(
    safetyGates?.productModeOk && safetyGates?.chipLockOk,
  );
  const packageLoading = catalogLoading || Boolean(otaDownloading) || parsing;
  const allOk =
    !busy && !packageLoading &&
    Boolean(huilian) &&
    bothConnected &&
    batteryOk &&
    otaFlagOk &&
    versionDateOk &&
    imageOk &&
    partitionLockOk &&
    modelChipLockOk &&
    Boolean(safetyGates?.ok);

  const batteryDetail: ReactNode = !huilian ? (
    t("huilianFota.connectFirst")
  ) : checkingPreflight && !preflight ? (
    t("huilianFota.readingBattery")
  ) : isCharging ? (
    <>
      {t("huilianFota.chargingActive", {
        l: batteryLeft ?? "?",
        r: batteryRight ?? "?",
      })}{" "}
      {!busy && (
        <button
          type="button"
          className="inline-flex items-center gap-1 font-medium text-teal hover:underline disabled:opacity-60"
          disabled={checkingPreflight || pending.battery}
          onClick={() => void runPreflightCheck()}
        >
          {t("common.recheck")}
        </button>
      )}
    </>
  ) : batteryOk ? (
    `${t("common.left")} ${batteryLeft}% · ${t("common.right")} ${batteryRight}%`
  ) : (
    <>
      {batteryLeft === null || batteryRight === null
        ? t("huilianFota.batteryUnknown", {
            l: batteryLeft === null ? t("common.unknown") : `${batteryLeft}%`,
            r: batteryRight === null ? t("common.unknown") : `${batteryRight}%`,
          })
        : t("huilianFota.batteryLow", {
            l: batteryLeft,
            r: batteryRight,
            min: HUILIAN_MIN_BATTERY_PERCENT,
          })}{" "}
      {!busy && (
        <button
          type="button"
          className="inline-flex items-center gap-1 font-medium text-teal hover:underline disabled:opacity-60"
          disabled={checkingPreflight || pending.battery}
          onClick={async () => {
            await refreshBattery();
            await runPreflightCheck();
          }}
        >
          {checkingPreflight ? t("common.reading") : t("hero.refreshBattery")}
        </button>
      )}
    </>
  );

  const startFlash = async () => {
    if (!huilian || !pkg || !allOk || !ack || busy) return;
    const ctrl = new AbortController();
    abortRef.current = ctrl;
    setFlash({
      phase: "flashing",
      progress: {
        stage: "preflight",
        percent: 0,
        message: "Starting Huilian OTA…",
      },
    });
    let last: HuilianOtaProgress | null = null;
    try {
      const result = await flashHuilianOta(huilian.hl, pkg, {
        signal: ctrl.signal,
        minBatteryPercent: HUILIAN_MIN_BATTERY_PERCENT,
        livePartitionTable: liveTable,
        enforceLivePartitionLock: true,
        expectedProductModel: huilian.info.productModel,
        expectedChipModel: huilian.info.chipModel,
        expectedDeviceVersion: huilian.info.firmwareVersion,
        isDemo: huilian.kind === "demo",
        preserveLiveEq2p,
        onProgress: (p) => {
          last = p;
          setFlash((prev) =>
            prev.phase === "flashing" ? { phase: "flashing", progress: p } : prev,
          );
        },
      });
      if (huilian.kind === "demo") {
        patchHlInfo({ firmwareVersion: result.version });
      }
      setFlash({
        phase: "done",
        result,
        progress: last ?? {
          stage: "complete",
          percent: 100,
          activeSide: result.activeSide,
          sideLabel: result.sideLabel,
          message: `${result.sideLabel} updated to v${result.version}.`,
        },
      });
      toast({
        tone: "success",
        title: `${result.sideLabel} updated to v${result.version}`,
        body: result.needsSecondBudPass
          ? `${result.eq2pPreserved ? "Live EQ2P calibration preserved. " : ""}Wait for the bud to reboot, then reconnect and run the same .up file for the second bud.`
          : `${result.eq2pPreserved ? "Live EQ2P calibration preserved. " : ""}Place both buds in the case and close the lid for 5 seconds.`,
      });
    } catch (e) {
      const cancelled = ctrl.signal.aborted;
      setFlash({
        phase: "error",
        message: cancelled
          ? "Huilian update cancelled. If cancelled before the final index chunk, your previous firmware remains intact."
          : errorMessage(e),
        progress: last,
      });
    } finally {
      abortRef.current = null;
    }
  };

  const resumeNoteFor = (e: ResumeEvent): string => {
    if (e.kind === "resumed") {
      return t("huilianDump.resumedAt", { percent: e.percent });
    }
    const key: Record<typeof e.reason, MessageKey> = {
      identity: "huilianDump.discardedIdentity",
      layout: "huilianDump.discardedLayout",
      verify: "huilianDump.discardedVerify",
      "no-identity": "huilianDump.discardedNoIdentity",
    };
    return t(key[e.reason]);
  };

  const startDump = async (mode: HuilianDumpMode, resume = true) => {
    if (!huilian || busy) return;
    const ctrl = new AbortController();
    dumpAbortRef.current = ctrl;
    setDumping(true);
    setDumpError(null);
    setDumpResult(null);
    setDumpResumeNote(null);
    setDumpProgress({
      bytesRead: 0,
      bytesTotal: 200,
      percent: 0,
      etaSeconds: null,
      label: "Starting read-only C0 83 flash dump…",
    });
    try {
      const res = await dumpHuilianFirmware(huilian.hl, {
        mode,
        chipModel: huilian.info.chipModel,
        productModel: huilian.info.productModel,
        firmwareVersion: huilian.info.firmwareVersion,
        deviceId: dumpDeviceId,
        resume,
        onResume: (e) => setDumpResumeNote(resumeNoteFor(e)),
        signal: ctrl.signal,
        onProgress: (p) => setDumpProgress(p),
      });
      setLiveTable(res.liveTable);
      setLiveTableError(null);
      setDumpResult(res);
      downloadBlob(res.bytes, res.suggestedFileName);
      toast({
        tone: "success",
        title: "Huilian firmware dump saved",
        body: `${res.suggestedFileName} (${formatBytes(res.bytes.length)}) downloaded cleanly via C0 83.`,
      });
    } catch (e) {
      setDumpError(
        ctrl.signal.aborted ? "Huilian firmware dump cancelled." : errorMessage(e),
      );
    } finally {
      dumpAbortRef.current = null;
      setDumping(false);
      setPartialTick((n) => n + 1);
    }
  };

  return {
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
  };
}
