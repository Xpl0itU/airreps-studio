import { History } from "lucide-react";
import { useI18n } from "../i18n";
import { Button } from "./ui";

/**
 * Asked before a saved name or serial number is offered to earbuds that nothing identifies
 * as the pair it came from. Putting it back on another pair would mix the two up for good.
 */
export function SamePairQuestion({
  name,
  serial,
  onAnswer,
  className = "",
}: {
  name: string | null;
  serial: string | null;
  onAnswer: (same: boolean) => void;
  className?: string;
}) {
  const { t } = useI18n();
  return (
    <div className={`notice notice-info ${className}`} role="status" data-same-pair>
      <History size={17} aria-hidden className="mt-0.5 flex-none" />
      <div className="min-w-0 flex-1 [overflow-wrap:anywhere]">
        <div className="font-medium text-ink">
          {name ? t("flash.whose.name", { name }) : t("flash.whose.serial", { serial: serial ?? "" })}
        </div>
        <p className="mt-1 text-[13px] leading-snug">{t("flash.whose.why")}</p>
        <div className="mt-3 flex flex-wrap gap-2">
          <Button size="sm" onClick={() => onAnswer(true)}>
            {t("flash.whose.yes")}
          </Button>
          <Button size="sm" variant="ghost" onClick={() => onAnswer(false)}>
            {t("flash.whose.no")}
          </Button>
        </div>
      </div>
    </div>
  );
}
