import type { Session } from "../session";
import { renameDraft, type Draft } from "./draft";
import { earbudState, setEarbudState } from "./earbudSounds";
import { findKept, library, renameSound } from "./library";
import { SLOTS, pairMemory, rememberSlot } from "./pairMemory";
import { playingOn } from "./playing";
import { curveTitle, type Translate } from "./titles";

/** The curve on the page, with everything that tells its copies apart from other ones. */
export interface OnPage extends Pick<Draft, "bands" | "onTop"> {
  sig: string;
  title: string;
}

/**
 * A new name for the curve on the page. What the earbuds play, the slots and "My sounds" have a name
 * of their own for it. They follow, except those the owner has given another one.
 * False when the browser did not store all of it.
 */
export function renameCurve(t: Translate, session: Session | null, { sig, title, bands, onTop }: OnPage, name: string): boolean {
  renameDraft(name);
  let stored = true;
  if (session) {
    const state = earbudState(session);
    if (state.live?.curve.sig === sig) setEarbudState(session, { live: { ...state.live, name } });
    if (session.chipset === "yfy") {
      const playing = playingOn(session, state);
      const heard = playing.kind === "curve" ? playing.sound?.slot : null;
      for (const slot of SLOTS) {
        const kept = pairMemory(session).slots[slot];
        if (kept?.sig !== sig || (slot !== heard && curveTitle(t, kept) !== title)) continue;
        stored = rememberSlot(session, slot, { ...kept, name }) && stored;
      }
    }
  }
  const mine = findKept(library.get(), { bands, onTop });
  if (mine?.name === title) stored = renameSound(mine.id, name) && stored;
  return stored;
}
