import { TriangleAlert } from "lucide-react";
import { useI18n } from "../../i18n";
import { parseCustomDumpRange } from "../../lib/dumper";
import { textOf } from "../../lib/say";
import { formatBytes, hex32 } from "../../util";

export function CustomDumpRangeFields({
  startText,
  lengthText,
  onStartChange,
  onLengthChange,
  disabled,
}: {
  startText: string;
  lengthText: string;
  onStartChange: (value: string) => void;
  onLengthChange: (value: string) => void;
  disabled?: boolean;
}) {
  const { t } = useI18n();
  const range = parseCustomDumpRange(startText, lengthText);
  const fields = [
    { label: t("lab.dumpCustomStart"), value: startText, placeholder: "0x1A6000", onChange: onStartChange },
    { label: t("lab.dumpCustomLength"), value: lengthText, placeholder: "0x5A000", onChange: onLengthChange },
  ];

  return (
    <div className="well mt-3 px-3.5 py-3" data-custom-dump-range>
      <div className="grid gap-3 sm:grid-cols-2">
        {fields.map((f) => (
          <label key={f.label} className="block min-w-0">
            <span className="block text-[12.5px] font-medium text-ink-2">{f.label}</span>
            <input
              className="input mt-1.5 font-mono"
              value={f.value}
              aria-invalid={!range.ok || undefined}
              autoCapitalize="none"
              spellCheck={false}
              disabled={disabled}
              placeholder={f.placeholder}
              onChange={(e) => f.onChange(e.target.value)}
            />
          </label>
        ))}
      </div>
      {range.ok ? (
        <p className="mt-2.5 font-mono text-[12px] text-ink-3" data-custom-dump-summary>
          {t("lab.dumpCustomSummary", {
            start: hex32(range.startAddr),
            end: hex32(range.endAddr - 1),
            size: formatBytes(range.length),
            pages: range.pages,
          })}
        </p>
      ) : (
        <div className="notice notice-bad mt-3" role="alert" data-custom-dump-error>
          <TriangleAlert size={15} className="mt-0.5 flex-none" />
          <span>{textOf(t, { message: range.error, ...range })}</span>
        </div>
      )}
    </div>
  );
}
