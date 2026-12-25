import { useEffect, useRef, useState } from "react";
import { hrIcForChipCode } from "../lib/hr";
import { useI18n } from "../i18n";
import {
  detectFotaSideHint,
  parseFotaPackage,
  type FotaPackageInfo,
  type FotaProgress,
} from "../lib/fota";
import { installUpdate, nothingInstalled } from "../lib/afterUpdate";
import { canContinueLater } from "../lib/fotaResume";
import {
  assessHrBoard,
  buildDemoHrFotaPackage,
  checkHrFotaCompatibility,
  flashHrTwsFota,
  getBullSuperOtaLookup,
  hrConsentKey,
  hrForeignImagesFromCatalog,
  hrKnownImagesFromCatalog,
  hrProbeBatteryFor,
  isHrBoardCleared,
  type HrPackageSource,
} from "../lib/hrFota";
import {
  COMMUNITY_FIRMWARES,
  WITHHELD_FIRMWARES,
  type CommunityFirmwareEntry,
} from "../lib/models";
import { checkBullsuperOfficialOta, downloadOtaBinary, type BullsuperOtaCheckResult } from "../lib/otaClient";
import { StudioError, textOf } from "../lib/say";
import { useSession } from "../session";
import { bringsNewSounds } from "./benefits";
import { MIN_BATTERY, shortVersion } from "./builds";
import { fitsPair } from "./compatible";
import { fetchWithProgress } from "./download";
import type { Confirmation, FlashCheck, Flasher, Loading } from "./flasher";
import { airohaProgress, airohaWroteSomething } from "./progress";
import { beginRun } from "./run";
import { runDevice } from "./runDevice";
import { useHrChannel } from "./useHrChannel";
import { useMakerServer } from "./useMakerServer";

const HR_KNOWN_IMAGES = hrKnownImagesFromCatalog(COMMUNITY_FIRMWARES);
// Builds for the other product families, and withheld ones: never flashable from here.
const HR_FOREIGN_IMAGES = hrForeignImagesFromCatalog([
  ...COMMUNITY_FIRMWARES,
  ...WITHHELD_FIRMWARES,
]);

/** One file per earbud, or one file for both. */
export type HrFileMode = "dual" | "unified";
export type HrSlot = "left" | "right" | "unified";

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

interface HrFiles {
  mode: HrFileMode;
  left: LoadedBin | null;
  right: LoadedBin | null;
  unified: LoadedBin | null;
  entry: CommunityFirmwareEntry | null;
}

const NO_FILES: HrFiles = { mode: "unified", left: null, right: null, unified: null, entry: null };

async function readBin(
  name: string,
  data: Uint8Array<ArrayBuffer>,
  source: HrPackageSource,
  lookedUpFor?: string,
): Promise<LoadedBin> {
  const pkg = await parseFotaPackage(data);
  return {
    file: new File([data], name, { type: "application/octet-stream" }),
    data,
    pkg,
    sideHint: detectFotaSideHint(name, pkg),
    source,
    lookedUpFor,
  };
}

const readFile = async (f: File) => readBin(f.name, new Uint8Array(await f.arrayBuffer()), "file");

/** Everything the HR (BullSuper) update needs: files, the update channel, gates and the run. */
export function useHrFlasher() {
  const { session, fotaLock, setFotaLock, expectRestart, refreshBattery, pending } = useSession();
  const { t } = useI18n();
  const hr = session?.chipset === "hr" ? session : null;
  const isDemo = hr?.kind === "demo";
  const [files, setFiles] = useState<HrFiles>(NO_FILES);
  const [loading, setLoading] = useState<Loading | null>(null);
  const [problem, setProblem] = useState<string | null>(null);
  const [ackRaw, setAck] = useState(false);
  // Typed board confirmation for packages the catalog cannot vouch for.
  const [boardConfirmRaw, setBoardConfirm] = useState("");
  // Which selection (mode and exact images) the two values above were given for.
  const [consentFor, setConsentFor] = useState<string | null>(null);
  /** Goes up with every choice, so a slow download never replaces a newer one. */
  const choice = useRef(0);
  const channel = useHrChannel(hr);
  const { client: raceClient, probe: raceProbe } = channel;
  const { mode, left: leftBin, right: rightBin, unified: unifiedBin, entry: catalogEntry } = files;

  const resetConsent = () => {
    setAck(false);
    setBoardConfirm("");
    setConsentFor(null);
  };

  const forget = () => {
    choice.current++;
    setFiles(NO_FILES);
    setLoading(null);
    setProblem(null);
    resetConsent();
  };

  const sessionId = session?.id ?? null;
  useEffect(() => {
    // The files stay for the next try. What was agreed to counted for that connection only.
    resetConsent();
    if (session && (session.chipset !== "hr" || (catalogEntry && !fitsPair(session, catalogEntry)))) forget();
    // eslint-disable-next-line react-hooks/exhaustive-deps
  }, [sessionId]);

  /** Runs one load. Returns false when it failed or something else was chosen meanwhile. */
  const load = async (
    entryId: string | null,
    fetchFiles: (onProgress: (loaded: number, total: number) => void) => Promise<HrFiles>,
  ): Promise<boolean> => {
    if (fotaLock) return false;
    const mine = ++choice.current;
    setProblem(null);
    resetConsent();
    setLoading({ entryId, percent: null });
    try {
      const next = await fetchFiles((done, total) => {
        if (choice.current === mine && total > 0) {
          setLoading({ entryId, percent: Math.round((done / total) * 100) });
        }
      });
      if (choice.current !== mine) return false;
      setFiles(next);
      return true;
    } catch (e) {
      if (choice.current === mine) setProblem(textOf(t, e));
      return false;
    } finally {
      if (choice.current === mine) setLoading(null);
    }
  };

  const loadBuild = async (entry: CommunityFirmwareEntry): Promise<boolean> => {
    forget();
    if (!fitsPair(session, entry)) {
      setProblem(t("fw.problem.otherModel"));
      return false;
    }
    return load(entry.id, async (onProgress) => {
      const url = entry.bundledUrl ?? "";
      const name = url.split("?")[0].split("/").pop() || `${entry.version}.bin`;
      const bin = await readBin(name, await fetchWithProgress(url, onProgress), "file");
      if (
        !bin.pkg.sha256Valid ||
        (entry.sha256 && bin.pkg.headerSha256.toLowerCase() !== entry.sha256.toLowerCase())
      ) {
        throw new StudioError("fw.problem.damaged");
      }
      return { ...NO_FILES, unified: bin, entry };
    });
  };

  const loadSlot = (slot: HrSlot, file: File): Promise<boolean> =>
    load(null, async () => {
      const bin = await readFile(file);
      return slot === "unified"
        ? { ...files, mode: "unified", unified: bin, entry: null }
        : { ...files, mode: "dual", [slot]: bin, entry: null };
    });

  /** Two files at once are a left and a right one; one alone goes where the mode says. */
  const loadFiles = (picked: File[]): Promise<boolean> => {
    if (picked.length < 2) return loadSlot(mode === "unified" ? "unified" : leftBin ? "right" : "left", picked[0]);
    return load(null, async () => {
      const [a, b] = await Promise.all([readFile(picked[0]), readFile(picked[1])]);
      const swapped = a.sideHint === "right" && b.sideHint === "left";
      return { ...NO_FILES, mode: "dual", left: swapped ? b : a, right: swapped ? a : b };
    });
  };

  const loadDemo = (): Promise<boolean> =>
    load(null, async () => {
      const chip = raceProbe?.chipName || hr?.info.chipModel || "AB1562AE";
      const side = async (letter: "L" | "R", fillByte: number) =>
        readBin(
          `HR_Demo_V208_${letter}_FotaPackage.bin`,
          await buildDemoHrFotaPackage({ chip, version: `HR_1562AE_V208_${letter}`, fillByte }),
          "demo",
        );
      return { ...NO_FILES, mode: "dual", left: await side("L", 0x4c), right: await side("R", 0x52) };
    });

  const otaVersion = hr?.info.otaVersion;
  const otaLookup = getBullSuperOtaLookup(otaVersion);
  const maker = useMakerServer<BullsuperOtaCheckResult>({
    name: "BullSuper",
    sessionId,
    ask: otaVersion && otaLookup ? () => checkBullsuperOfficialOta(otaVersion) : null,
    read: (r) => ({
      version:
        r.leftVersion === null && r.rightVersion === null
          ? null
          : r.leftVersion === r.rightVersion
            ? `${r.leftVersion}`
            : `L ${r.leftVersion ?? "?"} · R ${r.rightVersion ?? "?"}`,
      isNewer: r.isUpdateAvailable,
      notes: r.remark ?? null,
      fileNames: r.files.map((f) => f.filename),
      blocked: null,
    }),
    fetchFiles: (r, onProgress) =>
      load(null, async (report) => {
        // The vendor's server chose these files for the board profile in the lookup.
        const fetchBin = async (file: BullsuperOtaCheckResult["files"][number], from: number, parts: number) => {
          const bytes = await downloadOtaBinary(file.proxyPath, (done, total) => {
            onProgress(from * total + done, total * parts);
            report(from * total + done, total * parts);
          });
          const bin = await readBin(file.filename, bytes, "vendor-lookup", r.deviceType);
          if (!bin.pkg.sha256Valid) throw new StudioError("fw.problem.damaged");
          return bin;
        };
        const leftFile = r.files.find((f) => f.role === "left");
        const rightFile = r.files.find((f) => f.role === "right");
        if (leftFile && rightFile) {
          return {
            ...NO_FILES,
            mode: "dual",
            left: await fetchBin(leftFile, 0, 2),
            right: await fetchBin(rightFile, 1, 2),
          };
        }
        if (!r.files[0]) throw new StudioError("fw.problem.noMakerFile");
        return { ...NO_FILES, unified: await fetchBin(r.files[0], 0, 1) };
      }),
  });

  if (!hr) return null;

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

  const packageLoading = loading !== null;
  // AB1563 (or a chip Studio cannot map) takes updates in a way Studio has not confirmed:
  // flashing stays off. Before the RACE probe, the AT+CB chip code already tells for AB1563.
  const fotaUnconfirmed = raceProbe
    ? raceProbe.protocol === null
    : /AB1563/i.test(hrIcForChipCode(hr.info.chipCode) ?? hr.info.chipModel ?? "");
  const allOk =
    !fotaLock && !packageLoading && !fotaUnconfirmed &&
    packagesLoaded && packagesOk && raceReady && peerLinked && sideOk &&
    batteryOk && boardOk;
  const canInstall = allOk && ack;

  const name = catalogEntry ? shortVersion(catalogEntry.version) : (activeBins[0]?.file.name ?? "");

  const install = async () => {
    if (!allOk || !ack || !raceClient || !raceProbe) return;
    const run = beginRun({
      family: "hr",
      build: {
        name,
        entryId: catalogEntry?.id ?? null,
        sha256: activeBins[0].pkg.headerSha256,
        soundsOnly: false,
        newSounds: bringsNewSounds(catalogEntry?.benefits),
        tester: Boolean(catalogEntry?.tester),
      },
      ...runDevice(hr, "pair"),
    });
    let last: FotaProgress | null = null;
    let committing = false;
    setFotaLock(true);
    try {
      const input =
        mode === "dual"
          ? {
              mode: "dual" as const,
              leftData: leftBin!.data,
              rightData: rightBin!.data,
            }
          : { mode: "unified" as const, data: unifiedBin!.data };
      const { commit } = await flashHrTwsFota(raceClient, input, battL, battR, {
        signal: run.signal,
        minBatteryPercent: MIN_BATTERY,
        hrChipModel: hr.info.chipModel,
        probe: raceProbe,
        boardGate: { ...boardGate, confirmation: boardConfirm },
        onProgress: (p) => {
          last = p;
          run.report(airohaProgress(p));
        },
      });
      // Stop was pressed while the last comparison ran.
      if (run.signal.aborted) throw new StudioError("firmware.statusCancelled");
      // Install immediately once both earbuds hold the whole file: they do not wait long.
      committing = true;
      run.installing();
      expectRestart({ build: name });
      const { outcome } = await installUpdate(hr, commit);
      run.finish({
        // This board reports a version that no file names.
        expected: null,
        restartConfirmed: outcome === "acknowledged",
        settings: { kept: false, snapshot: null },
      });
      // Real earbuds drop both connections when they restart. The demo ones have to be told.
      if (isDemo) await hr.hr.transport.close();
    } catch (error) {
      expectRestart(null);
      const maybeInstalled = committing && !nothingInstalled(error);
      run.fail({
        error,
        stopped: run.signal.aborted,
        aftermath: maybeInstalled ? "unknown" : airohaWroteSomething(last) ? "old-version-runs" : "nothing-written",
        canContinue: !maybeInstalled && canContinueLater(last),
      });
    } finally {
      setFotaLock(false);
    }
  };

  const waitingFor = (ready: boolean, ok: boolean) => (!ready ? "waiting" : ok ? "ok" : "failed");
  /** Otherwise it is no firmware, or damaged, and nothing it says about itself can be believed. */
  const filesWhole = activeBins.every((b) => b.pkg.sha256Valid);
  const compatReason = (mode === "dual" ? [leftCompat, rightCompat] : [unifiedCompat]).find((c) => c && !c.ok)?.reason;
  const level = (v: number | null) => (v === null ? t("common.unknown") : `${v}%`);
  const batteryLevels = [
    t("firmware.batteryLevel", { label: t("common.left"), value: level(battL) }),
    t("firmware.batteryLevel", { label: t("common.right"), value: level(battR) }),
  ].join(" · ");
  const boardDetail = !boardVerdict
    ? undefined
    : boardVerdict.status === "blocked"
      ? t(
          boardVerdict.kind === "not-hr"
            ? "hrFota.boardNotHr"
            : boardVerdict.kind === "other-family"
              ? "hrFota.boardOtherFamily"
              : "hrFota.boardTwoBoards",
        )
      : boardVerdict.status === "needs-confirmation"
        ? boardOk
          ? t("hrFota.boardConfirmedByYou", { token: boardVerdict.token })
          : t("hrFota.boardNeedsConfirm")
        : undefined;

  const checks: FlashCheck[] = [
    {
      id: "buds",
      title: t("fw.check.buds"),
      state: waitingFor(raceReady, peerLinked),
      detail: raceReady && !peerLinked ? t("fw.check.oneBud") : undefined,
    },
    {
      id: "battery",
      title: t("fw.check.battery", { min: MIN_BATTERY }),
      state: batteryOk ? "ok" : raceReady || batteryKnown ? "failed" : "waiting",
      detail: batteryKnown
        ? batteryOk
          ? batteryLevels
          : t("fw.check.batteryLow", { levels: batteryLevels, min: MIN_BATTERY })
        : battL !== null || battR !== null
          ? t("fw.check.batteryOneMissing", { levels: batteryLevels, min: MIN_BATTERY })
          : t("fw.check.batteryUnread"),
    },
    {
      id: "model",
      title: t("fw.check.model"),
      state: waitingFor(packagesLoaded && filesWhole, packagesOk && boardOk),
      detail: !packagesLoaded
        ? activeBins.length === 0 && (leftBin || rightBin) && mode === "dual"
          ? t("hrFota.chooseBothBins")
          : undefined
        : !filesWhole
          ? undefined
          : packagesOk
            ? boardDetail
            : t("firmware.projectMismatch"),
      tech: packagesLoaded && !packagesOk ? compatReason : undefined,
    },
    {
      id: "file",
      title: t("fw.check.file"),
      state: waitingFor(packagesLoaded, filesWhole),
      // Files from the catalog and from the maker are refused before they get here.
      detail: packagesLoaded && !filesWhole ? t("fw.check.notFirmware") : undefined,
    },
  ];
  if (mode === "dual") {
    checks.push({
      id: "sides",
      title: t("hrFota.checkSides"),
      state: waitingFor(raceReady, Boolean(raceProbe?.agentSide)),
      detail: raceReady && !raceProbe?.agentSide ? t("hrFota.sidesBlocked") : undefined,
    });
  }
  if (fotaUnconfirmed) {
    checks.push({
      id: "support",
      title: t("fw.check.supported"),
      state: "failed",
      detail: t("hrFota.protocolUnconfirmed"),
    });
  }

  const confirmations: Confirmation[] = [
    {
      id: "risk",
      text: t("hrFota.ackBody"),
      checked: ack,
      disabled: fotaLock || packageLoading || !packagesLoaded,
      onChange: (on) => {
        // Anything typed for an earlier selection does not carry over.
        if (!consentCurrent) setBoardConfirm("");
        setAck(on);
        setConsentFor(selectionKey);
      },
    },
  ];

  const flasher: Flasher = {
    family: "hr",
    chosen:
      activeBins.length > 0
        ? {
            name,
            entry: catalogEntry,
            fileNames: activeBins.map((b) => b.file.name),
            size: activeBins.reduce((sum, b) => sum + b.file.size, 0),
            sha256: activeBins[0].pkg.headerSha256,
          }
        : null,
    loading,
    problem,
    checks,
    confirmations,
    canInstall,
    install,
    loadBuild,
    loadFiles,
    forget,
    recheck: raceReady
      ? () => {
          void refreshBattery();
          void channel.probeAgain();
        }
      : null,
    rechecking: channel.probing || Boolean(pending.battery),
    files: { accept: ".bin,application/octet-stream", leftAndRight: true, demo: isDemo ? loadDemo : null },
    maker: otaLookup ? maker : null,
  };

  return {
    flasher,
    isDemo,
    channel,
    channelReady: raceReady,
    fotaUnconfirmed,
    slots: {
      mode,
      left: leftBin,
      right: rightBin,
      unified: unifiedBin,
      looksSwapped: sideSwapWarning,
      setMode: (next: HrFileMode) => setFiles((f) => ({ ...f, mode: next })),
      swap: () => setFiles((f) => ({ ...f, left: f.right, right: f.left })),
      load: loadSlot,
    },
    /** The question to answer by typing, when nothing links this file to these earbuds. */
    board:
      filesWhole && boardVerdict?.status === "needs-confirmation"
        ? {
            verdict: boardVerdict,
            typed: boardConfirm,
            type: (text: string) => {
              setBoardConfirm(text);
              setAck(false);
              setConsentFor(selectionKey);
            },
          }
        : null,
  };
}

export type HrFlasher = NonNullable<ReturnType<typeof useHrFlasher>>;
