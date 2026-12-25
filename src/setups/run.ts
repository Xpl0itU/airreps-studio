/** Writes a setup, one setting after the other, and puts the old values back. */
import type { Plain } from "../controls/holdings";
import { markOf } from "../controls/marks";
import { askAgain } from "../controls/useControlItems";
import type { ControlsApi } from "../controls/writers";
import type { MessageKey } from "../i18n";
import { reasonOf } from "../lib/say";
import { ignoreDoubleTap } from "../navigation";
import { reportLog } from "../report/sessionLog";
import type { Session } from "../session";
import { outcomeOf, runTitle } from "./outcome";
import { inTurn, type Change } from "./plan";
import { equal, find, inWords, linesOf, readAll, scaleOf, settingsOf, type Setting } from "./settings";
import { isBusy, run, sheet, showSheet, undos, type Reason, type Run, type Stays, type Step, type Undo } from "./state";

type Answer = Pick<Step, "state" | "reason" | "holds" | "says" | "then">;

/** One connection, for as long as it lasts. */
export interface Earbuds {
  session: number;
  t: ControlsApi["t"];
  /** Everything a setup may change, as Studio knows it. Null: these earbuds are gone. */
  read(): Promise<Setting[] | null>;
  /** What one setting holds, asked now. Null: the earbuds don't say. */
  ask(setting: Setting): Promise<Plain[] | null>;
  write(step: Step): Promise<Answer>;
  /** Says outside the sheet what became of a run. */
  tell(title: string, body: string): void;
}

/** What is left to do by hand after some writes, by the name of their control. */
const THEN: Record<string, MessageKey> = { chime: "setups.then.case", hrPress: "setups.then.press" };

const after = (ms: number) => new Promise<undefined>((r) => setTimeout(r, ms));
/** The rest of Studio hears of a lost connection a moment after the write that failed with it. */
const NOTICED_MS = 150;
/** Earbuds that still answer say everything in two or three seconds. */
const ASK_MS = 6000;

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
              said = { title: opts.errorTitle ?? t("session.writeFailed"), body: reasonOf(t, e), error: true };
              reportLog.error("setup", [said.title, e instanceof Error ? e.message : String(e)].join(": "));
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
  const ask = async ({ id, read }: Setting): Promise<Plain[] | null> => {
    if (read) return read();
    const told = await Promise.race([askAgain(quiet().studio), after(ASK_MS)]);
    return (told && find(settingsOf(quiet(), told), id)?.now) ?? null;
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
    ask,
    write: async ({ id, to, before }) => {
      const { t } = api();
      const all = await settings();
      if (!all) return { state: "unsure" };
      const setting = find(all, id);
      if (!setting) return { state: "failed", reason: { title: t("setups.left.notHere"), error: false } };
      if (equal(setting.now, to) && markOf(setting.key) !== "sent") return { state: "done", holds: to };
      const took = (): Answer => ({
        state: markOf(setting.key) === "sent" ? "sent" : "done",
        holds: to,
        then: THEN[setting.key] && t(THEN[setting.key]),
      });

      said = null;
      if (await setting.set(to)) return took();
      const reason = (said as Reason | null) ?? { title: t("session.writeFailed"), error: true };
      if (reason.error) await after(NOTICED_MS);
      if (!connected()) return { state: "unsure" };
      // Earbuds that refuse something say what they hold. After an error only they know: the change
      // may have arrived, and its answer got lost.
      const held = reason.error ? await ask(setting) : (find((await settings()) ?? [], id)?.now ?? null);
      if (!connected()) return { state: "unsure" };
      // What has a `read` of its own is told by one earbud, which can't speak for the other one.
      if (equal(held, to) && !setting.read) return took();
      const failed: Answer = { state: "failed", reason };
      if (!held) return { ...failed, holds: null, says: t("setups.unknown") };
      if (equal(held, before ?? setting.now ?? [])) return failed;
      const half = held.length === 2 && held.some((v, i) => v === to[i]);
      return { ...failed, holds: held, says: half ? t("setups.half") : t("setups.reports", { value: inWords(t, setting, held) }) };
    },
    tell: (title, body) => {
      const { studio, t } = api();
      studio.toast({ tone: "warning", title, body, action: { label: t("setups.show"), run: showSheet } });
    },
  };
}

const patchRun = (patch: Partial<Run>) => {
  const now = run.get();
  if (now) run.set({ ...now, ...patch });
};

function patchStep(at: number, patch: Partial<Step>): void {
  patchRun({ steps: run.get()!.steps.map((s, i) => (i === at ? { ...s, ...patch } : s)) });
}

const isWritten = ({ state }: Step) => state === "done" || state === "sent";

/** The old values of a run, or null when nothing of it can be put back. */
function undoOf({ id, session, name, steps, stays }: Run): Undo | null {
  const written = steps.filter((s) => s.holds !== undefined);
  const values = written.flatMap(({ id, title, before, holds = null }) =>
    before && !equal(holds, before) ? [{ id, title, before, after: holds }] : [],
  );
  if (!values.length) return null;
  const unknown = written.filter((s) => !s.before).map(({ id, title }): Stays => ({ id, title, why: "unknown" }));
  return { run: id, session, name, extent: steps.every(isWritten) ? "whole" : "part", values, stays: [...stays, ...unknown] };
}

/** What an undo has not put back yet, and can still try. */
function restOf(undone: Undo, { steps, stays }: Run): Undo | null {
  const values = undone.values.flatMap((value) => {
    const step = steps.find((s) => s.id === value.id);
    if (!step) return stays.some((s) => s.id === value.id && s.why === "silent") ? [value] : [];
    if (isWritten(step) || (step.holds && equal(step.holds, value.before))) return [];
    return [step.holds === undefined ? value : { ...value, after: step.holds }];
  });
  if (!values.length) return null;
  return { ...undone, values, extent: steps.some(isWritten) ? "halfUndone" : undone.extent };
}

/** Ends or pauses the run, and keeps what it takes to undo it. */
function rest(earbuds: Earbuds, state: Run["state"]): void {
  patchRun({ state });
  const now = run.get()!;
  const others = undos.get().filter((u) => u.session === now.session && u.run !== now.id && u.run !== now.undoes);
  const undone = undos.get().find((u) => u.run === now.undoes);
  const undo = undone ? restOf(undone, now) : now.undoes === null ? undoOf(now) : null;
  undos.set(undo ? [undo, ...others] : others);
  const { tone, title } = outcomeOf(earbuds.t, now);
  if (tone === "warn" && !sheet.get().open) earbuds.tell(runTitle(earbuds.t, now), title);
}

/** Writes what is still waiting. Stops at the first setting that the earbuds do not take. */
async function carryOn(earbuds: Earbuds): Promise<void> {
  for (;;) {
    const now = run.get()!;
    const at = now.steps.findIndex((s) => s.state === "waiting");
    if (at < 0) return rest(earbuds, "done");
    if (now.state === "stopping") return rest(earbuds, "stopped");
    patchStep(at, { state: "writing" });
    const answer = await earbuds.write(now.steps[at]);
    patchStep(at, { holds: undefined, says: undefined, ...answer });
    if (answer.state === "unsure") return rest(earbuds, "lost");
    if (answer.state === "failed") return rest(earbuds, "failed");
  }
}

let runs = 0;

/** Stop appears where the button was that started this, and no second tap is meant for it. */
function begin(now: Run): void {
  ignoreDoubleTap();
  run.set({ ...now, state: "busy" });
}

const newRun = (earbuds: Earbuds, name: string, more: Partial<Run>): Run => ({
  id: ++runs,
  session: earbuds.session,
  name,
  undoes: null,
  steps: [],
  stays: [],
  kept: null,
  state: "busy",
  ...more,
});

/** Writes the changes of a setup. `kept`: under which name the settings from before were saved. */
export async function apply(earbuds: Earbuds, name: string, changes: readonly Change[], kept: string | null = null): Promise<void> {
  if (isBusy(run.get()) || !changes.length) return;
  const steps = changes.map(
    ({ id, title, lines, scale, from, to, needs }): Step => ({ id, title, lines, scale, before: from, to, needs, state: "waiting" }),
  );
  begin(newRun(earbuds, name, { steps, kept }));
  await carryOn(earbuds);
}

/** Puts the old values back, last change first. What was changed again since then stays. */
export async function undo(earbuds: Earbuds, { run: undoes, name, values, stays }: Undo): Promise<void> {
  if (isBusy(run.get())) return;
  begin(newRun(earbuds, name, { undoes }));
  const settings = await earbuds.read();
  if (!settings) return rest(earbuds, "lost");
  const steps: Step[] = [];
  const left: Stays[] = [];
  for (const { id, title, before, after } of [...values].reverse()) {
    const setting = find(settings, id);
    // One answer gets lost easily, and what Studio remembers does not count after a failed write.
    const now = setting && (after && setting.now ? setting.now : await earbuds.ask(setting));
    if (setting && !now && !setting.writeOnly) left.push({ id, title, why: "silent" });
    else if (!setting || (now && after && !equal(now, after))) left.push({ id, title, why: "changed" });
    else if (!equal(now ?? null, before)) {
      const lines = linesOf(earbuds.t, setting, now ?? after, before);
      const scale = scaleOf(earbuds.t, setting);
      steps.push({ id, title, lines, scale, before: now ?? after, to: before, needs: null, state: "waiting" });
    }
  }
  patchRun({ steps: inTurn(steps), stays: [...stays, ...left] });
  await carryOn(earbuds);
}

/**
 * Goes on after a stop: `on` with what is still waiting, `again` with the setting that failed as
 * well, `skip` without that one and what needs it.
 */
export async function resume(earbuds: Earbuds, how: "on" | "again" | "skip"): Promise<void> {
  const now = run.get();
  if (!now || isBusy(now)) return;
  const failed = now.steps.find((s) => s.state === "failed");
  const steps = now.steps.map((s): Step => {
    if (how === "again" && s === failed) return { ...s, state: "waiting", reason: undefined, says: undefined };
    const skipped = how === "skip" && (s === failed || (s.state === "waiting" && s.needs === failed?.id));
    return skipped ? { ...s, state: "skipped", reason: undefined } : s;
  });
  begin({ ...now, steps });
  await carryOn(earbuds);
}

/**
 * The last undo that still holds something: values changed again since then are not put back. One
 * that nobody could read may still be there.
 */
export function undoable(all: readonly Undo[], session: number, settings: readonly Setting[]): Undo | null {
  const last = all.find((u) => u.session === session);
  const holds = last?.values.some(({ id, after }) => {
    const setting = find(settings, id);
    return setting && (!setting.now || !after || equal(setting.now, after));
  });
  return last && holds ? last : null;
}
