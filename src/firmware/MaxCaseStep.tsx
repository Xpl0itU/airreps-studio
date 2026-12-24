import { TriangleAlert } from "lucide-react";
import { useI18n } from "../i18n";

/**
 * A step that must happen before the headset works normally again. Any update, the maker's
 * own too, leaves AirPods Max believing it is in its case, so the button, ANC and head
 * detection are ignored until it has been in the Smart Case once (from a community report on
 * r/AirReps, H25).
 */
export function MaxCaseStep() {
  const { t } = useI18n();
  return (
    <div className="notice notice-warn text-[13px]" data-after-update="max-smart-case">
      <TriangleAlert size={16} aria-hidden className="mt-0.5 flex-none" />
      <div>
        <div className="text-[14px] font-medium text-ink">{t("postFlash.maxSmartCaseTitle")}</div>
        <p className="mt-0.5 leading-relaxed">{t("postFlash.maxSmartCase")}</p>
      </div>
    </div>
  );
}
