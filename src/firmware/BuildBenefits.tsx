import { Check } from "lucide-react";
import { useI18n } from "../i18n";
import type { FirmwareBenefit } from "../lib/models";
import { BENEFIT_TEXT } from "./benefits";

export function BuildBenefits({ benefits }: { benefits: readonly FirmwareBenefit[] }) {
  const { t } = useI18n();
  return (
    <ul className="grid gap-2.5 text-[15px] leading-snug text-ink">
      {benefits.map((b) => (
        <li key={b} className="flex items-start gap-3">
          <Check size={16} aria-hidden className="mt-0.5 flex-none text-ok" />
          {t(BENEFIT_TEXT[b])}
        </li>
      ))}
    </ul>
  );
}
