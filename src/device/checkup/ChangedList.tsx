import { Undo2 } from "lucide-react";
import { Button, ListCard } from "../../components/ui";
import { useI18n } from "../../i18n";
import { useSession } from "../../session";
import { settingChange } from "./findings";
import type { Changed } from "./store";

/** What the checks changed on the earbuds. It may not have been the cause, so it can go back. */
export function ChangedList({ changed, onUndo }: { changed: readonly Changed[]; onUndo: (change: Changed) => void }) {
  const { pending } = useSession();
  const { t } = useI18n();
  if (changed.length === 0) return null;
  return (
    <section>
      <h2 className="mb-2.5 text-[15px] font-semibold">{t("check.changedHere")}</h2>
      <ListCard>
        {changed.map((change) => {
          const { id, side } = change.finding;
          const { name, text } = settingChange(change.finding, t);
          return (
            <div key={`${id}-${side}`} className="setting">
              <div className="min-w-0 flex-1">
                <div className="text-[15px] leading-tight font-medium">{name}</div>
                <p className="mt-1 text-[13px] leading-snug text-ink-3">{text}</p>
              </div>
              <Button icon={Undo2} loading={pending.check} onClick={() => onUndo(change)}>
                {t("common.undo")}
              </Button>
            </div>
          );
        })}
      </ListCard>
    </section>
  );
}
