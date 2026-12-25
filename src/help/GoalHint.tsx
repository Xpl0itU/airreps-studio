import { Flag, X } from "lucide-react";
import { useI18n } from "../i18n";
import { clearGoal, useGoal, useGoalLanding } from "./goals";

/**
 * Takes the owner to the section they came for once earbuds are connected, and says in one line
 * what to do there. The line goes away with the section.
 */
export function GoalHint() {
  const { t } = useI18n();
  useGoalLanding();
  const { landed } = useGoal();
  if (!landed?.hint) return null;
  return (
    <div className="notice notice-info items-center !py-1.5 !pe-1.5" role="status" data-testid="goal-hint">
      <Flag size={16} className="flex-none" />
      <p className="min-w-0 flex-1 py-1.5 text-[13.5px]">{t(landed.hint)}</p>
      <button type="button" className="icon-btn !size-10" aria-label={t("common.dismiss")} onClick={clearGoal}>
        <X size={15} />
      </button>
    </div>
  );
}
