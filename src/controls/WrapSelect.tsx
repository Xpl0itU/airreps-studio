import { ChevronDown } from "lucide-react";
import { Spinner, type SelectOption } from "../components/ui";

/**
 * A native select whose closed state shows the whole choice, on two lines if it has to. A plain
 * select cuts long ones off on a phone, and two of them then look the same.
 */
export function WrapSelect<T extends string | number>({
  value,
  options,
  onChange,
  label,
  describedBy,
  placeholder,
  pending,
  disabled,
}: {
  value: T | null;
  options: ReadonlyArray<SelectOption<T>>;
  onChange: (v: T) => void;
  label: string;
  /** The id of its explanation, for screen readers. */
  describedBy?: string;
  /** Shown when `value` is null or not in the list. */
  placeholder: string;
  pending?: boolean;
  disabled?: boolean;
}) {
  const current = options.find((o) => o.value === value);
  return (
    <div className="wrap-select" data-disabled={disabled || undefined}>
      <span aria-hidden className={current ? "min-w-0 flex-1" : "min-w-0 flex-1 text-ink-3"}>
        {current?.label ?? placeholder}
      </span>
      <span aria-hidden className="flex-none text-ink-3">
        {pending ? <Spinner size={14} /> : <ChevronDown size={16} />}
      </span>
      <select
        aria-label={label}
        aria-describedby={describedBy}
        aria-busy={pending || undefined}
        aria-disabled={pending || undefined}
        value={current ? String(current.value) : ""}
        disabled={disabled}
        onChange={(e) => {
          const next = options.find((o) => String(o.value) === e.target.value);
          if (next && !pending) onChange(next.value);
        }}
      >
        {!current && (
          <option value="" disabled>
            {placeholder}
          </option>
        )}
        {options.map((o) => (
          <option key={String(o.value)} value={String(o.value)}>
            {o.label}
          </option>
        ))}
      </select>
    </div>
  );
}
