import type { Plain } from "../controls/holdings";
import type { ControlsApi } from "../controls/writers";
import { equal, find, idsOf, inWords, kindOf, linesOf, type Line, type Setting, type SettingId, type Values } from "./settings";

type Translate = ControlsApi["t"];

/** One setting that a setup would change. */
export interface Change {
  id: SettingId;
  title: string;
  /** Null: these earbuds never say what it is set to. */
  from: Plain[] | null;
  to: Plain[];
  lines: Line[];
  /** Does nothing without this other change. */
  needs: SettingId | null;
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
 * noise mode. So it goes first when it is switched off, and last when it is switched on.
 */
const turn = ({ id, to }: Pick<Change, "id" | "to">) => (id === "inEar" ? (to[0] ? 1 : -1) : 0);
export const inTurn = <T extends Pick<Change, "id" | "to">>(changes: T[]): T[] =>
  [...changes].sort((a, b) => turn(a) - turn(b));

/** What a setup would do to this pair. Nothing here writes. */
export function planFor(t: Translate, values: Values, settings: readonly Setting[]): Plan {
  const plan: Plan = { changes: [], same: [], leftOut: [] };
  const titleOf = (id: SettingId) => find(settings, id)?.title ?? t(kindOf(id).titleKey);

  /** The switch a setting belongs to, when it is the wrong way now, and whether this setup turns it. */
  const blockedBy = (id: SettingId) => {
    const [parent, on] = kindOf(id).needs ?? [];
    if (!parent || find(settings, parent)?.now?.[0] !== !on) return null;
    return { parent, on, turned: values[parent]?.[0] === on };
  };

  const place = (id: SettingId, wanted: Plain[]) => {
    const title = titleOf(id);
    const leave = (why: string) => void plan.leftOut.push({ id, title, why });
    const setting = find(settings, id);
    const blocked = blockedBy(id);
    if (blocked && !(setting && blocked.turned)) {
      return leave(t(blocked.on ? "setups.left.needsOn" : "setups.left.needsOff", { setting: titleOf(blocked.parent) }));
    }
    if (!setting) return leave(t("setups.left.notHere"));
    const { now, words, writeOnly } = setting;
    if (!now && !writeOnly) return leave(t("setups.left.unread"));
    const to = fitted(wanted, now?.length ?? 1);
    if (to.some((v) => words(v) === null)) return leave(t("setups.left.noChoice"));
    if (equal(now, to)) return void plan.same.push({ id, title, text: inWords(t, setting, to) });
    plan.changes.push({ id, title, from: now, to, lines: linesOf(t, setting, now, to), needs: blocked?.parent ?? null });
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
