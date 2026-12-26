import { nothingInstalled, oneOfTwoInstalled } from "../lib/afterUpdate";
import type { FotaProgress } from "../lib/fota";
import { canContinueLater } from "../lib/fotaResume";
import { STEP, type RunFailure, type RunProgress, type Step } from "./run";

/** Below this the engine compares the first earbud, and the second still has to be written. */
const LAST_COMPARE_FROM = 90;

const STEP_OF: Record<FotaProgress["stage"], Step> = {
  preflight: STEP.check,
  "query-partition": STEP.check,
  "start-transaction": STEP.prepare,
  erase: STEP.prepare,
  program: STEP.copy,
  "integrity-check": STEP.compare,
  "ready-to-commit": STEP.compare,
  committing: STEP.restart,
  complete: STEP.restart,
};

/** Airoha engines (TB and HR) write one earbud after the other and compare each on its own. */
export function airohaProgress(p: FotaProgress): RunProgress {
  const comparesFirst = p.stage === "integrity-check" && p.percent < LAST_COMPARE_FROM;
  return {
    step: comparesFirst ? STEP.copy : STEP_OF[p.stage],
    percent: p.percent,
    bud: p.bud,
    ...(p.stage === "program" ? { done: p.pagesWritten, total: p.pagesTotal } : {}),
    // Only what is written completely gets compared.
    ...(p.stage === "integrity-check" ? { fill: 1 } : {}),
    report: p,
  };
}

/**
 * Follows an Airoha update, for what is certain when it stops. These chips write to a spare area
 * and switch over last.
 */
export function followAiroha() {
  let last: FotaProgress | null = null;
  // The second earbud starts from the beginning again, so the last report alone does not tell.
  let wrote = false;
  return {
    report(p: FotaProgress): RunProgress {
      last = p;
      wrote ||= !["preflight", "query-partition", "start-transaction"].includes(p.stage);
      return airohaProgress(p);
    },
    /** `installing`: the error comes from the last step, which installs the update. */
    ending(error: unknown, installing: boolean): Pick<RunFailure, "aftermath" | "canContinue"> {
      if (installing && !nothingInstalled(error)) {
        return { aftermath: oneOfTwoInstalled(error) ? "one-of-two" : "unknown", canContinue: false };
      }
      return { aftermath: wrote ? "old-version-runs" : "nothing-written", canContinue: canContinueLater(last) };
    },
  };
}
