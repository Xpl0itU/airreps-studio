import { useEffect, useRef, useState } from "react";
import { useI18n, type MessageKey } from "../i18n";
import {
  dumpHuilianFirmware,
  HUILIAN_PARTIAL_DUMP_FAMILY,
  huilianDumpDeviceId,
  type HuilianDumpMode,
  type HuilianFirmwareDumpResult,
  type HuilianFlashReadProgress,
} from "../lib/huilianFota";
import { partialDumps, type ResumeEvent } from "../lib/partialDump";
import { textOf } from "../lib/say";
import { useSession, type Session } from "../session";

type HuilianSession = Extract<Session, { chipset: "huilian" }>;

function downloadBlob(bytes: Uint8Array, filename: string): void {
  const copy = new Uint8Array(bytes.byteLength);
  copy.set(bytes);
  const url = URL.createObjectURL(new Blob([copy.buffer], { type: "application/octet-stream" }));
  const a = document.createElement("a");
  a.href = url;
  a.download = filename;
  document.body.appendChild(a);
  a.click();
  a.remove();
  window.setTimeout(() => URL.revokeObjectURL(url), 1000);
}

const DISCARDED: Record<Extract<ResumeEvent, { kind: "discarded" }>["reason"], MessageKey> = {
  identity: "huilianDump.discardedIdentity",
  layout: "huilianDump.discardedLayout",
  verify: "huilianDump.discardedVerify",
  "no-identity": "huilianDump.discardedNoIdentity",
};

/** Saves the firmware that is on Huilian earbuds to a file. It only reads. */
export function useHuilianDump(huilian: HuilianSession) {
  const { setFotaLock, fotaLock } = useSession();
  const { t } = useI18n();
  const [progress, setProgress] = useState<(HuilianFlashReadProgress & { label: string }) | null>(null);
  const [result, setResult] = useState<HuilianFirmwareDumpResult | null>(null);
  const [problem, setProblem] = useState<string | null>(null);
  // "Resumed at X %" or why a kept partial dump was thrown away.
  const [resumeNote, setResumeNote] = useState<string | null>(null);
  const [running, setRunning] = useState(false);
  const abortRef = useRef<AbortController | null>(null);
  const deviceId = huilianDumpDeviceId(huilian.info);

  // Leaving the page ends the copy: nobody could see or stop it any more.
  useEffect(() => () => abortRef.current?.abort(), []);

  const start = async (mode: HuilianDumpMode, resume = true) => {
    if (fotaLock) return;
    const ctrl = new AbortController();
    abortRef.current = ctrl;
    setRunning(true);
    setProgress(null);
    setProblem(null);
    setResult(null);
    setResumeNote(null);
    setFotaLock(true);
    try {
      const res = await dumpHuilianFirmware(huilian.hl, {
        mode,
        chipModel: huilian.info.chipModel,
        productModel: huilian.info.productModel,
        firmwareVersion: huilian.info.firmwareVersion,
        deviceId,
        resume,
        onResume: (e) =>
          setResumeNote(
            e.kind === "resumed" ? t("huilianDump.resumedAt", { percent: e.percent }) : t(DISCARDED[e.reason]),
          ),
        signal: ctrl.signal,
        onProgress: setProgress,
      });
      setResult(res);
      downloadBlob(res.bytes, res.suggestedFileName);
    } catch (e) {
      setProblem(ctrl.signal.aborted ? t("fw.copy.stopped") : textOf(t, e));
    } finally {
      abortRef.current = null;
      setRunning(false);
      setFotaLock(false);
    }
  };

  return {
    running,
    progress,
    result,
    problem,
    resumeNote,
    /** Without an id a copy that was cut off cannot be continued. */
    canResume: deviceId !== null,
    partial: partialDumps.forDevice(HUILIAN_PARTIAL_DUMP_FAMILY, deviceId),
    start,
    stop: () => abortRef.current?.abort(),
  };
}
