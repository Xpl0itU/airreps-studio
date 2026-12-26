import { useEffect, useMemo, useState } from "react";
import { useStoredTables } from "../controls/storedTables";
import type { ControlsApi } from "../controls/writers";
import { useI18n } from "../i18n";
import { useSession } from "../session";
import { decodeSetup } from "./code";
import { mySetups } from "./library";
import { leftBehind, planFor } from "./plan";
import { readyById, readyFor, readyValues } from "./ready";
import { earbudsOf, undoable, type Earbuds } from "./run";
import { readAll, settingsOf, type Setting, type Values } from "./settings";
import { undos, type Source, type Undo } from "./state";

/** Everything a setup may change on the connected pair. Null without earbuds. */
export function useSettings(): Setting[] | null {
  const studio = useSession();
  const { t } = useI18n();
  useStoredTables();
  return studio.session && settingsOf({ studio, t }, studio.session);
}

/**
 * The Studio of this moment. Kept here because the view that starts a setup is replaced by the
 * one that follows it, and would never hear that the earbuds are gone.
 */
let live: ControlsApi;

/** Where setups write to. Null without earbuds. */
export function useEarbuds(): Earbuds | null {
  const studio = useSession();
  const { t } = useI18n();
  live = { studio, t };
  const id = studio.session?.id;
  return useMemo(() => (id === undefined ? null : earbudsOf(id, () => live)), [id]);
}

/**
 * Asks the earbuds for what the list of settings leaves out, anew each time `active` turns true:
 * it may have been changed in Controls meanwhile. True until they have answered.
 */
export function useAsking(active: boolean): boolean {
  const studio = useSession();
  const { t } = useI18n();
  const { session } = studio;
  const [answered, setAnswered] = useState(false);
  const toAsk = session ? settingsOf({ studio, t }, session).filter((s) => s.read) : [];
  const id = session?.id;
  useEffect(() => {
    if (!active || id === undefined || !toAsk.length) return;
    let gone = false;
    void readAll(toAsk).then(() => !gone && setAnswered(true));
    return () => {
      gone = true;
      setAnswered(false);
    };
  }, [active, id]);
  return active && toAsk.length > 0 && !answered;
}

/** A setup as the sheet shows it. */
export interface Setup {
  name: string;
  about: string | null;
  /** Null when only the connected pair can tell. */
  values: Values | null;
  /** The link can't be read. */
  error: unknown;
}

export function useSetup(source: Source | null, settings: Setting[] | null): Setup | null {
  const { t } = useI18n();
  const mine = mySetups.use();
  const text = source?.kind === "link" ? source.text : null;
  const link = useMemo(() => {
    if (text === null) return null;
    try {
      return { shared: decodeSetup(text) };
    } catch (error) {
      return { error };
    }
  }, [text]);
  if (link) {
    const { shared, error = null } = link;
    if (!shared) return { name: t("setups.broken"), about: null, values: null, error };
    return { name: shared.name || t("setups.shared"), about: t("setups.sharedIntro"), values: shared.values, error };
  }
  if (source?.kind === "ready") {
    const ready = readyById(source.id);
    const values = settings && readyValues(ready, settings);
    return { name: t(ready.titleKey), about: t(ready.aboutKey), values, error: null };
  }
  const own = source?.kind === "mine" && mine.find((s) => s.id === source.id);
  return own ? { name: own.name, about: null, values: own.values, error: null } : null;
}

/** What a setup would do right now, with what earlier ones have left behind. */
export function usePlanner(settings: Setting[]) {
  const { t } = useI18n();
  const all = undos.use();
  const id = useSession().session?.id;
  const earlier = all.filter((u) => u.session === id);
  return (values: Values) => planFor(t, values, settings, leftBehind(earlier, values, settings));
}

/** The setup that can be undone right now. */
export function useUndoable(settings: Setting[] | null): Undo | null {
  const all = undos.use();
  const id = useSession().session?.id;
  return id === undefined || !settings ? null : undoable(all, id, settings);
}

/** Ready-made setups for the connected pair. */
export function useReadySetups() {
  const settings = useSettings();
  return settings ? readyFor(settings) : [];
}

/** There is a setup for the connected pair, or one to undo. Otherwise Studio does not mention setups. */
export function useHasSetups(): boolean {
  const settings = useSettings();
  const mine = mySetups.use();
  const last = useUndoable(settings);
  return settings !== null && (mine.length > 0 || last !== null || readyFor(settings).length > 0);
}
