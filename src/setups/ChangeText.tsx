import { ArrowRight } from "lucide-react";
import { useI18n } from "../i18n";
import type { Line } from "./settings";

/** The old value and the new one, on a line for each earbud where they differ, and what the numbers mean. */
export function ChangeText({ lines, scale }: { lines: Line[]; scale: string | null }) {
  const { t } = useI18n();
  return (
    <span className="mt-1 grid gap-0.5 text-[13.5px] leading-snug">
      {lines.map(({ side, from, to }) => {
        const old = from ?? t("common.notReported");
        return (
          <span key={side} className="flex gap-2">
            {side && <span className="flex-none text-ink-3">{t(side === "left" ? "common.left" : "common.right")}</span>}
            {from === to ? (
              <span className="font-medium text-ink">{to}</span>
            ) : (
              <>
                <span className="sr-only">{t("setups.arrow", { from: old, to })}</span>
                <span aria-hidden className="min-w-0 break-keep wrap-anywhere">
                  <span className="text-ink-3">{old}</span>
                  <ArrowRight size={13} className="mx-1.5 inline-block align-[-2px] text-ink-3 rtl:rotate-180" />
                  <span className="font-medium text-ink">{to}</span>
                </span>
              </>
            )}
          </span>
        );
      })}
      {scale && <span className="text-[13px] text-ink-3">{scale}</span>}
    </span>
  );
}
