import { useEffect, useRef, useState, type ReactNode } from "react";
import { describeSession } from "../deviceView";
import { useI18n } from "../i18n";
import { identityCheckRunning } from "../identityCheckStore";
import { detectHostOs } from "../lib/connectGuidance";
import {
  assignLeftRightImages,
  confirmationKey,
  deviceProjectForChipCheck,
  isBleFlashOnIos,
  isPackageChipAccepted,
  planYfyFlash,
} from "../lib/flashGates";
import {
  asFotaFrame,
  checkFotaProjectMatch,
  flashSingleFota,
  flashTwsFota,
  getFlyccFotaUrls,
  isCatalogEntryCompatible,
  isRofsOnlyFotaPackage,
  parseFotaPackage,
  resolveDeviceChipFamily,
  type FotaPackageInfo,
  type FotaProgress,
} from "../lib/fota";
import { flashYfy1562TwsFota, getBullSuperOtaLookup } from "../lib/hrFota";
import { normalizeHuilianProductMode, parseHuilianUpPackage } from "../lib/huilianFota";
import { rememberIdentity } from "../lib/identityGuard";
import {
  evaluateMaxLayout,
  isOfficialMaxOverrideCandidate,
  officialMaxProxyPath,
  pinnedMaxTargetFor,
  readMaxLayout,
  requiresMaxLayoutGuard,
  resolveActiveMaxTarget,
  summarizeMaxLayout,
  testerFlashGuardFor,
  verifyPinnedOfficialMaxPackage,
  type MaxLayoutVerdict,
} from "../lib/maxLayout";
import {
  isWithheldFirmwareSha,
  readBaseVersion,
  runsTesterBase,
  shownVersionAfterUpdate,
  SUPPORTED_MODELS,
  testerAckKeyFor,
  testerBuildForSha,
  testerVersionChange,
  type CommunityFirmwareEntry,
} from "../lib/models";
import {
  checkFlyccOfficialOta,
  downloadOtaBinary,
  type FlyccOtaCheckResult,
} from "../lib/otaClient";
import { capturePreFlashSettings, savePreFlashSettings } from "../lib/postFlashSettings";
import { buildRaceFrame, RACE_CMD } from "../lib/race";
import type { FirmwareVerificationResult } from "../lib/yfy";
import { rememberMaxLayout } from "../maxLayoutStore";
import { errorMessage, useSession } from "../session";
import { rememberTesterInstall } from "../testerResultStore";
import { MIN_BATTERY, modelName, modelOf } from "./builds";
import { fetchWithProgress, FirmwareHttpError } from "./download";
import type { HrCatalogPackage } from "./useHrFlasher";
import type { HuilianCatalogPackage } from "./useHuilianFlasher";

export type FlashState =
  | { phase: "idle" }
  | { phase: "flashing"; progress: FotaProgress }
  | { phase: "staged"; progress: FotaProgress; commit: () => Promise<void> }
  | { phase: "committing"; progress: FotaProgress }
  | {
      phase: "done";
      progress: FotaProgress;
      /** Captured at the moment of success: the session is gone once the device reboots. */
      after: { headset: boolean; chimePackOnly: boolean; settingsSaved: boolean; shownVersion: string | null };
    }
  | { phase: "error"; message: string; progress: FotaProgress | null };

/** Everything the TigerBuilder (YFY) update needs: the loaded file, its gates and the run itself. */
export function useTbFlasher() {
  const { session, toast, fotaLock, setFotaLock, refreshBattery, pending } =
    useSession();
  const { t } = useI18n();
  const [file, setFile] = useState<File | null>(null);
  const [data, setData] = useState<Uint8Array | null>(null);
  const [dualSideData, setDualSideData] = useState<{
    left: Uint8Array;
    right: Uint8Array;
    leftName: string;
    rightName: string;
  } | null>(null);
  const [pkg, setPkg] = useState<FotaPackageInfo | null>(null);
  const [catalogEntry, setCatalogEntry] =
    useState<CommunityFirmwareEntry | null>(null);
  const [hrCatalogPkg, setHrCatalogPkg] = useState<HrCatalogPackage | null>(
    null,
  );
  const [huilianCatalogPkg, setHuilianCatalogPkg] =
    useState<HuilianCatalogPackage | null>(null);
  const [parsing, setParsing] = useState(false);
  const [parseError, setParseError] = useState<string | null>(null);
  const [fetching, setFetching] = useState<{
    id: string;
    loaded: number;
    total: number;
  } | null>(null);
  const [otaChecking, setOtaChecking] = useState(false);
  const [otaResult, setOtaResult] = useState<FlyccOtaCheckResult | null>(null);
  const [otaError, setOtaError] = useState<string | null>(null);
  const [otaDownloading, setOtaDownloading] = useState<{
    label: string;
    loaded: number;
    total: number;
  } | null>(null);
  // What each box was ticked for, see `confirming`.
  const [ackFor, setAckFor] = useState<string | null>(null);
  const [testerAckFor, setTesterAckFor] = useState<string | null>(null);
  const [urlSearch] = useState<string>(() =>
    typeof window !== "undefined" ? window.location.search : "",
  );
  const [layoutChecking, setLayoutChecking] = useState(false);
  const [layoutResult, setLayoutResult] = useState<MaxLayoutVerdict | null>(null);
  const [layoutError, setLayoutError] = useState<string | null>(null);
  const [maxOptIn, setMaxOptIn] = useState(false);
  // Typed recovery confirmation for earbuds that cannot report their model.
  const [recoveryText, setRecoveryText] = useState("");
  const [flash, setFlash] = useState<FlashState>({ phase: "idle" });
  const [verifying, setVerifying] = useState(false);
  const [verifyResult, setVerifyResult] =
    useState<FirmwareVerificationResult | null>(null);
  const [verifyError, setVerifyError] = useState<string | null>(null);
  const abortRef = useRef<AbortController | null>(null);
  const settingsSavedRef = useRef(false);
  const flashRef = useRef<HTMLDivElement>(null);
  const doneRef = useRef<HTMLDivElement>(null);


  const yfy = session?.chipset === "yfy" ? session : null;
  const huilian = session?.chipset === "huilian" ? session : null;
  const hr = session?.chipset === "hr" ? session : null;
  const bluetrum = session?.chipset === "bluetrum" ? session : null;
  const info = yfy?.info ?? null;
  const view = session ? describeSession(session) : null;
  const urls = info?.firmwareVersion
    ? getFlyccFotaUrls(info.firmwareVersion, info.fotaCompany)
    : null;
  const connectedProject = urls?.project ?? null;
  const isMaxHeadset = Boolean(
    yfy?.settings.isAirPodsMax || view?.model?.category === "max",
  );
  // Layout-guarded H23 152.6.23.50 path: verified one-byte iOS 27 fix is offered directly
  // on eligible H23 AB1561M units, while `?tester=h23-50` keeps the official-file tester route.
  const activeMaxTarget = resolveActiveMaxTarget(
    urlSearch,
    info
      ? {
          isMaxHeadset,
          project: connectedProject,
          module: info.fotaModule,
          firmwareVersion: info.firmwareVersion,
        }
      : null,
  );
  const connectedHrDeviceType = hr
    ? (getBullSuperOtaLookup(hr.info.otaVersion)?.deviceType ?? null)
    : null;
  const connectedHuilianProductMode = huilian
    ? (huilian.info.productModel?.trim() || null)
    : null;
  const connectedFilterLabel =
    connectedProject ??
    (hr
      ? (connectedHrDeviceType ?? "HR (BullSuper)")
      : huilian
        ? (connectedHuilianProductMode ?? "Huilian")
        : bluetrum
          ? "Bluetrum"
          : null);
  const isEntryCompatible = (entry: CommunityFirmwareEntry): boolean => {
    const model = modelOf(entry.modelId);
    return isCatalogEntryCompatible({
      sessionChipset: session?.chipset ?? null,
      connectedProject,
      connectedHrDeviceType,
      connectedHuilianProductMode,
      entryChipset: model?.chipset,
      entryProject: entry.targetProject ?? model?.yfyProject,
      entryHrDeviceType: entry.hrDeviceType,
      entryHuilianProductMode: entry.huilianProductMode,
    });
  };
  const busy = flash.phase === "flashing" || flash.phase === "committing";
  const locked = busy || flash.phase === "staged";
  // HR, Huilian and Bluetrum own their transfer state and publish it through the session.
  const catalogLocked = locked || fotaLock;
  useEffect(() => {
    if (!huilian && !hr && !bluetrum) setFotaLock(locked);
  }, [huilian, hr, bluetrum, locked, setFotaLock]);
  useEffect(() => () => setFotaLock(false), [setFotaLock]);
  // Link dropped while staged: the commit closure is dead, so release the lock with a clear message.
  const sessionId = session?.id ?? null;
  const flashSessionRef = useRef<number | null>(null);
  useEffect(() => {
    setVerifyResult(null);
    setVerifyError(null);
    setVerifying(false);
    setOtaResult(null);
    setOtaError(null);
    setOtaChecking(false);
    setOtaDownloading(null);
    setHrCatalogPkg(null);
    setHuilianCatalogPkg(null);
    // A recovery confirmation is for one device and one package, never carried over.
    setRecoveryText("");
    // So is a layout check and the tester opt-in that rests on it.
    setLayoutResult(null);
    setLayoutError(null);
    setLayoutChecking(false);
    setMaxOptIn(false);
  }, [sessionId]);
  // The device restarts after an update. The connect panel then replaces its header and pushes
  // the finish card, with the next steps on it, out of view.
  const justInstalled = flash.phase === "done";
  useEffect(() => {
    if (sessionId !== null || !justInstalled) return;
    const frame = requestAnimationFrame(() => doneRef.current?.scrollIntoView({ block: "nearest" }));
    return () => cancelAnimationFrame(frame);
  }, [sessionId, justInstalled]);

  const activeMaxTargetId = activeMaxTarget?.id ?? null;
  useEffect(() => {
    setLayoutResult(null);
    setLayoutError(null);
    setMaxOptIn(false);
  }, [activeMaxTargetId]);

  const runMaxLayoutCheck = async () => {
    if (!yfy || !activeMaxTarget || locked || layoutChecking) return;
    if (identityCheckRunning()) {
      toast({ tone: "info", title: t("firmware.maxOverrideCheckRunning") });
      return;
    }
    setLayoutChecking(true);
    setLayoutError(null);
    setMaxOptIn(false);
    try {
      const reading = await readMaxLayout(yfy.race);
      const verdict = evaluateMaxLayout(reading, yfy.info.firmwareVersion, activeMaxTarget);
      rememberMaxLayout(yfy.id, summarizeMaxLayout(reading, verdict, activeMaxTarget));
      setLayoutResult(verdict);
    } catch (e) {
      setLayoutResult(null);
      setLayoutError(errorMessage(e));
    } finally {
      setLayoutChecking(false);
    }
  };

  const downloadMaxOverride = async () => {
    if (!layoutResult?.ok || !maxOptIn || !activeMaxTarget) return;
    if (busy || fetching || otaDownloading) return;
    const target = activeMaxTarget;
    try {
      setOtaDownloading({ label: target.fileName, loaded: 0, total: 0 });
      const onProgress = (loaded: number, total: number) =>
        setOtaDownloading({ label: target.fileName, loaded, total });
      // The vendor's own file goes through Studio's OTA proxy, the route the official update
      // uses. The tester build is served by Studio itself, like its other community builds.
      const bytes =
        target.variant === "official"
          ? await downloadOtaBinary(officialMaxProxyPath(target), onProgress)
          : await fetchWithProgress(target.bundledUrl ?? "", onProgress);
      // Either way it must be exactly the pinned file before anything else touches it.
      const problem = verifyPinnedOfficialMaxPackage(await parseFotaPackage(bytes), target);
      if (problem) throw new Error(problem);
      const parsed = await loadBytes(
        new File([bytes], target.fileName, { type: "application/octet-stream" }),
        bytes,
        null,
      );
      if (parsed) {
        toast({
          tone: "success",
          title: t(
            target.variant === "official"
              ? "firmware.maxOverrideLoaded"
              : "firmware.maxCandidateLoaded",
            { version: target.toVersion },
          ),
          body: t(
            target.variant === "official"
              ? "firmware.maxOverrideLoadedBody"
              : "firmware.maxCandidateLoadedBody",
          ),
        });
        window.setTimeout(
          () => flashRef.current?.scrollIntoView({ behavior: "smooth", block: "start" }),
          60,
        );
      }
    } catch (e) {
      toast({
        tone: "error",
        title: t("firmware.toastOfficialDownloadFailed"),
        body: errorMessage(e),
      });
    } finally {
      setOtaDownloading(null);
    }
  };

  const runFlyccOtaCheck = async () => {
    if (!yfy || !info?.firmwareVersion || locked || otaChecking) return;
    setOtaChecking(true);
    setOtaError(null);
    try {
      const companyProject = info.fotaCompany?.includes("_")
        ? info.fotaCompany.slice(0, info.fotaCompany.indexOf("_")).trim()
        : null;
      const moduleChip = info.fotaModule?.includes("_")
        ? info.fotaModule.slice(0, info.fotaModule.indexOf("_")).trim()
        : null;
      const resolvedChip =
        moduleChip && /^AB15\d{2}[A-Z0-9]*$/i.test(moduleChip)
          ? moduleChip
          : urls?.chip ?? undefined;
      const res = await checkFlyccOfficialOta(
        info.firmwareVersion,
        resolvedChip,
        {
          project: companyProject ?? urls?.project ?? undefined,
          company: info.fotaCompany ?? undefined,
          module: info.fotaModule ?? undefined,
        },
      );
      setOtaResult(res);
    } catch (e) {
      setOtaError(errorMessage(e));
    } finally {
      setOtaChecking(false);
    }
  };

  const downloadOfficialFlycc = async (res: FlyccOtaCheckResult) => {
    if (busy || fetching || otaDownloading || res.files.length === 0) return;
    try {
      if (res.mode === "dual-lr") {
        const leftFile = res.files.find((f) => f.role === "left");
        const rightFile = res.files.find((f) => f.role === "right");
        if (!leftFile || !rightFile) {
          throw new Error(t("firmware.errOfficialMissingSide"));
        }
        setOtaDownloading({ label: t("firmware.dlLeftBud"), loaded: 0, total: 0 });
        const leftBytes = await downloadOtaBinary(leftFile.proxyPath, (loaded, total) =>
          setOtaDownloading({ label: t("firmware.dlLeftBud"), loaded, total }),
        );
        setOtaDownloading({ label: t("firmware.dlRightBud"), loaded: 0, total: 0 });
        const rightBytes = await downloadOtaBinary(rightFile.proxyPath, (loaded, total) =>
          setOtaDownloading({ label: t("firmware.dlRightBud"), loaded, total }),
        );
        const rightParsed = await parseFotaPackage(rightBytes);
        if (!rightParsed.sha256Valid) {
          throw new Error(t("firmware.errOfficialRightSha"));
        }
        const parsed = await loadBytes(
          new File([leftBytes], leftFile.filename, { type: "application/octet-stream" }),
          leftBytes,
          null,
        );
        if (parsed) {
          setDualSideData({
            left: leftBytes,
            right: rightBytes,
            leftName: leftFile.filename,
            rightName: rightFile.filename,
          });
          toast({
            tone: parsed.sha256Valid ? "success" : "error",
            title: parsed.sha256Valid
              ? t("firmware.toastOfficialPairLoaded", {
                  version: res.latestVersion ?? res.project,
                })
              : t("firmware.toastVerificationFailed"),
            body: parsed.sha256Valid
              ? t("firmware.toastOfficialPairBody")
              : t("firmware.toastDownloadShaFailed"),
          });
        }
      } else {
        const primary = res.files.find((f) => f.role === "unified") ?? res.files[0];
        setOtaDownloading({ label: primary.filename, loaded: 0, total: 0 });
        const bytes = await downloadOtaBinary(primary.proxyPath, (loaded, total) =>
          setOtaDownloading({ label: primary.filename, loaded, total }),
        );
        const parsed = await loadBytes(
          new File([bytes], primary.filename, { type: "application/octet-stream" }),
          bytes,
          null,
        );
        if (parsed) {
          toast({
            tone: parsed.sha256Valid ? "success" : "error",
            title: parsed.sha256Valid
              ? t("firmware.toastOfficialLoaded", {
                  version: res.latestVersion ?? res.project,
                })
              : t("firmware.toastVerificationFailed"),
            body: parsed.sha256Valid
              ? res.mode === "single-rofs" && res.files.some((f) => f.role === "filesystem")
                ? t("firmware.toastOfficialSingleBody")
                : t("firmware.toastOfficialBody")
              : t("firmware.toastDownloadShaFailed"),
          });
        }
      }
      window.setTimeout(
        () =>
          flashRef.current?.scrollIntoView({
            behavior: "smooth",
            block: "start",
          }),
        60,
      );
    } catch (e) {
      toast({
        tone: "error",
        title: t("firmware.toastOfficialDownloadFailed"),
        body: errorMessage(e),
      });
    } finally {
      setOtaDownloading(null);
    }
  };

  const runVerifyInstalled = async () => {
    if (!yfy || locked || verifying) return;
    setVerifying(true);
    setVerifyError(null);
    try {
      const res = await yfy.yfy.verifyInstalledFirmware();
      setVerifyResult(res);
    } catch (e) {
      setVerifyError(errorMessage(e));
    } finally {
      setVerifying(false);
    }
  };

  useEffect(() => {
    if (flash.phase === "staged" && flashSessionRef.current !== sessionId) {
      setFlash({
        phase: "error",
        message: t("firmware.statusDisconnectedBeforeCommit"),
        progress: flash.progress,
      });
    }
  }, [sessionId, flash, t]);

  const loadBytes = async (
    f: File,
    bytes: Uint8Array,
    entry: CommunityFirmwareEntry | null,
  ) => {
    setFile(f);
    setCatalogEntry(entry);
    setDualSideData(null);
    setPkg(null);
    setData(null);
    setParseError(null);
    setFlash({ phase: "idle" });
    setAckFor(null);
    setTesterAckFor(null);
    setRecoveryText("");
    setParsing(true);
    try {
      const parsed = await parseFotaPackage(bytes);
      setData(bytes);
      setPkg(parsed);
      return parsed;
    } catch (e) {
      setParseError(errorMessage(e));
      return null;
    } finally {
      setParsing(false);
    }
  };

  const loadFile = async (f: File) => {
    if (busy) return;
    await loadBytes(f, new Uint8Array(await f.arrayBuffer()), null);
  };

  const hasBundledBinary = (entry: CommunityFirmwareEntry): boolean =>
    Boolean(entry.bundledUrl || (entry.bundledLeftUrl && entry.bundledRightUrl));

  const loadFromCatalog = async (entry: CommunityFirmwareEntry) => {
    if (catalogLocked || !hasBundledBinary(entry) || fetching) return;
    if (!isEntryCompatible(entry)) {
      toast({
        tone: "error",
        title: t("firmware.toastIncompatibleTitle"),
        body: entry.hrDeviceType
          ? t("firmware.toastIncompatibleHr", {
              target: entry.hrDeviceType,
              connected: connectedFilterLabel ?? t("firmware.yourEarbuds"),
            })
          : entry.huilianProductMode
            ? t("firmware.toastIncompatibleHuilian", {
                target: entry.huilianProductMode,
                connected: connectedFilterLabel ?? t("firmware.yourEarbuds"),
              })
            : t("firmware.toastIncompatibleOther"),
      });
      return;
    }
    setFetching({ id: entry.id, loaded: 0, total: 0 });
    try {
      if (entry.bundledLeftUrl && entry.bundledRightUrl) {
        const leftBytes = await fetchWithProgress(
          entry.bundledLeftUrl,
          (loaded, total) => setFetching({ id: entry.id, loaded, total: total * 2 }),
        );
        const rightBytes = await fetchWithProgress(
          entry.bundledRightUrl,
          (loaded, total) =>
            setFetching({
              id: entry.id,
              loaded: leftBytes.length + loaded,
              total: leftBytes.length + (total || leftBytes.length),
            }),
        );
        const leftName =
          entry.bundledLeftUrl.split("?")[0].split("/").pop() ||
          `${entry.version}_L.bin`;
        const rightName =
          entry.bundledRightUrl.split("?")[0].split("/").pop() ||
          `${entry.version}_R.bin`;
        const rightParsed = await parseFotaPackage(rightBytes);
        const rightShaMatch =
          !entry.rightSha256 ||
          rightParsed.headerSha256.toLowerCase() ===
            entry.rightSha256.toLowerCase();
        if (!rightParsed.sha256Valid || !rightShaMatch) {
          throw new Error(t("firmware.errCatalogRightSha"));
        }
        const parsed = await loadBytes(
          new File([leftBytes], leftName, { type: "application/octet-stream" }),
          leftBytes,
          entry,
        );
        if (parsed) {
          const leftShaMatch =
            !entry.sha256 ||
            parsed.headerSha256.toLowerCase() === entry.sha256.toLowerCase();
          if (parsed.sha256Valid && leftShaMatch) {
            setDualSideData({
              left: leftBytes,
              right: rightBytes,
              leftName,
              rightName,
            });
          }
          toast(
            parsed.sha256Valid && leftShaMatch
              ? {
                  tone: "success",
                  title: t("firmware.toastPairLoadedVerified", {
                    version: entry.version,
                  }),
                  body: t("firmware.toastPairCatalogBody"),
                }
              : {
                  tone: "error",
                  title: t("firmware.toastVerificationFailed"),
                  body: t("firmware.toastLeftMismatch"),
                },
          );
        }
      } else if (entry.bundledUrl) {
        const bytes = await fetchWithProgress(
          entry.bundledUrl,
          (loaded, total) => setFetching({ id: entry.id, loaded, total }),
        );
        const name =
          entry.bundledUrl.split("?")[0].split("/").pop() ||
          `${entry.version}.bin`;
        const isHuilianUp =
          Boolean(huilian) || name.toLowerCase().endsWith(".up");
        if (isHuilianUp) {
          const parsed = await parseHuilianUpPackage(bytes);
          const shaMatch =
            !entry.sha256 ||
            parsed.sha256.toLowerCase() === entry.sha256.toLowerCase();
          const modeMatch =
            !entry.huilianProductMode ||
            (parsed.productMode !== null &&
              normalizeHuilianProductMode(parsed.productMode) ===
                normalizeHuilianProductMode(entry.huilianProductMode));
          if (shaMatch && modeMatch) {
            setHuilianCatalogPkg({
              entry,
              fileName: name,
              bytes,
              loadedAt: Date.now(),
            });
          }
          toast(
            shaMatch && modeMatch
              ? {
                  tone: "success",
                  title: t("firmware.toastLoadedVerified", {
                    version: entry.version,
                  }),
                  body: huilian
                    ? t("firmware.toastHuilianLoadedBody")
                    : t("firmware.toastHuilianLoadedOffline"),
                }
              : {
                  tone: "error",
                  title: t("firmware.toastVerificationFailed"),
                  body: t("firmware.toastHuilianMismatch"),
                },
          );
        } else if (hr) {
          const parsed = await parseFotaPackage(bytes);
          const shaMatch =
            !entry.sha256 ||
            parsed.headerSha256.toLowerCase() === entry.sha256.toLowerCase();
          if (parsed.sha256Valid && shaMatch) {
            setHrCatalogPkg({
              entry,
              fileName: name,
              bytes,
              loadedAt: Date.now(),
            });
          }
          toast(
            parsed.sha256Valid && shaMatch
              ? {
                  tone: "success",
                  title: t("firmware.toastLoadedVerified", {
                    version: entry.version,
                  }),
                  body: t("firmware.toastHrLoadedBody"),
                }
              : {
                  tone: "error",
                  title: t("firmware.toastVerificationFailed"),
                  body: t("firmware.toastCatalogMismatch"),
                },
          );
        } else {
          const parsed = await loadBytes(
            new File([bytes], name, { type: "application/octet-stream" }),
            bytes,
            entry,
          );
          if (parsed) {
            const shaMatch =
              !entry.sha256 ||
              parsed.headerSha256.toLowerCase() === entry.sha256.toLowerCase();
            toast(
              parsed.sha256Valid && shaMatch
                ? {
                    tone: "success",
                    title: t("firmware.toastLoadedVerified", {
                      version: entry.version,
                    }),
                    body: t("firmware.toastCatalogMatchBody"),
                  }
                : {
                    tone: "error",
                    title: t("firmware.toastVerificationFailed"),
                    body: t("firmware.toastCatalogMismatch"),
                  },
            );
          }
        }
      }
      window.setTimeout(
        () =>
          flashRef.current?.scrollIntoView({
            behavior: "smooth",
            block: "start",
          }),
        60,
      );
    } catch (e) {
      toast({
        tone: "error",
        title: t("firmware.toastLoadFailed"),
        body:
          e instanceof FirmwareHttpError
            ? t("firmware.errLoadHttp", { status: e.status })
            : errorMessage(e),
      });
    } finally {
      setFetching(null);
    }
  };

  const clearFile = () => {
    setFile(null);
    setPkg(null);
    setData(null);
    setDualSideData(null);
    setCatalogEntry(null);
    setParseError(null);
    setFlash({ phase: "idle" });
    setAckFor(null);
    setTesterAckFor(null);
    setRecoveryText("");
  };

  // Pre-flight checks (in-app flashing is TigerBuilder / Airoha AB1571 TWS only)
  const linked = Boolean(info?.peer);
  // Both buds need a real reading at the threshold: a missing partner is unknown, never a pass.
  const batteryRead =
    info !== null &&
    info.batterySource !== "unavailable" &&
    info.batteryUpdatedAt > 0;
  const batteryLR =
    info !== null && (info.batteryLeft !== null || info.batteryRight !== null);
  const batteryBuds: Array<{ label: string; value: number | null }> = !info
    ? []
    : isMaxHeadset
      ? [{ label: t("common.headset"), value: info.batteryAgent ?? info.batteryLeft }]
      : batteryLR
        ? [
            { label: t("common.left"), value: info.batteryLeft },
            { label: t("common.right"), value: info.batteryRight },
          ]
        : [
            { label: t("common.primary"), value: info.batteryAgent },
            { label: t("common.partner"), value: info.batteryPartner },
          ];
  const atThreshold = (v: number | null) => v !== null && v >= MIN_BATTERY;
  const batteryOk =
    info !== null &&
    batteryRead &&
    (isMaxHeadset
      ? batteryBuds.every((bud) => atThreshold(bud.value))
      : atThreshold(info.batteryAgent) &&
        atThreshold(info.batteryPartner) &&
        batteryBuds.every((bud) => atThreshold(bud.value)));
  const batteryMissing = batteryBuds.filter((bud) => bud.value === null);
  const batteryLow = batteryBuds.filter(
    (bud) => bud.value !== null && bud.value < MIN_BATTERY,
  );
  const batteryReadAt =
    info && info.batteryUpdatedAt > 0
      ? new Date(info.batteryUpdatedAt).toLocaleTimeString([], {
          hour: "2-digit",
          minute: "2-digit",
        })
      : null;
  const batteryLevels = batteryBuds
    .map((bud) =>
      t("firmware.batteryLevel", {
        label: bud.label,
        value: bud.value === null ? t("common.unknown") : `${bud.value}%`,
      }),
    )
    .join(" · ");
  const batteryDetail: ReactNode = !session ? (
    t("firmware.connectFirst")
  ) : !info ? (
    t("firmware.needsTbConnection")
  ) : batteryOk ? (
    batteryReadAt ? (
      t("firmware.batteryReadAt", { levels: batteryLevels, time: batteryReadAt })
    ) : (
      batteryLevels
    )
  ) : (
    <>
      {!batteryRead || batteryMissing.length === batteryBuds.length
        ? t("firmware.batteryNoReading")
        : batteryMissing.length > 0
          ? t("firmware.batteryMissingDetail", {
              levels: batteryLevels,
              buds: batteryMissing
                .map((bud) => bud.label)
                .join(t("firmware.listAnd")),
            })
          : batteryLow.length > 0
            ? t("firmware.batteryLowDetail", {
                levels: batteryLevels,
                buds: batteryLow
                  .map((bud) => bud.label.toLowerCase())
                  .join(t("firmware.listAnd")),
                min: MIN_BATTERY,
              })
            : t("firmware.batteryNeedVerified", { levels: batteryLevels })}{" "}
      {!locked && (
        <button
          type="button"
          className="inline-flex items-center gap-1 font-medium text-teal hover:underline disabled:opacity-60"
          disabled={pending.battery}
          onClick={() => void refreshBattery()}
        >
          {pending.battery ? t("common.reading") : t("firmware.refreshBattery")}
        </button>
      )}
    </>
  );
  const projectMatch = pkg
    ? checkFotaProjectMatch(
        info?.firmwareVersion,
        pkg.version,
        file?.name ?? otaResult?.project ?? null,
        info?.fotaCompany,
        recoveryText,
      )
    : null;
  const projectOk = Boolean(pkg && projectMatch?.ok);
  // The chip family comes from what the earbuds report, then from the project they report.
  // The model card's display label is deliberately not an input (see resolveDeviceChipFamily).
  // The project can also come from the company tag alone (no version string), which only the
  // project check resolves. During a typed recovery the earbuds report no project at all, so
  // the one the user confirmed stands in for it.
  const deviceChipFamily = info
    ? resolveDeviceChipFamily({
        reported: [info.sdkVersion, info.fotaModule, ...info.buildInfo],
        project: deviceProjectForChipCheck({ connectedProject, projectMatch }),
      }).family
    : "unknown";
  const isDeviceAb1562 = deviceChipFamily === "AB1562";
  const chipOk = isPackageChipAccepted({ deviceFamily: deviceChipFamily, isMaxHeadset, pkg });
  // Offered only when the earbuds reported no model at all and the package names one.
  const recoveryToken =
    yfy && projectMatch && !projectMatch.deviceProject
      ? (projectMatch.recoveryToken ?? null)
      : null;
  const recoveryModelName = recoveryToken
    ? (SUPPORTED_MODELS.find((m) => m.yfyProject === recoveryToken)?.name ??
      (catalogEntry && catalogEntry.targetProject === recoveryToken
        ? modelName(catalogEntry.modelId)
        : null))
    : null;
  // Looked up by hash, so a tester build keeps its rules when it is loaded as a local file.
  const testerBuild = testerBuildForSha(pkg?.headerSha256);
  const testerVersions = testerBuild?.tester?.fromVersions.join(" / ") ?? "";
  const testerIsMax =
    testerBuild?.advisories?.some((a) => a === "testerBuildMax" || a === "testerBuildMaxFew") ?? false;
  const testerAckKey = testerAckKeyFor(testerBuild);
  const testerChange = testerVersionChange(testerBuild, info?.firmwareVersion);
  const testerBaseOk = testerBuild
    ? runsTesterBase(testerBuild, info?.firmwareVersion)
    : undefined;
  const testerVersionMessage = !readBaseVersion(info?.firmwareVersion)
    ? t("firmware.gateTesterUnread")
    : testerIsMax
      ? t("firmware.gateTesterVersionMax", {
          version: testerVersions,
          current: readBaseVersion(info?.firmwareVersion) ?? "",
        })
      : t("firmware.gateTesterVersion", { version: testerVersions });
  // A confirmation counts for this connection and these exact files. After a new connection or
  // with another file the boxes are empty again.
  const confirming = confirmationKey(sessionId, pkg?.headerSha256, dualSideData);
  const ack = ackFor === confirming;
  const testerAck = testerAckFor === confirming;
  // Which flasher runs, or why none may: a single image must never stand in for a pair.
  const hostOs = detectHostOs();
  const flashPlan = planYfyFlash({
    deviceProject: projectMatch?.deviceProject ?? connectedProject,
    packageProject: projectMatch?.pkgProject ?? null,
    isMaxHeadset,
    isDeviceAb1562,
    partnerLinked: linked,
    hasLeftRightPair: Boolean(dualSideData),
    fileName: file?.name ?? null,
    pkg,
    packageWithheld: isWithheldFirmwareSha(pkg?.headerSha256),
    testerBaseOk,
    transport: yfy?.kind ?? null,
    hostOs: detectHostOs(),
  });
  const bleOnIos = isBleFlashOnIos({
    transport: yfy?.kind ?? null,
    hostOs,
  });
  const flashPlanMessage = flashPlan.ok
    ? null
    : flashPlan.refusal === "ble-ios"
      ? t("firmware.gateBleIos")
      : flashPlan.refusal === "withheld-build"
      ? t("firmware.gateWithheldBuild")
      : flashPlan.refusal === "tester-other-version"
      ? testerVersionMessage
      : flashPlan.refusal === "side-specific-file"
      ? t(
          flashPlan.side === "right"
            ? "firmware.gateSideSpecificRight"
            : "firmware.gateSideSpecificLeft",
        )
      : flashPlan.refusal === "dual-cup-needs-pair"
        ? t("firmware.gateDualCupNeedsPair")
        : flashPlan.refusal === "dual-cup-needs-partner"
          ? t("firmware.gateDualCupNeedsPartner")
          : t("firmware.gatePairNeedsPartner");
  // H23 .50 outside the vendor's manifest (the verified one-byte iOS 27 fix, or the
  // official file on a .41 unit behind `?tester=h23-50`): layout check passed + explicit opt-in.
  // Versions the manifest lists never need the official override. The package loaded must match
  // the active target.
  const maxOverrideCandidate =
    activeMaxTarget !== null &&
    isOfficialMaxOverrideCandidate(
      {
        testerEnabled: true,
        isMaxHeadset,
        project: connectedProject,
        module: info?.fotaModule,
        firmwareVersion: info?.firmwareVersion,
      },
      activeMaxTarget,
    );
  const guardTarget = pinnedMaxTargetFor(pkg);
  const layoutGuardRequired = requiresMaxLayoutGuard(pkg, info?.firmwareVersion, guardTarget);
  // A tester build can bring its own check. The flasher runs it, there is no card for it.
  const flashGuard = (layoutGuardRequired ? guardTarget : null) ?? testerFlashGuardFor(pkg?.headerSha256);
  const layoutGuardOk =
    !layoutGuardRequired ||
    (maxOverrideCandidate &&
      guardTarget?.id === activeMaxTarget?.id &&
      maxOptIn &&
      Boolean(layoutResult?.ok));
  const shaOk = Boolean(pkg?.sha256Valid);
  const catalogOk =
    !catalogEntry?.sha256 ||
    (pkg
      ? pkg.headerSha256.toLowerCase() === catalogEntry.sha256.toLowerCase()
      : false);
  const packageLoading = Boolean(fetching || otaDownloading || parsing);
  const allOk =
    !packageLoading &&
    Boolean(yfy) &&
    (isMaxHeadset || linked) &&
    batteryOk &&
    chipOk &&
    projectOk &&
    flashPlan.ok &&
    layoutGuardOk &&
    shaOk &&
    catalogOk;

  /**
   * Cancel active FOTA transaction so the next attempt starts clean:
   * - `libfota1562` (AB1561M / AB1562 / AB1563): plain `0x05` `0x1C03 [7, 1, 0xFF, reason]`
   * - `libfota1568` (AB1568 / AB157x): `0x15`-headed `0x1C03 [7, 1 = Single / 3 = TWS, reason]`
   */
  const sendCancel = async (reason: 0 | 1) => {
    if (!yfy || !yfy.race.transport.connected) return;
    try {
      const stopFrame = isDeviceAb1562
        ? buildRaceFrame(
            RACE_CMD.FOTA_STOP,
            new Uint8Array([0x07, 0x01, 0xff, reason]),
          )
        : asFotaFrame(
            buildRaceFrame(
              RACE_CMD.FOTA_STOP,
              new Uint8Array([0x07, isMaxHeadset ? 0x01 : 0x03, reason]),
            ),
          );
      await yfy.race.request(
        stopFrame,
        (f) => f.cmd === RACE_CMD.FOTA_STOP && f.type !== 0x5a,
        3000,
      );
    } catch {
      // best effort — the buds also drop the transaction when they reboot
    }
  };

  const startFlash = async () => {
    if (!yfy || !data || !allOk || !ack || (testerBuild && !testerAck)) return;
    if (identityCheckRunning()) {
      // The iPhone identity check is still reading from the buds. It stops by itself
      // once the lock is on, but the update should not start while it holds the link.
      toast({
        tone: "info",
        title: t("firmware.identityCheckRunningTitle"),
        body: t("firmware.identityCheckRunningBody"),
      });
      return;
    }
    const ctrl = new AbortController();
    abortRef.current = ctrl;
    flashSessionRef.current = yfy.id;
    setFlash({
      phase: "flashing",
      progress: { stage: "preflight", percent: 0, message: t("firmware.statusStarting") },
    });
    let last: FotaProgress | null = null;
    // 865.10 installs reset the Bluetooth name (and some builds the serial);
    // remember them so the Identity tab can offer a one-click restore.
    rememberIdentity(yfy.info.bluetoothName ?? null, yfy.info.serial ?? null);
    // Snapshot the current session without adding any preflight reads. Publish
    // the offer only after a successful firmware commit, never for a chime pack.
    settingsSavedRef.current = false;
    const snapshot = yfy.kind !== "demo" && pkg && !isRofsOnlyFotaPackage(pkg)
      ? capturePreFlashSettings(yfy.info, yfy.settings)
      : null;
    try {
      const flashOpts = {
        signal: ctrl.signal,
        minBatteryPercent: MIN_BATTERY,
        expectedDeviceVersion: yfy.info.firmwareVersion,
        expectedDeviceCompany: yfy.info.fotaCompany,
        fallbackPkgHint: file?.name ?? otaResult?.project ?? null,
        recoveryProjectConfirmation: recoveryText,
        onProgress: (p: FotaProgress) => {
          last = p;
          setFlash((prev) =>
            prev.phase === "flashing" || prev.phase === "committing"
              ? { ...prev, progress: p }
              : prev,
          );
        },
      };
      // The route was fixed by `planYfyFlash`. A refusal never gets here: `allOk` includes
      // `flashPlan.ok`, which is also what lets `flashPlan.route` type-check below.
      const peer = yfy.info.peer;
      if ((layoutGuardRequired || flashGuard) && flashPlan.route !== "single-unit") {
        throw new Error(t("firmware.maxLayoutNeedsTester"));
      }
      // A two-cup headset reports one battery level; earbuds report one per bud.
      const pairBatteries = isMaxHeadset
        ? batteryBuds
        : [
            { label: "Primary", value: yfy.info.batteryAgent },
            { label: "Partner", value: yfy.info.batteryPartner },
          ];
      const { commit } =
        flashPlan.route === "left-right-pair"
          ? await (async () => {
              if (!dualSideData || !peer) {
                throw new Error(t("firmware.gatePairNeedsPartner"));
              }
              // Never guess: writing the left image to the right bud (or the
              // reverse) is not recoverable from the app.
              const sides = assignLeftRightImages(
                await yfy.race.getAudioChannel(1500),
                dualSideData,
              );
              return flashYfy1562TwsFota(
                yfy.race,
                sides.agent,
                sides.partner,
                peer,
                pairBatteries,
                {
                  ...flashOpts,
                  agentLabel: `${sides.agentSide} bud`,
                  partnerLabel: `${sides.partnerSide} bud`,
                  agentSide: sides.agentSide,
                },
              );
            })()
          : flashPlan.route === "single-unit"
            ? await flashSingleFota(
                yfy.race,
                data,
                yfy.info.batteryAgent ?? yfy.info.batteryLeft,
                {
                  ...flashOpts,
                  allowNonAB1571: true,
                  singleProtocol: isDeviceAb1562 || flashGuard ? "ab1562" : "auto",
                  // Read again inside the flasher, after the partition query and before any erase.
                  ...(flashGuard ? { maxLayoutGuard: flashGuard } : {}),
                },
              )
            : flashPlan.route === "same-image-both-buds"
              ? await (async () => {
                  if (!peer) throw new Error(t("firmware.gatePairNeedsPartner"));
                  return flashYfy1562TwsFota(
                    yfy.race,
                    data,
                    data,
                    peer,
                    pairBatteries,
                    flashOpts,
                  );
                })()
              : await flashTwsFota(
                  yfy.race,
                  data,
                  yfy.info.batteryAgent,
                  yfy.info.batteryPartner,
                  flashOpts,
                );
      // Commit & reboot immediately after integrity passes so the earbuds'
      // FOTA transaction never times out waiting for a second manual button click.
      setFlash({
        phase: "committing",
        progress: last ?? {
          stage: "committing",
          percent: 98,
          message: isMaxHeadset
            ? t("firmware.statusCommittingHeadset")
            : t("firmware.statusCommittingBoth"),
        },
      });
      await commit();
      if (testerBuild && yfy.kind !== "demo") rememberTesterInstall(testerBuild.id);
      if (snapshot) {
        settingsSavedRef.current = savePreFlashSettings(snapshot, yfy.info, Date.now(), yfy.id);
      }
      const rofsOnly = isRofsOnlyFotaPackage(pkg);
      const rofsSuffix = rofsOnly ? ` ${t("firmware.statusRofsNote")}` : "";
      setFlash({
        phase: "done",
        after: {
          headset: isMaxHeadset,
          chimePackOnly: rofsOnly,
          settingsSaved: settingsSavedRef.current,
          shownVersion: shownVersionAfterUpdate(pkg?.version),
        },
        progress: {
          stage: "complete",
          percent: 100,
          message:
            t(
              isMaxHeadset
                ? rofsOnly
                  ? "firmware.statusDoneChimeHeadset"
                  : "firmware.statusDoneFirmwareHeadset"
                : rofsOnly
                  ? "firmware.statusDoneChimeBuds"
                  : "firmware.statusDoneFirmwareBuds",
            ) + rofsSuffix,
        },
      });
      toast({
        tone: "success",
        title: rofsOnly
          ? t("firmware.toastChimeInstalled")
          : t("firmware.toastFirmwareInstalled"),
        body: rofsOnly
          ? t("firmware.toastRofsBody")
          : isMaxHeadset
            ? t("firmware.toastHeadsetBody")
            : t("firmware.toastBudsBody"),
      });
    } catch (e) {
      const cancelled = ctrl.signal.aborted;
      await sendCancel(cancelled ? 0 : 1);
      setFlash({
        phase: "error",
        message: cancelled
          ? t("firmware.statusCancelled")
          : errorMessage(e),
        progress: last,
      });
    } finally {
      abortRef.current = null;
    }
  };

  const commitNow = async () => {
    if (flash.phase !== "staged") return;
    const { commit } = flash;
    setFlash({ phase: "committing", progress: flash.progress });
    try {
      await commit();
      if (testerBuild && yfy?.kind !== "demo") rememberTesterInstall(testerBuild.id);
      const rofsOnly = isRofsOnlyFotaPackage(pkg);
      setFlash({
        phase: "done",
        after: {
          headset: isMaxHeadset,
          chimePackOnly: rofsOnly,
          settingsSaved: settingsSavedRef.current,
          shownVersion: shownVersionAfterUpdate(pkg?.version),
        },
        progress: {
          stage: "complete",
          percent: 100,
          message: rofsOnly
            ? t("firmware.statusCommittedChime")
            : t("firmware.statusCommitted"),
        },
      });
      toast({
        tone: "success",
        title: rofsOnly
          ? t("firmware.toastChimeCommitted")
          : t("firmware.toastFirmwareCommitted"),
        body: t("firmware.toastWillReboot"),
      });
    } catch (e) {
      setFlash({
        phase: "error",
        message: errorMessage(e),
        progress: flash.progress,
      });
    }
  };

  const cancelStaged = async () => {
    await sendCancel(0);
    setFlash({ phase: "idle" });
    toast({ tone: "info", title: t("firmware.toastStagedDiscarded") });
  };

  return {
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
  };
}
