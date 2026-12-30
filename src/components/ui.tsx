import {
  cloneElement,
  isValidElement,
  useEffect,
  useId,
  useLayoutEffect,
  useRef,
  useState,
  type ButtonHTMLAttributes,
  type ComponentProps,
  type ComponentType,
  type CSSProperties,
  type KeyboardEvent as ReactKeyboardEvent,
  type ReactNode,
} from "react";
import { createPortal } from "react-dom";
import { Check, ChevronDown, ChevronLeft, ChevronRight, LoaderCircle, X } from "lucide-react";
import { useI18n } from "../i18n";
import { useTechNames } from "../techNames";
import { clamp, cx } from "../util";
import { useDialog } from "./useDialog";
import { useDragToClose } from "./useDragToClose";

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
  onClick,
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
      aria-busy={loading || undefined}
      // Not `disabled` while it works: that would throw the keyboard focus away.
      aria-disabled={loading || undefined}
      // `preventDefault` also holds back the form that Enter in a text field would send.
      onClick={loading ? (e) => e.preventDefault() : onClick}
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
  describedBy,
}: {
  checked: boolean;
  onChange: (next: boolean) => void;
  pending?: boolean;
  disabled?: boolean;
  label: string;
  /** The id of its explanation, for screen readers. */
  describedBy?: string;
}) {
  return (
    <button
      type="button"
      role="switch"
      aria-checked={checked}
      aria-label={label}
      aria-describedby={describedBy}
      aria-busy={pending || undefined}
      // Not `disabled` while a write runs: that would throw the keyboard focus away.
      aria-disabled={pending || undefined}
      disabled={disabled}
      className="switch"
      style={pending ? { opacity: 0.85, cursor: "progress" } : undefined}
      onClick={() => !pending && onChange(!checked)}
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
  describedBy,
  className,
}: {
  options: SegOption<T>[];
  /** Null, or a value outside `options`, marks nothing: the earbuds have not told us yet. */
  value: T | null;
  onChange: (v: T) => void;
  pending?: boolean;
  disabled?: boolean;
  tall?: boolean;
  label: string;
  /** The id of its explanation, for screen readers. */
  describedBy?: string;
  className?: string;
}) {
  const at = options.findIndex((o) => o.value === value);
  // Each choice waits for an answer of the earbuds, and people are faster than that. What they
  // tap meanwhile is sent afterwards, the last tap only.
  const [asked, setAsked] = useState<T | null>(null);
  const sent = useRef<T | null>(null);
  const send = (v: T) => {
    sent.current = v;
    onChange(v);
  };
  const choose = (v: T) => {
    if (!pending && v === value) return;
    setAsked(v);
    if (!pending) send(v);
  };
  useEffect(() => {
    if (pending) return;
    if (asked !== null && asked !== (sent.current ?? value)) return send(asked);
    sent.current = null;
    setAsked(null);
    // Only when a write ends: every tap has already been through `choose`.
    // eslint-disable-next-line react-hooks/exhaustive-deps
  }, [pending]);
  // Where the marker stands. On a phone the options of a `tall` one are as wide as their words
  // need: "Transparency" gets the room that "Off" leaves. Two words may stand on two lines.
  const words = options.map(({ label }) => Math.max(label.length / 2, ...label.split(" ").map((w) => w.length)) + 6);
  const sum = (list: number[]) => list.reduce((a, b) => a + b, 0);
  const places = {
    "--from": at / options.length,
    "--size": 1 / options.length,
    "--words": words.map((w) => `${w}fr`).join(" "),
    "--words-from": sum(words.slice(0, Math.max(0, at))) / sum(words),
    "--words-size": (words[at] ?? 0) / sum(words),
  };
  // One Tab stop per group. Arrows only move the focus, because choosing writes to the
  // earbuds: Space or Enter does that.
  const onKeyDown = (e: ReactKeyboardEvent<HTMLDivElement>) => {
    const step =
      e.key === "ArrowRight" || e.key === "ArrowDown" ? 1 : e.key === "ArrowLeft" || e.key === "ArrowUp" ? -1 : 0;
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
      aria-describedby={describedBy}
      aria-busy={pending || undefined}
      data-count={options.length}
      className={cx("seg", tall && "seg-tall", disabled && "opacity-45", className)}
      style={places as CSSProperties}
      onKeyDown={onKeyDown}
    >
      {at >= 0 && <span className="seg-indicator" aria-hidden />}
      {options.map((o, i) => {
        const selected = i === at;
        const waiting = pending && o.value === (asked ?? value);
        const Icon = o.icon;
        return (
          <button
            key={String(o.value)}
            type="button"
            role="radio"
            aria-checked={selected}
            tabIndex={i === Math.max(0, at) ? 0 : -1}
            title={o.hint}
            className="seg-btn"
            disabled={disabled}
            onClick={() => choose(o.value)}
          >
            {waiting ? (
              <Spinner size={tall ? 18 : Icon ? 14 : 11} className={Icon ? "flex-none" : "absolute end-1 top-1"} />
            ) : (
              Icon && <Icon size={tall ? 18 : 14} className={cx("flex-none", selected && "text-coral")} />
            )}
            <span className="seg-label">{o.label}</span>
          </button>
        );
      })}
    </div>
  );
}

/** What `.range` fills: from the start, or from zero when the values go below it. */
function fillOfRange(value: number, min: number, max: number): CSSProperties {
  const share = (v: number) => (v - min) / (max - min);
  if (min >= 0 || max <= 0) return { "--pct": `${share(value) * 100}%` } as CSSProperties;
  // The middle of the 20 px knob stays 10 px away from both ends.
  const at = (v: number) => `calc(10px + ${share(v)} * (100% - 20px))`;
  return { "--from": at(Math.min(value, 0)), "--to": at(Math.max(value, 0)), "--zero": at(0) } as CSSProperties;
}

/**
 * `onChange` follows the finger and is for showing the value. Write to the earbuds in
 * `onCommit`: it fires once, when the drag or key press ends and the value is a new one.
 */
export function RangeSlider({
  value,
  min,
  max,
  step = 1,
  onChange,
  onCommit,
  disabled,
  label,
  valueText,
}: {
  value: number;
  min: number;
  max: number;
  step?: number;
  onChange: (v: number) => void;
  onCommit?: (v: number) => void;
  disabled?: boolean;
  label: string;
  /** What a screen reader says instead of the bare number, e.g. "+3 dB". */
  valueText?: string;
}) {
  const input = useRef<HTMLInputElement>(null);
  /** The value before this drag or key press; null when nothing is being moved. */
  const start = useRef<number | null>(null);
  const byPointer = useRef(false);
  /** The browser took the touch over to scroll the page. Its last value must not count. */
  const cancelled = useRef(false);
  const begin = (pointer: boolean) => {
    cancelled.current = false;
    byPointer.current = pointer;
    start.current ??= value;
  };
  const end = (v: number) => {
    const from = start.current;
    start.current = null;
    if (from !== null && v !== from) onCommit?.(v);
  };
  const endRef = useRef(end);
  endRef.current = end;
  // React's onChange is the browser's `input` event. The real `change` event is the reliable
  // end of a drag, also when the mouse is released next to the slider.
  useEffect(() => {
    const el = input.current;
    const onRealChange = () => byPointer.current && endRef.current(Number(el!.value));
    el?.addEventListener("change", onRealChange);
    return () => el?.removeEventListener("change", onRealChange);
  }, []);
  return (
    <input
      ref={input}
      type="range"
      className={cx("range", min < 0 && max > 0 && "range-signed")}
      aria-label={label}
      aria-valuetext={valueText}
      min={min}
      max={max}
      step={step}
      value={value}
      disabled={disabled}
      style={fillOfRange(value, min, max)}
      onPointerDown={() => begin(true)}
      onKeyDown={() => begin(false)}
      onChange={(e) => !cancelled.current && onChange(Number(e.target.value))}
      onPointerUp={(e) => end(Number(e.currentTarget.value))}
      onKeyUp={(e) => end(Number(e.currentTarget.value))}
      onPointerCancel={() => {
        cancelled.current = true;
        const from = start.current;
        start.current = null;
        if (from !== null) onChange(from);
      }}
      onBlur={(e) => end(Number(e.currentTarget.value))}
    />
  );
}

/**
 * A number people can type. The text stays as typed until Enter, Tab or an arrow key; only
 * then is it limited to the range. Escape or an empty field brings the old value back.
 */
export function NumberField({
  value,
  min,
  max,
  step = 1,
  onCommit,
  label,
  unit,
  disabled,
  className,
}: {
  value: number;
  min: number;
  max: number;
  step?: number;
  onCommit: (v: number) => void;
  label: string;
  unit?: string;
  disabled?: boolean;
  className?: string;
}) {
  const [draft, setDraft] = useState<string | null>(null);
  const commit = (v: number) => {
    setDraft(null);
    if (!Number.isFinite(v)) return;
    const next = clamp(v, min, max);
    if (next !== value) onCommit(next);
  };
  const typed = () => (draft === null || !draft.trim() ? NaN : Number(draft.trim().replace(",", ".")));
  return (
    <span className={cx("relative block", className)}>
      <input
        type="text"
        inputMode={min < 0 ? "text" : "decimal"}
        role="spinbutton"
        aria-label={label}
        aria-valuemin={min}
        aria-valuemax={max}
        aria-valuenow={value}
        aria-valuetext={unit ? `${value} ${unit}` : undefined}
        className={cx("input font-mono tabular", unit && "!pe-10")}
        value={draft ?? String(value)}
        disabled={disabled}
        onFocus={(e) => e.currentTarget.select()}
        onChange={(e) => setDraft(e.target.value)}
        onBlur={() => draft !== null && commit(typed())}
        onKeyDown={(e) => {
          if (e.key === "Enter") commit(typed());
          else if (e.key === "Escape" && draft !== null) {
            e.stopPropagation();
            setDraft(null);
          } else if (e.key === "ArrowUp" || e.key === "ArrowDown") {
            e.preventDefault();
            const from = Number.isFinite(typed()) ? typed() : value;
            const next = from + (e.key === "ArrowUp" ? step : -step);
            // Steps like 0.1 would otherwise leave 0.30000000000000004 behind.
            commit(Number(next.toFixed(4)));
          }
        }}
      />
      {unit && (
        <span aria-hidden className="pointer-events-none absolute inset-y-0 end-3 grid place-items-center text-[12.5px] text-ink-3">
          {unit}
        </span>
      )}
    </span>
  );
}

/**
 * Dialogs hang on the root of the app. Inside a card its `overflow`, or the animation of its
 * page, would hold them in: `fixed` then means "in this card".
 */
function onTop(dialog: ReactNode): ReactNode {
  if (typeof document === "undefined") return dialog;
  return createPortal(dialog, document.getElementById("root") ?? document.body);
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
  useDialog(panelRef, open, onClose);
  if (!open) return null;
  return onTop(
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
        tabIndex={-1}
        role="dialog"
        aria-modal="true"
        aria-labelledby={titleId}
        className="card rise relative w-full max-h-[90dvh] overflow-auto scroll-thin outline-none"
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
          <div className="modal-footer flex flex-wrap justify-end gap-2 border-t border-line px-6 py-4">
            {footer}
          </div>
        )}
      </div>
    </div>,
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
  const titleId = useId();
  const panelRef = useRef<HTMLElement>(null);
  useDialog(panelRef, open, onClose);
  const header = useDragToClose(panelRef, onClose);
  return onTop(
    <div
      // Hidden only once it has slid away, but shown at once: nothing hidden can take the focus.
      className={cx("fixed inset-0 z-50", !open && "invisible transition-[visibility] duration-300")}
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
        aria-labelledby={titleId}
        data-open={open}
        className="sheet-panel outline-none"
      >
        <div className="flex-none border-b border-line max-sm:touch-none" {...header}>
          <span aria-hidden className="mx-auto mt-2.5 block h-1 w-9 rounded-full bg-white/20 sm:hidden" />
          <div className="flex items-center justify-between gap-3 px-6 py-4">
            <h2 id={titleId} className="text-[16px] font-semibold tracking-[-0.01em]">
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
        </div>
        <div className="scroll-thin flex-1 overflow-y-auto px-6 py-5">
          {children}
        </div>
      </aside>
    </div>,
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
  current,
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
  /** Wide layouts: the page of this row is open next to the list. */
  current?: boolean;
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
      {value && <span className="max-w-[45%] flex-none text-end text-[13px] [overflow-wrap:anywhere] text-ink-3">{value}</span>}
      {trailing ?? ((onClick || href) && <ChevronRight size={16} aria-hidden className="flex-none text-ink-3 rtl:rotate-180" />)}
    </>
  );
  const cls = cx("list-row", !Icon && "list-row-plain", current && "mx-1 !w-auto rounded-2xl !bg-white/[0.07] !ps-3 !pe-2.5");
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
    <button id={id} type="button" className={cls} onClick={onClick} disabled={disabled} aria-current={current ? "page" : undefined}>
      {body}
    </button>
  );
}

/** On/off tile for Home. All of it presses the switch. */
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
  const Box = onChange ? "label" : "div";
  return (
    <Box className="tile" data-on={checked}>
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
    </Box>
  );
}

/**
 * One setting inside a card: words, then its control. `stack` puts the control underneath. The
 * words of a switch press it too.
 */
export function SettingRow({
  id,
  helpId,
  title,
  help,
  tech,
  badge,
  stack,
  group,
  found,
  children,
}: {
  id?: string;
  /** For a control that has to name the help itself. A switch gets it from here. */
  helpId?: string;
  title: ReactNode;
  help?: ReactNode;
  tech?: ReactNode;
  badge?: ReactNode;
  stack?: boolean;
  /** Several controls with names of their own: title and help go to all of them together. */
  group?: boolean;
  /** Search landed here: light the row up once. */
  found?: boolean;
  children?: ReactNode;
}) {
  const showTech = useTechNames();
  const ownId = useId();
  const titleId = `${ownId}-title`;
  const describedBy = help ? (helpId ?? `${ownId}-help`) : undefined;
  const flips = isValidElement<ComponentProps<typeof Switch>>(children) && children.type === Switch;
  const Row = flips ? "label" : "div";
  return (
    <Row
      id={id}
      className={cx("setting", stack && "setting-stack", found && "setting-found")}
      {...(group && { role: "group", "aria-labelledby": titleId, "aria-describedby": describedBy })}
    >
      <div className="min-w-0 flex-1">
        <div className="flex flex-wrap items-center gap-2 text-[15px] leading-tight font-medium text-ink">
          <span id={titleId}>{title}</span>
          {badge}
        </div>
        {help && (
          <div id={describedBy} className="mt-1 text-[13px] leading-snug text-ink-3">
            {help}
          </div>
        )}
        {showTech && tech && <div className="mt-1 font-mono text-[12px] text-ink-3">{tech}</div>}
      </div>
      {flips ? cloneElement(children, { describedBy }) : children}
    </Row>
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
  useEffect(() => {
    // Arrow keys walk along the sections in the header. A heading that took the focus would end that.
    if (document.activeElement?.getAttribute("role") === "tab") return;
    heading.current?.focus({ preventScroll: true });
  }, [title]);
  return (
    <div className="subpage grid min-w-0 grid-cols-1 gap-3 sm:gap-5">
      <header>
        {onBack && (
          <button type="button" className="btn btn-ghost -ms-3 -mt-1.5 !h-10 !px-2.5" onClick={onBack}>
            <ChevronLeft size={18} aria-hidden className="rtl:rotate-180" /> {backLabel ?? t("common.back")}
          </button>
        )}
        <h1
          ref={heading}
          tabIndex={-1}
          className="text-[20px] leading-tight font-semibold tracking-[-0.025em] [overflow-wrap:anywhere] !outline-none lg:text-[26px]"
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
    <div className="action-bar" role="group" aria-label={label}>
      {children}
    </div>
  );
}

export interface MenuItem {
  icon: IconType;
  label: string;
  onSelect: () => void;
  disabled?: boolean;
}

/** What the header covers at the top of the screen, and a little air. */
const HEADER_PX = 72;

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
  const [up, setUp] = useState(false);
  const root = useRef<HTMLDivElement>(null);
  const button = useRef<HTMLButtonElement>(null);
  const panel = useRef<HTMLDivElement>(null);
  const id = useId();
  // Upwards when it would end below the screen or behind the tab bar of a phone.
  useLayoutEffect(() => {
    if (!open) return setUp(false);
    const bar = document.querySelector<HTMLElement>(".mobile-tabbar")?.offsetHeight ?? 0;
    const { bottom, height } = panel.current!.getBoundingClientRect();
    setUp(bottom > window.innerHeight - bar && button.current!.getBoundingClientRect().top > height + HEADER_PX);
  }, [open]);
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
        <div ref={panel} id={id} className={cx("menu", up && "menu-up")}>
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
  required,
  invalid,
  describedBy,
}: {
  value: T;
  options: ReadonlyArray<SelectOption<T>>;
  onChange: (v: T) => void;
  pending?: boolean;
  disabled?: boolean;
  label: string;
  className?: string;
  id?: string;
  required?: boolean;
  invalid?: boolean;
  /** Id of the text that explains the choice, or what is missing. */
  describedBy?: string;
}) {
  const { t } = useI18n();
  const known = options.some((o) => o.value === value);
  return (
    <div className={cx("relative min-w-0", className)}>
      <select
        id={id}
        aria-label={label}
        aria-busy={pending || undefined}
        aria-disabled={pending || undefined}
        aria-required={required || undefined}
        aria-invalid={invalid || undefined}
        aria-describedby={describedBy}
        className="input select pe-9"
        value={String(value)}
        disabled={disabled}
        onChange={(e) => {
          if (pending) return;
          const raw = e.target.value;
          const match = options.find((o) => String(o.value) === raw);
          if (match) onChange(match.value);
        }}
      >
        {!known && (
          <option value={String(value)}>{t("common.unknownChoice", { value: String(value) })}</option>
        )}
        {options.map((o) => (
          <option key={String(o.value)} value={String(o.value)}>
            {o.label}
          </option>
        ))}
      </select>
      <span className="pointer-events-none absolute inset-y-0 end-3 grid place-items-center text-ink-3">
        {pending ? <Spinner size={14} /> : <ChevronDown size={15} />}
      </span>
    </div>
  );
}

export function ProgressBar({
  percent,
  label,
  tone = "brand",
  animated,
  className,
}: {
  percent: number;
  /** What is progressing, for screen readers. */
  label?: string;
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
      aria-label={label}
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
