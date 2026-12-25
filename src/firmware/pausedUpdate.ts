import type { MessageKey } from "../i18n";
import type { FlashRun } from "./run";

/** What to say about an update that was put aside. Also on the first page of Studio. */
export function pausedUpdateText({ phase, failure, progress: { side } }: FlashRun): {
  title: MessageKey;
  body: MessageKey;
} {
  if (phase !== "failed") return { title: "fw.paused.sent", body: "fw.paused.sentBody" };
  const title = failure?.stopped ? "fw.fail.stopped" : "fw.fail.title";
  // The one state in which an earbud may not start. Which one it is matters more than who stopped.
  if (failure?.aftermath === "partly-written") {
    const cutOff = { left: "fw.second.cutOffLeft", right: "fw.second.cutOffRight", both: title } as const;
    return { title: cutOff[side ?? "both"], body: "fw.paused.partlyWritten" };
  }
  if (failure?.aftermath === "one-of-two") return { title, body: "fw.fail.oneOfTwo" };
  return { title, body: failure?.aftermath === "unknown" ? "fw.fail.unknown" : "fw.paused.failedBody" };
}
