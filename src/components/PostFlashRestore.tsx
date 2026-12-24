import { RotateCcw, X } from "lucide-react";
import { GROUP_LABEL, useSettingsOffer } from "../firmware/useSettingsOffer";
import { useI18n } from "../i18n";
import { cx } from "../util";
import { Button } from "./ui";

/**
 * After a firmware update, the next time the same earbuds connect: names the settings
 * the update reset and restores the backup Studio took right before it, in one click.
 * Settings the new firmware does not offer are listed and skipped. Never shown on the
 * connection that took the backup, and nothing is written until the user clicks.
 */
export function PostFlashRestore({ className }: { className?: string }) {
  const { t } = useI18n();
  const offer = useSettingsOffer();
  if (!offer) return null;

  const items = [
    ...(offer.name ? [t("postFlashRestore.nameItem", { name: offer.name })] : []),
    ...offer.reset.map((g) => t(GROUP_LABEL[g])),
  ];
  const join = (list: string[]) => list.join(t("postFlashRestore.listSep"));

  return (
    <div className={cx("notice notice-warn", className)} role="status" data-testid="post-flash-restore">
      <RotateCcw size={16} className="mt-0.5 flex-none" />
      <div className="min-w-0 flex-1 space-y-2 text-[13px]">
        <div className="font-medium">{t("postFlashRestore.title")}</div>
        <div>{t("postFlashRestore.resetList", { items: join(items) })}</div>
        {offer.heySiriTurnedOff && (
          <div className="text-[12.5px]">{t("postFlashRestore.heySiriNote")}</div>
        )}
        {offer.unsupported.length > 0 && (
          <div className="text-[12px] opacity-85">
            {t("postFlashRestore.unsupported", {
              items: join(offer.unsupported.map((g) => t(GROUP_LABEL[g]))),
            })}
          </div>
        )}
        <div className="flex flex-wrap items-center gap-2 pt-1">
          <Button
            size="sm"
            variant="primary"
            icon={RotateCcw}
            disabled={offer.restoring}
            loading={offer.restoring}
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
