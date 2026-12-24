import { useEffect, useRef, useState } from "react";
import { useI18n } from "../i18n";
import { BluetrumDemoTransport } from "../lib/bluetrum";
import {
  BLUETRUM_FOT_MAX_FILE_BYTES,
  flashBluetrumFot,
  parseBluetrumFotPackage,
  type BluetrumFotPackage,
  type BluetrumFotProgress,
} from "../lib/bluetrumFota";
import { asBluetrum, errorMessage, useSession } from "../session";

export type FlashState =
  | { phase: "idle" }
  | { phase: "flashing"; progress: BluetrumFotProgress | null }
  | { phase: "done"; rebooting: boolean; bytesWritten: number }
  | { phase: "error"; message: string };

/** Everything the Bluetrum update needs: the .fot file, what blocks it, and the run. */
export function useBluetrumFlasher() {
  const { session, setFotaLock, act, patchBluetrumInfo, pending, toast } = useSession();
  const { t } = useI18n();
  const bt = session?.chipset === "bluetrum" ? session : null;

  const [file, setFile] = useState<{ name: string; bytes: Uint8Array } | null>(null);
  const [pkg, setPkg] = useState<BluetrumFotPackage | null>(null);
  const [parsing, setParsing] = useState(false);
  const [loadError, setLoadError] = useState<string | null>(null);
  const [ack, setAck] = useState(false);
  const [flash, setFlash] = useState<FlashState>({ phase: "idle" });
  const abortRef = useRef<AbortController | null>(null);
  const loadGenRef = useRef(0);
  const busyRef = useRef(false);

  const busy = flash.phase === "flashing";
  busyRef.current = busy;
  useEffect(() => {
    setFotaLock(busy);
  }, [busy, setFotaLock]);
  useEffect(() => () => setFotaLock(false), [setFotaLock]);

  // A confirmation belongs to one device + one package; never carry it over.
  const sessionId = bt?.id ?? null;
  useEffect(() => {
    setAck(false);
    if (!busyRef.current) setFlash({ phase: "idle" });
  }, [sessionId]);

  if (!bt) return null;
  const { info } = bt;
  const fot = info.fot;

  const loadBytes = async (name: string, bytes: Uint8Array, gen = ++loadGenRef.current) => {
    if (busyRef.current || gen !== loadGenRef.current) return;
    setLoadError(null);
    setAck(false);
    setFlash({ phase: "idle" });
    setPkg(null);
    if (bytes.length > BLUETRUM_FOT_MAX_FILE_BYTES) {
      setFile(null);
      setLoadError(t("btFota.tooLarge"));
      return;
    }
    setFile({ name, bytes });
    setParsing(true);
    try {
      const parsed = await parseBluetrumFotPackage(bytes);
      if (busyRef.current || gen !== loadGenRef.current) return;
      setPkg(parsed);
    } catch (e) {
      if (busyRef.current || gen !== loadGenRef.current) return;
      setLoadError(errorMessage(e));
    } finally {
      if (gen === loadGenRef.current) setParsing(false);
    }
  };

  const loadFile = async (f: File | undefined) => {
    if (!f || busyRef.current) return;
    const gen = ++loadGenRef.current;
    if (f.size > BLUETRUM_FOT_MAX_FILE_BYTES) {
      setFile(null);
      setPkg(null);
      setLoadError(t("btFota.tooLarge"));
      return;
    }
    const buf = new Uint8Array(await f.arrayBuffer());
    if (busyRef.current || gen !== loadGenRef.current) return;
    await loadBytes(f.name, buf, gen);
  };

  const clear = () => {
    if (busyRef.current) return;
    loadGenRef.current++;
    setFile(null);
    setPkg(null);
    setLoadError(null);
    setAck(false);
    setFlash({ phase: "idle" });
  };

  const recheck = async () => {
    const fotInfo = await act("btRecheck", (s) => asBluetrum(s).bt.probeFotInfo(), {
      errorTitle: t("btFota.recheckFailed"),
    });
    if (fotInfo) {
      patchBluetrumInfo({
        fot: fotInfo,
        fotVersionCode: fotInfo.versionCode,
        firmwareVersion: fotInfo.versionLabel,
        twsConnected: fotInfo.twsConnected,
        btAddress: fotInfo.edrAddress ?? info.btAddress,
      });
    }
  };

  const blockers: string[] = [];
  if (!pkg) blockers.push(t("btFota.blockNoPackage"));
  else if (!pkg.valid) blockers.push(t("btFota.blockInvalid"));
  if (!fot) blockers.push(t("btFota.blockNoFot"));
  if (!info.twsConnected) blockers.push(t("btFota.blockTws"));
  if (!ack) blockers.push(t("btFota.blockAck"));
  const canFlash = blockers.length === 0 && !busy && !pending.btRecheck && file !== null;

  const start = async () => {
    if (!canFlash || !file) return;
    loadGenRef.current++;
    busyRef.current = true;
    const controller = new AbortController();
    abortRef.current = controller;
    setFlash({ phase: "flashing", progress: null });
    try {
      // The demo transport only "reboots" once it has seen the whole file.
      if (bt.bt.transport instanceof BluetrumDemoTransport) {
        bt.bt.transport.fotSimulatedFileSize = file.bytes.length;
      }
      const res = await flashBluetrumFot(bt.bt, file.bytes, {
        signal: controller.signal,
        onProgress: (p) => setFlash({ phase: "flashing", progress: p }),
      });
      setFlash({ phase: "done", rebooting: res.rebooting, bytesWritten: res.bytesWritten });
      setAck(false);
      toast({
        tone: res.rebooting ? "success" : "warning",
        title: res.rebooting ? t("btFota.doneRebootTitle") : t("btFota.doneNoRebootTitle"),
      });
    } catch (e) {
      setFlash({ phase: "error", message: errorMessage(e) });
      toast({ tone: "error", title: t("btFota.failedTitle"), body: errorMessage(e) });
    } finally {
      abortRef.current = null;
    }
  };

  return {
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
  };
}
