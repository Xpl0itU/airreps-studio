import {
  useEffect,
  useId,
  useRef,
  useState,
  type ButtonHTMLAttributes,
  type ComponentType,
  type ReactNode,
} from "react";
import { Check, ChevronDown, ChevronLeft, ChevronRight, LoaderCircle, X } from "lucide-react";
import { useI18n } from "../i18n";
import { useTechNames } from "../techNames";
import { cx } from "../util";

export type IconType = ComponentType<{
  size?: number;
  className?: string;
  strokeWidth?: number;
}>;

export function Spinner({
  size = 16,
  className,
}: {
  size?: number;
  className?: string;
}) {
  return (
    <LoaderCircle size={size} className={cx("spin", className)} aria-hidden />
  );
}

type BtnVariant = "primary" | "secondary" | "ghost" | "danger" | "teal";

export function Button({
  variant = "secondary",
  size,
  icon: Icon,
  loading,
  children,
  className,
  disabled,
  ...rest
}: ButtonHTMLAttributes<HTMLButtonElement> & {
  variant?: BtnVariant;
  size?: "sm" | "lg";
  icon?: IconType;
  loading?: boolean;
}) {
  const iconSize = size === "sm" ? 14 : size === "lg" ? 18 : 16;
  return (
    <button
      type="button"
      className={cx("btn", `btn-${variant}`, size && `btn-${size}`, className)}
      disabled={disabled || loading}
      aria-busy={loading || undefined}
      {...rest}
    >
      {loading ? (
        <Spinner size={iconSize} />
      ) : Icon ? (
        <Icon size={iconSize} />
      ) : null}
      {children}
    </button>
  );
}

export function Card({
  id,
  title,
  icon: Icon,
  eyebrow,
  tech,
  actions,
  children,
  className,
  bodyClassName,
}: {
  id?: string;
  title?: ReactNode;
  icon?: IconType;
  /** A plain-language category. Protocol names belong in `tech`. */
  eyebrow?: ReactNode;
  /** Setting numbers, key IDs, commands: shown only with "Show technical names" on. */
  tech?: ReactNode;
  actions?: ReactNode;
  children: ReactNode;
  className?: string;
  bodyClassName?: string;
}) {
  const showTech = useTechNames();
  const over = eyebrow ?? (showTech ? tech : null);
  return (
    <section id={id} className={cx("card rise", className)}>
      {(title || actions) && (
        <header className="flex items-start justify-between gap-3 px-5 pt-5 pb-1 sm:px-6">
          <div className="flex min-w-0 items-center gap-3">
            {Icon && (
              <span className="grid size-9 flex-none place-items-center rounded-xl border border-line bg-well text-ink-2">
                <Icon size={17} />
              </span>
            )}
            <div className="min-w-0">
              {over && <div className="eyebrow mb-1.5">{over}</div>}
              {title && (
                <h2 className="text-[16px] font-semibold tracking-[-0.015em] text-ink max-sm:leading-snug max-sm:text-balance sm:truncate">
                  {title}
                </h2>
              )}
            </div>
          </div>
          {actions && (
            <div className="flex flex-none items-center gap-2">{actions}</div>
          )}
        </header>
      )}
      <div className={cx("px-5 pt-4 pb-5 sm:px-6 sm:pb-6", bodyClassName)}>
        {children}
      </div>
    </section>
  );
}

export function Switch({
  checked,
  onChange,
  pending,
  disabled,
  label,
}: {
  checked: boolean;
  onChange: (next: boolean) => void;
  pending?: boolean;
  disabled?: boolean;
  label: string;
}) {
  return (
    <button
      type="button"
      role="switch"
      aria-checked={checked}
      aria-label={label}
      aria-busy={pending || undefined}
      disabled={disabled || pending}
      className="switch"
      style={pending ? { opacity: 0.85, cursor: "progress" } : undefined}
      onClick={() => onChange(!checked)}
    >
      <span className="switch-thumb">{pending && <Spinner size={12} />}</span>
    </button>
  );
}

export function ToggleRow({
  icon: Icon,
  title,
  desc,
  checked,
  onChange,
  pending,
  disabled,
  badge,
}: {
  icon?: IconType;
  title: string;
  desc?: ReactNode;
  checked: boolean;
  onChange: (next: boolean) => void;
  pending?: boolean;
  disabled?: boolean;
  badge?: ReactNode;
}) {
  return (
    <div className="flex items-center gap-3.5 py-3">
      {Icon && (
        <span
          className={cx(
            "grid size-8 flex-none place-items-center rounded-[10px] transition-colors",
            checked ? "bg-coral/12 text-coral" : "bg-white/[0.04] text-ink-3",
          )}
        >
          <Icon size={16} />
        </span>
      )}
      <div className="min-w-0 flex-1">
        <div className="flex flex-wrap items-center gap-2 text-[14px] font-medium text-ink">
          {title}
          {badge}
        </div>
        {desc && (
          <div className="mt-0.5 text-[12.5px] leading-snug text-ink-3">
            {desc}
          </div>
        )}
      </div>
      <Switch
        checked={checked}
        onChange={onChange}
        pending={pending}
        disabled={disabled}
        label={title}
      />
    </div>
  );
}

export interface SegOption<T extends string | number> {
  value: T;
  label: string;
  icon?: IconType;
  hint?: string;
}

export function Segmented<T extends string | number>({
  options,
  value,
  onChange,
  pending,
  disabled,
  tall,
  label,
  className,
}: {
  options: SegOption<T>[];
  value: T;
  onChange: (v: T) => void;
  pending?: boolean;
  disabled?: boolean;
  tall?: boolean;
  label: string;
  className?: string;
}) {
  const idx = Math.max(
    0,
    options.findIndex((o) => o.value === value),
  );
  const n = options.length;
  return (
    <div
      role="radiogroup"
      aria-label={label}
      aria-busy={pending || undefined}
      data-count={n}
      className={cx("seg", tall && "seg-tall", className)}
      style={pending ? { cursor: "progress" } : undefined}
    >
      <span
        className="seg-indicator"
        style={{
          left: `calc(3px + ${idx} * ((100% - 6px) / ${n}))`,
          width: `calc((100% - 6px) / ${n})`,
        }}
        aria-hidden
      />
      {options.map((o) => {
        const selected = o.value === value;
        const Icon = o.icon;
        return (
          <button
            key={String(o.value)}
            type="button"
            role="radio"
            aria-checked={selected}
            title={o.hint}
            className="seg-btn"
            disabled={disabled || pending}
            onClick={() => !selected && onChange(o.value)}
          >
            {Icon &&
              (pending && selected ? (
                <Spinner size={tall ? 18 : 14} />
              ) : (
                <Icon
                  size={tall ? 18 : 14}
                  className={cx("flex-none", selected ? "text-coral" : undefined)}
                />
              ))}
            <span className="block max-w-full truncate">{o.label}</span>
          </button>
        );
      })}
    </div>
  );
}

export function RangeSlider({
  value,
  min,
  max,
  step = 1,
  onChange,
  onCommit,
  disabled,
  label,
}: {
  value: number;
  min: number;
  max: number;
  step?: number;
  onChange: (v: number) => void;
  onCommit?: (v: number) => void;
  disabled?: boolean;
  label: string;
}) {
  const pct = ((value - min) / (max - min)) * 100;
  return (
    <input
      type="range"
      className="range"
      aria-label={label}
      min={min}
      max={max}
      step={step}
      value={value}
      disabled={disabled}
      style={{ ["--pct" as string]: `${pct}%` }}
      onChange={(e) => onChange(Number(e.target.value))}
      onPointerUp={(e) =>
        onCommit?.(Number((e.target as HTMLInputElement).value))
      }
      onKeyUp={(e) => onCommit?.(Number((e.target as HTMLInputElement).value))}
    />
  );
}

export function Modal({
  open,
  onClose,
  title,
  children,
  footer,
  width = 560,
}: {
  open: boolean;
  onClose: () => void;
  title: ReactNode;
  children: ReactNode;
  footer?: ReactNode;
  width?: number;
}) {
  const { t } = useI18n();
  const titleId = useId();
  const panelRef = useRef<HTMLDivElement>(null);
  useEffect(() => {
    if (!open) return;
    const onKey = (e: KeyboardEvent) => e.key === "Escape" && onClose();
    window.addEventListener("keydown", onKey);
    panelRef.current
      ?.querySelector<HTMLElement>("textarea, input, button")
      ?.focus();
    return () => window.removeEventListener("keydown", onKey);
  }, [open, onClose]);
  if (!open) return null;
  return (
    <div
      className="fixed inset-0 z-50 grid place-items-center p-4"
      role="presentation"
    >
      <div
        className="absolute inset-0 bg-black/60 backdrop-blur-sm"
        onClick={onClose}
      />
      <div
        ref={panelRef}
        role="dialog"
        aria-modal="true"
        aria-labelledby={titleId}
        className="card rise relative w-full max-h-[90dvh] overflow-auto scroll-thin"
        style={{ maxWidth: width }}
      >
        <div className="flex items-center justify-between gap-3 px-6 pt-5">
          <h2
            id={titleId}
            className="text-[16px] font-semibold tracking-[-0.01em]"
          >
            {title}
          </h2>
          <button
            type="button"
            className="icon-btn"
            onClick={onClose}
            aria-label={t("common.close")}
          >
            <X size={16} />
          </button>
        </div>
        <div className="px-6 pt-4 pb-6">{children}</div>
        {footer && (
          <div className="flex flex-wrap justify-end gap-2 border-t border-line px-6 py-4">
            {footer}
          </div>
        )}
      </div>
    </div>
  );
}

export function Drawer({
  open,
  onClose,
  title,
  children,
}: {
  open: boolean;
  onClose: () => void;
  title: ReactNode;
  children: ReactNode;
}) {
  const { t } = useI18n();
  const panelRef = useRef<HTMLElement>(null);
  useEffect(() => {
    if (!open) return;
    const before = document.activeElement as HTMLElement | null;
    panelRef.current?.focus();
    return () => before?.focus?.();
  }, [open]);
  useEffect(() => {
    if (!open) return;
    const onKey = (e: KeyboardEvent) => e.key === "Escape" && onClose();
    window.addEventListener("keydown", onKey);
    return () => window.removeEventListener("keydown", onKey);
  }, [open, onClose]);
  return (
    <div
      className={cx(
        "fixed inset-0 z-50 transition-[visibility]",
        !open && "invisible",
      )}
      aria-hidden={!open}
      inert={!open}
    >
      <div
        className={cx(
          "absolute inset-0 bg-black/55 backdrop-blur-[2px] transition-opacity duration-300",
          open ? "opacity-100" : "opacity-0",
        )}
        onClick={onClose}
      />
      <aside
        ref={panelRef}
        tabIndex={-1}
        role="dialog"
        aria-modal="true"
        aria-label={typeof title === "string" ? title : undefined}
        data-open={open}
        className="sheet-panel outline-none"
      >
        <span aria-hidden className="mx-auto mt-2.5 h-1 w-9 flex-none rounded-full bg-white/20 sm:hidden" />
        <div className="flex items-center justify-between gap-3 border-b border-line px-6 py-4">
          <h2 className="text-[16px] font-semibold tracking-[-0.01em]">
            {title}
          </h2>
          <button
            type="button"
            className="icon-btn"
            onClick={onClose}
            aria-label={t("common.close")}
          >
            <X size={16} />
          </button>
        </div>
        <div className="scroll-thin flex-1 overflow-y-auto px-6 py-5">
          {children}
        </div>
      </aside>
    </div>
  );
}

/** The panel for details and choices: from the right on a computer, from the bottom on a phone. */
export const Sheet = Drawer;

/** A card made of rows. */
export function ListCard({ children, className }: { children: ReactNode; className?: string }) {
  return <div className={cx("card list-card overflow-hidden", className)}>{children}</div>;
}

/** A row that opens something, or just states a fact when it has no `onClick`. */
export function ListRow({
  icon: Icon,
  title,
  sub,
  value,
  onClick,
  href,
  disabled,
  trailing,
  id,
}: {
  icon?: IconType;
  title: ReactNode;
  sub?: ReactNode;
  /** The current state, right-aligned. */
  value?: ReactNode;
  onClick?: () => void;
  href?: string;
  disabled?: boolean;
  /** Replaces the chevron, e.g. with a switch or a badge. */
  trailing?: ReactNode;
  id?: string;
}) {
  const body = (
    <>
      {Icon && (
        <span className="tile-icon">
          <Icon size={17} />
        </span>
      )}
      <span className="min-w-0 flex-1">
        <span className="block text-[15px] leading-tight font-medium text-ink">{title}</span>
        {sub && <span className="mt-1 block text-[13px] leading-snug text-ink-3">{sub}</span>}
      </span>
      {value && <span className="max-w-[45%] flex-none text-end text-[13px] text-ink-3">{value}</span>}
      {trailing ?? ((onClick || href) && <ChevronRight size={16} aria-hidden className="flex-none text-ink-3 rtl:rotate-180" />)}
    </>
  );
  const cls = cx("list-row", !Icon && "list-row-plain");
  if (href) {
    return (
      <a id={id} className={cls} href={href} target="_blank" rel="noreferrer">
        {body}
      </a>
    );
  }
  if (!onClick) {
    return (
      <div id={id} className={cls}>
        {body}
      </div>
    );
  }
  return (
    <button id={id} type="button" className={cls} onClick={onClick} disabled={disabled}>
      {body}
    </button>
  );
}

/** On/off tile for Home. */
export function Tile({
  icon: Icon,
  title,
  state,
  checked,
  onChange,
  pending,
  disabled,
}: {
  icon: IconType;
  title: string;
  /** Under the title: "On", "Off", or why it can't be switched. */
  state: string;
  checked: boolean;
  /** Without it the tile only shows a state. */
  onChange?: (next: boolean) => void;
  pending?: boolean;
  disabled?: boolean;
}) {
  return (
    <div className="tile" data-on={checked}>
      <span className="tile-icon">
        <Icon size={17} />
      </span>
      {onChange ? (
        <span className="justify-self-end">
          <Switch checked={checked} onChange={onChange} pending={pending} disabled={disabled} label={title} />
        </span>
      ) : (
        <span />
      )}
      <span className="col-span-2 min-w-0 self-end">
        <span className="block text-[14px] leading-tight font-medium text-ink">{title}</span>
        <span className="mt-0.5 block text-[12.5px] text-ink-3">{state}</span>
      </span>
    </div>
  );
}

/** One setting inside a card: words, then its control. `stack` puts the control underneath. */
export function SettingRow({
  id,
  title,
  help,
  tech,
  badge,
  stack,
  found,
  children,
}: {
  id?: string;
  title: ReactNode;
  help?: ReactNode;
  tech?: ReactNode;
  badge?: ReactNode;
  stack?: boolean;
  /** Search landed here: light the row up once. */
  found?: boolean;
  children?: ReactNode;
}) {
  const showTech = useTechNames();
  return (
    <div id={id} className={cx("setting", stack && "setting-stack", found && "setting-found")}>
      <div className="min-w-0 flex-1">
        <div className="flex flex-wrap items-center gap-2 text-[15px] leading-tight font-medium text-ink">
          {title}
          {badge}
        </div>
        {help && <div className="mt-1 text-[13px] leading-snug text-ink-3">{help}</div>}
        {showTech && tech && <div className="mt-1 font-mono text-[12px] text-ink-3">{tech}</div>}
      </div>
      {children}
    </div>
  );
}

/** A page inside a section. Its heading takes the focus, so screen readers announce it. */
export function Subpage({
  title,
  intro,
  onBack,
  backLabel,
  children,
}: {
  title: string;
  intro?: ReactNode;
  /** Leave out on wide layouts where the list stays visible. */
  onBack?: () => void;
  backLabel?: string;
  children: ReactNode;
}) {
  const { t } = useI18n();
  const heading = useRef<HTMLHeadingElement>(null);
  useEffect(() => heading.current?.focus({ preventScroll: true }), [title]);
  return (
    <div className="subpage grid min-w-0 grid-cols-1 gap-3 sm:gap-5">
      <header>
        {onBack && (
          <button type="button" className="btn btn-ghost -ms-3 mb-1 !h-10 !px-2.5" onClick={onBack}>
            <ChevronLeft size={18} aria-hidden className="rtl:rotate-180" /> {backLabel ?? t("common.back")}
          </button>
        )}
        <h1
          ref={heading}
          tabIndex={-1}
          className="text-[20px] leading-tight font-semibold tracking-[-0.025em] outline-none lg:text-[26px]"
        >
          {title}
        </h1>
        {intro && <p className="mt-1.5 max-w-[62ch] text-[14px] leading-relaxed text-ink-2">{intro}</p>}
      </header>
      {children}
    </div>
  );
}

/** The buttons a page is about: fixed above the tab bar on phones, in place on computers. */
export function ActionBar({ children, label }: { children: ReactNode; label: string }) {
  return (
    <>
      <div className="action-bar" role="group" aria-label={label}>
        {children}
      </div>
      <div aria-hidden className="h-[66px] lg:hidden" />
    </>
  );
}

export interface MenuItem {
  icon: IconType;
  label: string;
  onSelect: () => void;
  disabled?: boolean;
}

/** A button with a short menu. Arrow keys move, Escape and a click elsewhere close it. */
export function Menu({
  label,
  trigger,
  triggerClassName,
  items,
  children,
}: {
  label: string;
  trigger: ReactNode;
  triggerClassName?: string;
  items: MenuItem[];
  /** Extra content above the items, such as the language picker. */
  children?: ReactNode;
}) {
  const [open, setOpen] = useState(false);
  const root = useRef<HTMLDivElement>(null);
  const button = useRef<HTMLButtonElement>(null);
  const id = useId();
  useEffect(() => {
    if (!open) return;
    const items = () => Array.from(root.current?.querySelectorAll<HTMLElement>("[role=menuitem]:not(:disabled)") ?? []);
    items()[0]?.focus();
    const onDown = (e: PointerEvent) => {
      if (!root.current?.contains(e.target as Node)) setOpen(false);
    };
    const onKey = (e: KeyboardEvent) => {
      if (e.key === "Escape") {
        setOpen(false);
        button.current?.focus();
        return;
      }
      if (e.key !== "ArrowDown" && e.key !== "ArrowUp") return;
      e.preventDefault();
      const all = items();
      const at = all.indexOf(document.activeElement as HTMLElement);
      all[(at + (e.key === "ArrowDown" ? 1 : -1) + all.length) % all.length]?.focus();
    };
    document.addEventListener("pointerdown", onDown);
    document.addEventListener("keydown", onKey);
    return () => {
      document.removeEventListener("pointerdown", onDown);
      document.removeEventListener("keydown", onKey);
    };
  }, [open]);
  return (
    <div ref={root} className="relative flex-none">
      <button
        ref={button}
        type="button"
        aria-label={label}
        aria-haspopup="menu"
        aria-expanded={open}
        aria-controls={open ? id : undefined}
        className={triggerClassName ?? "icon-btn"}
        onClick={() => setOpen((o) => !o)}
      >
        {trigger}
      </button>
      {open && (
        <div id={id} className="menu">
          {children}
          <div role="menu" aria-label={label} className="grid">
            {items.map(({ icon: Icon, label: text, onSelect, disabled }) => (
              <button
                key={text}
                type="button"
                role="menuitem"
                disabled={disabled}
                className="menu-item"
                onClick={() => {
                  setOpen(false);
                  onSelect();
                }}
              >
                <Icon size={16} /> {text}
              </button>
            ))}
          </div>
        </div>
      )}
    </div>
  );
}

export function CheckItem({
  ok,
  waiting,
  title,
  detail,
}: {
  ok: boolean;
  /** Not evaluated yet (e.g. no package chosen) — neutral instead of failed. */
  waiting?: boolean;
  title: string;
  detail?: ReactNode;
}) {
  return (
    <li className="flex items-start gap-3 py-2.5">
      <span
        className={cx(
          "mt-px grid size-5 flex-none place-items-center rounded-full",
          ok
            ? "bg-ok/15 text-ok"
            : waiting
              ? "border border-line-strong text-ink-3"
              : "bg-bad/15 text-bad",
        )}
      >
        {ok ? (
          <Check size={12} strokeWidth={3} />
        ) : waiting ? (
          <span className="size-1.5 rounded-full bg-ink-3/70" />
        ) : (
          <X size={12} strokeWidth={3} />
        )}
      </span>
      <div className="min-w-0">
        <div
          className={cx(
            "text-[13.5px] font-medium",
            ok ? "text-ink" : "text-ink-2",
          )}
        >
          {title}
        </div>
        {detail && (
          <div className="mt-0.5 text-[12.5px] text-ink-3">{detail}</div>
        )}
      </div>
    </li>
  );
}

export function EmptyState({
  icon: Icon,
  title,
  body,
  action,
}: {
  icon: IconType;
  title: string;
  body: ReactNode;
  action?: ReactNode;
}) {
  return (
    <div className="card rise flex flex-col items-center px-6 py-14 text-center">
      <span className="mb-4 grid size-12 place-items-center rounded-2xl border border-line bg-well text-ink-3">
        <Icon size={22} />
      </span>
      <h3 className="text-[16px] font-semibold">{title}</h3>
      <p className="mt-1.5 max-w-md text-[13.5px] leading-relaxed text-ink-3">
        {body}
      </p>
      {action && <div className="mt-5">{action}</div>}
    </div>
  );
}

export interface SelectOption<T extends string | number> {
  value: T;
  label: string;
}

/** Native select (fully accessible) dressed to match the dark UI. */
export function Select<T extends string | number>({
  value,
  options,
  onChange,
  pending,
  disabled,
  label,
  className,
  id,
}: {
  value: T;
  options: ReadonlyArray<SelectOption<T>>;
  onChange: (v: T) => void;
  pending?: boolean;
  disabled?: boolean;
  label: string;
  className?: string;
  id?: string;
}) {
  const known = options.some((o) => o.value === value);
  return (
    <div className={cx("relative min-w-0", className)}>
      <select
        id={id}
        aria-label={label}
        aria-busy={pending || undefined}
        className="input select pr-9"
        value={String(value)}
        disabled={disabled || pending}
        onChange={(e) => {
          const raw = e.target.value;
          const match = options.find((o) => String(o.value) === raw);
          if (match) onChange(match.value);
        }}
      >
        {!known && (
          <option value={String(value)}>Custom ({String(value)})</option>
        )}
        {options.map((o) => (
          <option key={String(o.value)} value={String(o.value)}>
            {o.label}
          </option>
        ))}
      </select>
      <span className="pointer-events-none absolute inset-y-0 right-3 grid place-items-center text-ink-3">
        {pending ? <Spinner size={14} /> : <ChevronDown size={15} />}
      </span>
    </div>
  );
}

export function ProgressBar({
  percent,
  tone = "brand",
  animated,
  className,
}: {
  percent: number;
  tone?: "brand" | "ok" | "warn" | "bad";
  animated?: boolean;
  className?: string;
}) {
  return (
    <div
      className={cx(
        "h-2.5 overflow-hidden rounded-full bg-white/[0.07]",
        className,
      )}
      role="progressbar"
      aria-valuemin={0}
      aria-valuemax={100}
      aria-valuenow={Math.round(percent)}
    >
      <div
        className="relative h-full overflow-hidden rounded-full transition-[width] duration-700 ease-out"
        style={{
          width: `${Math.max(0, Math.min(100, percent))}%`,
          backgroundColor:
            tone === "bad"
              ? "#f2555a"
              : tone === "ok"
                ? "#5fcf8f"
                : tone === "warn"
                  ? "#f0b44c"
                  : undefined,
          backgroundImage:
            tone === "brand" ? "var(--brand-gradient)" : undefined,
        }}
      >
        {animated && (
          <span aria-hidden className="progress-stripes absolute inset-0" />
        )}
      </div>
    </div>
  );
}
