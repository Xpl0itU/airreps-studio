/**
 * Finds up to ten peaking bands that follow a given curve: the earbuds' own sound plus the
 * owner's change, a file with more filters than the earbuds take, or a list of points.
 *
 * Damped least squares (Levenberg-Marquardt) over frequency, gain and Q of every band plus one
 * overall level. Mostly the strongest known bands are a good enough start. Where they are not,
 * all of them are, and the band that is missed least is taken out until ten are left. A run
 * takes from a few milliseconds to about a tenth of a second.
 */
import { computeFrequencyResponse, createDefaultBands, type EqBand } from "./peq";

type Curve = (freqs: readonly number[]) => number[];
type Vec = Float64Array;

export interface FitResult {
  bands: EqBand[];
  /** Overall level the bands leave out: curve = bands + offset. */
  offsetDb: number;
  /** Furthest the bands are from the curve between 30 Hz and 16 kHz, also between the points. */
  errorDb: number;
}

export const MAX_FIT_BANDS = 10;
/** Closer than this nobody hears a difference. */
const GOOD_DB = 0.5;
/** More bands than this take too long to thin out. */
const MAX_START_BANDS = 24;
const MIN_Q = 0.3;
/** A band narrower than this could hide a peak between two points. */
const MAX_Q = 6;

const HZ = 48000;
const LOW = 20;
const HIGH = 20000;
const POINTS = 160;
const DB = 10 / Math.LN10;

const spaced = (from: number, to: number, count: number) =>
  Array.from({ length: count }, (_, i) => from * (to / from) ** (i / (count - 1)));
const FREQS = spaced(LOW, HIGH, POINTS);
/** Finer than the points and not the same ones, so that it finds what they miss. */
const CHECK = spaced(30, 16000, 397);
const COS = Float64Array.from(FREQS, (f) => Math.cos((2 * Math.PI * f) / HZ));
const SIN2 = COS.map((c) => 1 - c * c);
/** The very lowest and highest tones count less: hardly anybody hears them. */
const audible = (f: number) => f >= 28 && f <= 16500;
const WEIGHT = Float64Array.from(FREQS, (f) => (audible(f) ? 1 : 0.4));

interface Problem {
  target: Vec;
  weight: Vec;
  maxGainDb: number;
  /** Frequencies, widths and the level stay as they are. */
  onlyGains?: boolean;
}

/** Per band ln(frequency), gain and ln(Q), so that a step in each means about the same; then the level. */
type Params = Vec;
const bandsIn = (p: Params) => (p.length - 1) / 3;

interface Guess {
  p: Params;
  /** Curve minus target at every point. */
  rest: Vec;
  /** How each number moves the curve. */
  slopes: Vec[];
  cost: number;
}

const clamp = (v: number, lo: number, hi: number) => Math.max(lo, Math.min(hi, v));
const vec = (length: number) => new Float64Array(length);

/**
 * Adds one band to `sum` (or takes it away), and writes its slopes. This is `designBiquad` for a
 * peak in closed form: numerator and denominator only differ in the sign of the gain.
 */
function addBand(p: Params, band: number, sum: Vec, sign: 1 | -1, slopes?: Vec[]): void {
  const [lnFreq, gain, lnQ] = p.subarray(band * 3);
  const w = (2 * Math.PI * Math.exp(lnFreq)) / HZ;
  const [sin, cos] = [Math.sin(w), Math.cos(w)];
  const width = (sin / (2 * Math.exp(lnQ))) ** 2;
  const [up, down] = [width * 10 ** (gain / 20), width / 10 ** (gain / 20)];
  for (let k = 0; k < POINTS; k++) {
    const x = COS[k] - cos;
    const [u, v] = [up * SIN2[k], down * SIN2[k]];
    const [above, below] = [x * x + u, x * x + v];
    sum[k] += sign * DB * Math.log(above / below);
    if (!slopes) continue;
    const [a, b] = [u / above, v / below];
    slopes[band * 3][k] = 2 * DB * w * (x * sin * (1 / above - 1 / below) + (cos / sin) * (a - b));
    slopes[band * 3 + 1][k] = 0.5 * (a + b);
    slopes[band * 3 + 2][k] = -2 * DB * (a - b);
  }
}

function restOf({ target }: Problem, p: Params, slopes?: Vec[]): Vec {
  const level = p[p.length - 1];
  const rest = target.map((t) => level - t);
  for (let band = 0; band < bandsIn(p); band++) addBand(p, band, rest, 1, slopes);
  return rest;
}

/** Weighted sum of products over all points. */
function dot(a: Vec, b: Vec, weight: Vec): number {
  let sum = 0;
  for (let k = 0; k < POINTS; k++) sum += a[k] * b[k] * weight[k];
  return sum;
}

/**
 * What bands that can't move pay for loud gains. Without it, neighbours that overlap end up far
 * apart (+8 next to -5 dB) to win a tenth of a dB, and filters are never exactly as computed.
 */
const CALM = 4;
const gainsOf = (p: Params) => [...p.keys()].filter((i) => i % 3 === 1);

function costOf({ weight, onlyGains }: Problem, p: Params, rest: Vec): number {
  const cost = dot(rest, rest, weight);
  return onlyGains ? gainsOf(p).reduce((sum, i) => sum + CALM * p[i] ** 2, cost) : cost;
}

function look(problem: Problem, p: Params): Guess {
  const slopes = Array.from(p, () => vec(POINTS));
  slopes[p.length - 1].fill(1);
  const rest = restOf(problem, p, slopes);
  return { p, rest, slopes, cost: costOf(problem, p, rest) };
}

/** Every slope times every other, for the equations of one step. */
function products(slopes: Vec[], weight: Vec): Vec[] {
  const all = slopes.map(() => vec(slopes.length));
  slopes.forEach((a, i) => {
    for (let j = 0; j <= i; j++) all[i][j] = all[j][i] = dot(a, slopes[j], weight);
  });
  return all;
}

/**
 * The step that brings the rest closest to zero if the slopes stayed the same (Cholesky).
 * `free`: the numbers that may move. `damping` keeps the step short.
 */
function stepFor(all: Vec[], wish: Vec, damping: number, free: readonly number[]): Vec {
  const n = free.length;
  const lower = free.map(() => vec(n));
  const half = vec(n);
  for (let i = 0; i < n; i++) {
    const [row, line] = [lower[i], all[free[i]]];
    let sum = wish[free[i]];
    for (let j = 0; j <= i; j++) {
      let v = i === j ? line[free[i]] * (1 + damping) + 1e-6 : line[free[j]];
      for (let k = 0; k < j; k++) v -= row[k] * lower[j][k];
      row[j] = i === j ? Math.sqrt(Math.max(v, 1e-12)) : v / lower[j][j];
      if (j < i) sum -= row[j] * half[j];
    }
    half[i] = sum / row[i];
  }
  const step = vec(wish.length);
  for (let i = n - 1; i >= 0; i--) {
    let sum = half[i];
    for (let k = i + 1; k < n; k++) sum -= lower[k][i] * step[free[k]];
    step[free[i]] = sum / lower[i][i];
  }
  return step;
}

const downhill = ({ slopes, rest }: Guess, weight: Vec) => Float64Array.from(slopes, (s) => -dot(s, rest, weight));

/** Improves a guess for up to `rounds` steps, or until a step gains less than `least` of the cost. */
function polish(problem: Problem, start: Params, rounds: number, least: number): Guess {
  const limits = Array.from(start, (v, i): [low: number, high: number, step: number] => {
    if (problem.onlyGains && (i === start.length - 1 || i % 3 !== 1)) return [v, v, 0];
    if (i === start.length - 1) return [-99, 99, 99];
    if (i % 3 === 0) return [Math.log(LOW), Math.log(HIGH), 0.5];
    if (i % 3 === 1) return [-problem.maxGainDb, problem.maxGainDb, 6];
    return [Math.log(MIN_Q), Math.log(MAX_Q), 0.7];
  });
  let now = look(problem, start.map((v, i) => clamp(v, limits[i][0], limits[i][1])));
  let damping = 0.1;
  for (let round = 0; round < rounds; round++) {
    const all = products(now.slopes, problem.weight);
    const wish = downhill(now, problem.weight);
    if (problem.onlyGains) {
      for (const i of gainsOf(now.p)) {
        all[i][i] += CALM;
        wish[i] -= CALM * now.p[i];
      }
    }
    // What is at its limit and wants to go further stays where it is.
    const free = [...wish.keys()].filter(
      (i) => !(now.p[i] <= limits[i][0] && wish[i] < 0) && !(now.p[i] >= limits[i][1] && wish[i] > 0),
    );
    let better: Params | null = null;
    for (let attempt = 0; attempt < 6 && !better; attempt++) {
      const step = stepFor(all, wish, damping, free);
      const p = now.p.map((v, i) => clamp(v + clamp(step[i], -limits[i][2], limits[i][2]), limits[i][0], limits[i][1]));
      const rest = restOf(problem, p);
      if (costOf(problem, p, rest) < now.cost) better = p;
      damping = better ? Math.max(1e-7, damping / 5) : damping * 6;
    }
    if (!better) break;
    const { cost } = now;
    now = look(problem, better);
    if (now.cost > cost * (1 - least)) break;
  }
  return now;
}

/** Takes out the band that the others can make up for best. */
function thinOut(problem: Problem, { p, rest, slopes }: Guess): Guess {
  const all = products(slopes, problem.weight);
  const without = Array.from({ length: bandsIn(p) }, (_, band) => {
    const gap = rest.slice();
    addBand(p, band, gap, -1);
    const others = [...p.keys()].filter((i) => Math.floor(i / 3) !== band);
    const wish = Float64Array.from(slopes, (s) => -dot(s, gap, problem.weight));
    const step = stepFor(all, wish, 0.02, others);
    for (const i of others) for (let k = 0; k < POINTS; k++) gap[k] += slopes[i][k] * step[i];
    return { cost: dot(gap, gap, problem.weight), p: p.filter((_, i) => Math.floor(i / 3) !== band) };
  });
  return without
    .sort((a, b) => a.cost - b.cost)
    .slice(0, 2)
    .map((next) => polish(problem, next.p, 6, 0.02))
    .reduce((a, b) => (b.cost < a.cost ? b : a));
}

const worst = ({ rest }: Guess) => rest.reduce((max, v, k) => (audible(FREQS[k]) ? Math.max(max, Math.abs(v)) : max), 0);

/** A few more steps that care most about the places that are furthest off. */
function evenOut(problem: Problem, start: Guess): Guess {
  let best = start;
  for (let round = 0; round < 2 && worst(best) > GOOD_DB / 2; round++) {
    const { rest } = best;
    const usual = dot(rest, rest, problem.weight) / POINTS;
    const weight = problem.weight.map((w, k) => w * (1 + rest[k] ** 2 / usual));
    const next = polish({ ...problem, weight }, best.p, 15, 1e-3);
    if (worst(next) >= worst(best)) break;
    best = next;
  }
  return best;
}

/** A shelf is not a peak, but a wide peak past its corner is a fair start. */
const asPeak = ({ freq, gain, q, type }: EqBand): number[] =>
  type === "peaking"
    ? [Math.log(freq), gain, Math.log(q)]
    : [Math.log(type === "lowshelf" ? freq / 3 : freq * 3), gain, Math.log(0.4)];

const paramsOf = (bands: readonly EqBand[], level: number): Params => Float64Array.from([...bands.flatMap(asPeak), level]);

/** Twenty bands half an octave apart that roughly follow the curve. */
function bandsAlong(target: Vec): Params {
  const level = target.reduce((sum, v) => sum + v, 0) / POINTS;
  const at = spaced(25, 17500, 20);
  return paramsOf(
    at.map((freq) => {
      const k = Math.round((Math.log(freq / LOW) / Math.log(HIGH / LOW)) * (POINTS - 1));
      return { ...createDefaultBands()[0], freq, gain: (target[k] - level) * 0.6, q: 2 };
    }),
    level,
  );
}

/**
 * `known`: bands the curve was added up from, or is close to. `onlyGains`: the earbuds have
 * exactly these bands, and only their gains can change.
 */
export function fitBands(
  curve: Curve,
  known: readonly EqBand[] = [],
  {
    maxGainDb = 12,
    maxBands = MAX_FIT_BANDS,
    onlyGains = false,
  }: { maxGainDb?: number; maxBands?: number; onlyGains?: boolean } = {},
): FitResult {
  const problem: Problem = { target: Float64Array.from(curve(FREQS)), weight: WEIGHT, maxGainDb, onlyGains };
  if (onlyGains) return resultOf(curve, evenOut(problem, polish(problem, paramsOf(known, 0), 40, 1e-3)));
  const usable = known.length > 0 && known.length <= MAX_START_BANDS;
  const strongest = [...known].sort((a, b) => Math.abs(b.gain) - Math.abs(a.gain)).slice(0, maxBands);
  let best = usable ? polish(problem, paramsOf(strongest, 0), 40, 1e-3) : null;
  if (!best || worst(best) > GOOD_DB) {
    let all = polish(problem, usable ? paramsOf(known, 0) : bandsAlong(problem.target), 8, 0.02);
    while (bandsIn(all.p) > maxBands) all = thinOut(problem, all);
    all = polish(problem, all.p, 40, 1e-3);
    if (!best || worst(all) < worst(best)) best = all;
  }
  return resultOf(curve, evenOut(problem, best));
}

function resultOf(curve: Curve, { p }: Guess): FitResult {
  const bands = Array.from({ length: bandsIn(p) }, (_, i): EqBand => {
    const [lnFreq, gain, lnQ] = p.subarray(i * 3);
    return { freq: Math.exp(lnFreq), gain, q: Math.exp(lnQ), type: "peaking", enabled: true };
  });
  const offsetDb = p[p.length - 1];
  const drawn = computeFrequencyResponse(bands, CHECK);
  const errorDb = Math.max(...curve(CHECK).map((v, i) => Math.abs(v - drawn[i] - offsetDb)));
  return { bands, offsetDb, errorDb };
}
