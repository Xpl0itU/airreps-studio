import { useCallback, useEffect, useRef, useState } from "react";
import { closeTopDialog, onDialogOpened } from "./components/useDialog";

export type TabId = "home" | "controls" | "eq" | "firmware" | "identity" | "lab";

/** Every addressable tab (`?tab=lab` still deep-links to the tucked-away Advanced Lab). */
export const TAB_IDS: TabId[] = ["home", "controls", "eq", "firmware", "identity", "lab"];

/** The five sections in the header and the phone tab bar. */
export const MAIN_TAB_IDS: TabId[] = ["home", "controls", "eq", "firmware", "identity"];

/** Where the user is: a section, and for some sections a page inside it. */
export interface Place {
  tab: TabId;
  /** Page inside a section, such as `touch` in Controls. Null is the section's first page. */
  section: string | null;
}

/** What Studio keeps in `history.state`, so Back walks through the app instead of leaving it. */
interface Entry extends Place {
  studio: true;
  /** 0 is where the visitor arrived: one more Back leaves Studio. */
  index: number;
  scrollY: number;
}

export function readPlace(search: string): Place | null {
  const params = new URLSearchParams(search);
  const tab = params.get("tab");
  if (!tab || !(TAB_IDS as string[]).includes(tab)) return null;
  const section = params.get("section");
  return { tab: tab as TabId, section: section && /^[a-z0-9-]{1,40}$/.test(section) ? section : null };
}

/** The query string for a place. Other keys (`?demo=`, `?report`) stay; Home needs none. */
export function placeSearch(place: Place, search: string): string {
  const params = new URLSearchParams(search);
  params.delete("tab");
  params.delete("section");
  if (place.tab !== "home") params.set("tab", place.tab);
  if (place.section) params.set("section", place.section);
  // `?demo` and `?demo=` mean the same; keep the short form people paste.
  const text = params.toString().replace(/=(?=&|$)/g, "");
  return text ? `?${text}` : "";
}

function entryOf(state: unknown): Entry | null {
  const s = state as Partial<Entry> | null;
  return s && s.studio === true && typeof s.index === "number" ? (s as Entry) : null;
}

const samePlace = (a: Place, b: Place) => a.tab === b.tab && a.section === b.section;

/** Shows the question and calls `leave` once the owner agrees. */
type LeaveQuestion = (leave: () => void) => void;
let leaveQuestion: LeaveQuestion | null = null;

/** For work that leaving the section would end, such as a running read in the Lab. */
export function askBeforeLeaving(question: LeaveQuestion): () => void {
  leaveQuestion = question;
  return () => {
    if (leaveQuestion === question) leaveQuestion = null;
  };
}

/** How long "press Back again to leave" stands before Back is caught again. */
export const LEAVE_WINDOW_MS = 3000;

/**
 * Sections as browser history. Two things must never happen by accident:
 * - Back during a firmware update (it is ignored), and
 * - Back out of Studio while earbuds are connected, because that ends the link. The first
 *   Back only warns (`onLeaveWarning`); a second one within three seconds leaves.
 */
export function useNavigation(opts: {
  /** Firmware is being written: stay where the progress is. */
  isLocked: () => boolean;
  /** Real earbuds are connected. */
  isConnected: () => boolean;
  onLeaveWarning: () => void;
}) {
  const optsRef = useRef(opts);
  optsRef.current = opts;
  const [place, setPlace] = useState<Place>(
    () => readPlace(window.location.search) ?? { tab: "home", section: null },
  );
  const placeRef = useRef(place);
  /** A `popstate` we caused ourselves with `history.go(1)`. */
  const ignorePop = useRef(false);

  const show = useCallback((next: Place, scrollY: number) => {
    placeRef.current = next;
    setPlace(next);
    // After the new section has rendered; a restored position needs its height.
    requestAnimationFrame(() => requestAnimationFrame(() => window.scrollTo({ top: scrollY })));
  }, []);

  useEffect(() => {
    if ("scrollRestoration" in history) history.scrollRestoration = "manual";
    if (!entryOf(history.state)) {
      const entry: Entry = { ...placeRef.current, studio: true, index: 0, scrollY: 0 };
      history.replaceState(entry, "");
    }
    let rearm: number | undefined;
    let whenBack: (() => void) | undefined;
    const goForwardAgain = (then?: () => void) => {
      ignorePop.current = true;
      whenBack = then;
      history.go(1);
    };
    const onPop = (e: PopStateEvent) => {
      if (ignorePop.current) {
        ignorePop.current = false;
        whenBack?.();
        return;
      }
      if (optsRef.current.isLocked()) {
        goForwardAgain();
        return;
      }
      // Back closes what lies on top first, as people know it from apps.
      if (closeTopDialog()) {
        goForwardAgain();
        return;
      }
      const entry = entryOf(e.state);
      if (!entry) return;
      if (leaveQuestion && entry.tab !== placeRef.current.tab) {
        // The question is a dialog, and dialogs count on standing at the current entry.
        goForwardAgain(() =>
          leaveQuestion?.(() => {
            leaveQuestion = null;
            history.back();
          }),
        );
        return;
      }
      if (entry.index === 0 && optsRef.current.isConnected()) {
        optsRef.current.onLeaveWarning();
        window.clearTimeout(rearm);
        rearm = window.setTimeout(() => goForwardAgain(), LEAVE_WINDOW_MS);
        return;
      }
      show({ tab: entry.tab, section: entry.section }, entry.scrollY);
    };
    window.addEventListener("popstate", onPop);
    return () => {
      window.clearTimeout(rearm);
      window.removeEventListener("popstate", onPop);
    };
  }, [show]);

  const push = useCallback((next: Place) => {
    const current = entryOf(history.state);
    if (current) history.replaceState({ ...current, scrollY: window.scrollY }, "");
    const entry: Entry = { ...next, studio: true, index: (current?.index ?? 0) + 1, scrollY: 0 };
    history.pushState(entry, "", window.location.pathname + placeSearch(next, window.location.search));
  }, []);

  /** Opens a section, always at its top. Leaving Firmware during an update is refused. */
  const go = useCallback(
    (tab: TabId, section: string | null = null) => {
      if (optsRef.current.isLocked() && tab !== "firmware") return;
      const next = { tab, section };
      const open = () => {
        if (!samePlace(next, placeRef.current)) push(next);
        show(next, 0);
      };
      if (leaveQuestion && tab !== placeRef.current.tab) leaveQuestion(open);
      else open();
    },
    [push, show],
  );

  /** One step back inside a section: real Back when that is where we came from. */
  const up = useCallback(() => {
    if ((entryOf(history.state)?.index ?? 0) > 0) history.back();
    else go(placeRef.current.tab, null);
  }, [go]);

  /**
   * Puts an entry on top of the one the visitor arrived on, so that the next Back stays in
   * Studio: it warns while earbuds are connected, or closes the open dialog.
   */
  const guardLeaving = useCallback(() => {
    if ((entryOf(history.state)?.index ?? 0) === 0) push(placeRef.current);
  }, [push]);
  useEffect(() => onDialogOpened(guardLeaving), [guardLeaving]);

  return { place, go, up, guardLeaving };
}
