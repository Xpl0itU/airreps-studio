import type { MessageKey } from "../i18n";
import { useSession } from "../session";
import { useFlashRun, type FlashRun, type NextEarbud, type WhichEarbud } from "./run";
import { anyAsked, nextEarbud, notesFor, useNotes, type HalfDone } from "./secondEarbud";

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

const WAITS: Record<NextEarbud, MessageKey> = {
  left: "fw.second.leftWaits",
  right: "fw.second.rightWaits",
  other: "fw.second.otherWaits",
};

/** What a note about a pair says. Also on the first page of Studio. */
export function noteText(note: HalfDone): { title: MessageKey; body: MessageKey } {
  const { cutOff } = note;
  if (!cutOff) return { title: WAITS[nextEarbud(note) ?? "other"], body: "fw.second.waitsBody" };
  return { title: CUT_OFF[cutOff], body: cutOff === "both" ? "fw.second.cutOffBothBody" : "fw.second.cutOffBody" };
}

/** The earbud that may not start until its update is finished, so that it must not go into the case. */
export function useHalfWritten(): WhichEarbud | null {
  const { session } = useSession();
  const run = useFlashRun();
  const notes = notesFor(useNotes(), session);
  return run?.failure?.halfWritten ?? notes.find((note) => note.cutOff)?.cutOff ?? null;
}

export function useKeepOutOfCase(): boolean {
  const half = useHalfWritten();
  return half !== null || anyAsked();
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
  // It has the update. What is left to do is the other one.
  if (failure?.sameSide === "left") return { title: WAITS.right, body: "fw.fail.sameLeft" };
  if (failure?.sameSide === "right") return { title: WAITS.left, body: "fw.fail.sameRight" };
  const title = failure?.stopped ? "fw.fail.stopped" : "fw.fail.title";
  if (failure?.aftermath === "one-of-two") return { title, body: "fw.fail.oneOfTwo" };
  return { title, body: failure?.aftermath === "unknown" ? "fw.fail.unknown" : "fw.paused.failedBody" };
}
