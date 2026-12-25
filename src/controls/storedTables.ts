import type { RaceClient } from "../lib/race";
import { createStore } from "../sound/store";

/**
 * The stored tables that are not part of the settings, as the earbuds last told them. Kept outside
 * their rows, because a setup changes one without its row. Every connection has a `race` of its own.
 */
const tables = new WeakMap<RaceClient, Map<string, unknown>>();
const changes = createStore(() => 0);

/** Null: the earbuds were asked, and have no such table or did not answer. Undefined: not asked yet. */
export const storedTable = <T>(race: RaceClient, key: string) => tables.get(race)?.get(key) as T | null | undefined;

export function keepTable<T>(race: RaceClient, key: string, value: T | null): void {
  if (!tables.has(race)) tables.set(race, new Map());
  tables.get(race)!.set(key, value);
  changes.set(changes.get() + 1);
}

/** Renders again when one of them changes. */
export const useStoredTables = () => void changes.use();
