/** Writes a setup, one setting after the other, and puts the old values back. */
import type { Plain } from "../controls/holdings";
import { markOf } from "../controls/marks";
import type { ControlsApi } from "../controls/writers";
import type { MessageKey } from "../i18n";
import { textOf } from "../lib/say";
import { reportLog } from "../report/sessionLog";
import type { Session } from "../session";
import { inTurn, type Change } from "./plan";
import { equal, find, linesOf, readAll, settingsOf, type Setting, type SettingId } from "./settings";
import { asked, isBusy, run, undos, type Reason, type Run, type Stays, type Step, type Undo } from "./state";

type Answer = Pick<Step, "state" | "reason" | "holds" | "then">;

/** One connection, for as long as it lasts. */
export interface Earbuds {
  session: number;
  t: ControlsApi["t"];
  /** Everything a setup may change, asked now. Null: these earbuds are gone. */
  read(): Promise<Setting[] | null>;
  write(id: SettingId, to: Plain[]): Promise<Answer>;
}

/** What is left to do by hand after some writes, by the name of their control. */
const THEN: Record<string, MessageKey> = { chime: "setups.then.case", hrPress: "setups.then.press" };

/** The rest of Studio hears of a lost connection a moment after the write that failed with it. */
const NOTICED_MS = 150;

/**
 * The connected pair as a setup writes to it: through the writers of Controls, but what those
 * would say in a toast is kept, because the sheet says it next to the setting. `api` gives the
 * Studio of this moment.
 */
export function earbudsOf(session: number, api: () => ControlsApi): Earbuds {
  let said: Reason | null = null;
  const quiet = (): ControlsApi => {
    const { studio, t } = api();
    return {
      t,
      studio: {
        ...studio,
        toast: ({ title, body }) => {
          said = { title, body, error: false };
          reportLog.event("setup.refused", [title, body].filter(Boolean).join(": "));
        },
        act: (key, fn, opts = {}) =>
          studio.act(key, async (s) => {
            try {
              return await fn(s);
            } catch (e) {
              said = { title: opts.errorTitle ?? t("session.writeFailed"), body: textOf(t, e), error: true };
              reportLog.error("setup", [said.title, said.body].join(": "));
              return undefined as never;
            }
          }),
      },
    };
  };
  const connected = () => api().studio.session?.id === session;
  const settings = async (): Promise<Setting[] | null> => {
    if (!connected()) return null;
    // `act` hands out the session as it is now. The one on the page is a moment behind.
    const now = await api().studio.act("setup", async (s: Session) => s);
    return now?.id === session ? settingsOf(quiet(), now) : null;
  };

  return {
    session,
    get t() {
      return api().t;
    },
    read: async () => {
      const all = await settings();
      return all && readAll(all);
    },
    write: async (id, to) => {
      const { t } = api();
      const all = await settings();
      if (!all) return { state: "unsure" };
      const setting = find(all, id);
      if (!setting) return { state: "failed", reason: { title: t("setups.left.notHere"), error: false } };
      if (equal(setting.now, to)) return { state: "done", holds: to };
      said = null;
      const ok = await setting.set(to);
      const then = THEN[setting.key] && t(THEN[setting.key]);
      if (ok) {
        if (setting.read) remember(session, id, to);
        return { state: markOf(setting.key) === "sent" ? "sent" : "done", holds: to, then };
      }
      // Earbuds that refuse something say why. Without a word, they may be gone.
      if ((said as Reason | null)?.error !== false) await new Promise((r) => setTimeout(r, NOTICED_MS));
      const after = await settings();
      if (!after) return { state: "unsure" };
      const held = find(after, id)?.now ?? null;
      return {
        state: "failed",
        reason: said ?? { title: t("session.writeFailed"), error: true },
        // One earbud may have taken it before the other refused.
        holds: held && setting.now && !equal(setting.now, held) ? held : undefined,
      };
    },
  };
}

function remember(session: number, id: SettingId, value: Plain[]): void {
  const before = asked.get();
  asked.set({ session, values: { ...(before?.session === session && before.values), [id]: value } });
}

const patchRun = (patch: Partial<Run>) => {
  const now = run.get();
  if (now) run.set({ ...now, ...patch });
};

function patchStep(at: number, patch: Partial<Step>): void {
  patchRun({ steps: run.get()!.steps.map((s, i) => (i === at ? { ...s, ...patch } : s)) });
}

/** The old values of a run, or null when nothing of it can be put back. */
export function undoOf({ id, session, name, steps, stays }: Run): Undo | null {
  const written = steps.filter((s) => s.holds);
  const values = written.flatMap(({ id, title, before, holds }) =>
    before && !equal(before, holds!) ? [{ id, title, before, after: holds! }] : [],
  );
  if (!values.length) return null;
  const unknown = written.filter((s) => !s.before).map(({ title }): Stays => ({ title, why: "unknown" }));
  const whole = steps.every((s) => s.state === "done" || s.state === "sent");
  return { run: id, session, name, whole, values, stays: [...stays, ...unknown] };
}

/** Ends or pauses the run, and keeps what it takes to undo it. */
function rest(state: Run["state"]): void {
  patchRun({ state });
  const now = run.get()!;
  const others = undos.get().filter((u) => u.session === now.session && u.run !== now.id && u.run !== now.undoes);
  if (now.undoes !== null) {
    const undone = undos.get().find((u) => u.run === now.undoes);
    undos.set(state === "done" || !undone ? others : [{ ...undone, whole: false }, ...others]);
    return;
  }
  const undo = undoOf(now);
  undos.set(undo ? [undo, ...others] : others);
}

/** Writes what is still waiting. Stops at the first setting that the earbuds do not take. */
async function carryOn(earbuds: Earbuds): Promise<void> {
  for (;;) {
    const now = run.get()!;
    const at = now.steps.findIndex((s) => s.state === "waiting");
    if (at < 0) return rest("done");
    if (now.state === "stopping") return rest("stopped");
    patchStep(at, { state: "writing" });
    const { id, to, holds } = now.steps[at];
    const answer = await earbuds.write(id, to);
    // What one earbud took at the first attempt is still there after a second one that failed.
    patchStep(at, { ...answer, holds: answer.holds ?? holds });
    if (answer.state === "unsure") return rest("lost");
    if (answer.state === "failed") return rest("failed");
  }
}

let runs = 0;
const started = (earbuds: Earbuds, name: string, undoes: number | null, steps: Step[]): Run => ({
  id: ++runs,
  session: earbuds.session,
  name,
  undoes,
  steps,
  stays: [],
  state: "busy",
});

/** Writes the changes of a setup. */
export async function apply(earbuds: Earbuds, name: string, changes: readonly Change[]): Promise<void> {
  if (isBusy(run.get()) || !changes.length) return;
  const steps = changes.map(
    ({ id, title, lines, from, to, needs }): Step => ({ id, title, lines, before: from, to, needs, state: "waiting" }),
  );
  run.set(started(earbuds, name, null, steps));
  await carryOn(earbuds);
}

/** Puts the old values back, last change first. What was changed again since then stays. */
export async function undo(earbuds: Earbuds, { run: undoes, name, values, stays }: Undo): Promise<void> {
  if (isBusy(run.get())) return;
  run.set(started(earbuds, name, undoes, []));
  const settings = await earbuds.read();
  if (!settings) return rest("lost");
  const steps: Step[] = [];
  const changed: Stays[] = [];
  for (const { id, title, before, after } of [...values].reverse()) {
    const setting = find(settings, id);
    if (!setting || !equal(setting.now, after)) {
      changed.push({ title, why: "changed" });
      continue;
    }
    const lines = linesOf(earbuds.t, setting, after, before);
    steps.push({ id, title, lines, before: after, to: before, needs: null, state: "waiting" });
  }
  patchRun({ steps: inTurn(steps), stays: [...stays, ...changed] });
  await carryOn(earbuds);
}

/** Goes on after a stop: with the setting that failed once more, or without it and what needs it. */
export async function resume(earbuds: Earbuds, how: "again" | "skip"): Promise<void> {
  const now = run.get();
  if (!now || isBusy(now)) return;
  const failed = now.steps.find((s) => s.state === "failed");
  const steps = now.steps.map((s): Step => {
    if (how === "again") return s === failed ? { ...s, state: "waiting", reason: undefined } : s;
    return s === failed || (s.state === "waiting" && s.needs === failed?.id) ? { ...s, state: "skipped", reason: undefined } : s;
  });
  run.set({ ...now, steps, state: "busy" });
  await carryOn(earbuds);
}

/** An undo as far as it still holds: values changed again since then are not put back. */
export function undoable(all: readonly Undo[], session: number, settings: readonly Setting[]): Undo | null {
  const last = all.find((u) => u.session === session);
  const holds = last?.values.some(({ id, after }) => equal(find(settings, id)?.now ?? null, after));
  return last && holds ? last : null;
}
