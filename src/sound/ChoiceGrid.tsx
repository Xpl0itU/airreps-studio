import type { KeyboardEvent } from "react";
import { Check } from "lucide-react";
import { Spinner } from "../components/ui";
import { cx } from "../util";

/**
 * One choice out of several with names of any length: they wrap instead of being cut off.
 * Like `Segmented` it is one Tab stop, arrows move, Space or Enter chooses.
 */
export function ChoiceGrid<T extends number>({
  label,
  options,
  value,
  pending,
  onChange,
}: {
  label: string;
  options: ReadonlyArray<{ value: T; label: string }>;
  /** Null marks nothing: the earbuds have not told us. */
  value: T | null;
  pending?: boolean;
  onChange: (v: T) => void;
}) {
  const at = options.findIndex((o) => o.value === value);
  const onKeyDown = (e: KeyboardEvent<HTMLDivElement>) => {
    const step = { ArrowRight: 1, ArrowDown: 1, ArrowLeft: -1, ArrowUp: -1 }[e.key];
    if (!step) return;
    const buttons = Array.from(e.currentTarget.querySelectorAll<HTMLElement>("[role=radio]"));
    const from = buttons.indexOf(document.activeElement as HTMLElement);
    if (from < 0) return;
    e.preventDefault();
    buttons[(from + step + buttons.length) % buttons.length].focus();
  };
  return (
    <div
      role="radiogroup"
      aria-label={label}
      aria-busy={pending || undefined}
      className="grid grid-cols-[repeat(auto-fill,minmax(120px,1fr))] gap-2"
      onKeyDown={onKeyDown}
    >
      {options.map((o, i) => (
        <button
          key={o.value}
          type="button"
          role="radio"
          aria-checked={i === at}
          aria-disabled={pending || undefined}
          tabIndex={i === Math.max(0, at) ? 0 : -1}
          onClick={() => i !== at && !pending && onChange(o.value)}
          className={cx(
            "flex min-h-12 items-center justify-between gap-2 rounded-xl border px-3 py-2 text-start text-[14px] leading-tight font-medium",
            i === at ? "border-coral/50 bg-coral/10 text-ink" : "border-line-strong bg-raised/60 text-ink-2 hover:text-ink",
          )}
        >
          <span className="min-w-0 wrap-anywhere">{o.label}</span>
          {i === at && (pending ? <Spinner size={15} /> : <Check size={16} className="flex-none text-coral" />)}
        </button>
      ))}
    </div>
  );
}
