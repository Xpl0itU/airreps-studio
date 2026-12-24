import { RotateCcw, X } from "lucide-react";
import { Button } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";
import { useHrRestore, type HrResetItem } from "./useHrRestore";

const ITEM_LABEL: Record<HrResetItem, MessageKey> = {
  name: "fw.hr.item.name",
  serials: "fw.hr.item.serials",
  icon: "fw.hr.item.icon",
  eq: "fw.hr.item.eq",
};

/** After an HR update: what it reset, and one button to put it back. */
export function HrRestoreNotice() {
  const { t } = useI18n();
  const offer = useHrRestore();
  if (!offer) return null;
  return (
    <div className="notice notice-warn" role="status" data-testid="hr-restore">
      <RotateCcw size={16} aria-hidden className="mt-0.5 flex-none" />
      <div className="min-w-0 flex-1 space-y-2 text-[13px]">
        <div className="font-medium">{t("postFlashRestore.title")}</div>
        <div>
          {t("postFlashRestore.resetList", {
            items: offer.items.map((i) => t(ITEM_LABEL[i])).join(t("postFlashRestore.listSep")),
          })}
        </div>
        <div className="flex flex-wrap items-center gap-2 pt-1">
          <Button
            size="sm"
            variant="primary"
            icon={RotateCcw}
            loading={offer.restoring}
            disabled={offer.restoring}
            onClick={() => void offer.restore()}
          >
            {t("postFlashRestore.restoreBtn")}
          </Button>
          <Button size="sm" variant="ghost" icon={X} disabled={offer.restoring} onClick={offer.keepDefaults}>
            {t("postFlashRestore.dismissBtn")}
          </Button>
        </div>
      </div>
    </div>
  );
}
