import type { ControlsApi } from "../controls/writers";
import type { Run } from "./state";

type Translate = ControlsApi["t"];

export interface Outcome {
  tone: "ok" | "info" | "warn";
  title: string;
  body?: string;
}

export const runTitle = (t: Translate, { name, undoes }: Run) => (undoes === null ? name : t("setups.undoTitle", { name }));

/** What became of a run that has ended or was stopped, without a word more than the earbuds confirmed. */
export function outcomeOf(t: Translate, { state, steps, undoes, stays }: Run, gone = state === "lost"): Outcome {
  if (gone) return { tone: "warn", title: t("setups.lost"), body: t("setups.lostBody") };
  const done = steps.filter((s) => s.state === "done").length;
  // A count would be wrong where one was not confirmed, only one earbud took it, or nobody knows.
  const mixed = steps.some((s) => s.state === "sent" || (s.state !== "done" && s.holds !== undefined));
  const progress = mixed ? t("setups.progressMixed") : t("setups.progress", { done, total: steps.length });

  if (state === "failed") {
    const setting = steps.find((s) => s.state === "failed")?.title ?? "";
    return { tone: "warn", title: t("setups.failed", { setting }), body: progress };
  }
  if (state !== "done") return { tone: "warn", title: t("setups.stopped"), body: progress };
  if (stays.some((s) => s.why === "silent")) return { tone: "warn", title: t("setups.undoneNotAll") };
  if (!steps.length && stays.length) return { tone: "info", title: t("setups.undoneNone") };
  if (steps.some((s) => s.state === "sent")) return { tone: "info", title: t("setups.doneSent"), body: t("setups.doneSentBody") };
  if (steps.some((s) => s.state === "skipped")) return { tone: "ok", title: t("setups.doneSkipped"), body: progress };
  return { tone: "ok", title: t(undoes === null ? "setups.done" : "setups.undone") };
}
