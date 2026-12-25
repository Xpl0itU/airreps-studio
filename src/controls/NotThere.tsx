import { RefreshCw } from "lucide-react";
import { Button } from "../components/ui";
import { useI18n } from "../i18n";

/** While reading, and when the earbuds do not have the table or did not answer. */
export function NotThere({ value, onRetry }: { value: null | undefined; onRetry: () => void }) {
  const { t } = useI18n();
  if (value === undefined) return <span role="status" aria-label={t("common.reading")} className="skeleton block h-10 rounded-xl" />;
  return (
    <div className="flex flex-wrap items-center gap-x-4 gap-y-2 text-[13px] text-ink-3">
      <span className="min-w-0 flex-1 basis-48">{t("controls2.expert.notReported")}</span>
      <Button size="sm" variant="ghost" icon={RefreshCw} onClick={onRetry}>
        {t("controls2.readAgain")}
      </Button>
    </div>
  );
}
