import { useMemo } from "react";
import { stableDeviceKey } from "../lib/deviceKey";
import type { EqBand } from "../lib/peq";
import { applyTuningLayer, parseStoredTuning, tuningStorageKey, type StoredTuning } from "../lib/personalTuning";
import { useSession, type Session } from "../session";
import { createKeptStore, createStore, type KeptStore } from "./store";

/** Results of "Tune to my hearing" by pair. Without an address or serial: for this connection. */
const results = new Map<string, KeptStore<StoredTuning | null>>();
const nobody = createStore<StoredTuning | null>(() => null);

const scopeOf = (s: Session) => stableDeviceKey(s) ?? `session-${s.id}`;

export function resultFor(scope: string): KeptStore<StoredTuning | null> {
  const result = results.get(scope) ?? createKeptStore(tuningStorageKey(scope), parseStoredTuning);
  results.set(scope, result);
  return result;
}

export interface Tuning {
  result: StoredTuning | null;
  set(next: StoredTuning): void;
  /** Changes how the result is used, and nothing of what was heard. */
  adjust(use: Partial<Pick<StoredTuning, "enabled" | "amount">>): void;
  /** Why the result does not last: the pair has nothing to know it by, or the browser stores nothing. */
  notKept: "unnamed" | "refused" | null;
  /** Changes with the pair, so a running test never saves its result for another one. */
  scope: string;
  /** Grows with every change another tab makes. */
  changedElsewhere: number;
}

/** Null without earbuds: the result belongs to the pair it was heard with. */
export function useTuning(): Tuning | null {
  const { session } = useSession();
  const scope = session && scopeOf(session);
  const lasts = session !== null && stableDeviceKey(session) !== null;
  const kept = scope === null ? null : resultFor(scope);
  const result = (kept ?? nobody).use();
  const changedElsewhere = kept?.changedElsewhere() ?? 0;
  return useMemo(() => {
    if (scope === null || !kept) return null;
    const set = (next: StoredTuning) => void ((lasts && kept.set(next)) || kept.hold(next));
    return {
      result,
      notKept: !lasts ? "unnamed" : kept.isHeld() ? "refused" : null,
      scope,
      changedElsewhere,
      set,
      adjust(use) {
        const now = kept.get();
        if (now) set({ ...now, ...use });
      },
    };
  }, [scope, kept, result, changedElsewhere]);
}

/** The result added to a curve, when it is switched on. */
export const withTuning = (bands: EqBand[], result: StoredTuning | null) =>
  result?.enabled ? applyTuningLayer(bands, result.curve, result.amount) : bands;
