import type { MessageKey } from "../i18n";
import { useFlashRun, type FlashRun, type WhichEarbud } from "./run";
import { useNotes } from "./secondEarbud";

/** An earbud that is half-written, and what it means for its owner. */
export const CUT_OFF: Record<WhichEarbud, MessageKey> = {
  left: "fw.second.cutOffLeft",
  right: "fw.second.cutOffRight",
  both: "fw.second.cutOffBoth",
  one: "fw.second.cutOffOne",
};
export const MAY_NOT_START: Record<WhichEarbud, MessageKey> = {
  left: "fw.fail.halfLeft",
  right: "fw.fail.halfRight",
  both: "fw.fail.halfBoth",
  one: "fw.fail.partlyWritten",
};

/** Whether an earbud may not start until its update is finished, so that none may go into the case. */
export function useKeepOutOfCase(): boolean {
  const run = useFlashRun();
  const notes = useNotes();
  return Boolean(run?.failure?.halfWritten) || notes.some((note) => note.cutOff);
}

/** What to say about an update that was put aside. Also on the first page of Studio. */
export function pausedUpdateText({ phase, failure }: Pick<FlashRun, "phase" | "failure">): {
  title: MessageKey;
  body: MessageKey;
} {
  if (phase !== "failed") return { title: "fw.paused.sent", body: "fw.paused.sentBody" };
  // The one state in which an earbud may not start. Which one it is matters more than who stopped.
  const half = failure?.halfWritten;
  if (half) return { title: CUT_OFF[half], body: MAY_NOT_START[half] };
  const title = failure?.stopped ? "fw.fail.stopped" : "fw.fail.title";
  if (failure?.aftermath === "one-of-two") return { title, body: "fw.fail.oneOfTwo" };
  return { title, body: failure?.aftermath === "unknown" ? "fw.fail.unknown" : "fw.paused.failedBody" };
}
