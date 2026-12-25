import { Undo2 } from "lucide-react";
import { useI18n } from "../i18n";
import { cx } from "../util";
import { Button } from "./ui";

/**
 * Stands where an entry of the owner's own list was, with the way back. In that place and not in
 * a message at the edge: under a long list nobody would see it, and a dialog keeps the keyboard
 * inside itself.
 */
export function DeletedRow({ name, onUndo, className }: { name: string; onUndo: () => void; className?: string }) {
  const { t } = useI18n();
  return (
    <li className={cx("flex items-center gap-3", className)}>
      <span role="status" className="min-w-0 flex-1 text-[13.5px] leading-snug text-ink-3 wrap-anywhere">
        {t("sound.deleted", { name })}
      </span>
      {/* The button that was pressed is gone, so the focus would be too. */}
      <Button autoFocus icon={Undo2} className="!h-10 flex-none" onClick={onUndo}>
        {t("common.undo")}
      </Button>
    </li>
  );
}
