import type { ReactNode } from "react";
import { cx } from "../../util";

/** A native radio button or checkbox with a line of explanation, as large as a finger. */
export function Choice({
  type,
  name,
  checked,
  disabled,
  title,
  children,
  onChange,
  className,
}: {
  type: "radio" | "checkbox";
  name?: string;
  checked: boolean;
  disabled?: boolean;
  title: string;
  children?: ReactNode;
  onChange: (checked: boolean) => void;
  className?: string;
}) {
  return (
    <label
      className={cx(
        "flex min-w-0 items-start gap-3 rounded-xl border px-3.5 py-3 transition-colors",
        checked ? "border-teal/45 bg-teal/[0.07]" : "border-line bg-well hover:border-line-strong",
        disabled ? "cursor-not-allowed opacity-70" : "cursor-pointer",
        className,
      )}
    >
      <input
        type={type}
        name={name}
        className="mt-0.5 size-4 flex-none accent-teal"
        checked={checked}
        disabled={disabled}
        onChange={(e) => onChange(e.target.checked)}
      />
      <span className="min-w-0">
        <span className="block text-[13.5px] font-medium text-ink">{title}</span>
        <span className="mt-0.5 block text-[12.5px] leading-snug text-ink-3">{children}</span>
      </span>
    </label>
  );
}
