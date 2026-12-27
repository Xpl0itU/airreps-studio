import { useSyncExternalStore } from "react";
import {
  FlashDumpError,
  dumpFlashRegion,
  type DumpPreset,
  type DumpProgress,
} from "../../lib/dumper";
import type { PeerDestination } from "../../lib/race";
import type { YfySession } from "../../session";
import { buildPartialDumpFilename, dumpFileName, saveBytes, type DumpTarget } from "./dumpFiles";

export interface DumpFile {
  bytes: Uint8Array;
  fileName: string;
  target: DumpTarget;
  seconds: number;
}

export interface PartialDump {
  file: DumpFile;
  pagesRead: number;
  pagesTotal: number;
}

export type DumpState =
  | { phase: "idle" }
  | { phase: "running"; preset: DumpPreset; target: DumpTarget; progress: DumpProgress }
  | { phase: "done"; preset: DumpPreset; files: DumpFile[]; totalSeconds: number }
  | { phase: "cancelled"; preset: DumpPreset; files?: DumpFile[]; partial?: PartialDump }
  | { phase: "error"; preset: DumpPreset; error: unknown; files?: DumpFile[]; partial?: PartialDump };

export function buildInterruptedDumpState(input: {
  error: unknown;
  aborted: boolean;
  preset: DumpPreset;
  target: DumpTarget;
  elapsedSeconds: number;
  completedFiles: DumpFile[];
  completeFileName: string;
}): Extract<DumpState, { phase: "idle" | "cancelled" | "error" }> {
  const { error, aborted, preset, target, elapsedSeconds, completedFiles, completeFileName } = input;
  const isCancelled = aborted || (error instanceof FlashDumpError && error.cancelled);
  const partial: PartialDump | undefined =
    error instanceof FlashDumpError && error.partialBytes && error.partialBytes.length > 0
      ? {
          file: {
            bytes: error.partialBytes,
            fileName: buildPartialDumpFilename(completeFileName, error.partialBytes.length),
            target,
            seconds: elapsedSeconds,
          },
          pagesRead: error.pagesRead,
          pagesTotal: error.pagesTotal,
        }
      : undefined;
  const files = completedFiles.length > 0 ? [...completedFiles] : undefined;
  if (isCancelled && !partial && !files) return { phase: "idle" };
  const kept = { ...(files ? { files } : {}), ...(partial ? { partial } : {}) };
  return isCancelled
    ? { phase: "cancelled", preset, ...kept }
    : { phase: "error", preset, error, ...kept };
}

/**
 * The dump lives here and not in the card, so what was read can still be saved after the owner
 * left the Lab or the connection dropped halfway.
 */
export interface DumpJob {
  /** The connection it reads or read from. */
  sessionId: number | null;
  /** Firmware version of that pair, to name it once another pair is connected. */
  version: string | null;
  state: DumpState;
}

const IDLE: DumpJob = { sessionId: null, version: null, state: { phase: "idle" } };
let job = IDLE;
let abort: AbortController | null = null;
const listeners = new Set<() => void>();

function commit(next: DumpJob) {
  job = next;
  listeners.forEach((l) => l());
}

export const currentDump = (): DumpJob => job;

export function useDumpJob(): DumpJob {
  return useSyncExternalStore(
    (l) => {
      listeners.add(l);
      return () => listeners.delete(l);
    },
    currentDump,
    currentDump,
  );
}

export function cancelDump(): void {
  abort?.abort();
}

/** Throws away a finished or stopped dump. A running one has to be cancelled first. */
export function clearDump(): void {
  if (job.state.phase !== "running") commit(IDLE);
}

/** Between two earbuds the link gets a moment to settle. Ends early when the owner cancels. */
function pause(ms: number, signal: AbortSignal): Promise<void> {
  return new Promise((resolve) => {
    const finish = () => {
      clearTimeout(timer);
      signal.removeEventListener("abort", finish);
      resolve();
    };
    const timer = setTimeout(finish, ms);
    signal.addEventListener("abort", finish, { once: true });
  });
}

const secondsSince = (at: number) => Math.round((Date.now() - at) / 1000);

/**
 * One of the fork's one-click AB157x dumps (boot region / emulator evidence
 * bundle): a single read with its own reader and a fixed file name, driven
 * through the same job store as the preset dumps. The readers honour the
 * abort signal themselves (they throw a cancelled FlashDumpError).
 */
export async function runOneClickDump(
  session: YfySession,
  preset: DumpPreset,
  fileName: string,
  read: (opts: { signal: AbortSignal; onProgress: (progress: DumpProgress) => void }) => Promise<Uint8Array>,
  save: (bytes: Uint8Array, name: string) => void = saveBytes,
): Promise<DumpState> {
  if (job.state.phase === "running") return job.state;
  const ctrl = new AbortController();
  abort = ctrl;
  const show = (state: DumpState) => commit({ sessionId: session.id, version: session.info.firmwareVersion, state });
  const pagesTotal = Math.ceil(preset.length / 256);
  const startedAt = Date.now();
  show({
    phase: "running",
    preset,
    target: "single",
    progress: { pagesRead: 0, pagesTotal, bytesRead: 0, bytesTotal: pagesTotal * 256, percent: 0, etaSeconds: null },
  });
  try {
    const bytes = await read({
      signal: ctrl.signal,
      onProgress: (progress) => show({ phase: "running", preset, target: "single", progress }),
    });
    const file: DumpFile = { bytes, fileName, target: "single", seconds: secondsSince(startedAt) };
    save(file.bytes, file.fileName);
    show({ phase: "done", preset, files: [file], totalSeconds: secondsSince(startedAt) });
  } catch (error) {
    show(
      buildInterruptedDumpState({
        error,
        aborted: ctrl.signal.aborted,
        preset,
        target: "single",
        elapsedSeconds: secondsSince(startedAt),
        completedFiles: [],
        completeFileName: fileName,
      }),
    );
  } finally {
    abort = null;
  }
  return job.state;
}

/** Reads one region, from one chip after the other, and saves each file as soon as it is complete. */
export async function runDump(
  session: YfySession,
  preset: DumpPreset,
  steps: { target: DumpTarget; peer?: PeerDestination | null }[],
  save: (bytes: Uint8Array, name: string) => void = saveBytes,
): Promise<DumpState> {
  if (job.state.phase === "running") return job.state;
  const ctrl = new AbortController();
  abort = ctrl;
  const show = (state: DumpState) => commit({ sessionId: session.id, version: session.info.firmwareVersion, state });
  const pagesTotal = Math.ceil(preset.length / 256);
  const startedAt = Date.now();
  const files: DumpFile[] = [];
  let target = steps[0].target;
  let fileStartedAt = startedAt;
  try {
    for (const [i, step] of steps.entries()) {
      if (i > 0) await pause(500, ctrl.signal);
      // Nothing of this chip was read yet, so an empty result is right.
      if (ctrl.signal.aborted) throw new Error("Firmware dump cancelled.");
      target = step.target;
      fileStartedAt = Date.now();
      show({
        phase: "running",
        preset,
        target,
        progress: { pagesRead: 0, pagesTotal, bytesRead: 0, bytesTotal: pagesTotal * 256, percent: 0, etaSeconds: null },
      });
      const bytes = await dumpFlashRegion(session.race, preset.startAddr, preset.length, {
        signal: ctrl.signal,
        peer: (step.peer && (await session.race.currentPeer(step.peer))) ?? undefined,
        targetLabel: target === "single" ? undefined : `${target} chip`,
        onProgress: (progress) => show({ phase: "running", preset, target, progress }),
      });
      const file: DumpFile = {
        bytes,
        fileName: dumpFileName(session.info, preset, target),
        target,
        seconds: secondsSince(fileStartedAt),
      };
      files.push(file);
      save(file.bytes, file.fileName);
    }
    show({ phase: "done", preset, files, totalSeconds: secondsSince(startedAt) });
  } catch (error) {
    show(
      buildInterruptedDumpState({
        error,
        aborted: ctrl.signal.aborted,
        preset,
        target,
        elapsedSeconds: secondsSince(fileStartedAt),
        completedFiles: files,
        completeFileName: dumpFileName(session.info, preset, target),
      }),
    );
  } finally {
    abort = null;
  }
  return job.state;
}
