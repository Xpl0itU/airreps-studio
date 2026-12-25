import { useEffect, useMemo, useRef, useState, type PointerEvent, type ReactNode } from "react";
import { RefreshCw } from "lucide-react";
import {
  DRAIN_MAX_GAP_MS,
  appendBatteryPoint,
  chartStart,
  compareDrain,
  drainsAlike,
  estimateBudsDrain,
  estimateDrain,
  loadBatteryHistory,
  recordBatteryReading,
  saveBatteryHistory,
  splitHoursMinutes,
  type BatteryPoint,
  type DrainComparison,
  type DrainEstimate,
} from "../lib/batteryHistory";
import { DoubleTapGuard } from "./DoubleTapGuard";
import { Button, Segmented } from "./ui";
import { useI18n, type Locale } from "../i18n";
import { useSession } from "../session";
import { cx } from "../util";

/** Series colours, validated as a categorical set against the dark surface (#1c1c1c). */
const SERIES = [
  { key: "l", color: "#ec645d", labelKey: "common.left", dashed: false },
  { key: "r", color: "#3f9fe0", labelKey: "common.right", dashed: false },
  { key: "c", color: "#b8901c", labelKey: "common.case", dashed: true },
] as const;

type SeriesKey = (typeof SERIES)[number]["key"];

/** History of pairs without a stable key, kept until the page is closed. */
const inMemory = new Map<string, BatteryPoint[]>();

/**
 * Record each battery reading the app already has, per device, and return the history.
 * Readings only change when the earbuds report something, so this adds no radio traffic.
 * With `persist` off (no address or serial to key on) the history lives in memory only.
 */
export function useBatteryHistory(
  deviceKey: string | null,
  reading: Omit<BatteryPoint, "t"> | null,
  readAt: number,
  persist: boolean,
): [BatteryPoint[], () => void] {
  const [points, setPoints] = useState<BatteryPoint[]>([]);
  useEffect(() => {
    setPoints(!deviceKey ? [] : persist ? loadBatteryHistory(deviceKey) : (inMemory.get(deviceKey) ?? []));
  }, [deviceKey, persist]);

  const sig = reading
    ? [reading.l, reading.r, reading.c, reading.chL, reading.chR, reading.chC].join(",")
    : "";
  useEffect(() => {
    // Without a time nothing was read yet. Opening a page is no new reading.
    if (!deviceKey || !reading || readAt <= 0) return;
    const point = { t: readAt, ...reading };
    if (persist) setPoints(recordBatteryReading(deviceKey, point));
    else {
      const next = appendBatteryPoint(inMemory.get(deviceKey) ?? [], point);
      inMemory.set(deviceKey, next);
      setPoints(next);
    }
    // `sig` captures every field of `reading`.
    // eslint-disable-next-line react-hooks/exhaustive-deps
  }, [deviceKey, sig, readAt, persist]);

  const clear = () => {
    if (deviceKey && persist) saveBatteryHistory(deviceKey, []);
    if (deviceKey) inMemory.delete(deviceKey);
    setPoints([]);
  };
  return [points, clear];
}

export function useDrainEstimate(points: BatteryPoint[]): DrainEstimate | null {
  return useMemo(() => estimateBudsDrain(points), [points]);
}

export function useFormatDuration() {
  const { t } = useI18n();
  return (hours: number) => {
    const { h, m } = splitHoursMinutes(hours);
    return h === 0
      ? t("battHist.durM", { m })
      : m === 0
        ? t("battHist.durH", { h })
        : t("battHist.durHM", { h, m });
  };
}

/** One-line drain summary for the hero meta row. */
export function DrainSummary({ estimate }: { estimate: DrainEstimate }) {
  const { t } = useI18n();
  const fmt = useFormatDuration();
  return (
    <span
      className="text-[11.5px] leading-tight text-ink-3"
      title={t("battHist.estimateNote")}
    >
      {t("battHist.drainShort", {
        rate: estimate.ratePerHour.toFixed(estimate.ratePerHour < 10 ? 1 : 0),
        time: fmt(estimate.hoursLeft),
      })}
    </span>
  );
}

const rateText = (rate: number) => rate.toFixed(rate < 10 ? 1 : 0);

/** Seven days of readings can't come back, so the button asks first. */
function ClearHistory({ onClear }: { onClear: () => void }) {
  const { t } = useI18n();
  // Null until it was asked once: the button takes the focus back, but not on its first showing.
  const [asking, setAsking] = useState<boolean | null>(null);
  return (
    <DoubleTapGuard screen={asking ? "ask" : "idle"}>
      {asking ? (
        <div role="group" aria-label={t("battHist.clearAsk")} className="flex flex-wrap items-center gap-2">
          <span className="basis-full text-ink-2">{t("battHist.clearAsk")}</span>
          <Button size="sm" autoFocus onClick={() => setAsking(false)}>
            {t("battHist.clearNo")}
          </Button>
          <Button size="sm" variant="danger" onClick={onClear}>
            {t("battHist.clear")}
          </Button>
        </div>
      ) : (
        <Button size="sm" variant="ghost" autoFocus={asking === false} onClick={() => setAsking(true)} className="-mx-3">
          {t("battHist.clear")}
        </Button>
      )}
    </DoubleTapGuard>
  );
}

/** The words above the chart: time left, each side's drain, and whether one side is worse. */
function DrainText({
  points,
  estimate,
  comparison,
  charging,
}: {
  points: BatteryPoint[];
  estimate: DrainEstimate | null;
  comparison: DrainComparison | null;
  charging: boolean;
}) {
  const { t } = useI18n();
  const fmt = useFormatDuration();
  if (charging) return <p className="text-[14px] leading-relaxed text-ink-2">{t("battHist.charging")}</p>;
  if (!estimate) return <p className="text-[14px] leading-relaxed text-ink-2">{t("battHist.noEstimate")}</p>;
  const sides = (["l", "r"] as const).flatMap((side) => {
    const drain = estimateDrain(points, side);
    return drain ? [{ side, drain }] : [];
  });
  return (
    <div className="grid gap-3">
      <p className="text-[17px] leading-snug font-semibold tracking-[-0.015em]">
        {t("battHist.left", { time: fmt(estimate.hoursLeft) })}
      </p>
      {sides.length === 2 && (
        <ul className="grid gap-1 text-[14px] text-ink-2">
          {sides.map(({ side, drain }) => (
            <li key={side}>
              {t(side === "l" ? "battHist.sideLeft" : "battHist.sideRight", {
                rate: rateText(drain.ratePerHour),
                time: fmt(drain.hoursLeft),
              })}
            </li>
          ))}
        </ul>
      )}
      {comparison && (
        <p className={cx("text-[13px] leading-relaxed", comparison.faster ? "notice notice-warn" : "text-ink-3")}>
          {/* Without numbers: measured over another stretch than the two lines above, they differ. */}
          {t(
            comparison.faster === "l"
              ? "battHist.unevenLeft"
              : comparison.faster === "r"
                ? "battHist.unevenRight"
                : drainsAlike(comparison)
                  ? "battHist.even"
                  : "battHist.unclear",
          )}
        </p>
      )}
    </div>
  );
}

const RANGES = { day: 24 * 60 * 60_000, week: 7 * 24 * 60 * 60_000 } as const;
type RangeId = keyof typeof RANGES;

interface Segment {
  x0: number;
  x1: number;
  y: number;
}

function stepSegments(
  points: BatteryPoint[],
  key: SeriesKey,
  start: number,
  end: number,
): Segment[] {
  const span = end - start;
  const out: Segment[] = [];
  const known = points.filter((p) => p[key] !== null);
  for (let i = 0; i < known.length; i++) {
    const p = known[i];
    const next = known[i + 1];
    // Hold a level until the next reading, but not across a long silence.
    const until = Math.min(next ? next.t : end, p.t + DRAIN_MAX_GAP_MS, end);
    if (until <= start) continue;
    const from = Math.max(p.t, start);
    out.push({ x0: (from - start) / span, x1: (until - start) / span, y: p[key] as number });
  }
  return out;
}

function segmentsToPath(segs: Segment[], w: number, h: number): string {
  let d = "";
  let prev: Segment | null = null;
  for (const s of segs) {
    const x0 = s.x0 * w;
    const x1 = s.x1 * w;
    const y = h - (s.y / 100) * h;
    if (prev && Math.abs(prev.x1 - s.x0) < 1e-9) d += `V${y.toFixed(2)}H${x1.toFixed(2)}`;
    else d += `M${x0.toFixed(2)},${y.toFixed(2)}H${x1.toFixed(2)}`;
    prev = s;
  }
  return d;
}

function chargingSpans(points: BatteryPoint[], start: number, end: number) {
  const span = end - start;
  const out: Array<{ x0: number; x1: number }> = [];
  for (let i = 0; i < points.length; i++) {
    const p = points[i];
    if (p.chL !== true && p.chR !== true) continue;
    const until = Math.min(points[i + 1]?.t ?? end, p.t + DRAIN_MAX_GAP_MS, end);
    if (until <= start) continue;
    out.push({ x0: (Math.max(p.t, start) - start) / span, x1: (until - start) / span });
  }
  return out;
}

/** The words are in the language of Studio, the clock as people have it: English alone would mean AM and PM. */
const { hourCycle } = new Intl.DateTimeFormat([], { hour: "numeric" }).resolvedOptions();

/** Precise enough that the marks of one chart differ. */
function formatTick(t: number, span: number, locale: Locale): string {
  const d = new Date(t);
  const time = { hour: "2-digit", minute: "2-digit", hourCycle } as const;
  if (span <= RANGES.day) return d.toLocaleTimeString(locale, time);
  return d.toLocaleDateString(locale, { weekday: "short", ...(span < 3 * RANGES.day ? time : { day: "numeric" }) });
}

const W = 600;
const H = 150;

/** Readings come in on their own. A recent one needs no remark, an old one may no longer be true. */
export const FRESH_MS = 2 * 60_000;

/** "4 min. ago", in the words of the language itself. */
export function readingAge(ageMs: number, locale: Locale): string {
  const minutes = Math.max(1, Math.round(ageMs / 60_000));
  const [value, unit] =
    minutes < 60
      ? ([minutes, "minute"] as const)
      : minutes < 48 * 60
        ? ([Math.floor(minutes / 60), "hour"] as const)
        : ([Math.floor(minutes / 1440), "day"] as const);
  return new Intl.RelativeTimeFormat(locale, { style: "short" }).format(-value, unit);
}

const seriesOf = (points: BatteryPoint[]) => SERIES.filter((s) => points.some((p) => p[s.key] !== null));

/** What was read last, part by part. With `lines` it also says which line in the chart is which. */
function Levels({ points, age, lines, children }: { points: BatteryPoint[]; age: number; lines?: boolean; children?: ReactNode }) {
  const { t, locale } = useI18n();
  const latest = points[points.length - 1];
  return (
    <div className={cx("flex flex-wrap items-center gap-x-4 gap-y-1.5 text-ink-2", lines ? "text-[13px]" : "text-[15px]")}>
      {seriesOf(points).map((s) => (
        <span key={s.key} className="inline-flex items-center gap-1.5">
          {lines && (
            <svg width="16" height="6" aria-hidden>
              <line
                x1="1" x2="15" y1="3" y2="3"
                stroke={s.color} strokeWidth="2" strokeLinecap="round"
                strokeDasharray={s.dashed ? "3 3" : undefined}
              />
            </svg>
          )}
          {t(s.labelKey)}
          {latest[s.key] !== null && <span className={lines ? "text-ink-3" : "text-ink"}>{latest[s.key]}%</span>}
        </span>
      ))}
      {children}
      {age >= FRESH_MS && <span className="text-ink-3">{t("home.battery.updated", { age: readingAge(age, locale) })}</span>}
    </div>
  );
}

/** The levels are often the same as before, so it also says when they were read. */
function ReadNow({ readAt }: { readAt: number }) {
  const { refreshBattery, pending, fotaLock } = useSession();
  const { t, locale } = useI18n();
  const [askedAt, setAskedAt] = useState(Infinity);
  const read = () => {
    setAskedAt(Date.now());
    void refreshBattery();
  };
  return (
    <div className="flex flex-wrap items-center gap-x-4 gap-y-2">
      <Button className="max-sm:w-full" icon={RefreshCw} loading={pending.battery} disabled={fotaLock} onClick={read}>
        {t("device.battery.refresh")}
      </Button>
      <p role="status" className="text-[13px] text-ink-3 empty:hidden">
        {!pending.battery &&
          readAt >= askedAt &&
          t("battHist.readAt", { time: new Date(readAt).toLocaleTimeString(locale, { timeStyle: "medium", hourCycle }) })}
      </p>
    </div>
  );
}

export function BatteryHistoryPanel({
  points,
  estimate,
  charging,
  onClear,
  now,
  readAt,
}: {
  points: BatteryPoint[];
  estimate: DrainEstimate | null;
  charging: boolean;
  onClear: () => void;
  now: number;
  /** When the battery was last read, also when that brought nothing new. */
  readAt: number;
}) {
  const { t } = useI18n();
  const comparison = useMemo(() => compareDrain(points), [points]);
  const [picked, setPicked] = useState<RangeId | null>(null);
  const latest = points.at(-1)?.t ?? 0;
  const end = Math.max(now, latest);
  const age = end - Math.max(readAt, latest);
  const starts = { day: chartStart(points, end, RANGES.day), week: chartStart(points, end, RANGES.week) };
  const few = starts.day === null && starts.week === null;
  const range = picked ?? (starts.day === null ? "week" : "day");
  const start = starts[range];
  return (
    <div className="grid gap-4">
      {(!few || estimate || charging) && (
        <DrainText points={points} estimate={estimate} comparison={comparison} charging={charging} />
      )}
      {/* Both ranges show the same while everything is from the last 24 hours. */}
      {!few && points[0].t < end - RANGES.day && (
        <Segmented
          options={[
            { value: "day", label: t("battHist.range24h") },
            { value: "week", label: t("battHist.range7d") },
          ]}
          value={range}
          onChange={setPicked}
          label={t("battHist.rangeAria")}
        />
      )}
      {start !== null ? (
        <Plot points={points} start={start} end={end} age={age} />
      ) : (
        <>
          {points.length > 0 && <Levels points={points} age={age} />}
          <p className="max-w-[62ch] text-[14px] leading-relaxed text-ink-2">{t(few ? "battHist.few" : "battHist.fewHere")}</p>
        </>
      )}
      <div className="flex flex-wrap items-center justify-between gap-x-4 gap-y-2 text-[13px] leading-relaxed text-ink-3">
        <span className="max-w-[56ch]">{t("battHist.passiveNote")}</span>
        {points.length > 0 && <ClearHistory onClear={onClear} />}
      </div>
      <ReadNow readAt={readAt} />
    </div>
  );
}

function Plot({ points, start, end, age }: { points: BatteryPoint[]; start: number; end: number; age: number }) {
  const { t, locale } = useI18n();
  const [hover, setHover] = useState<number | null>(null);
  const plotRef = useRef<HTMLDivElement>(null);
  const visible = points.filter((p) => p.t >= start);
  const series = seriesOf(points);
  const paths = series.map((s) => ({
    ...s,
    d: segmentsToPath(stepSegments(points, s.key, start, end), W, H),
  }));
  const chargeSpans = chargingSpans(points, start, end);

  const hoverPoint =
    hover === null
      ? null
      : [...points].reverse().find((p) => p.t <= start + hover * (end - start)) ?? null;

  const onMove = (e: PointerEvent<HTMLDivElement>) => {
    const r = plotRef.current?.getBoundingClientRect();
    if (!r || r.width === 0) return;
    setHover(Math.max(0, Math.min(1, (e.clientX - r.left) / r.width)));
  };

  return (
    <>
      <Levels points={points} age={age} lines>
        {chargeSpans.length > 0 && (
          <span className="inline-flex items-center gap-1.5">
            <span aria-hidden className="h-1.5 w-3.5 rounded-sm bg-ok/50" />
            {t("battHist.chargingLegend")}
          </span>
        )}
      </Levels>

      <div dir="ltr" className="grid grid-cols-[auto_minmax(0,1fr)] gap-x-2.5 pt-1.5">
        <div className="relative h-[150px] w-7 text-right font-mono text-[12px] text-ink-3" aria-hidden>
          <span className="absolute top-0 right-0 -translate-y-1/2">100</span>
          <span className="absolute top-1/2 right-0 -translate-y-1/2">50</span>
          <span className="absolute bottom-0 right-0 translate-y-1/2">0</span>
        </div>
        <div
          ref={plotRef}
          // Sideways drags read the chart, up and down scrolls the page.
          className="relative h-[150px] touch-pan-y"
          onPointerMove={onMove}
          onPointerDown={onMove}
          // A finger leaves the screen to read what it found.
          onPointerLeave={(e) => e.pointerType === "mouse" && setHover(null)}
          onPointerCancel={() => setHover(null)}
        >
          <svg
            viewBox={`0 0 ${W} ${H}`}
            preserveAspectRatio="none"
            className="absolute inset-0 size-full overflow-visible"
            role="img"
            aria-label={t("battHist.chartAria")}
          >
            {[0, 0.5, 1].map((f) => (
              <line
                key={f}
                x1={0} x2={W} y1={f * H} y2={f * H}
                stroke="rgba(255,255,255,0.07)"
                vectorEffect="non-scaling-stroke"
              />
            ))}
            {chargeSpans.map((c, i) => (
              <rect
                key={i}
                x={c.x0 * W}
                width={Math.max(1, (c.x1 - c.x0) * W)}
                y={H - 6}
                height={6}
                rx={2}
                className="fill-ok/40"
              />
            ))}
            {paths.map((s) => (
              <path
                key={s.key}
                d={s.d}
                fill="none"
                stroke={s.color}
                strokeWidth={2}
                strokeLinecap="round"
                strokeLinejoin="round"
                strokeDasharray={s.dashed ? "4 4" : undefined}
                vectorEffect="non-scaling-stroke"
              />
            ))}
          </svg>
          {hover !== null && (
            <div
              aria-hidden
              className="pointer-events-none absolute inset-y-0 w-px bg-white/25"
              style={{ left: `${hover * 100}%` }}
            />
          )}
          {hover !== null && hoverPoint && (
            <div
              className={cx(
                "pointer-events-none absolute top-1 z-10 min-w-[8.5rem] rounded-xl border border-line-strong bg-raised/95 px-3 py-2 text-[12px] shadow-lg backdrop-blur",
                hover > 0.6 ? "-translate-x-[calc(100%+10px)]" : "translate-x-[10px]",
              )}
              style={{ left: `${hover * 100}%` }}
            >
              <div className="mb-1 text-ink-3">
                {new Date(hoverPoint.t).toLocaleString(locale, {
                  weekday: "short",
                  hour: "2-digit",
                  minute: "2-digit",
                  hourCycle,
                })}
              </div>
              {series.map((s) =>
                hoverPoint[s.key] === null ? null : (
                  <div key={s.key} className="flex items-center justify-between gap-3 text-ink">
                    <span className="inline-flex items-center gap-1.5 text-ink-2">
                      <span aria-hidden className="size-2 rounded-full" style={{ background: s.color }} />
                      {t(s.labelKey)}
                    </span>
                    <span className="font-mono">{hoverPoint[s.key]}%</span>
                  </div>
                ),
              )}
              {(hoverPoint.chL || hoverPoint.chR) && (
                <div className="mt-1 text-ok">{t("battHist.chargingLegend")}</div>
              )}
            </div>
          )}
        </div>
        <div />
        <div className="mt-2 flex justify-between text-[12px] text-ink-3" aria-hidden>
          <span>{formatTick(start, end - start, locale)}</span>
          <span>{formatTick((start + end) / 2, end - start, locale)}</span>
          <span>{t("battHist.now")}</span>
        </div>
      </div>

      {/* Table view for screen readers. */}
      <table className="sr-only">
        <caption>{t("battHist.chartAria")}</caption>
        <thead>
          <tr>
            <th scope="col">{t("battHist.time")}</th>
            {series.map((s) => (
              <th key={s.key} scope="col">{t(s.labelKey)}</th>
            ))}
          </tr>
        </thead>
        <tbody>
          {visible.slice(-50).map((p) => (
            <tr key={p.t}>
              <td>{new Date(p.t).toLocaleString(locale, { dateStyle: "medium", timeStyle: "short", hourCycle })}</td>
              {series.map((s) => (
                <td key={s.key}>{p[s.key] === null ? "–" : `${p[s.key]}%`}</td>
              ))}
            </tr>
          ))}
        </tbody>
      </table>
    </>
  );
}
