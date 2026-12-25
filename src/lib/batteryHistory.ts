/**
 * Battery history: a small per-device ring buffer of the battery readings the app
 * already receives (passive YFY events, connect-time reads, manual refreshes).
 * Nothing here talks to the earbuds; it only records what arrived.
 */

export interface BatteryPoint {
  /** Epoch ms of the reading. */
  t: number;
  l: number | null;
  r: number | null;
  c: number | null;
  /** Charging flags; `null` when the earbuds did not say. */
  chL: boolean | null;
  chR: boolean | null;
  chC: boolean | null;
}

export const HISTORY_MAX_POINTS = 2000;
export const HISTORY_MAX_AGE_MS = 7 * 24 * 60 * 60_000;
export const HISTORY_STORAGE_PREFIX = "airreps.batteryHistory.v1:";

function sameReading(a: BatteryPoint, b: BatteryPoint): boolean {
  return (
    a.l === b.l && a.r === b.r && a.c === b.c &&
    a.chL === b.chL && a.chR === b.chR && a.chC === b.chC
  );
}

function validLevel(v: unknown): number | null {
  return typeof v === "number" && Number.isFinite(v) && v >= 0 && v <= 100 ? Math.round(v) : null;
}

/** Drop points that are too old, then keep only the newest `maxPoints`. */
export function pruneHistory(
  points: BatteryPoint[],
  now: number,
  maxAgeMs = HISTORY_MAX_AGE_MS,
  maxPoints = HISTORY_MAX_POINTS,
): BatteryPoint[] {
  const cutoff = now - maxAgeMs;
  const fresh = points.filter((p) => p.t >= cutoff);
  return fresh.length > maxPoints ? fresh.slice(fresh.length - maxPoints) : fresh;
}

/** An unchanged reading is stored again after this long: "still 80 %" is news by then. */
export const HISTORY_REPEAT_MS = 15 * 60_000;

/**
 * Append a reading. Returns the same array when there is nothing to add: readings with no
 * level at all, repeats of the last one, and out-of-order readings are skipped.
 */
export function appendBatteryPoint(
  points: BatteryPoint[],
  point: BatteryPoint,
  opts: { maxAgeMs?: number; maxPoints?: number } = {},
): BatteryPoint[] {
  if (point.l === null && point.r === null && point.c === null) return points;
  const last = points[points.length - 1];
  if (last && (point.t < last.t || (sameReading(last, point) && point.t - last.t < HISTORY_REPEAT_MS))) {
    return points;
  }
  return pruneHistory([...points, point], point.t, opts.maxAgeMs, opts.maxPoints);
}

/** Compact storage form: `[t, l, r, c, chargingBits]`, 2 bits per flag (0 unknown, 1 no, 2 yes). */
type PackedPoint = [number, number | null, number | null, number | null, number];

function packFlag(v: boolean | null): number {
  return v === null ? 0 : v ? 2 : 1;
}

function unpackFlag(bits: number): boolean | null {
  return bits === 2 ? true : bits === 1 ? false : null;
}

export function serializeHistory(points: BatteryPoint[]): string {
  const packed: PackedPoint[] = points.map((p) => [
    p.t, p.l, p.r, p.c,
    packFlag(p.chL) | (packFlag(p.chR) << 2) | (packFlag(p.chC) << 4),
  ]);
  return JSON.stringify(packed);
}

/** Parse stored history; anything malformed is dropped rather than thrown. */
export function parseHistory(raw: string | null): BatteryPoint[] {
  if (!raw) return [];
  let data: unknown;
  try {
    data = JSON.parse(raw);
  } catch {
    return [];
  }
  if (!Array.isArray(data)) return [];
  const out: BatteryPoint[] = [];
  for (const row of data) {
    if (!Array.isArray(row) || typeof row[0] !== "number" || !Number.isFinite(row[0])) continue;
    const bits = typeof row[4] === "number" ? row[4] : 0;
    const p: BatteryPoint = {
      t: row[0],
      l: validLevel(row[1]),
      r: validLevel(row[2]),
      c: validLevel(row[3]),
      chL: unpackFlag(bits & 3),
      chR: unpackFlag((bits >> 2) & 3),
      chC: unpackFlag((bits >> 4) & 3),
    };
    if (p.l === null && p.r === null && p.c === null) continue;
    if (out.length && p.t < out[out.length - 1].t) continue;
    out.push(p);
  }
  return out;
}

export interface StorageLike {
  getItem(key: string): string | null;
  setItem(key: string, value: string): void;
}

function defaultStorage(): StorageLike | null {
  try {
    return typeof window !== "undefined" ? window.localStorage : null;
  } catch {
    return null;
  }
}

export function loadBatteryHistory(
  deviceKey: string,
  now = Date.now(),
  storage: StorageLike | null = defaultStorage(),
): BatteryPoint[] {
  try {
    return pruneHistory(parseHistory(storage?.getItem(HISTORY_STORAGE_PREFIX + deviceKey) ?? null), now);
  } catch {
    return [];
  }
}

export function saveBatteryHistory(
  deviceKey: string,
  points: BatteryPoint[],
  storage: StorageLike | null = defaultStorage(),
): void {
  try {
    storage?.setItem(HISTORY_STORAGE_PREFIX + deviceKey, serializeHistory(points));
  } catch {
    // Storage full or blocked: history is a convenience, never an error.
  }
}

/** Record one reading for a device and return the updated history. */
export function recordBatteryReading(
  deviceKey: string,
  point: BatteryPoint,
  storage: StorageLike | null = defaultStorage(),
): BatteryPoint[] {
  const before = loadBatteryHistory(deviceKey, point.t, storage);
  const after = appendBatteryPoint(before, point);
  if (after !== before) saveBatteryHistory(deviceKey, after, storage);
  return after;
}

export interface DrainEstimate {
  /** Discharge rate in percentage points per hour (positive). */
  ratePerHour: number;
  /** Rough hours until empty from the latest reading. */
  hoursLeft: number;
  /** Latest level used for the estimate. */
  level: number;
  /** Length of the window the estimate was fitted over. */
  spanMs: number;
}

export type BatterySide = "l" | "r" | "c";

const CHARGE_KEY: Record<BatterySide, "chL" | "chR" | "chC"> = { l: "chL", r: "chR", c: "chC" };

export const DRAIN_MIN_SPAN_MS = 10 * 60_000;
export const DRAIN_MIN_DROP = 2;
export const DRAIN_WINDOW_MS = 6 * 60 * 60_000;
/** A gap this long between readings ends the run: the buds were probably put away. */
export const DRAIN_MAX_GAP_MS = 2 * 60 * 60_000;

/**
 * Estimate the discharge rate for one side from the latest uninterrupted discharging run.
 * The run stops at a charging reading, a rise in level (charged in between), a long gap
 * or the window limit. A least-squares slope over that run gives %/h.
 * Returns null while charging, with too little data, or when the level isn't dropping.
 */
export function estimateDrain(
  points: BatteryPoint[],
  side: BatterySide,
  opts: { windowMs?: number; minSpanMs?: number; minDrop?: number; maxGapMs?: number } = {},
): DrainEstimate | null {
  const windowMs = opts.windowMs ?? DRAIN_WINDOW_MS;
  const minSpanMs = opts.minSpanMs ?? DRAIN_MIN_SPAN_MS;
  const minDrop = opts.minDrop ?? DRAIN_MIN_DROP;
  const maxGapMs = opts.maxGapMs ?? DRAIN_MAX_GAP_MS;
  const chKey = CHARGE_KEY[side];

  const run: Array<{ t: number; v: number }> = [];
  for (let i = points.length - 1; i >= 0; i--) {
    const p = points[i];
    const v = p[side];
    if (v === null) continue;
    if (p[chKey] === true) break;
    const newest = run[0];
    if (newest) {
      if (v < newest.v) break; // level was lower before: it charged in between
      if (newest.t - p.t > maxGapMs) break;
      if (run[run.length - 1].t - p.t > windowMs) break;
    }
    run.unshift({ t: p.t, v });
  }
  if (run.length < 2) return null;
  const first = run[0];
  const last = run[run.length - 1];
  const spanMs = last.t - first.t;
  if (spanMs < minSpanMs || first.v - last.v < minDrop) return null;

  const hours = run.map((p) => (p.t - first.t) / 3_600_000);
  const n = run.length;
  const meanX = hours.reduce((a, b) => a + b, 0) / n;
  const meanY = run.reduce((a, p) => a + p.v, 0) / n;
  let num = 0;
  let den = 0;
  for (let i = 0; i < n; i++) {
    num += (hours[i] - meanX) * (run[i].v - meanY);
    den += (hours[i] - meanX) ** 2;
  }
  if (den <= 0) return null;
  const ratePerHour = -num / den;
  if (!(ratePerHour > 0)) return null;
  return { ratePerHour, hoursLeft: last.v / ratePerHour, level: last.v, spanMs };
}

/**
 * Earbud estimate for the hero: the faster-draining bud sets the time left, since
 * listening stops when the first one runs out.
 */
export function estimateBudsDrain(points: BatteryPoint[]): DrainEstimate | null {
  const est = [estimateDrain(points, "l"), estimateDrain(points, "r")].filter(
    (e): e is DrainEstimate => e !== null,
  );
  if (!est.length) return null;
  return est.reduce((a, b) => (b.hoursLeft < a.hoursLeft ? b : a));
}

export interface DrainComparison {
  /** Percentage points per hour, measured over the same stretch of time. */
  left: number;
  right: number;
  /** The side that clearly drains faster; null when both are about the same. */
  faster: "l" | "r" | null;
}

export const COMPARE_MIN_SPAN_MS = 30 * 60_000;
/** The faster side must have dropped at least this much, or the comparison means nothing. */
export const COMPARE_MIN_DROP = 8;
/** One earbud always works a little harder, so a small difference is not worth a warning. */
export const COMPARE_MIN_DIFFERENCE = 5;
export const COMPARE_MIN_RATIO = 1.4;

/**
 * Compares both sides over the latest stretch in which neither was charging and both told
 * their level. Null until there is enough data to say anything.
 */
export function compareDrain(points: BatteryPoint[]): DrainComparison | null {
  const run: Array<{ t: number; l: number; r: number }> = [];
  for (let i = points.length - 1; i >= 0; i--) {
    const { t, l, r, chL, chR } = points[i];
    if (chL === true || chR === true) break;
    if (l === null || r === null) continue;
    const next = run[0];
    if (next && (l < next.l || r < next.r || next.t - t > DRAIN_MAX_GAP_MS)) break;
    run.unshift({ t, l, r });
  }
  if (run.length < 2) return null;
  const first = run[0];
  const last = run[run.length - 1];
  const span = last.t - first.t;
  const left = first.l - last.l;
  const right = first.r - last.r;
  if (span < COMPARE_MIN_SPAN_MS || Math.max(left, right) < COMPARE_MIN_DROP) return null;
  // Many earbuds only tell their level in steps of 5 or 10, which alone makes a difference.
  const step = [10, 5].find((n) => run.every((p) => p.l % n === 0 && p.r % n === 0)) ?? 1;
  const difference = Math.abs(left - right);
  const uneven =
    difference >= Math.max(COMPARE_MIN_DIFFERENCE, 2 * step) &&
    Math.max(left, right) >= COMPARE_MIN_RATIO * Math.min(left, right);
  const hours = span / 3_600_000;
  return { left: left / hours, right: right / hours, faster: uneven ? (left > right ? "l" : "r") : null };
}

/** Close enough to call it the same. Between this and `faster` nothing can be said yet. */
export const drainsAlike = ({ left, right }: DrainComparison): boolean =>
  Math.max(left, right) <= 1.25 * Math.min(left, right);

/** Fewer readings, or less time than this, make a few dots in an empty frame, and no line. */
const CHART_MIN_POINTS = 3;
const CHART_MIN_MS = 30 * 60_000;
/** So do a few readings far apart: this much of the chart has to have a level to show. */
const CHART_MIN_FILLED = 0.1;

/**
 * Where a chart of the last `rangeMs` begins: at its first reading, so that a short history fills
 * it. Null when there is too little to draw. A level counts until the next reading, but not across
 * a long silence.
 */
export function chartStart(points: BatteryPoint[], end: number, rangeMs: number): number | null {
  const from = end - rangeMs;
  if (points.filter((p) => p.t >= from).length < CHART_MIN_POINTS) return null;
  let start = end;
  let filled = 0;
  points.forEach((p, i) => {
    const since = Math.max(p.t, from);
    const until = Math.min(points[i + 1]?.t ?? end, p.t + DRAIN_MAX_GAP_MS, end);
    if (until <= since) return;
    start = Math.min(start, since);
    filled += until - since;
  });
  return filled >= CHART_MIN_MS && filled >= CHART_MIN_FILLED * (end - start) ? start : null;
}

/** Percent per hour the way the language writes numbers. A tenth only counts below 10. */
export function drainRate(percentPerHour: number, locale: string): string {
  const digits = percentPerHour < 10 ? 1 : 0;
  return new Intl.NumberFormat(locale, { minimumFractionDigits: digits, maximumFractionDigits: digits }).format(
    percentPerHour,
  );
}

/**
 * An estimate in hours and minutes for display. It is a guess from a few readings, so it is
 * rounded to half an hour, and below one hour to ten minutes.
 */
export function splitHoursMinutes(hours: number): { h: number; m: number } {
  const step = hours < 1 ? 10 : 30;
  const minutes = Math.max(10, Math.round((hours * 60) / step) * step);
  return { h: Math.floor(minutes / 60), m: minutes % 60 };
}
