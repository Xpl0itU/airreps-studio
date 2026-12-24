import { useCallback, useEffect, useRef, useState, type DragEvent } from "react";
import { rememberHrRaceProbe } from "../hrRaceProbeStore";
import { useI18n } from "../i18n";
import { LocalBridgeTransport, probeLocalBridge } from "../lib/bridge";
import {
  detectFotaSideHint,
  parseFotaPackage,
  type FotaPackageInfo,
  type FotaProgress,
} from "../lib/fota";
import { hrIcForChipCode } from "../lib/hr";
import {
  assessHrBoard,
  buildDemoHrFotaPackage,
  checkHrFotaCompatibility,
  clearHrOtaRecovery,
  DemoHrRaceTransport,
  flashHrTwsFota,
  getBullSuperOtaLookup,
  hrConsentKey,
  hrForeignImagesFromCatalog,
  hrKnownImagesFromCatalog,
  hrProbeBatteryFor,
  isHrBoardCleared,
  loadHrOtaRecovery,
  probeHrRaceChannel,
  restoreHrOtaRecovery,
  saveHrOtaRecovery,
  type HrFotaProbe,
  type HrOtaRecoverySnapshot,
  type HrPackageSource,
} from "../lib/hrFota";
import {
  COMMUNITY_FIRMWARES,
  WITHHELD_FIRMWARES,
  type CommunityFirmwareEntry,
} from "../lib/models";
import {
  checkBullsuperOfficialOta,
  downloadOtaBinary,
  type BullsuperOtaCheckResult,
} from "../lib/otaClient";
import { RaceClient } from "../lib/race";
import {
  checkWebBluetoothSupport,
  checkWebSerialSupport,
  WebBluetoothRaceTransport,
  WebSerialTransport,
} from "../lib/transport";
import { errorMessage, useSession } from "../session";
import { MIN_BATTERY } from "./builds";

const HR_KNOWN_IMAGES = hrKnownImagesFromCatalog(COMMUNITY_FIRMWARES);
// Builds for the other product families, and withheld ones: never flashable from here.
const HR_FOREIGN_IMAGES = hrForeignImagesFromCatalog([
  ...COMMUNITY_FIRMWARES,
  ...WITHHELD_FIRMWARES,
]);

export interface HrCatalogPackage {
  entry: CommunityFirmwareEntry;
  fileName: string;
  bytes: Uint8Array<ArrayBuffer>;
  loadedAt: number;
}

export type PackageMode = "dual" | "unified";

export interface LoadedBin {
  file: File;
  data: Uint8Array;
  pkg: FotaPackageInfo;
  sideHint: "left" | "right" | null;
  /** Decides how the board check treats this package. */
  source: HrPackageSource;
  /** Board profile the vendor lookup was made for (`vendor-lookup` only). */
  lookedUpFor?: string;
}

export type FlashState =
  | { phase: "idle" }
  | { phase: "flashing"; progress: FotaProgress }
  | { phase: "committing"; progress: FotaProgress }
  | { phase: "done"; progress: FotaProgress }
  | { phase: "error"; message: string; progress: FotaProgress | null };

/** Everything the HR (BullSuper) update needs: files, the update channel, gates and the run. */
export function useHrFlasher({
  catalogPackage,
  catalogLoading = false,
  onClearCatalogPackage,
}: {
  catalogLoading?: boolean;
  catalogPackage?: HrCatalogPackage | null;
  onClearCatalogPackage?: () => void;
} = {}) {
  const { session, toast, setFotaLock, patchHrInfo, patchHrSettings, isMacOs } =
    useSession();
  const { t } = useI18n();
  const hr = session?.chipset === "hr" ? session : null;
  const isDemo = hr?.kind === "demo";

  const [mode, setMode] = useState<PackageMode>("dual");
  const [leftBin, setLeftBin] = useState<LoadedBin | null>(null);
  const [rightBin, setRightBin] = useState<LoadedBin | null>(null);
  const [unifiedBin, setUnifiedBin] = useState<LoadedBin | null>(null);
  const [loadedCatalogEntry, setLoadedCatalogEntry] =
    useState<CommunityFirmwareEntry | null>(null);
  const [parseError, setParseError] = useState<string | null>(null);
  const [parsingFile, setParsingFile] = useState(false);

  const [raceClient, setRaceClient] = useState<RaceClient | null>(null);
  const [raceProbe, setRaceProbe] = useState<HrFotaProbe | null>(null);
  const [raceConnecting, setRaceConnecting] = useState<
    "spp" | "ble" | "bridge" | "demo" | null
  >(null);
  const [raceError, setRaceError] = useState<string | null>(null);

  const [ackRaw, setAck] = useState(false);
  // Typed board confirmation for packages the catalog cannot vouch for.
  const [boardConfirmRaw, setBoardConfirm] = useState("");
  // Which selection (mode and exact images) the two values above were given for.
  const [consentFor, setConsentFor] = useState<string | null>(null);
  const [flash, setFlash] = useState<FlashState>({ phase: "idle" });
  const [recovery, setRecovery] = useState<HrOtaRecoverySnapshot | null>(() =>
    loadHrOtaRecovery(),
  );
  const [restoring, setRestoring] = useState(false);
  const [otaChecking, setOtaChecking] = useState(false);
  const [otaResult, setOtaResult] = useState<BullsuperOtaCheckResult | null>(
    null,
  );
  const [otaError, setOtaError] = useState<string | null>(null);
  const [otaDownloading, setOtaDownloading] = useState<{
    label: string;
    loaded: number;
    total: number;
  } | null>(null);

  const openingRef = useRef<AbortController | null>(null);
  const raceClientRef = useRef<RaceClient | null>(null);
  const abortRef = useRef<AbortController | null>(null);
  const leftInputRef = useRef<HTMLInputElement>(null);
  const rightInputRef = useRef<HTMLInputElement>(null);
  const unifiedInputRef = useRef<HTMLInputElement>(null);

  const busy = flash.phase === "flashing" || flash.phase === "committing";
  useEffect(() => {
    setFotaLock(busy);
  }, [busy, setFotaLock]);

  const closeRaceChannel = useCallback(async () => {
    openingRef.current?.abort();
    openingRef.current = null;
    const cur = raceClientRef.current;
    raceClientRef.current = null;
    setRaceClient(null);
    setRaceProbe(null);
    if (cur) {
      try {
        await cur.close();
      } catch {
        // Ignore close errors
      }
    }
  }, []);

  useEffect(() => {
    return () => {
      setFotaLock(false);
      void closeRaceChannel();
    };
  }, [setFotaLock, closeRaceChannel]);

  const [appliedCatalogAt, setAppliedCatalogAt] = useState<number | null>(null);
  const catalogPending = Boolean(catalogPackage && appliedCatalogAt !== catalogPackage.loadedAt);
  const parsing = parsingFile || catalogPending;
  const hrOtaVersion = hr?.info.otaVersion ?? null;
  useEffect(() => {
    if (!catalogPackage || !catalogPending || busy) return;
    let cancelled = false;
    void (async () => {
      setParseError(null);
      setFlash({ phase: "idle" });
      setAck(false);
      setBoardConfirm("");
      try {
        const connectedDeviceType =
          getBullSuperOtaLookup(hrOtaVersion)?.deviceType ?? null;
        if (
          catalogPackage.entry.hrDeviceType &&
          (!connectedDeviceType ||
            connectedDeviceType.toUpperCase() !==
              catalogPackage.entry.hrDeviceType.toUpperCase())
        ) {
          throw new Error(
            `Blocked: ${catalogPackage.entry.version} requires exact HR board profile ${catalogPackage.entry.hrDeviceType}, but your earbuds report ${connectedDeviceType ?? "an unknown profile"}.`,
          );
        }
        const pkg = await parseFotaPackage(catalogPackage.bytes);
        if (
          !pkg.sha256Valid ||
          (catalogPackage.entry.sha256 &&
            pkg.headerSha256.toLowerCase() !==
              catalogPackage.entry.sha256.toLowerCase())
        ) {
          throw new Error(
            "Catalog HR binary failed SHA-256 verification. Do not flash it.",
          );
        }
        if (cancelled) return;
        const file = new File([catalogPackage.bytes], catalogPackage.fileName, {
          type: "application/octet-stream",
        });
        setMode("unified");
        setUnifiedBin({
          file,
          data: catalogPackage.bytes,
          pkg,
          sideHint: detectFotaSideHint(file.name, pkg),
          source: "file",
        });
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
  }, [catalogPackage, catalogPending, busy, hrOtaVersion]);

  if (!hr) return null;

  const serialSupport = checkWebSerialSupport();
  const bleSupport = checkWebBluetoothSupport();
  const otaLookup = getBullSuperOtaLookup(hr.info.otaVersion);

  const checkBullsuperOta = async () => {
    if (!hr.info.otaVersion || busy || otaChecking) return;
    setOtaChecking(true);
    setOtaError(null);
    try {
      const res = await checkBullsuperOfficialOta(hr.info.otaVersion);
      setOtaResult(res);
    } catch (e) {
      setOtaError(errorMessage(e));
    } finally {
      setOtaChecking(false);
    }
  };

  const downloadOfficialBullsuper = async (res: BullsuperOtaCheckResult) => {
    if (busy || otaDownloading || res.files.length === 0) return;
    setParseError(null);
    setFlash({ phase: "idle" });
    setAck(false);
    setBoardConfirm("");
    const parseDownload = async (bytes: Uint8Array<ArrayBuffer>, filename: string) => {
      const loaded: LoadedBin = {
        ...(await parseFile(
          new File([bytes], filename, { type: "application/octet-stream" }),
        )),
        // The vendor's server chose these files for the board profile in the lookup.
        source: "vendor-lookup",
        lookedUpFor: res.deviceType,
      };
      if (!loaded.pkg.sha256Valid) {
        throw new Error(`${filename} failed SHA-256 verification.`);
      }
      return loaded;
    };
    try {
      const leftFile = res.files.find((f) => f.role === "left");
      const rightFile = res.files.find((f) => f.role === "right");
      if (leftFile && rightFile) {
        setOtaDownloading({ label: "Left bud (.bin)", loaded: 0, total: 0 });
        const lBytes = await downloadOtaBinary(leftFile.proxyPath, (loaded, total) =>
          setOtaDownloading({ label: "Left bud (.bin)", loaded, total }),
        );
        setOtaDownloading({ label: "Right bud (.bin)", loaded: 0, total: 0 });
        const rBytes = await downloadOtaBinary(rightFile.proxyPath, (loaded, total) =>
          setOtaDownloading({ label: "Right bud (.bin)", loaded, total }),
        );
        const [lLoaded, rLoaded] = await Promise.all([
          parseDownload(lBytes, leftFile.filename),
          parseDownload(rBytes, rightFile.filename),
        ]);
        setMode("dual");
        setLeftBin(lLoaded);
        setRightBin(rLoaded);
        toast({
          tone: "success",
          title: "Official BullSuper L + R loaded",
          body: `Left v${res.leftVersion ?? "?"} · Right v${res.rightVersion ?? "?"} passed SHA-256 verification.`,
        });
      } else {
        const primary = res.files[0];
        setOtaDownloading({ label: primary.filename, loaded: 0, total: 0 });
        const bytes = await downloadOtaBinary(primary.proxyPath, (loaded, total) =>
          setOtaDownloading({ label: primary.filename, loaded, total }),
        );
        const loaded = await parseDownload(bytes, primary.filename);
        setMode("unified");
        setUnifiedBin(loaded);
        toast({
          tone: "success",
          title: "Official BullSuper package loaded",
          body: `${primary.filename} passed SHA-256 verification.`,
        });
      }
    } catch (e) {
      toast({
        tone: "error",
        title: "BullSuper download failed",
        body: errorMessage(e),
      });
    } finally {
      setOtaDownloading(null);
    }
  };

  const parseFile = async (f: File): Promise<LoadedBin> => {
    const bytes = new Uint8Array(await f.arrayBuffer());
    const pkg = await parseFotaPackage(bytes);
    return {
      file: f,
      data: bytes,
      pkg,
      sideHint: detectFotaSideHint(f.name, pkg),
      source: "file",
    };
  };

  const handleLoadSlot = async (
    slot: "left" | "right" | "unified",
    f: File,
  ) => {
    if (busy) return;
    setParsingFile(true);
    setParseError(null);
    setFlash({ phase: "idle" });
    setAck(false);
    setBoardConfirm("");
    setLoadedCatalogEntry(null);
    onClearCatalogPackage?.();
    try {
      const loaded = await parseFile(f);
      if (slot === "left") setLeftBin(loaded);
      else if (slot === "right") setRightBin(loaded);
      else setUnifiedBin(loaded);
    } catch (e) {
      setParseError(errorMessage(e));
    } finally {
      setParsingFile(false);
    }
  };

  const handleDropSlot =
    (slot: "left" | "right" | "unified") => (e: DragEvent) => {
      e.preventDefault();
      if (busy || parsing) return;
      const files = Array.from(e.dataTransfer.files ?? []);
      if (files.length === 0) return;
      if (slot !== "unified" && files.length >= 2) {
        // Smart auto-assign if user drops both L + R files at once!
        void (async () => {
          setParsingFile(true);
          setParseError(null);
          setAck(false);
          setBoardConfirm("");
          try {
            const [a, b] = await Promise.all([
              parseFile(files[0]),
              parseFile(files[1]),
            ]);
            if (a.sideHint === "right" && b.sideHint === "left") {
              setLeftBin(b);
              setRightBin(a);
            } else {
              setLeftBin(a);
              setRightBin(b);
            }
          } catch (err) {
            setParseError(errorMessage(err));
          } finally {
            setParsingFile(false);
          }
        })();
        return;
      }
      void handleLoadSlot(slot, files[0]);
    };

  const loadDemoPackages = async () => {
    if (busy) return;
    setParsingFile(true);
    setParseError(null);
    try {
      const chip = raceProbe?.chipName || hr.info.chipModel || "AB1562AE";
      const [lBytes, rBytes] = await Promise.all([
        buildDemoHrFotaPackage({
          chip,
          version: "HR_1562AE_V208_L",
          fillByte: 0x4c,
        }),
        buildDemoHrFotaPackage({
          chip,
          version: "HR_1562AE_V208_R",
          fillByte: 0x52,
        }),
      ]);
      const lFile = new File([lBytes], "HR_Demo_V208_L_FotaPackage.bin");
      const rFile = new File([rBytes], "HR_Demo_V208_R_FotaPackage.bin");
      const [lPkg, rPkg] = await Promise.all([
        parseFotaPackage(lBytes),
        parseFotaPackage(rBytes),
      ]);
      setMode("dual");
      setLeftBin({
        file: lFile,
        data: lBytes,
        pkg: lPkg,
        sideHint: "left",
        source: "demo",
      });
      setRightBin({
        file: rFile,
        data: rBytes,
        pkg: rPkg,
        sideHint: "right",
        source: "demo",
      });
      toast({
        tone: "info",
        title: "Demo HR L + R packages loaded",
        body: `${chip} dual-file FOTA packages verified.`,
      });
    } catch (e) {
      setParseError(errorMessage(e));
    } finally {
      setParsingFile(false);
    }
  };

  const openRaceChannel = async (kind: "spp" | "ble" | "bridge" | "demo") => {
    if (busy || raceConnecting) return;
    setRaceConnecting(kind);
    setRaceError(null);
    const closing = closeRaceChannel();
    const opening = new AbortController();
    openingRef.current = opening;
    try {
      await closing;
      if (openingRef.current !== opening) return;
      let client: RaceClient;
      if (kind === "demo" || isDemo) {
        const transport = new DemoHrRaceTransport({
          chipName: hr.info.chipModel || "AB1562AE",
          agentSide: "right",
        });
        client = new RaceClient(transport);
      } else if (kind === "spp") {
        const transport = await WebSerialTransport.connect({ secondary: true });
        client = new RaceClient(transport);
      } else if (kind === "ble") {
        const transport = await WebBluetoothRaceTransport.connect({
          secondary: true,
          signal: opening.signal,
        });
        client = new RaceClient(transport);
      } else {
        const probed = await probeLocalBridge();
        if (openingRef.current !== opening) return;
        const airohaDev = probed.devices.find(
          (d) =>
            d.protocol === "airoha" ||
            (d.mode === "ble" && /airoha/i.test(d.protocol)),
        );
        if (!airohaDev) {
          throw new Error(
            "macOS Bridge is running, but no Airoha RACE channel was found. Make sure both HR earbuds are connected in macOS Bluetooth Settings and out of the case.",
          );
        }
        const transport = await LocalBridgeTransport.connect({
          deviceId: airohaDev.id,
        });
        client = new RaceClient(transport);
      }

      if (openingRef.current !== opening) {
        await client.close();
        return;
      }
      // Unmount must be able to close the channel while the probe is pending.
      raceClientRef.current = client;
      client.transport.onDisconnect(() => {
        if (raceClientRef.current === client) {
          raceClientRef.current = null;
          setRaceClient(null);
          setRaceProbe(null);
        }
      });

      const probe = await probeHrRaceChannel(client, hr.info.chipModel);
      if (raceClientRef.current !== client) return;
      setRaceClient(client);
      setRaceProbe(probe);
      rememberHrRaceProbe(hr.id, probe);
      toast({
        tone: probe.protocol ? "success" : "info",
        title: "Airoha RACE OTA channel ready",
        body: `${probe.chipName ?? hr.info.chipModel} · ${probe.protocol?.toUpperCase() ?? t("hrFota.protocolUnconfirmedShort")} · Agent is ${probe.agentSide ?? "detected"}`,
      });
    } catch (e) {
      if (openingRef.current !== opening) return;
      setRaceError(errorMessage(e));
      setRaceConnecting(null);
      await closeRaceChannel();
    } finally {
      if (openingRef.current === opening) {
        openingRef.current = null;
        setRaceConnecting(null);
      }
    }
  };

  const reprobeRace = async () => {
    if (!raceClient || busy) return;
    setRaceError(null);
    try {
      const probe = await probeHrRaceChannel(raceClient, hr.info.chipModel);
      if (raceClientRef.current !== raceClient) return;
      setRaceProbe(probe);
      rememberHrRaceProbe(hr.id, probe);
    } catch (e) {
      if (raceClientRef.current === raceClient) setRaceError(errorMessage(e));
    }
  };

  // Compatibility checks
  const leftCompat = leftBin
    ? checkHrFotaCompatibility(
        leftBin.pkg,
        hr.info.chipModel,
        raceProbe?.chipName,
      )
    : null;
  const rightCompat = rightBin
    ? checkHrFotaCompatibility(
        rightBin.pkg,
        hr.info.chipModel,
        raceProbe?.chipName,
      )
    : null;
  const unifiedCompat = unifiedBin
    ? checkHrFotaCompatibility(
        unifiedBin.pkg,
        hr.info.chipModel,
        raceProbe?.chipName,
      )
    : null;

  const packagesLoaded =
    mode === "dual" ? Boolean(leftBin && rightBin) : Boolean(unifiedBin);
  const packagesOk =
    mode === "dual"
      ? Boolean(leftCompat?.ok && rightCompat?.ok)
      : Boolean(unifiedCompat?.ok);

  const sideSwapWarning =
    mode === "dual" &&
    ((leftBin?.sideHint === "right" && rightBin?.sideHint !== "right") ||
      (rightBin?.sideHint === "left" && leftBin?.sideHint !== "left"));

  // Same rule as the flasher: a probe reading is only assigned to a side it belongs to.
  const battL = hr.info.batteryLeft ?? hrProbeBatteryFor("left", raceProbe);
  const battR = hr.info.batteryRight ?? hrProbeBatteryFor("right", raceProbe);
  // An unread battery level is not a pass: a bud that dies mid-write is the failure
  // this check exists to prevent, so both levels must be known and high enough.
  const batteryKnown = battL !== null && battR !== null;
  const batteryOk =
    battL !== null &&
    battR !== null &&
    battL >= MIN_BATTERY &&
    battR >= MIN_BATTERY;

  const raceReady = Boolean(raceClient && raceProbe);
  const peerLinked = Boolean(raceProbe?.peer);
  const sideOk = mode === "unified" || Boolean(raceProbe?.agentSide);

  // Board check: is this package known to be for the connected board?
  const activeBins: LoadedBin[] =
    mode === "dual"
      ? leftBin && rightBin
        ? [leftBin, rightBin]
        : []
      : unifiedBin
        ? [unifiedBin]
        : [];
  // The typed confirmation and the risk acknowledgement count for one selection only.
  // Switching between a single image and a pair, or changing an image, voids both, so a
  // confirmation given for one package can never clear a different one.
  const selectionKey = hrConsentKey(
    mode,
    activeBins.map((b) => b.pkg.headerSha256),
  );
  const consentCurrent = consentFor === selectionKey;
  const boardConfirm = consentCurrent ? boardConfirmRaw : "";
  const ack = consentCurrent && ackRaw;
  const connectedDeviceType = otaLookup?.deviceType ?? null;
  const boardSource: HrPackageSource =
    isDemo && activeBins.every((b) => b.source === "demo")
      ? "demo"
      : connectedDeviceType !== null &&
          activeBins.every(
            (b) =>
              b.source === "vendor-lookup" &&
              b.lookedUpFor?.toUpperCase() === connectedDeviceType.toUpperCase(),
          )
        ? "vendor-lookup"
        : "file";
  const boardGate = {
    connectedDeviceType,
    knownImages: HR_KNOWN_IMAGES,
    foreignImages: HR_FOREIGN_IMAGES,
    source: boardSource,
  };
  const boardVerdict =
    activeBins.length > 0
      ? assessHrBoard(
          activeBins.map((b) => b.pkg),
          boardGate,
        )
      : null;
  const boardOk = Boolean(
    boardVerdict && isHrBoardCleared(boardVerdict, boardConfirm),
  );

  const packageLoading = catalogLoading || Boolean(otaDownloading) || parsing;
  // AB1563 (or a chip Studio cannot map) takes updates in a way Studio has not confirmed:
  // flashing stays off. Before the RACE probe, the AT+CB chip code already tells for AB1563.
  const fotaUnconfirmed = raceProbe
    ? raceProbe.protocol === null
    : /AB1563/i.test(hrIcForChipCode(hr.info.chipCode) ?? hr.info.chipModel ?? "");
  const allOk =
    !busy && !packageLoading && !fotaUnconfirmed &&
    packagesLoaded && packagesOk && raceReady && peerLinked && sideOk &&
    batteryOk && boardOk;

  const startFlash = async () => {
    if (!allOk || !ack || !raceClient || !raceProbe) return;
    const ctrl = new AbortController();
    abortRef.current = ctrl;
    setFlash({
      phase: "flashing",
      progress: {
        stage: "preflight",
        percent: 0,
        message: "Saving HR identity backup & starting FOTA…",
      },
    });

    // Save BullSuper RecoverBean identity snapshot before flashing!
    const snap = saveHrOtaRecovery(hr.info, hr.settings);
    setRecovery(snap);

    try {
      const input =
        mode === "dual"
          ? {
              mode: "dual" as const,
              leftData: leftBin!.data,
              rightData: rightBin!.data,
            }
          : { mode: "unified" as const, data: unifiedBin!.data };

      const { commit } = await flashHrTwsFota(
        raceClient,
        input,
        battL,
        battR,
        {
          signal: ctrl.signal,
          minBatteryPercent: MIN_BATTERY,
          hrChipModel: hr.info.chipModel,
          probe: raceProbe,
          boardGate: { ...boardGate, confirmation: boardConfirm },
          onProgress: (p) => {
            setFlash((prev) =>
              prev.phase === "committing"
                ? { phase: "committing", progress: p }
                : { phase: "flashing", progress: p },
            );
          },
        },
      );

      // Auto-commit & reboot immediately once both buds pass SHA-256 integrity
      setFlash({
        phase: "committing",
        progress: {
          stage: "committing",
          percent: 99,
          message:
            "Verified on both HR buds — committing and rebooting automatically…",
        },
      });
      await commit();
      setFlash({
        phase: "done",
        progress: {
          stage: "complete",
          percent: 100,
          message:
            "Both HR earbuds rebooted into the new firmware. Reconnect to verify version or restore your saved name/serials if reset.",
        },
      });
      toast({
        tone: "success",
        title: "HR firmware update complete",
        body: "Both earbuds verified & rebooted.",
      });
    } catch (e) {
      setFlash((prev) => ({
        phase: "error",
        message: errorMessage(e),
        progress: "progress" in prev ? prev.progress : null,
      }));
    } finally {
      abortRef.current = null;
    }
  };

  const handleRestoreRecovery = async () => {
    if (!recovery || restoring) return;
    setRestoring(true);
    try {
      const { restored } = await restoreHrOtaRecovery(hr.hr, recovery);
      patchHrInfo({
        ...(recovery.btName ? { bluetoothName: recovery.btName } : {}),
        ...(recovery.serial ? { serial: recovery.serial } : {}),
        ...(recovery.serialLeft ? { serialLeft: recovery.serialLeft } : {}),
        ...(recovery.serialRight ? { serialRight: recovery.serialRight } : {}),
      });
      patchHrSettings({
        ...(recovery.iconId !== null ? { iconId: recovery.iconId } : {}),
        ...(recovery.eqEnable !== null ? { eqEnable: recovery.eqEnable } : {}),
      });
      clearHrOtaRecovery();
      setRecovery(null);
      toast({
        tone: "success",
        title: "HR settings restored",
        body: restored.length
          ? `Restored ${restored.join(", ")}.`
          : "No fields needed restoring.",
      });
    } catch (e) {
      toast({
        tone: "error",
        title: "Restore failed",
        body: errorMessage(e),
      });
    } finally {
      setRestoring(false);
    }
  };

  return {
    abortRef,
    ack,
    allOk,
    battL,
    battR,
    batteryKnown,
    batteryOk,
    bleSupport,
    boardConfirm,
    boardOk,
    boardVerdict,
    busy,
    checkBullsuperOta,
    closeRaceChannel,
    connectedDeviceType,
    consentCurrent,
    downloadOfficialBullsuper,
    flash,
    fotaUnconfirmed,
    handleDropSlot,
    handleLoadSlot,
    handleRestoreRecovery,
    hr,
    isDemo,
    isMacOs,
    leftBin,
    leftCompat,
    leftInputRef,
    loadDemoPackages,
    loadedCatalogEntry,
    mode,
    openRaceChannel,
    otaChecking,
    otaDownloading,
    otaError,
    otaLookup,
    otaResult,
    packageLoading,
    packagesLoaded,
    packagesOk,
    parseError,
    parsing,
    peerLinked,
    raceConnecting,
    raceError,
    raceProbe,
    raceReady,
    recovery,
    reprobeRace,
    restoring,
    rightBin,
    rightCompat,
    rightInputRef,
    selectionKey,
    serialSupport,
    setAck,
    setBoardConfirm,
    setConsentFor,
    setFlash,
    setLeftBin,
    setLoadedCatalogEntry,
    setMode,
    setRecovery,
    setRightBin,
    setUnifiedBin,
    sideSwapWarning,
    startFlash,
    toast,
    unifiedBin,
    unifiedCompat,
    unifiedInputRef,
  };
}
