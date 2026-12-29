import type { Plain } from "../controls/holdings";
import { markOf } from "../controls/marks";
import type { ControlsApi } from "../controls/writers";
import {
  equal,
  find,
  idsOf,
  inWords,
  kindOf,
  linesOf,
  missing,
  scaleOf,
  type Line,
  type Setting,
  type SettingId,
  type Values,
} from "./settings";
import type { Undo } from "./state";

type Translate = ControlsApi["t"];

/** One setting that a setup would change. */
export interface Change {
  id: SettingId;
  title: string;
  /** Null: these earbuds never say what it is set to. */
  from: Plain[] | null;
  to: Plain[];
  lines: Line[];
  scale: string | null;
  /** Studio has sent this value before, and the earbuds did not confirm it. */
  again: boolean;
  /** Does nothing without this other change. */
  needs: SettingId | null;
  /** The earlier setup that this comes from, when it only goes back to how it was before. */
  leftBy: string | null;
}

export interface LeftOut {
  id: SettingId;
  title: string;
  why: string;
}

export interface Plan {
  changes: Change[];
  /** What is already as the setup wants it. */
  same: Array<{ id: SettingId; title: string; text: string }>;
  leftOut: LeftOut[];
}

/** One value for both earbuds, or the left one where there is only one to set. */
const fitted = (wanted: Plain[], sides: number) => Array.from({ length: sides }, (_, i) => wanted[i] ?? wanted[0]);

/**
 * While "Pause when removed" is on, earbuds that are not worn refuse some changes, such as the
 * noise mode. So it goes first when it is switched off, and last when it is switched on. After it
 * only "Hey Siri", because some earbuds drop the link for that (`HEY_SIRI_DROPS`).
 */
const turn = ({ id, to }: Pick<Change, "id" | "to">) =>
  id === "siri" ? 2 : id === "inEar" ? (to[0] ? 1 : -1) : 0;
export const inTurn = <T extends Pick<Change, "id" | "to">>(changes: T[]): T[] =>
  [...changes].sort((a, b) => turn(a) - turn(b));

type LeftBehind = ReadonlyMap<SettingId, { to: Plain[]; name: string }>;

/**
 * What earlier setups changed on this connection, still is so, and means nothing to this one: how
 * it was before them. Otherwise a very firm press for the night would stay for the train.
 */
export function leftBehind(earlier: readonly Undo[], values: Values, settings: readonly Setting[]): LeftBehind {
  const left = new Map<SettingId, { to: Plain[]; name: string }>();
  const nowOf = (id: SettingId) => find(settings, id)?.now ?? null;
  for (const { name, values: changed } of earlier) {
    for (const { id, before, after } of changed) {
      const newer = left.get(id);
      if (values[id] || !after || !equal(newer?.to ?? nowOf(id), after)) continue;
      left.set(id, { to: before, name: newer?.name ?? name });
    }
  }
  return new Map([...left].filter(([id, { to }]) => !equal(nowOf(id), to)));
}

/** What a setup would do to this pair. Nothing here writes. */
export function planFor(t: Translate, own: Values, settings: readonly Setting[], left: LeftBehind = new Map()): Plan {
  const plan: Plan = { changes: [], same: [], leftOut: [] };
  const values: Values = { ...Object.fromEntries([...left].map(([id, { to }]) => [id, to])), ...own };
  const titleOf = (id: SettingId) => find(settings, id)?.title ?? t(kindOf(id).titleKey);

  const whyIdle = ([parent, value]: readonly [SettingId, Plain]) => {
    const setting = titleOf(parent);
    if (typeof value === "boolean") return t(value ? "setups.left.needsOn" : "setups.left.needsOff", { setting });
    return t("setups.left.needsChoice", { setting, value: inWords(t, find(settings, parent)!, [value]) });
  };

  const place = (id: SettingId, wanted: Plain[]) => {
    const title = titleOf(id);
    const leftBy = left.get(id)?.name ?? null;
    // Only what the setup itself asks for needs a reason.
    const leave = (why: string) => void (leftBy ?? plan.leftOut.push({ id, title, why }));
    const setting = find(settings, id);
    const needs = missing(id, settings);
    // Unless this setup changes that as well.
    if (needs && !values[needs[0]]?.includes(needs[1])) return leave(whyIdle(needs));
    if (!setting) return leave(t("setups.left.notHere"));
    const { now, words, writeOnly } = setting;
    if (!now && !writeOnly) return leave(t("setups.left.unread"));
    const to = fitted(wanted, now?.length ?? 1);
    if (to.some((v) => words(v) === null)) return leave(t("setups.left.noChoice"));
    const again = equal(now, to);
    if (again && markOf(setting.key) !== "sent") return void plan.same.push({ id, title, text: inWords(t, setting, to) });
    const lines = again
      ? linesOf(t, setting, null, to).map((l) => ({ ...l, from: l.to }))
      : linesOf(t, setting, now, to);
    plan.changes.push({ id, title, from: now, to, lines, scale: scaleOf(t, setting), again, needs: needs && needs[0], leftBy });
  };

  // As on the Controls page, then what this pair does not have.
  const here = settings.map((s) => s.id).filter((id) => values[id]);
  for (const id of new Set([...here, ...idsOf(values)])) place(id, values[id]!);
  plan.changes = inTurn(plan.changes);
  return plan;
}

/** The changes to write: those that were not unticked, without what does nothing alone. */
export const chosen = (changes: readonly Change[], off: ReadonlySet<SettingId>): Change[] =>
  changes.filter((c) => !off.has(c.id) && !(c.needs && off.has(c.needs)));
