/**
 * What a pair of S52 earbuds still needs, from what Studio knows already: nothing is read for
 * it. This brings the work behind the guided page along, so only these earbuds load it, through
 * `useWaiting.ts`.
 */
import { chimeCheckOf, onChimeCheck } from "../device/chimes/check";
import { areGone, canComeBack, titleOf } from "../device/chimes/verdict";
import type { MessageKey } from "../i18n";
import { stableDeviceKey } from "../lib/deviceKey";
import type { SoundCheck } from "../lib/soundRestore";
import type { Session, YfySession } from "../session";
import { check, onFlow, readFlow, soundsFrom } from "./flow";
import { chimesWritten, isUnderWay, journalOf, note, onJournal, readJournal, waitsForEarbuds } from "./journal";
import { isS52 } from "./place";

export interface Waiting {
  /** `chimes`: they are gone, and nobody has begun to put them back. */
  state: "writing" | "unfinished" | "chimes";
  title: MessageKey;
  body: MessageKey;
  /** The button to the guided page. */
  action: MessageKey;
}

const WRITING: Waiting = {
  state: "writing",
  title: "s52.wait.writing",
  body: "s52.wait.writingBody",
  action: "s52.wait.show",
};
const UNFINISHED: Waiting = {
  state: "unfinished",
  title: "s52.wait.title",
  body: "s52.wait.body",
  action: "setups.goOn",
};
/** By title, so that the same answer is always the same object. */
const CHIMES = new Map<MessageKey, Waiting>();

function chimesGone(result: SoundCheck): Waiting | null {
  if (!canComeBack(result)) return null;
  const title = titleOf(result);
  if (!CHIMES.has(title)) CHIMES.set(title, { state: "chimes", title, body: "s52.wait.chimesBody", action: "s52.steps.chimes" });
  return CHIMES.get(title)!;
}

/** What the guided page or the page "Are the chimes missing?" found on this connection. */
function soundsOf(session: Session): SoundCheck | null {
  const { inspection } = readFlow();
  if (inspection?.sessionId === session.id) return soundsFrom(inspection);
  const asked = chimeCheckOf(session);
  return asked?.state === "done" ? asked.result : null;
}

/** Without earbuds it is about the pair that was here last. */
export function waitingFor(session: Session | null): Waiting | null {
  const { job } = readFlow();
  if (job?.kind === "install" || job?.kind === "sounds") return WRITING;
  if (session && !isS52(session)) return null;
  if (isUnderWay(journalOf(session && stableDeviceKey(session)))) return UNFINISHED;
  const sounds = session && soundsOf(session);
  return sounds && chimesGone(sounds);
}

/**
 * The guided page asks a new connection at once how far its earbuds are: halfway through, or when
 * the page "Are the chimes missing?" has just found that they are gone again. Not one that was
 * worked on already: the reason why that ended is still on the screen.
 */
export function goOn(session: YfySession): void {
  if (readFlow().sessionId === session.id) return;
  const sounds = soundsOf(session);
  // Written down first. If this check is cut off, nothing says any longer that they are back.
  if (sounds && areGone(sounds) && chimesWritten(readJournal())) note("chimes-gone");
  if (isUnderWay(readJournal()) || waitsForEarbuds(readJournal())) void check(session);
}

export function onWaiting(listener: () => void): () => void {
  const ends = [onFlow(listener), onJournal(listener), onChimeCheck(listener)];
  return () => ends.forEach((end) => end());
}
