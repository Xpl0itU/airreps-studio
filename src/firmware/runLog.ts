/**
 * What a problem report says about an update: when it started, where it was and how it ended.
 * Without this, "it disconnected after writing" can be a normal restart or a broken update, and
 * nobody can tell. English and without file names, like everything in the session log.
 */
import { reportLog } from "../report/sessionLog";
import { STEP, type FlashRun, type RunProgress, type Step } from "./run";

const nameOf = (step: Step) => (Object.keys(STEP) as Array<keyof typeof STEP>).find((name) => STEP[name] === step);

function where({ step, percent, bud, side }: RunProgress): string {
  return [`${nameOf(step)} at ${Math.round(percent)} %`, side ?? (bud && `earbud ${bud}`)].filter(Boolean).join(", ");
}

/** Tells one file from another. Twelve digits would look like a Bluetooth address, and be masked. */
const fingerprint = (sha256: string) => sha256.slice(0, 16);

function begun({ family, build, device, link, otherSideDone }: FlashRun): string {
  return [
    `${family} via ${link.kind}`,
    `${build.entryId ?? "a file of one's own"} (${fingerprint(build.sha256)})`,
    `from ${device.versionBefore ?? "an unknown version"}`,
    otherSideDone && `${otherSideDone} is done already`,
  ]
    .filter(Boolean)
    .join(", ");
}

/** Writes down what changed from one state of the update to the next. */
export function logRun(before: FlashRun | null, now: FlashRun | null): void {
  if (!now) return;
  if (before?.id !== now.id) return reportLog.event("update.start", begun(now));
  if (now.phase !== before.phase) {
    if (now.phase === "failed" && now.failure) {
      const { error, stopped, aftermath, canContinue, halfWritten } = now.failure;
      const why = error instanceof Error ? error.message : String(error);
      const text = [
        `${where(now.progress)}: ${why}`,
        aftermath,
        halfWritten && `half-written: ${halfWritten}`,
        canContinue && "can continue",
      ]
        .filter(Boolean)
        .join("; ");
      return stopped ? reportLog.event("update.stopped", text) : reportLog.error("update", text);
    }
    if (now.phase === "restarting" && now.result) {
      const { expected, restartConfirmed, nextSide } = now.result;
      const text = [
        restartConfirmed ? "written, the earbuds restart" : "written, the restart was not confirmed",
        `expected ${expected ?? "version unknown"}`,
        nextSide && `${nextSide} is next`,
      ];
      return reportLog.event("update.written", text.filter(Boolean).join(", "));
    }
    if (now.phase === "back") return reportLog.event("update.back", `reports ${now.after?.version ?? "no version"}`);
    return;
  }
  if (now.stopping && !before.stopping) return reportLog.event("update.stop", where(now.progress));
  if (now.installing && !before.installing) return reportLog.event("update.install", where(now.progress));
  const [a, b] = [before.progress, now.progress];
  if (a.step !== b.step || a.side !== b.side || a.bud !== b.bud) reportLog.event("update.step", where(b));
}
