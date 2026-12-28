import { useI18n, type MessageKey } from "../i18n";
import { BRAVE_WEB_BLUETOOTH_FLAG } from "../lib/connectGuidance";
import { cx } from "../util";

export function GuidanceSteps({
  heading,
  steps,
  ordered,
}: {
  heading: MessageKey;
  steps: MessageKey[];
  ordered: boolean;
}) {
  const { t } = useI18n();
  if (steps.length === 0) return null;
  const List = ordered ? "ol" : "ul";
  return (
    <>
      <div className="eyebrow mt-3.5">{t(heading)}</div>
      <List
        className={cx(
          "mt-2 space-y-1.5 ps-5 text-[13px] leading-relaxed text-ink-2",
          ordered ? "list-decimal" : "list-disc",
        )}
      >
        {steps.map((key) => (
          <li key={key}>{t(key, { flag: BRAVE_WEB_BLUETOOTH_FLAG })}</li>
        ))}
      </List>
    </>
  );
}
