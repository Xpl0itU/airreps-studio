import { Undo2 } from "lucide-react";
import { Button } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";
import { cx } from "../util";
import { undo } from "./run";
import type { Setting } from "./settings";
import { showSheet, type Undo } from "./state";
import { useEarbuds, useUndoable } from "./useSetups";

/** What just happened, and the way back. It stays until it is used or no longer possible. */
export function UndoLine({ text, onUndo, className }: { text: string; onUndo: () => void; className?: string }) {
  const { t } = useI18n();
  return (
    <div role="status" className={cx("well flex items-center gap-3 py-1.5 ps-4 pe-2", className)}>
      <span className="min-w-0 flex-1 py-1 text-[13.5px] leading-snug text-ink-2 wrap-anywhere">{text}</span>
      <Button icon={Undo2} className="!h-10 flex-none" onClick={onUndo}>
        {t("setups.undo")}
      </Button>
    </div>
  );
}

const TEXT: Record<Undo["extent"], MessageKey> = {
  whole: "setups.applied",
  part: "setups.appliedPart",
  halfUndone: "setups.undonePart",
};

/** Puts the values back that the last setup changed. */
export function UndoRow({ settings, className }: { settings: Setting[]; className?: string }) {
  const { t } = useI18n();
  const earbuds = useEarbuds();
  const last = useUndoable(settings);
  if (!last || !earbuds) return null;
  return (
    <UndoLine
      text={t(TEXT[last.extent], { name: last.name })}
      className={className}
      onUndo={() => {
        showSheet();
        void undo(earbuds, last);
      }}
    />
  );
}
