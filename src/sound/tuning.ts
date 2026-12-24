import { useMemo } from "react";
import { stableDeviceKey } from "../lib/deviceKey";
import type { EqBand } from "../lib/peq";
import { applyTuningLayer, parseStoredTuning, tuningStorageKey, type StoredTuning } from "../lib/personalTuning";
import { useSession, type Session } from "../session";
import { readStore, writeStore } from "../util";
import { createStore } from "./store";

/** Results of "Tune to my hearing" by pair. Without an address or serial: for this connection. */
const results = new Map<string, StoredTuning | null>();
const version = createStore(() => 0);

const scopeOf = (s: Session) => stableDeviceKey(s) ?? `session-${s.id}`;

export interface Tuning {
  result: StoredTuning | null;
  set(next: StoredTuning): void;
  /** Kept in this browser for this pair, or only until it disconnects. */
  kept: boolean;
  /** Changes with the pair, so a running test never saves its result for another one. */
  scope: string;
}

/** Null without earbuds: the result belongs to the pair it was heard with. */
export function useTuning(): Tuning | null {
  const { session } = useSession();
  const seen = version.use();
  return useMemo(() => {
    if (!session) return null;
    const scope = scopeOf(session);
    const kept = stableDeviceKey(session) !== null;
    if (!results.has(scope)) results.set(scope, kept ? parseStoredTuning(readStore(tuningStorageKey(scope))) : null);
    return {
      result: results.get(scope) ?? null,
      kept,
      scope,
      set(next) {
        results.set(scope, next);
        if (kept) writeStore(tuningStorageKey(scope), JSON.stringify(next));
        version.set(version.get() + 1);
      },
    };
  }, [session && scopeOf(session), seen]);
}

/** The result added to a curve, when it is switched on. */
export const withTuning = (bands: EqBand[], result: StoredTuning | null) =>
  result?.enabled ? applyTuningLayer(bands, result.curve, result.amount) : bands;
