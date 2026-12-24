import { useId } from "react";
import type { I18nContextValue } from "../i18n";
import { cx } from "../util";

const PRINTABLE = /^[\x20-\x7e]*$/;

/** What is wrong with a typed serial number; null while it is empty or fine. */
export function serialProblem(raw: string, max: number, t: I18nContextValue["t"], min = 1): string | null {
  const text = raw.trim();
  if (!text) return null;
  if (!PRINTABLE.test(text)) return t("identity.serialAsciiErr");
  if (text.length > max) return t("identity.serialTooLong", { max });
  if (text.length < min) return t("identity.serialTooShort", { min });
  return null;
}

export function SerialInput({
  label,
  tech,
  value,
  max,
  problem,
  note,
  placeholder,
  disabled,
  onChange,
}: {
  label: string;
  tech?: string | null;
  value: string;
  max: number;
  problem: string | null;
  /** Shown next to the counter, such as "Not saved yet". */
  note?: string | null;
  placeholder?: string;
  disabled?: boolean;
  onChange: (next: string) => void;
}) {
  const id = useId();
  const count = value.trim().length;
  return (
    <div>
      <div className="mb-2 flex items-center justify-between gap-3 text-[13px]">
        <span>
          <label htmlFor={id} className="font-medium text-ink-2">
            {label}
          </label>
          {tech && <span className="ms-2 font-mono text-[12px] text-ink-3">{tech}</span>}
        </span>
        <span className="flex items-center gap-2.5">
          {note && <span className="text-warn">{note}</span>}
          <span className={cx("font-mono text-[12px] tabular-nums", count > max ? "text-bad" : "text-ink-3")}>
            {count}/{max}
          </span>
        </span>
      </div>
      <input
        id={id}
        className="input font-mono tracking-[0.04em]"
        value={value}
        placeholder={placeholder}
        spellCheck={false}
        autoComplete="off"
        autoCapitalize="characters"
        disabled={disabled}
        aria-invalid={problem !== null}
        aria-describedby={problem ? `${id}-problem` : undefined}
        onChange={(e) => onChange(e.target.value.toUpperCase())}
      />
      {problem && (
        <p id={`${id}-problem`} className="mt-1.5 text-[13px] text-bad">
          {problem}
        </p>
      )}
    </div>
  );
}
