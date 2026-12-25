/**
 * What the owner came for. A goal is picked on the start page, or arrives in a link
 * (`?goal=sound`), waits in the address until earbuds are connected, and then opens the section
 * that belongs to it. A help answer that leads to a setting waits the same way, without an address.
 */
import { useEffect, useSyncExternalStore } from "react";
import { describeSession } from "../deviceView";
import type { MessageKey } from "../i18n";
import { deriveCapabilities, type CapabilityId } from "../lib/capabilities";
import { readPlace, type Place, type TabId } from "../navigation";
import { isIosHost, useSession, type Session } from "../session";
import { readParam, writeParam } from "./params";

export const GOAL_IDS = ["pair", "popup", "sound", "taps", "update", "broken"] as const;
export type GoalId = (typeof GOAL_IDS)[number];

/** Where a goal ends up, with one line on what to do there. */
export interface Landing extends Place {
  hint: MessageKey | null;
}

interface GoalState {
  goal: GoalId | null;
  /** The place a help answer leads to, while it waits for earbuds. */
  place: Place | null;
  /** Set once earbuds were connected and the section was opened. */
  landed: Landing | null;
}

/** Goals with a page of their own, useful before anything is connected. */
export const GOAL_PAGE: Partial<Record<GoalId, string>> = { pair: "iphone", broken: "problems" };

/** Going anywhere else without earbuds means the owner changed their mind. */
const WAITING_TABS: TabId[] = ["home", "help"];

const NONE: GoalState = { goal: null, place: null, landed: null };
const isGoal = (v: string | null): v is GoalId => (GOAL_IDS as readonly (string | null)[]).includes(v);
const fromAddress = readParam("goal");
let state: GoalState = isGoal(fromAddress) ? { ...NONE, goal: fromAddress } : NONE;
const listeners = new Set<() => void>();

function set(next: GoalState): void {
  state = next;
  writeParam("goal", next.landed ? null : next.goal);
  listeners.forEach((l) => l());
}

function subscribe(l: () => void): () => void {
  listeners.add(l);
  return () => listeners.delete(l);
}

export function pickGoal(goal: GoalId): void {
  set({ ...NONE, goal });
}

/** Opens this place as soon as earbuds are connected. */
export function pickPlace(place: Place): void {
  set({ ...NONE, place });
}

export function clearGoal(): void {
  set(NONE);
}

/** What was picked, and the landing with its hint once the section is open. */
export function useGoal(): GoalState {
  return useSyncExternalStore(subscribe, () => state, () => state);
}

function can(session: Session, id: CapabilityId): boolean {
  const { model } = describeSession(session);
  return deriveCapabilities({ chipset: session.chipset, model }).some((c) => c.id === id && c.available);
}

function soundHint(session: Session): MessageKey {
  // Some Huilian firmware takes no curve of the owner's. Only Sound asks the earbuds for that.
  if (session.chipset === "huilian") return "help.land.soundHuilian";
  return can(session, "eq") ? "help.land.sound" : "help.land.builtInSounds";
}

export function landingFor(goal: GoalId, session: Session): Landing {
  switch (goal) {
    case "pair":
      return { tab: "help", section: "iphone", hint: null };
    case "popup":
      return can(session, "popup")
        ? { tab: "controls", section: "devices", hint: null }
        : { tab: "controls", section: null, hint: "help.land.noPopup" };
    case "sound":
      return { tab: "eq", section: null, hint: soundHint(session) };
    case "taps":
      return can(session, "gestures")
        ? { tab: "controls", section: "touch", hint: "help.land.taps" }
        : { tab: "controls", section: null, hint: "help.land.noTaps" };
    case "update":
      return { tab: "firmware", section: null, hint: isIosHost() ? "help.land.updateIos" : "help.land.update" };
    case "broken":
      return { tab: "identity", section: "check", hint: "help.land.broken" };
  }
}

/** Mounted once, in the shell: opens the right section when earbuds connect. */
export function useGoalLanding(): void {
  const { session, tab, section, setTab } = useSession();
  const { goal, place, landed } = useGoal();

  // A shared link such as `?goal=pair` opens the goal's page, like the tile does.
  useEffect(() => {
    const page = state.goal && GOAL_PAGE[state.goal];
    if (page && !readPlace(window.location.search)) setTab("help", page);
  }, [setTab]);

  // Back and Forward bring along what was picked at that step. With earbuds connected it is settled.
  useEffect(() => {
    if (session) return;
    const follow = () => {
      // Back closes an open dialog and nothing else.
      if (document.documentElement.dataset.dialog) return;
      const waiting = readParam("goal");
      const next = isGoal(waiting) ? waiting : null;
      if (next !== state.goal || state.place) set({ ...NONE, goal: next });
    };
    // Captured, to run while that dialog is still open.
    window.addEventListener("popstate", follow, true);
    return () => window.removeEventListener("popstate", follow, true);
  }, [session]);

  useEffect(() => {
    if (!goal && !place) {
      // Back can return to an address that still carries a finished goal.
      writeParam("goal", null);
    } else if (landed) {
      if (landed.tab !== tab || landed.section !== section) clearGoal();
    } else if (session) {
      const next = goal ? landingFor(goal, session) : { ...place!, hint: null };
      set({ goal, place, landed: next });
      setTab(next.tab, next.section);
    } else if (!WAITING_TABS.includes(tab)) {
      clearGoal();
    }
  }, [goal, place, landed, session, tab, section, setTab]);
}
