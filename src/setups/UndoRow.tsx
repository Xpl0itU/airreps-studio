import { Undo2 } from "lucide-react";
import { Button } from "../components/ui";
import { useAnySent } from "../controls/marks";
import { useI18n, type MessageKey } from "../i18n";
import { cx } from "../util";
import { undo } from "./run";
import type { Setting } from "./settings";
import { showSheet, type Undo } from "./state";
import { useEarbuds, useUndoable } from "./useSetups";

const TEXT: Record<Undo["extent"], MessageKey> = {
  whole: "setups.applied",
  part: "setups.appliedPart",
  halfUndone: "setups.undonePart",
};

/** What the last setup did, and the way back to the values from before. It stays as long as that is possible. */
export function UndoRow({ settings, className }: { settings: Setting[]; className?: string }) {
  const { t } = useI18n();
  const earbuds = useEarbuds();
  const last = useUndoable(settings);
  const written = settings.filter((s) => last?.values.some((v) => v.id === s.id));
  const unconfirmed = useAnySent(written.map((s) => s.key)) && last?.extent !== "halfUndone";
  if (!last || !earbuds) return null;
  const back = () => {
    showSheet();
    void undo(earbuds, last);
  };
  return (
    <div role="status" className={cx("well flex items-center gap-3 py-1.5 ps-4 pe-2", className)}>
      <span className="min-w-0 flex-1 py-1 text-[13.5px] leading-snug text-ink-2 wrap-anywhere">
        {t(unconfirmed ? "setups.appliedSent" : TEXT[last.extent], { name: last.name })}
      </span>
      <Button icon={Undo2} className="!h-10 flex-none" onClick={back}>
        {t("common.undo")}
      </Button>
    </div>
  );
}
