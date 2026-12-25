import type { DeviceView } from "../deviceView";
import { batteryParts, earbudsTogether, isLow } from "../home/pair";
import type { HuilianExtraInfo } from "../lib/huilian";
import type { Unfinished } from "../firmware/secondEarbud";
import { canRepairAppleModeOn } from "../lib/appleModeBuilds";
import type { Session } from "../session";

/** Everything Studio may ask for attention for, the most important first. */
const ATTENTION_ORDER = [
  "updateWaits",
  "unfinishedUpdate",
  "secondWaits",
  "onlyAsked",
  "differentFirmware",
  "settingsReset",
  "earbudMissing",
  "lowBattery",
  "appleMode",
  "testerResult",
  "popupNeedsUpdate",
  "news",
] as const;
export type AttentionId = (typeof ATTENTION_ORDER)[number];

export interface AttentionFacts {
  session: Session | null;
  view: DeviceView | null;
  /** What Huilian earbuds say about themselves; null until they have, and for other families. */
  huilian: Pick<HuilianExtraInfo, "versionMismatch" | "singleBudOnly"> | null;
  /** Huilian: an update that is not finished on both earbuds, by a note or by the earbud itself. */
  unfinished: Unfinished;
  /** An update set settings back, and the ones from before are at hand. */
  settingsReset: boolean;
  /** An update was put aside before the earbuds were back, or after it failed. */
  updateWaits: boolean;
  appleModeDismissed: boolean;
  /** What the earbuds run can't show the popup, as far as Studio knows. */
  lacksPopup: boolean;
  /** A tester build was installed and nobody has said how it went. */
  testerBuild: boolean;
  /** Something for exactly this pair has arrived, or helps with a trouble it is known for. */
  news: boolean;
  /** Firmware is being written: nothing else matters then. */
  fotaLock: boolean;
  /** Put away until the earbuds connect again. */
  putAway: ReadonlySet<AttentionId>;
}

/** Many pairs leave the factory with Apple mode off. Said only where Studio can switch it on. */
function appleModeOff(session: Session, view: DeviceView): boolean {
  return (
    session.chipset === "yfy" &&
    session.info.appleModeOff === true &&
    canRepairAppleModeOn(view.model?.yfyProject, session.info.firmwareVersion)
  );
}

/** What to say now, in order. */
export function attentionFor(facts: AttentionFacts): AttentionId[] {
  const { session, view, huilian, putAway } = facts;
  const { note, waits, onlyAsked } = facts.unfinished;
  const secondWaits = note !== null && !note.cutOff && !waits;
  if (facts.fotaLock) return [];
  const together = session && view ? earbudsTogether(session, view) : "unknown";
  const applies: Record<AttentionId, boolean> = {
    updateWaits: facts.updateWaits,
    unfinishedUpdate: waits || Boolean(note?.cutOff),
    secondWaits,
    onlyAsked,
    // Until the second earbud had its turn, that is no surprise.
    differentFirmware: huilian?.versionMismatch === true && !secondWaits,
    settingsReset: facts.settingsReset,
    earbudMissing:
      together === "left" ||
      together === "right" ||
      together === "one" ||
      // Asked once, when the earbuds connected. What they reported since then counts more.
      (together === "unknown" && huilian?.singleBudOnly === true),
    lowBattery: session !== null && view !== null && batteryParts(session, view).some(isLow),
    appleMode: !facts.appleModeDismissed && session !== null && view !== null && appleModeOff(session, view),
    testerResult: facts.testerBuild,
    popupNeedsUpdate: facts.lacksPopup,
    news: facts.news,
  };
  return ATTENTION_ORDER.filter((id) => applies[id] && !putAway.has(id));
}
