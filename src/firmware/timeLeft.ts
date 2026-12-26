/** How much was written at a moment, in whatever unit the engine counts. */
export interface RateSample {
  at: number;
  done: number;
}

/** The speed of the last half minute counts: Bluetooth gets faster and slower on the way. */
const WINDOW_MS = 30_000;
/** No guess before this much has been measured. */
const MEASURE_MS = 20_000;

/** Adds a measurement and drops what is too old to matter. */
export function addSample(samples: RateSample[], sample: RateSample): RateSample[] {
  const last = samples[samples.length - 1];
  // Counting started over: another earbud, or the same one from the beginning.
  if (last && sample.done < last.done) return [sample];
  const from = sample.at - WINDOW_MS;
  // One sample from before the window stays, so the window is always fully covered.
  const firstInside = samples.findIndex((s) => s.at >= from);
  const kept = firstInside < 0 ? samples.slice(-1) : samples.slice(Math.max(0, firstInside - 1));
  return [...kept, sample];
}

/**
 * Whole minutes until `remaining` units are written, rounded up; 0 means less than a minute.
 * Null until 20 seconds were measured, and while nothing moves.
 */
export function minutesLeft(samples: RateSample[], remaining: number | null, now: number): number | null {
  const first = samples[0];
  const last = samples[samples.length - 1];
  if (remaining === null || !first || now - first.at < MEASURE_MS || last.done <= first.done) return null;
  const perMs = (last.done - first.done) / (now - first.at);
  const ms = remaining / perMs;
  return ms < 60_000 ? 0 : Math.ceil(ms / 60_000);
}

/** How long a higher number has to hold before it is shown. */
const RISE_MS = 15_000;

/** The minutes on screen, and since when every new guess has been higher. */
export interface TimeLeft {
  minutes: number | null;
  higherSince: number | null;
}

/** Around a whole minute the guess goes up and down with every report. Less is shown at once, more only when it lasts. */
export function holdMinutes(shown: TimeLeft, guess: number | null, now: number): TimeLeft {
  if (guess === null || shown.minutes === null || guess <= shown.minutes) return { minutes: guess, higherSince: null };
  const higherSince = shown.higherSince ?? now;
  return now - higherSince < RISE_MS ? { ...shown, higherSince } : { minutes: guess, higherSince: null };
}
