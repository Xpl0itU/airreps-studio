/** What the answers of both earbuds add up to, and the words for it. */
import type { MessageKey } from "../../i18n";
import type { SoundCheck, SoundsFound } from "../../lib/soundRestore";
import { isRunning, type ChimeCheck } from "./check";

export type Verdict = SoundsFound | "unsure";

/** The engine says why it would not write. Here nobody asked it to, so the reasons read differently. */
const WHY: Partial<Record<MessageKey, MessageKey>> = {
  "sounds.refuse.model": "sounds.check.why.model",
  "sounds.refuse.layout": "sounds.check.why.layout",
  "sounds.refuse.sides": "sounds.check.why.sides",
  "sounds.refuse.update": "sounds.check.why.update",
  "sounds.refuse.other": "sounds.check.why.other",
};
/** With one of these, nothing that was found about the sounds can be relied on. */
const UNRELIABLE: readonly MessageKey[] = ["sounds.refuse.model", "sounds.refuse.layout", "sounds.refuse.sides"];

const TITLE: Record<Verdict, MessageKey> = {
  present: "sounds.check.present",
  missing: "sounds.check.missing",
  damaged: "sounds.check.damaged",
  other: "sounds.check.other",
  unsure: "sounds.check.unsure",
};

/** The worst of both earbuds, unless their answers can't be trusted. */
export function verdictOf({ earbuds, refusal }: SoundCheck): Verdict {
  if (refusal && UNRELIABLE.includes(refusal.text.key)) return "unsure";
  const found = earbuds.map((e) => e.found);
  return (["missing", "damaged", "other"] as const).find((state) => found.includes(state)) ?? "present";
}

/** For what is wrong with one earbud while the other one is different. */
const TITLE_ONE: Partial<Record<Verdict, MessageKey>> = {
  missing: "sounds.check.missingOne",
  other: "sounds.check.otherOne",
};

export function titleOf(result: SoundCheck): MessageKey {
  const verdict = verdictOf(result);
  const both = result.earbuds.every((e) => e.found === verdict);
  return (!both && TITLE_ONE[verdict]) || TITLE[verdict];
}

/** Why Studio leaves this pair alone, where the verdict has not said it already. */
export function reasonOf(result: SoundCheck): MessageKey | null {
  const key = result.refusal?.text.key;
  return (key && verdictOf(result) !== "other" && WHY[key]) || null;
}

/** Often gone at the next try: one earbud was asleep and the other answered for it. */
export const worthAnotherTry = (result: SoundCheck) => result.refusal?.text.key === "sounds.refuse.sides";

/** What the check says, short enough for the row that opens it. */
export function rowStateOf(check: ChimeCheck | null): MessageKey | null {
  if (isRunning(check)) return "common.checking";
  if (check?.state !== "done") return null;
  const verdict = verdictOf(check.result);
  // With a note about an open update, the page asks for the result. "All fine" would keep it closed.
  if (verdict === "present") return check.result.refusal ? null : "identity.check.rowOk";
  return verdict === "missing" || verdict === "damaged" ? "identity.check.rowProblem" : null;
}
