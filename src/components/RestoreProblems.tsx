import { useI18n } from "../i18n";
import { textOf } from "../lib/say";
import { notRestored, type RestoreItem } from "../lib/settingsBackup";
import type { Toast } from "../session";
import { sentences } from "../util";

type Translate = ReturnType<typeof useI18n>["t"];

const line = (t: Translate, item: RestoreItem) =>
  t("flash.restore.line", { item: textOf(t, item), reason: textOf(t, item.why) });

/** What a restore did not put back, each with the reason. */
export function RestoreProblems({ items }: { items: RestoreItem[] }) {
  const { t } = useI18n();
  const problems = items.filter((item) => item.why);
  if (problems.length === 0) return null;
  return (
    <ul className="grid gap-1 text-[13px] leading-snug" data-restore-problems>
      {problems.map((item) => (
        <li key={item.message}>{line(t, item)}</li>
      ))}
    </ul>
  );
}

/** The message after the settings from before an update were put back. */
export function restoreToast(t: Translate, items: RestoreItem[]): Omit<Toast, "id"> {
  const problems = notRestored(items);
  return problems.length > 0
    ? {
        tone: "warning",
        title: t("postFlashRestore.restorePartial"),
        body: sentences(problems.map((item) => line(t, item))),
      }
    : { tone: "success", title: t("postFlashRestore.restoreDone") };
}
