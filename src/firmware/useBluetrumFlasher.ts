import { useEffect, useRef, useState } from "react";
import { buildDemoBluetrumFot } from "../demoFota";
import { useI18n } from "../i18n";
import type { BluetrumDemoTransport } from "../lib/demo/bluetrum";
import {
  BLUETRUM_FOT_MAX_FILE_BYTES,
  flashBluetrumFot,
  parseBluetrumFotPackage,
  type BluetrumFotPackage,
  type BluetrumFotProgress,
} from "../lib/bluetrumFota";
import { StudioError, textKey, textOf } from "../lib/say";
import { asBluetrum, useSession } from "../session";
import type { Flasher, FlashCheck } from "./flasher";
import { beginRun, STEP, type RunProgress } from "./run";
import { runDevice } from "./runDevice";

interface FotFile {
  name: string;
  bytes: Uint8Array;
  pkg: BluetrumFotPackage;
}

/** The same file is refused every time. Only another one helps. */
const REFUSED = /^flash\.bt\.(sameVersion|wrongFile|badFile)$/;
/** These come with an answer to a block, or when one gets none: a part of the file can be on them. */
const PARTLY_SENT = /^flash\.bt\.(wrongFile|badFile|damaged|partnerLost|paused|stopped|cancelled|linkDropped|noAnswer)$/;

const everythingSent = (p: BluetrumFotProgress) => p.phase === "done" || p.bytesSent >= p.totalBytes;

/** The earbuds check the file themselves and restart, so there is no step in between to show. */
const bluetrumProgress = (p: BluetrumFotProgress): RunProgress => ({
  step: everythingSent(p) ? STEP.restart : p.phase === "writing" ? STEP.copy : STEP.prepare,
  percent: p.percent,
  ...(p.phase === "writing" ? { done: p.bytesSent, total: p.totalBytes } : {}),
  report: p,
});

/** Everything the Bluetrum update needs: the .fot file, what blocks it, and the run. */
export function useBluetrumFlasher() {
  const { session, fotaLock, setFotaLock, expectRestart, act, patchBluetrumInfo, pending } = useSession();
  const { t } = useI18n();
  const bt = session?.chipset === "bluetrum" ? session : null;
  const [loaded, setLoaded] = useState<FotFile | null>(null);
  const [parsing, setParsing] = useState(false);
  const [problem, setProblem] = useState<string | null>(null);
  const [ack, setAck] = useState(false);
  /** The connection on which the earbuds did not say whether they take updates. */
  const [silent, setSilent] = useState<number | null>(null);
  /** Goes up with every choice, so a slow file never replaces a newer one. */
  const choice = useRef(0);

  const forget = () => {
    choice.current++;
    setLoaded(null);
    setParsing(false);
    setProblem(null);
    setAck(false);
  };

  // A confirmation belongs to one device + one package; never carry it over.
  const sessionId = session?.id ?? null;
  useEffect(() => {
    setAck(false);
    if (session && !bt) forget();
    // eslint-disable-next-line react-hooks/exhaustive-deps
  }, [sessionId]);

  if (!bt) return null;
  const { info } = bt;
  const fot = info.fot;
  const pkg = loaded?.pkg ?? null;

  const load = async (name: string, size: number, read: () => Promise<Uint8Array>): Promise<boolean> => {
    if (fotaLock) return false;
    forget();
    const mine = choice.current;
    setParsing(true);
    try {
      if (size > BLUETRUM_FOT_MAX_FILE_BYTES) throw new StudioError("btFota.tooLarge");
      const bytes = await read();
      const next = { name, bytes, pkg: await parseBluetrumFotPackage(bytes) };
      if (choice.current !== mine) return false;
      setLoaded(next);
      return true;
    } catch (e) {
      if (choice.current === mine) setProblem(textOf(t, e));
      return false;
    } finally {
      if (choice.current === mine) setParsing(false);
    }
  };

  const recheck = async () => {
    const fotInfo = await act("btRecheck", (s) => asBluetrum(s).bt.probeFotInfo(), {
      errorTitle: t("btFota.recheckFailed"),
    });
    if (!fotInfo) setSilent(sessionId);
    else {
      patchBluetrumInfo({
        fot: fotInfo,
        fotVersionCode: fotInfo.versionCode,
        firmwareVersion: fotInfo.versionLabel,
        twsConnected: fotInfo.twsConnected,
        btAddress: fotInfo.edrAddress ?? info.btAddress,
      });
    }
  };

  const canInstall =
    Boolean(pkg?.valid) && Boolean(fot) && Boolean(info.twsConnected) && ack && !fotaLock && !pending.btRecheck;

  const install = async () => {
    if (!canInstall || !loaded) return;
    choice.current++;
    const run = beginRun({
      family: "bluetrum",
      build: {
        name: loaded.name,
        entryId: null,
        sha256: loaded.pkg.sha256,
        soundsOnly: false,
        newSounds: false,
        tester: false,
      },
      ...runDevice(bt, "pair"),
    });
    setFotaLock(true);
    try {
      const demo = bt.kind === "demo" ? (bt.bt.transport as BluetrumDemoTransport) : null;
      // The demo transport only "reboots" once it has seen the whole file.
      if (demo) demo.fotSimulatedFileSize = loaded.bytes.length;
      const res = await flashBluetrumFot(bt.bt, loaded.bytes, {
        signal: run.signal,
        onProgress: (p) => {
          run.report(bluetrumProgress(p));
          if (everythingSent(p)) expectRestart({ build: loaded.name });
        },
      });
      setAck(false);
      run.finish({
        expected: null,
        restartConfirmed: res.rebooting,
        settings: { kept: false, snapshot: null },
      });
      // Real earbuds drop the connection when they restart. The demo ones have to be told.
      await demo?.close();
    } catch (error) {
      expectRestart(null);
      const key = textKey(error) ?? "";
      run.fail({
        error,
        stopped: run.signal.aborted,
        // The earbuds install on their own after the last block, so only a break there is unclear.
        aftermath: key === "flash.bt.unsure" ? "unknown" : PARTLY_SENT.test(key) ? "incomplete" : "nothing-written",
        canContinue: false,
        refused: REFUSED.test(key),
      });
    } finally {
      setFotaLock(false);
    }
  };

  const checks: FlashCheck[] = [
    {
      id: "buds",
      // Whether they are out of the case is not something these earbuds say.
      title: t("fw.check.linked"),
      state: info.twsConnected ? "ok" : "failed",
      detail: info.twsConnected ? undefined : t("fw.check.oneBud"),
    },
    {
      id: "support",
      title: t("fw.check.supported"),
      // Not asked on its own: the earbuds stop answering about noise control afterwards.
      onDemand: !fot && silent !== sessionId,
      state: fot ? "ok" : silent === sessionId ? "failed" : "waiting",
      detail: fot ? undefined : t(silent === sessionId ? "btFota.blockNoFot" : "fw.bluetrum.notAsked"),
    },
    {
      id: "file",
      title: t("fw.check.file"),
      state: !pkg ? "waiting" : pkg.valid ? "ok" : "failed",
      detail: pkg && !pkg.valid ? t("fw.check.notFirmware") : undefined,
      tech: pkg && !pkg.valid ? pkg.errors.join(" ") : undefined,
    },
  ];

  const flasher: Flasher = {
    family: "bluetrum",
    chosen: loaded
      ? {
          name: loaded.name,
          entry: null,
          fileNames: [loaded.name],
          size: loaded.bytes.length,
          sha256: loaded.pkg.sha256,
        }
      : null,
    loading: parsing ? { entryId: null, percent: null } : null,
    problem,
    checks,
    confirmations: [
      { id: "risk", text: t("btFota.ack"), checked: ack, disabled: fotaLock || parsing || !pkg?.valid, onChange: setAck },
    ],
    canInstall,
    install,
    // The catalog has no Bluetrum builds: the makers publish none.
    loadBuild: async () => false,
    loadFiles: ([f]) => load(f.name, f.size, async () => new Uint8Array(await f.arrayBuffer())),
    forget,
    recheck: () => void recheck(),
    rechecking: Boolean(pending.btRecheck),
    files: {
      accept: ".fot,application/octet-stream",
      leftAndRight: false,
      demo:
        bt.kind === "demo"
          ? () => {
              const bytes = buildDemoBluetrumFot();
              return load("demo-pro3-se.fot", bytes.length, async () => bytes);
            }
          : null,
    },
    maker: null,
  };

  return {
    flasher,
    pkg,
    /** They only say their version when asked, and on this connection nobody did yet. */
    notAsked: !fot && silent !== sessionId,
  };
}
