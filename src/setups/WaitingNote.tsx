import { ListChecks, X } from "lucide-react";
import { useI18n } from "../i18n";
import { waiting } from "./state";

/** On the start page, next to the Connect button: the setup from a link that opens after connecting. */
export function WaitingNote() {
  const { t } = useI18n();
  const next = waiting.use();
  if (!next) return null;
  return (
    <div role="status" className="card rise mb-5 flex items-start gap-3 !rounded-2xl p-4 text-start">
      <ListChecks size={17} aria-hidden className="mt-0.5 flex-none text-coral" />
      <p className="min-w-0 flex-1 text-[14px] leading-snug text-ink wrap-anywhere">
        {t("setups.waiting", { name: next.name ?? t("setups.shared") })}
      </p>
      <button
        type="button"
        className="icon-btn -me-2 -my-2 !size-10"
        aria-label={t("common.dismiss")}
        onClick={() => waiting.set(null)}
      >
        <X size={15} />
      </button>
    </div>
  );
}
