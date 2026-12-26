import { useEffect, useId, useMemo, useRef, useState, type PointerEvent as RPointerEvent } from "react";
import { computeFrequencyResponse, type EqBand } from "../lib/peq";
import { useMediaQuery } from "../useMediaQuery";
import { clamp, cx, formatHz } from "../util";

const F_MIN = 20;
const F_MAX = 20000;
const DB = 12;
const LOG_MIN = Math.log10(F_MIN);
const LOG_SPAN = Math.log10(F_MAX) - LOG_MIN;

const GRID_F = [20, 50, 100, 200, 500, 1000, 2000, 5000, 10000, 20000];
const GRID_F_PHONE = [20, 100, 1000, 10000];
const GRID_DB = [12, 6, 0, -6, -12];

function logFreqs(n: number): number[] {
  return Array.from({ length: n }, (_, i) => Math.pow(10, LOG_MIN + (LOG_SPAN * i) / (n - 1)));
}

function useWidth<T extends HTMLElement>() {
  const ref = useRef<T>(null);
  const [w, setW] = useState(0);
  useEffect(() => {
    const el = ref.current;
    if (!el) return;
    const ro = new ResizeObserver(([e]) => setW(e.contentRect.width));
    ro.observe(el);
    setW(el.getBoundingClientRect().width);
    return () => ro.disconnect();
  }, []);
  return [ref, w] as const;
}

/** Follows `target` smoothly; at once for people who asked for less motion. */
function useEased(target: number): number {
  const still = useMediaQuery("(prefers-reduced-motion: reduce)");
  const [value, setValue] = useState(target);
  const from = useRef(target);
  from.current = value;
  useEffect(() => {
    if (still) {
      setValue(target);
      return;
    }
    const [start, t0] = [from.current, performance.now()];
    let frame = requestAnimationFrame(function step(now) {
      const p = Math.min(1, (now - t0) / 260);
      setValue(start + (target - start) * (1 - (1 - p) ** 3));
      if (p < 1) frame = requestAnimationFrame(step);
    });
    return () => cancelAnimationFrame(frame);
  }, [target, still]);
  return value;
}

/** How far a finger may be from a band's dot and still mean it: 44 px across. */
const HANDLE_RADIUS = 22;

/** Small changes should show, and a strong curve must still fit. */
const scaleFor = (vals: readonly number[], least: number) => Math.max(least, ...vals.map((v) => Math.abs(v) * 1.08));

interface Editing {
  selected: number;
  onSelect: (i: number) => void;
  /** Follows the pointer. */
  onBandChange: (i: number, patch: Partial<EqBand>) => void;
  /** The drag is over; `false` when the browser took the touch over. */
  onBandEnd: (kept: boolean) => void;
}

/**
 * The curve over frequency. With `editing` its bands can be dragged: any of them with a mouse,
 * only the selected one with a finger, so that a swipe across the graph scrolls the page.
 */
export function EqGraph({
  bands,
  height,
  added,
  flat = false,
  under,
  words,
  label,
  editing,
}: {
  bands: EqBand[];
  height: number;
  /** The curve to draw when something is added to the bands, such as Tune to my hearing. */
  added?: EqBand[];
  /** Shows the zero line, as while "Hold for original" plays. */
  flat?: boolean;
  /** Another curve behind it in grey, as a function of frequency. */
  under?: (freqs: readonly number[]) => number[];
  /** Bass, voices, treble instead of frequencies. */
  words?: readonly [string, string, string];
  /** What a screen reader says. */
  label: string;
  editing?: Editing;
}) {
  const gid = useId();
  const [wrapRef, width] = useWidth<HTMLDivElement>();
  /** Where the drag started: the band as it was, and the pointer. */
  const drag = useRef<{ i: number; band: EqBand; x: number; y: number } | null>(null);
  const amount = useEased(flat ? 0 : 1);

  const padL = words ? 10 : 32;
  const padR = 10;
  const padT = 12;
  const padB = 24;
  const W = Math.max(width, 240);
  const plotW = W - padL - padR;
  const plotH = height - padT - padB;

  const freqs = useMemo(() => logFreqs(Math.max(80, Math.round(plotW / 4))), [plotW]);
  const total = useMemo(() => computeFrequencyResponse(added ?? bands, freqs), [added, bands, freqs]);
  // While a band can be dragged the scale has to stand still.
  const scale = editing ? DB : scaleFor(total, 8);
  const xOf = (f: number) => padL + ((Math.log10(f) - LOG_MIN) / LOG_SPAN) * plotW;
  // A little past the edge, so that a curve that leaves the graph is seen to leave it.
  const yOf = (db: number) => padT + ((scale - clamp(db, -scale - 3, scale + 3)) / (2 * scale)) * plotH;

  const one = editing ? bands[editing.selected] : undefined;
  const solo = useMemo(() => (one?.enabled ? computeFrequencyResponse([one], freqs) : null), [one, freqs]);

  const behind = useMemo(() => under?.(freqs), [under, freqs]);

  const path = (vals: number[], share = amount) =>
    vals.map((v, i) => `${i ? "L" : "M"}${xOf(freqs[i]).toFixed(1)},${yOf(v * share).toFixed(1)}`).join("");
  const zeroY = yOf(0);
  const filled = (line: string) => `${line}L${xOf(F_MAX).toFixed(1)},${zeroY}L${xOf(F_MIN).toFixed(1)},${zeroY}Z`;
  const curve = path(total);

  const onDown = (e: RPointerEvent<HTMLDivElement>) => {
    if (!editing || e.button !== 0) return;
    const rect = e.currentTarget.getBoundingClientRect();
    const [x, y] = [e.clientX - rect.left, e.clientY - rect.top];
    const near = bands
      .map((b, i) => ({ i, d: Math.hypot(xOf(b.freq) - x, yOf(b.gain) - y) }))
      .filter(({ d }) => d <= HANDLE_RADIUS)
      // The selected dot wins over a closer neighbour, or it could never be picked up again.
      .sort((a, b) => Number(b.i === editing.selected) - Number(a.i === editing.selected) || a.d - b.d)[0];
    if (!near) return;
    if (e.pointerType !== "mouse" && near.i !== editing.selected) return;
    e.preventDefault();
    e.currentTarget.setPointerCapture(e.pointerId);
    editing.onSelect(near.i);
    drag.current = { i: near.i, band: bands[near.i], x: e.clientX, y: e.clientY };
  };

  const onMove = (e: RPointerEvent) => {
    const d = drag.current;
    if (!d) return;
    const f = clamp(d.band.freq * 10 ** (((e.clientX - d.x) / plotW) * LOG_SPAN), F_MIN, F_MAX);
    const freq = f >= 1000 ? Math.round(f / 10) * 10 : Math.round(f);
    const gain = clamp(Math.round((d.band.gain - ((e.clientY - d.y) / plotH) * 2 * DB) * 2) / 2, -DB, DB);
    // With a finger, sideways only counts once it is clearly meant.
    const sideways = !e.shiftKey && Math.abs(e.clientX - d.x) > (e.pointerType === "mouse" ? 2 : 10);
    editing?.onBandChange(d.i, { gain, freq: sideways ? freq : d.band.freq });
  };

  const end = (kept: boolean) => {
    if (!drag.current) return;
    drag.current = null;
    editing?.onBandEnd(kept);
  };

  return (
    <div
      ref={wrapRef}
      className="relative w-full touch-pan-y select-none"
      style={{ height }}
      onPointerDown={onDown}
      onPointerMove={onMove}
      onPointerUp={() => end(true)}
      onPointerCancel={() => end(false)}
    >
      {width > 0 && (
        <svg width={W} height={height} className="block" role="img" aria-label={label}>
          <defs>
            <linearGradient id={`${gid}-stroke`} gradientUnits="userSpaceOnUse" x1={padL} x2={W - padR} y1="0" y2="0">
              <stop offset="0" stopColor="#5ca9be" />
              <stop offset="1" stopColor="#ec645d" />
            </linearGradient>
          </defs>

          {(words ? [6, 0, -6] : GRID_DB).map((d) => (
            <g key={d}>
              <line
                x1={padL}
                x2={W - padR}
                y1={yOf(d)}
                y2={yOf(d)}
                stroke={d === 0 ? "rgba(255,255,255,0.2)" : "rgba(255,255,255,0.06)"}
                strokeDasharray={d === 0 ? "3 4" : undefined}
              />
              {!words && (
                <text x={padL - 7} y={yOf(d) + 3.5} textAnchor="end" className="fill-ink-3 font-mono text-[10.5px]">
                  {d > 0 ? `+${d}` : d}
                </text>
              )}
            </g>
          ))}
          {words
            ? words.map((word, i) => (
                <text
                  key={word}
                  x={[padL, padL + plotW / 2, W - padR][i]}
                  y={height - 7}
                  textAnchor={(["start", "middle", "end"] as const)[i]}
                  className="fill-ink-3 text-[12px]"
                >
                  {word}
                </text>
              ))
            : (plotW < 420 ? GRID_F_PHONE : GRID_F).map((f) => (
                <g key={f}>
                  <line x1={xOf(f)} x2={xOf(f)} y1={padT} y2={padT + plotH} stroke="rgba(255,255,255,0.045)" />
                  <text
                    x={xOf(f)}
                    y={height - 7}
                    textAnchor={f === F_MIN ? "start" : f === F_MAX ? "end" : "middle"}
                    className="fill-ink-3 font-mono text-[10.5px]"
                  >
                    {formatHz(f)}
                  </text>
                </g>
              ))}

          {behind && <path d={path(behind, 1)} fill="none" stroke="rgba(255,255,255,0.3)" strokeWidth={1.5} strokeLinejoin="round" />}
          {solo && <path d={filled(path(solo))} fill="rgba(255,255,255,0.05)" />}
          <path d={filled(curve)} fill={`url(#${gid}-stroke)`} fillOpacity={0.18} />
          <path
            d={curve}
            fill="none"
            stroke={`url(#${gid}-stroke)`}
            strokeWidth={2.5}
            strokeLinejoin="round"
            strokeLinecap="round"
          />

          {editing &&
            amount === 1 &&
            bands.map((b, i) => {
              const [x, y] = [xOf(b.freq), yOf(b.gain)];
              const picked = i === editing.selected;
              return (
                <g
                  key={i}
                  className={cx("cursor-grab", !b.enabled && "opacity-35")}
                  // Where the browser scrolls first, a tap still selects.
                  onClick={() => editing.onSelect(i)}
                >
                  <circle cx={x} cy={y} r={picked ? HANDLE_RADIUS : 14} fill="transparent" />
                  {picked && <circle cx={x} cy={y} r={12} fill="rgba(236,100,93,0.18)" />}
                  <circle
                    cx={x}
                    cy={y}
                    r={picked ? 7.5 : 5.5}
                    fill={picked ? "#ec645d" : "#1c1c1c"}
                    stroke={picked ? "#fff" : "rgba(255,255,255,0.6)"}
                    strokeWidth={1.5}
                  />
                </g>
              );
            })}
        </svg>
      )}
      {/* Holds the finger. Not part of the drawing: phones ignore touch-action inside an svg. */}
      {editing && one && (
        <span
          aria-hidden
          className="absolute size-11 -translate-1/2 cursor-grab touch-none rounded-full"
          style={{ left: xOf(one.freq), top: yOf(one.gain) }}
        />
      )}
    </div>
  );
}

/** Small picture of a curve, given as bands or as a function of frequency. */
export function MiniCurve({
  bands,
  response,
  width = 112,
  height = 34,
  className,
}: {
  bands?: readonly EqBand[];
  response?: (freqs: readonly number[]) => number[];
  width?: number;
  height?: number;
  className?: string;
}) {
  const gid = useId();
  const freqs = useMemo(() => logFreqs(48), []);
  const vals = useMemo(
    () => (response ? response(freqs) : computeFrequencyResponse(bands ?? [], freqs)),
    [bands, response, freqs],
  );
  const x = (i: number) => (i / (freqs.length - 1)) * width;
  const scale = scaleFor(vals, 6);
  const y = (v: number) => height / 2 - (v / scale) * (height / 2 - 2);
  const d = vals.map((v, i) => `${i ? "L" : "M"}${x(i).toFixed(1)},${y(v).toFixed(1)}`).join("");
  return (
    <svg width={width} height={height} viewBox={`0 0 ${width} ${height}`} className={cx("max-w-full", className)} aria-hidden>
      <defs>
        {/* By position, not by outline: a flat line has no outline to fill. */}
        <linearGradient id={gid} gradientUnits="userSpaceOnUse" x1="0" x2={width}>
          <stop offset="0" stopColor="#5ca9be" />
          <stop offset="1" stopColor="#ec645d" />
        </linearGradient>
      </defs>
      <line x1={0} x2={width} y1={height / 2} y2={height / 2} stroke="rgba(255,255,255,0.1)" />
      <path d={d} fill="none" stroke={`url(#${gid})`} strokeWidth={1.75} strokeLinecap="round" />
    </svg>
  );
}

/**
 * A vertical fader, -12 to +12 dB. It moves by as much as the pointer moves and never jumps to
 * it. A finger moves only the selected one, by its handle; anywhere else it scrolls the page.
 */
export function VerticalFader({
  value,
  selected,
  onSelect,
  onChange,
  onEnd,
  disabled,
  label,
  valueText,
  height = 150,
}: {
  value: number;
  selected: boolean;
  onSelect: () => void;
  onChange: (v: number) => void;
  /** The move is over; `false` when the browser took the touch over. */
  onEnd: (kept: boolean) => void;
  disabled?: boolean;
  label: string;
  valueText: string;
  height?: number;
}) {
  const drag = useRef<{ y: number; value: number } | null>(null);
  const track = height - 24;
  const top = 12 + ((DB - value) / (2 * DB)) * track;
  const zero = 12 + track / 2;

  const end = (kept: boolean) => {
    if (!drag.current) return;
    drag.current = null;
    onEnd(kept);
  };
  const jump = (v: number) => {
    onChange(clamp(v, -DB, DB));
    onEnd(true);
  };
  const KEYS: Record<string, number> = {
    ArrowUp: value + 0.5,
    ArrowRight: value + 0.5,
    ArrowDown: value - 0.5,
    ArrowLeft: value - 0.5,
    PageUp: value + 3,
    PageDown: value - 3,
    Home: -DB,
    End: DB,
    "0": 0,
  };
  return (
    <div
      role="slider"
      tabIndex={disabled ? -1 : 0}
      aria-label={label}
      aria-valuemin={-DB}
      aria-valuemax={DB}
      aria-valuenow={value}
      aria-valuetext={valueText}
      aria-orientation="vertical"
      aria-disabled={disabled || undefined}
      // The margin brings the name of the band along, which stands below it.
      className={cx("group relative w-full touch-pan-y scroll-mb-6 rounded-lg outline-none", disabled && "opacity-35")}
      style={{ height }}
      onFocus={onSelect}
      onClick={onSelect}
      onPointerDown={(e) => {
        const onHandle = (e.target as Element).closest("[data-handle]");
        if (disabled || e.button !== 0) return;
        if (e.pointerType !== "mouse" && !(selected && onHandle)) return;
        e.currentTarget.setPointerCapture(e.pointerId);
        drag.current = { y: e.clientY, value };
      }}
      onPointerMove={(e) => {
        const d = drag.current;
        if (d) onChange(clamp(Math.round((d.value - ((e.clientY - d.y) / track) * 2 * DB) * 2) / 2, -DB, DB));
      }}
      onPointerUp={() => end(true)}
      onPointerCancel={() => end(false)}
      onDoubleClick={() => !disabled && jump(0)}
      onKeyDown={(e) => {
        if (disabled || !(e.key in KEYS)) return;
        e.preventDefault();
        jump(KEYS[e.key]);
      }}
    >
      <div className="absolute inset-y-3 left-1/2 w-[4px] -translate-x-1/2 rounded-full bg-white/[0.08]" />
      <div className="absolute left-1/2 h-px w-3.5 -translate-x-1/2 bg-white/25" style={{ top: zero }} />
      <div
        className="absolute left-1/2 w-[4px] -translate-x-1/2 rounded-full"
        style={{ top: Math.min(top, zero), height: Math.abs(top - zero), background: value >= 0 ? "#ec645d" : "#5ca9be" }}
      />
      <div
        data-handle
        className={cx("absolute inset-x-0 -mt-[22px] grid h-11 place-items-center", selected ? "touch-none" : "")}
        style={{ top }}
      >
        <span
          className={cx(
            "h-3 w-6 rounded-[5px] shadow-[0_2px_6px_rgba(0,0,0,0.55)] transition-shadow group-focus-visible:shadow-[0_0_0_3px_rgba(92,169,190,0.7)]",
            selected ? "bg-white" : "bg-[#b9b8b4]",
          )}
        />
      </div>
    </div>
  );
}
