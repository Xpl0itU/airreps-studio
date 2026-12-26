import { TriangleAlert } from "lucide-react";
import { Button } from "../components/ui";
import { useI18n } from "../i18n";
import { isIosHost } from "../session";
import { sentences } from "../util";
import { CUT_OFF, MAY_NOT_START } from "./pausedUpdate";
import type { WhichEarbud } from "./run";

/** Stands where advice would send earbuds into the case while one of them has only half an update. */
export function HalfWrittenNotice({ side, onUpdate }: { side: WhichEarbud; onUpdate: () => void }) {
  const { t } = useI18n();
  return (
    <div className="notice notice-warn" data-half-done="advice">
      <TriangleAlert size={16} aria-hidden className="mt-0.5 flex-none" />
      <div className="min-w-0 flex-1 text-[13px]">
        <h2 className="text-[14px] font-medium text-ink">{t(CUT_OFF[side])}</h2>
        <HalfWrittenAdvice side={side} className="mt-0.5 leading-relaxed" />
        <Button variant="primary" className="mt-2.5" onClick={onUpdate}>
          {t("common.openFirmware")}
        </Button>
      </div>
    </div>
  );
}

/** What to do with such an earbud, in place of an answer that would send it into the case. */
export function HalfWrittenAdvice({ side, className }: { side: WhichEarbud; className?: string }) {
  const { t } = useI18n();
  return (
    <p className={className}>
      {sentences([t(MAY_NOT_START[side]), ...(isIosHost() ? [t("help.note.updateIos")] : [])])}
    </p>
  );
}
