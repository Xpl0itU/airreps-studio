import { ChevronDown } from "lucide-react";
import { useId, useState } from "react";
import { useI18n } from "../i18n";
import { cx, formatBytes } from "../util";
import type { RecordedMeasurement } from "./store";

/** What a test recorded goes along unless its owner says no, and can be read before it does. */
export function MeasurementField({
  measurement,
  size,
  included,
  disabled,
  onChange,
}: {
  measurement: RecordedMeasurement;
  size: number;
  included: boolean;
  disabled: boolean;
  onChange: (included: boolean) => void;
}) {
  const { t } = useI18n();
  const id = useId();
  const [open, setOpen] = useState(false);
  return (
    <div className="mt-6">
      <label className={cx("report-option", disabled && "report-option-off")}>
        <input
          type="checkbox"
          checked={included}
          disabled={disabled}
          aria-describedby={`${id}-hint`}
          onChange={(e) => onChange(e.target.checked)}
        />
        <span className="min-w-0 flex-1">
          <span className="block text-[14px] font-medium">{t("reports2.measurement.label")}</span>
          <span id={`${id}-hint`} className="report-hint !mt-1 block">
            {t("reports2.measurement.hint", { size: formatBytes(size), n: measurement.lines })}
          </span>
        </span>
      </label>
      <button
        type="button"
        className="report-link mt-1"
        aria-expanded={open}
        aria-controls={`${id}-text`}
        onClick={() => setOpen((v) => !v)}
      >
        <ChevronDown size={15} aria-hidden className={cx("transition-transform", open && "rotate-180")} />
        {t(open ? "report.previewHide" : "reports2.measurement.show")}
      </button>
      {open && (
        <pre
          id={`${id}-text`}
          className="report-preview scroll-thin mt-1.5"
          tabIndex={0}
          aria-label={t("reports2.measurement.aria")}
        >
          {measurement.text}
        </pre>
      )}
    </div>
  );
}
