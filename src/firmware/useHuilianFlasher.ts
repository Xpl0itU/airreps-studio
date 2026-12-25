import { useCallback, useEffect, useRef, useState } from "react";
import { useI18n } from "../i18n";
import {
  buildDemoHuilianUpPackage,
  checkHuilianOtaPreflight,
  checkHuilianSafetyGates,
  flashHuilianOta,
  HUILIAN_FINISH_BATTERY_PERCENT,
  HUILIAN_MIN_BATTERY_PERCENT,
  HUILIAN_OTA_SIDE,
  isHuilianVersionDateOk,
  parseHuilianUpPackage,
  readHuilianLivePartitionTable,
  type HuilianEarbud,
  type HuilianLivePartitionTable,
  type HuilianOtaPreflightResult,
  type HuilianOtaProgress,
  type HuilianUpPackageInfo,
} from "../lib/huilianFota";
import type { HuilianDemoTransport } from "../lib/demo/huilian";
import type { CommunityFirmwareEntry } from "../lib/models";
import { checkStarfunOfficialOta, downloadOtaBinary, type StarfunOtaCheckResult } from "../lib/otaClient";
import { StudioError, textKey, textOf } from "../lib/say";
import { useSession } from "../session";
import { withGap } from "../util";
import { bringsNewSounds } from "./benefits";
import { buildLabel } from "./builds";
import { fitsPair } from "./compatible";
import { fetchWithProgress } from "./download";
import type { Confirmation, FlashCheck, Flasher, Loading } from "./flasher";
import { forgetTuning, keepTuning, keptTuning } from "./earbudTuning";
import { beginRun, currentRun, STEP, type RunProgress, type Step, type WhichEarbud } from "./run";
import { runDevice } from "./runDevice";
import {
  clearHalfDone,
  isSamePair,
  nextEarbud,
  pairId,
  rememberHalfDone,
  stateFor,
  useHalfDone,
  whenWritten,
  whileWriting,
  type PairState,
  type Side,
} from "./secondEarbud";
import { useMakerServer } from "./useMakerServer";

interface UpPackage {
  file: File;
  pkg: HuilianUpPackageInfo;
  entry: CommunityFirmwareEntry | null;
}

const STEP_OF: Record<HuilianOtaProgress["stage"], Step> = {
  preflight: STEP.check,
  "enter-ota": STEP.prepare,
  prepare: STEP.prepare,
  metadata: STEP.prepare,
  transfer: STEP.copy,
  verify: STEP.compare,
  reboot: STEP.restart,
  complete: STEP.restart,
};

/** Not every earbud says which one it is. The engine then only knows the one that is connected. */
const whichOf = (earbud: HuilianEarbud = "connected"): WhichEarbud => (earbud === "connected" ? "one" : earbud);
const earbudOf = (which: WhichEarbud | null): HuilianEarbud | null => (which === "one" ? "connected" : which);

const huilianProgress = (p: HuilianOtaProgress): RunProgress => ({
  step: STEP_OF[p.stage],
  percent: p.percent,
  side: p.earbud === "connected" ? undefined : p.earbud,
  ...(p.stage === "transfer" ? { done: p.chunksSent, total: p.chunksTotal } : {}),
  report: p,
});

/** Everything the Huilian update needs: the file, the live checks, the gates and the run. */
export function useHuilianFlasher() {
  const { session, fotaLock, setFotaLock, expectRestart, patchHlInfo } = useSession();
  const { t } = useI18n();
  const huilian = session?.chipset === "huilian" ? session : null;
  const [loaded, setLoaded] = useState<UpPackage | null>(null);
  const [loading, setLoading] = useState<Loading | null>(null);
  const [problem, setProblem] = useState<string | null>(null);
  const [ack, setAck] = useState(false);
  // The owner agreed to lose the sound tuning that is on the earbuds.
  const [dropTuning, setDropTuning] = useState(false);
  const [preflight, setPreflight] = useState<HuilianOtaPreflightResult | null>(null);
  const [liveTable, setLiveTable] = useState<HuilianLivePartitionTable | null>(null);
  const [liveTableError, setLiveTableError] = useState<string | null>(null);
  const [checkingPreflight, setCheckingPreflight] = useState(false);
  const [preflightError, setPreflightError] = useState<string | null>(null);
  /** The owner wants an earbud updated once more although it has this file. */
  const [again, setAgain] = useState(false);
  /** It waits for an update because Studio said so on this connection, and wrote nothing since. */
  const [onlyAsked, setOnlyAsked] = useState(false);
  /** The earbud that answered is not one of those whose tuning was read before. */
  const [noCopy, setNoCopy] = useState(false);
  /** Goes up with every choice, so a slow download never replaces a newer one. */
  const choice = useRef(0);
  const halfDone = useHalfDone();
  const pkg = loaded?.pkg ?? null;
  const catalogEntry = loaded?.entry ?? null;

  const sessionId = huilian?.id ?? null;
  const connectedId = useRef(sessionId);
  connectedId.current = sessionId;
  const runPreflightCheck = useCallback(async () => {
    if (!huilian || fotaLock) return;
    // An answer that comes late says nothing about the earbuds that are connected by then.
    const gone = () => connectedId.current !== huilian.id;
    setCheckingPreflight(true);
    setPreflightError(null);
    setLiveTableError(null);
    try {
      const res = await checkHuilianOtaPreflight(huilian.hl, {
        minBatteryPercent: HUILIAN_MIN_BATTERY_PERCENT,
      });
      if (gone()) return;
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
        if (gone()) return;
        setLiveTable(table);
        setLiveTableError(null);
      } catch (e) {
        if (gone()) return;
        setLiveTable(null);
        setLiveTableError(textOf(t, e));
      }
    } catch (e) {
      if (!gone()) setPreflightError(textOf(t, e));
    } finally {
      if (!gone()) setCheckingPreflight(false);
    }
  }, [huilian, fotaLock, patchHlInfo, t]);

  useEffect(() => {
    setLiveTable(null);
    setLiveTableError(null);
    setPreflightError(null);
    setPreflight(null);
    setCheckingPreflight(false);
    // What was agreed to counted for that connection only.
    setAck(false);
    setDropTuning(false);
    setAgain(false);
    setOnlyAsked(false);
    setNoCopy(false);
    if (session && (!huilian || (catalogEntry && !fitsPair(session, catalogEntry)))) forget();
    if (huilian) void runPreflightCheck();
    // Only auto-run once per Huilian connection
    // eslint-disable-next-line react-hooks/exhaustive-deps
  }, [sessionId]);

  const forget = () => {
    choice.current++;
    setLoaded(null);
    setLoading(null);
    setProblem(null);
    setAck(false);
    setDropTuning(false);
    setAgain(false);
  };

  /** Runs one load. Whatever was chosen before is gone, and a newer choice wins. */
  const load = async (
    entry: CommunityFirmwareEntry | null,
    fetchFile: (onProgress: (loaded: number, total: number) => void) => Promise<File>,
  ): Promise<boolean> => {
    if (fotaLock) return false;
    forget();
    const mine = choice.current;
    const entryId = entry?.id ?? null;
    setLoading({ entryId, percent: null });
    try {
      const file = await fetchFile((done, total) => {
        if (choice.current === mine && total > 0) {
          setLoading({ entryId, percent: Math.round((done / total) * 100) });
        }
      });
      const parsed = await parseHuilianUpPackage(new Uint8Array(await file.arrayBuffer()));
      if (entry?.sha256 && parsed.sha256.toLowerCase() !== entry.sha256.toLowerCase()) {
        throw new StudioError("fw.problem.damaged");
      }
      if (choice.current !== mine) return false;
      setLoaded({ file, pkg: parsed, entry });
      return true;
    } catch (e) {
      if (choice.current === mine) setProblem(textOf(t, e));
      return false;
    } finally {
      if (choice.current === mine) setLoading(null);
    }
  };

  const loadBuild = async (entry: CommunityFirmwareEntry): Promise<boolean> => {
    if (!fitsPair(session, entry)) {
      forget();
      setProblem(t("fw.problem.otherModel"));
      return false;
    }
    return load(entry, async (onProgress) => {
      const url = entry.bundledUrl ?? "";
      const name = url.split("?")[0].split("/").pop() || `${entry.version}.up`;
      return new File([await fetchWithProgress(url, onProgress)], name);
    });
  };

  const loadFiles = (files: File[]): Promise<boolean> => load(null, async () => files[0]);

  const loadDemo = (): Promise<boolean> =>
    load(null, () =>
      buildDemoHuilianUpPackage({
        version: 261212,
        firmwareKb: 8,
        productMode: huilian?.info.productModel || "H2S Ultra",
        includePsmp: Boolean(liveTable?.psmp),
        otaPosition: liveTable?.otap?.offset,
        psmpPosition: liveTable?.psmp?.offset,
      }),
    );

  const maker = useMakerServer<StarfunOtaCheckResult>({
    name: "StarFun",
    sessionId,
    ask: huilian
      ? () =>
          checkStarfunOfficialOta(
            huilian.info.productModel || huilian.info.chipModel || "h2sultra",
            huilian.info.firmwareVersion || "0",
          )
      : null,
    read: (r) => ({
      version: r.latestVersion,
      isNewer: r.isUpdateAvailable,
      notes: r.comment ?? null,
      fileNames: r.file ? [r.file.filename] : [],
      blocked: null,
    }),
    fetchFiles: (r, onProgress) =>
      load(null, async (report) => {
        if (!r.file) throw new StudioError("fw.problem.noMakerFile");
        const bytes = await downloadOtaBinary(r.file.proxyPath, (done, total) => {
          onProgress(done, total);
          report(done, total);
        });
        return new File([bytes], r.file.filename);
      }),
  });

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
  const pair = huilian ? pairId(huilian) : null;
  const waitingHere = halfDone && pair && isSamePair(halfDone, pair) ? halfDone : null;
  const inUpdateMode = preflight?.inOtaMode === true;
  /** Half-written: Studio noted which one, or the one that is connected says so. */
  const cutOff: WhichEarbud | null = waitingHere?.cutOff ?? (inUpdateMode && !onlyAsked ? "one" : null);
  const minBattery = cutOff ? HUILIAN_FINISH_BATTERY_PERCENT : HUILIAN_MIN_BATTERY_PERCENT;
  const batteryOk =
    preflight !== null &&
    !isCharging &&
    batteryLeft !== null &&
    batteryRight !== null &&
    batteryLeft >= minBattery &&
    batteryRight >= minBattery;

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
  const packageLoading = loading !== null;
  const allOk =
    !fotaLock && !packageLoading &&
    Boolean(huilian) &&
    bothConnected &&
    batteryOk &&
    otaFlagOk &&
    versionDateOk &&
    imageOk &&
    partitionLockOk &&
    modelChipLockOk &&
    Boolean(safetyGates?.ok);

  // The sound tuning is read from the earbuds and put into the file. A half-written earbud does
  // not give it away, and then it is the one that was read before the update stopped. Without
  // that, the file's own tuning replaces it, and only the owner can decide that.
  const asksForCopy = inUpdateMode && cutOff !== null;
  const tuningLost = !pkg || !liveTable ? null : asksForCopy
    ? pair && keptTuning(pair) && !noCopy ? null : "interrupted"
    : !pkg.partitions.some((p) => p.tag.toUpperCase() === "EQ2P") || !liveTable.eq2p?.length
      ? "not-there"
      : null;
  const tuningAnswered = tuningLost !== "interrupted" || dropTuning;
  const canInstall = allOk && ack && tuningAnswered;

  const name = catalogEntry ? buildLabel(catalogEntry) : (loaded?.file.name ?? "");

  const install = async () => {
    if (!huilian || !pair || !loaded || !pkg || !allOk || !ack || !tuningAnswered) return;
    const before = stateFor(waitingHere, pkg.sha256);
    const run = beginRun({
      family: "huilian",
      build: {
        name,
        entryId: catalogEntry?.id ?? null,
        sha256: pkg.sha256,
        soundsOnly: false,
        newSounds: bringsNewSounds(catalogEntry?.benefits),
        tester: Boolean(catalogEntry?.tester),
      },
      ...runDevice(huilian, "one-by-one"),
      otherSideDone: before.done ?? undefined,
    });
    // Two ways to stop: the owner, and the same earbud answering again.
    const stop = new AbortController();
    run.signal.addEventListener("abort", () => stop.abort(), { once: true });
    let last = null as HuilianOtaProgress | null;
    let sameSide: Side | undefined;
    let tuning: Uint8Array | null = null;
    let tuningGone = false;
    let state: PairState = { ...before, cutOff };
    const note = (next: PairState | null) => {
      state = next ?? { done: null, cutOff: null };
      if (!next) return clearHalfDone();
      rememberHalfDone({
        ...next,
        sha256: pkg.sha256,
        entryId: catalogEntry?.id ?? null,
        name,
        fileName: loaded.file.name,
        pair,
        at: Date.now(),
      });
    };
    /** This earbud has the file and passed its check. Returns the one that still needs it. */
    const written = (which: WhichEarbud) => {
      note(whenWritten(before, which, inUpdateMode));
      forgetTuning(pair, which, tuning);
      return nextEarbud(state);
    };
    const onProgress = (p: HuilianOtaProgress) => {
      // The earbud waits for the rest of an update, and nobody agreed to lose its tuning yet:
      // the page asks for that. Nothing has been written so far.
      if (p.text?.key === "flash.hl.eq.interrupted") {
        state = { ...state, cutOff: state.cutOff ?? "one" };
        tuningGone = true;
        setNoCopy(true);
        return stop.abort();
      }
      // This report comes before the first command that changes the earbud.
      if (p.stage === "prepare" && last?.stage !== "prepare") {
        const which = whichOf(p.earbud);
        // One that waits for the rest of an update gets it, whatever the note says.
        const waits = inUpdateMode && !onlyAsked;
        if (which !== "one" && which === before.done && !again && !waits) {
          sameSide = before.done;
          // It has the whole file. What it waits for is another one.
          state = before;
          return stop.abort();
        }
        note(whileWriting(before, which));
        setOnlyAsked(false);
      }
      last = p;
      run.report(huilianProgress(p));
      if (p.stage !== "reboot") return;
      expectRestart({ build: name });
      // It is written and checked. Stopping now helps nobody.
      run.installing();
    };
    const kept = keptTuning(pair);
    setFotaLock(true);
    try {
      if (huilian.kind === "demo") {
        // Real earbuds drop the connection when they restart, and the other one answers next.
        const demo = huilian.hl.transport as HuilianDemoTransport;
        demo.rebootDisconnects = true;
        demo.otaSide = before.done === "left" ? HUILIAN_OTA_SIDE.RIGHT : HUILIAN_OTA_SIDE.LEFT;
      }
      const result = await flashHuilianOta(huilian.hl, pkg, {
        signal: stop.signal,
        minBatteryPercent: HUILIAN_MIN_BATTERY_PERCENT,
        livePartitionTable: liveTable,
        enforceLivePartitionLock: true,
        expectedProductModel: huilian.info.productModel,
        expectedChipModel: huilian.info.chipModel,
        expectedDeviceVersion: huilian.info.firmwareVersion,
        isDemo: huilian.kind === "demo",
        preserveLiveEq2p: !dropTuning,
        // What the note says, or that nothing is half-written. Otherwise the earbud says it.
        halfWritten: before.cutOff || onlyAsked ? earbudOf(before.cutOff) : undefined,
        savedEq2p: kept ? (earbud, waits) => kept(whichOf(earbud), waits) : undefined,
        onEq2p: (bytes, earbud) => {
          tuning = bytes;
          keepTuning(pair, earbud && whichOf(earbud), bytes);
        },
        onProgress,
      });
      run.finish({
        expected: result.version,
        restartConfirmed: result.restart === "acknowledged",
        settings: { kept: false, snapshot: null },
        nextSide: written(whichOf(result.earbud)),
        tuningLost: !result.eq2pPreserved && result.eqNotKept?.text.key !== "flash.hl.eq.notOnEarbuds",
      });
    } catch (error) {
      // Written and checked, only the restart failed: this earbud does not need the file again.
      const done = last?.stage === "reboot";
      if (done) written(whichOf(last?.earbud));
      else expectRestart(null);
      // The earbud may have said only to the engine that it waits for the rest of an update.
      const halfWritten = state.cutOff ?? (textKey(error)?.startsWith("flash.hl.partway.") ? "one" : null);
      const asked = last?.stage === "enter-ota";
      if (asked && !halfWritten) setOnlyAsked(true);
      // What the earbud answered before this no longer counts: it can be waiting for the rest.
      setPreflight(null);
      run.fail({
        error: tuningGone ? new StudioError("fw.huilian.tuningLost") : error,
        stopped: run.signal.aborted,
        aftermath: done
          ? "unknown"
          : halfWritten
            ? "partly-written"
            : asked && stop.signal.aborted
              ? "update-mode"
              : "nothing-written",
        canContinue: false,
        sameSide,
        halfWritten: halfWritten ?? undefined,
      });
    } finally {
      setFotaLock(false);
      if (currentRun()?.phase === "failed" && huilian.hl.transport.connected) void runPreflightCheck();
    }
  };

  const checking = checkingPreflight && !preflight;
  const waitingFor = (ready: boolean, ok: boolean) => (!ready ? "waiting" : ok ? "ok" : "failed");
  const level = (v: number | null) => (v === null ? t("common.unknown") : `${v}%`);
  const batteryLevels = [
    t("firmware.batteryLevel", { label: t("common.left"), value: level(batteryLeft) }),
    t("firmware.batteryLevel", { label: t("common.right"), value: level(batteryRight) }),
  ].join(" · ");
  const fileChecked = Boolean(huilian && pkg && !checking);
  // Whether the layout could be read at all is about the earbuds, not about the file.
  const layoutUnread = fileChecked && !liveTable;
  const modelReason = !safetyGates
    ? undefined
    : [
        !safetyGates.productModeOk && safetyGates.productModeDetail,
        !safetyGates.chipLockOk && safetyGates.chipLockDetail,
        !safetyGates.partitionLockOk && (liveTableError ?? safetyGates.partitionLockDetail),
      ]
        .filter(Boolean)
        .join(" ");

  const checks: FlashCheck[] = [
    {
      id: "buds",
      title: t("fw.check.buds"),
      state: waitingFor(Boolean(huilian) && !checking, bothConnected && !isCharging),
      detail: checking
        ? undefined
        : isCharging
          ? t("fw.check.charging")
          : bothConnected
            ? undefined
            : t("fw.check.oneBud"),
      keepOut: cutOff !== null,
    },
    {
      id: "battery",
      title: t("fw.check.battery", { min: minBattery }),
      state: waitingFor(preflight !== null, batteryOk || isCharging),
      detail:
        preflight === null
          ? undefined
          : batteryLeft === null || batteryRight === null
            ? t("fw.check.batteryOneMissing", { levels: batteryLevels, min: minBattery })
            : batteryOk || isCharging
              ? batteryLevels
              : t(cutOff ? "fw.check.batteryFinish" : "fw.check.batteryLow", { levels: batteryLevels, min: minBattery }),
    },
    {
      id: "model",
      title: t("fw.check.model"),
      state: waitingFor(fileChecked, modelChipLockOk && partitionLockOk),
      detail: !fileChecked
        ? undefined
        : !modelChipLockOk
          ? t("firmware.projectMismatch")
          : layoutUnread
            ? t("fw.huilian.layoutUnread")
            : partitionLockOk
              ? undefined
              : t("fw.huilian.otherLayout"),
      tech: fileChecked && !(modelChipLockOk && partitionLockOk) ? modelReason : undefined,
    },
    {
      id: "file",
      title: t("fw.check.file"),
      state: waitingFor(pkg !== null, imageOk),
      detail: pkg && !imageOk ? t("fw.problem.damaged") : undefined,
      tech: pkg && !imageOk ? safetyGates?.crcIntegrityDetail : undefined,
    },
  ];
  if (huilian && !checking && !(otaFlagOk && versionDateOk)) {
    checks.push({
      id: "support",
      title: t("fw.check.supported"),
      state: "failed",
      detail: t(otaFlagOk ? "fw.huilian.tooOld" : preflight?.otaSupported === false ? "fw.huilian.noUpdates" : "fw.huilian.noAnswer"),
    });
  }

  const confirmations: Confirmation[] = [
    {
      id: "risk",
      text: withGap(t("huilianFota.ackPrefix")) + t("huilianFota.ackBody"),
      checked: ack,
      disabled: fotaLock || packageLoading || !loaded,
      onChange: setAck,
    },
  ];
  if (tuningLost === "interrupted") {
    confirmations.push({
      id: "tuning",
      text: t("fw.huilian.dropTuning"),
      checked: dropTuning,
      disabled: fotaLock || packageLoading || !loaded,
      onChange: setDropTuning,
    });
  }

  const flasher: Flasher = {
    family: "huilian",
    chosen: loaded
      ? {
          name,
          entry: catalogEntry,
          fileNames: [loaded.file.name],
          size: loaded.file.size,
          sha256: loaded.pkg.sha256,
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
    recheck: huilian ? () => void runPreflightCheck() : null,
    rechecking: checkingPreflight,
    files: { accept: ".up,.bin,application/octet-stream", leftAndRight: false, demo: huilian?.kind === "demo" ? loadDemo : null },
    maker: huilian ? maker : null,
  };

  return {
    flasher,
    pkg,
    liveTable,
    preflightError,
    /** The two earbuds report different versions: one of them still needs this update. */
    versionsDiffer: Boolean(preflight?.versionMismatch),
    halfDone: waitingHere,
    cutOff,
    tuningLost,
    /** The earbuds said in what state they are. Until then nothing is offered that depends on it. */
    answered: preflight !== null,
    keepTuning: { kept: !dropTuning, set: (keep: boolean) => setDropTuning(!keep) },
    /** Update the earbud that has this file once more, instead of the other one. */
    updateAgain: () => setAgain(true),
  };
}

export type HuilianFlasher = ReturnType<typeof useHuilianFlasher>;
