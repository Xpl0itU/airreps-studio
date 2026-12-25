import { useId } from "react";
import { useI18n, type I18nContextValue } from "../i18n";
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

/** Allowed, but usually a slip: no serial number has a space. */
const hasSpace = (raw: string): boolean => raw.trim().includes(" ");

export function SerialInput({
  label,
  tech,
  value,
  max,
  problem,
  note,
  edited,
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
  /** The owner typed this, so a space in it is worth a word. */
  edited: boolean;
  placeholder?: string;
  disabled?: boolean;
  onChange: (next: string) => void;
}) {
  const id = useId();
  const { t } = useI18n();
  const count = value.trim().length;
  const hint = problem ?? (edited && hasSpace(value) ? t("identity.serialSpace") : null);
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
        aria-describedby={hint ? `${id}-hint` : undefined}
        onChange={(e) => onChange(e.target.value.toUpperCase())}
      />
      {hint && (
        <p id={`${id}-hint`} className={cx("mt-1.5 text-[13px]", problem ? "text-bad" : "text-warn")}>
          {hint}
        </p>
      )}
    </div>
  );
}
