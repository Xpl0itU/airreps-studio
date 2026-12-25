import type { MessageKey } from "../i18n";
import type { FlashRun } from "./run";

/** What to say about an update that was put aside. Also on the first page of Studio. */
export function pausedUpdateText({ phase, failure }: FlashRun): { title: MessageKey; body: MessageKey } {
  if (phase !== "failed") return { title: "fw.paused.sent", body: "fw.paused.sentBody" };
  return {
    title: failure?.stopped ? "fw.fail.stopped" : "fw.fail.title",
    body: failure?.aftermath === "unknown" ? "fw.fail.unknown" : "fw.paused.failedBody",
  };
}
