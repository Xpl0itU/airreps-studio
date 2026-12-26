/**
 * Sounds as text: the code inside a Studio link, Studio's older `AIRREPS-EQ1:` code, and the
 * text files other equalizer apps write (Equalizer APO, Peace, AutoEq, Squiglink).
 */
import { DEFAULT_FREQUENCIES, createDefaultBands, computeFrequencyResponse, type BandFilterType, type EqBand } from "./peq";
import { MAX_FIT_BANDS, fitBands } from "./peqFit";
import { StudioError } from "./say";

/** A curve somebody shared. */
export interface SharedSound {
  /** Plain text of at most `MAX_SOUND_NAME`; empty when none was given. */
  name: string;
  bands: EqBand[];
  /** Made on top of the earbuds' own sound, or from zero. Null when it doesn't say. */
  onTop: boolean | null;
  /** Id of the model it was made on (`lib/models.ts`), if known. */
  madeOn: string | null;
}

export const MAX_SOUND_NAME = 32;

/**
 * Control characters and the marks that turn the reading direction around. The two joiners stay
 * between visible characters: scripts and emoji need them.
 */
const NOT_PLAIN =
  /([\p{L}\p{M}\p{Extended_Pictographic}\p{Emoji_Modifier}][\u200c\u200d](?=[\p{L}\p{M}\p{Extended_Pictographic}]))|[\p{Cc}\p{Cf}\p{Zl}\p{Zp}]/gu;

/** The start of a name, without a joiner or a space left hanging at the cut. */
export const cutName = (name: string, max: number): string =>
  [...name].slice(0, max).join("").replace(/[\s\u200c\u200d]+$/u, "");

/** A name from anywhere, as one line of plain text. */
export function cleanSoundName(raw: unknown): string {
  if (typeof raw !== "string") return "";
  const plain = raw
    .replace(NOT_PLAIN, (_, joined?: string) => joined ?? " ")
    .replace(/\s+/g, " ")
    .trim();
  return cutName(plain, MAX_SOUND_NAME);
}

const PREFIX_V1 = "AIRREPS-EQ1:";
const PREFIX_V2 = "2.";
/** Ten bands and a name need about 200 characters. */
const MAX_CODE_CHARS = 4096;
const MADE_ON = /^[a-z0-9-]{1,24}$/;
const TYPE_CODE: Record<BandFilterType, number> = { peaking: 0, lowshelf: 1, highshelf: 2 };
const TYPES: BandFilterType[] = ["peaking", "lowshelf", "highshelf"];

const clamp = (v: number, lo: number, hi: number) => Math.max(lo, Math.min(hi, v));

export function toBase64Url(text: string): string {
  const binary = Array.from(new TextEncoder().encode(text), (b) => String.fromCharCode(b)).join("");
  return btoa(binary).replace(/\+/g, "-").replace(/\//g, "_").replace(/=+$/, "");
}

/** Reads both alphabets. Throws when it is not the code of a text. */
export function fromBase64(code: string): string {
  const binary = atob(code.replace(/-/g, "+").replace(/_/g, "/"));
  return new TextDecoder("utf-8", { fatal: true }).decode(Uint8Array.from(binary, (c) => c.charCodeAt(0)));
}

/**
 * `2.<base64url>` of a small JSON object: n name, g gains in tenths of a dB, x the bands that
 * differ from the usual ten as [index, Hz, Q × 100, type, on], b 1 on top of the earbuds' own
 * sound or 0 from zero, m the model it was made on.
 */
export function encodeSound(sound: SharedSound): string {
  const usual = createDefaultBands();
  const bands = sound.bands.slice(0, MAX_FIT_BANDS);
  const x = bands.flatMap((b, i) => {
    const row = [i, Math.round(b.freq), Math.round(b.q * 100), TYPE_CODE[b.type], b.enabled ? 1 : 0];
    const plain = [i, usual[i].freq, Math.round(usual[i].q * 100), 0, 1];
    return row.every((v, k) => v === plain[k]) ? [] : [row];
  });
  const json = {
    n: cleanSoundName(sound.name),
    g: bands.map((b) => Math.round(b.gain * 10)),
    ...(x.length > 0 && { x }),
    ...(sound.onTop !== null && { b: sound.onTop ? 1 : 0 }),
    ...(sound.madeOn && { m: sound.madeOn }),
  };
  return PREFIX_V2 + toBase64Url(JSON.stringify(json));
}

const finite = (v: unknown): v is number => typeof v === "number" && Number.isFinite(v);

/** Values within the limits of the editor; null when a row isn't made of numbers. */
function bandFrom(freq: unknown, gain: unknown, q: unknown, type: BandFilterType, enabled: boolean): EqBand | null {
  if (!finite(freq) || !finite(gain) || !finite(q)) return null;
  return { freq: clamp(freq, 20, 20000), gain: clamp(gain, -12, 12), q: clamp(q, 0.3, 10), type, enabled };
}

function complete(bands: Array<EqBand | null>): EqBand[] {
  if (bands.length === 0 || bands.length > MAX_FIT_BANDS || bands.includes(null)) {
    throw new StudioError("sound.errBrokenCode");
  }
  return bands as EqBand[];
}

function parseCode(base64: string): Record<string, unknown> {
  try {
    const value: unknown = JSON.parse(fromBase64(base64));
    if (typeof value === "object" && value !== null && !Array.isArray(value)) return value as Record<string, unknown>;
  } catch {
    // Cut off or changed on the way: the same answer as for anything else that isn't a code.
  }
  throw new StudioError("sound.errBrokenCode");
}

function decodeV2(base64: string): SharedSound {
  const { n, g, x, b, m } = parseCode(base64);
  if (!Array.isArray(g)) throw new StudioError("sound.errBrokenCode");
  const usual = createDefaultBands();
  const special = new Map((Array.isArray(x) ? x : []).filter(Array.isArray).map((row) => [row[0], row] as const));
  const bands = g.map((gain, i) => {
    const [, freq, q, type, on] = special.get(i) ?? [i, usual[i]?.freq, (usual[i]?.q ?? 0) * 100, 0, 1];
    return bandFrom(freq, finite(gain) ? gain / 10 : null, finite(q) ? q / 100 : null, TYPES[type] ?? "peaking", on !== 0);
  });
  return {
    name: cleanSoundName(n),
    bands: complete(bands),
    onTop: b === 1 ? true : b === 0 ? false : null,
    madeOn: typeof m === "string" && MADE_ON.test(m) ? m : null,
  };
}

/** The code Studio shared before links: a name and rows of [Hz, dB, Q, on, type]. */
function decodeV1(base64: string): SharedSound {
  const { n, b } = parseCode(base64);
  if (!Array.isArray(b)) throw new StudioError("sound.errBrokenCode");
  const bands = b.map((row: unknown, i) => {
    if (!Array.isArray(row)) return null;
    const type = String(row[4] ?? "").toLowerCase();
    return bandFrom(
      row[0] ?? DEFAULT_FREQUENCIES[i],
      row[1],
      row[2] ?? 1.41,
      type === "ls" || type === "lowshelf" ? "lowshelf" : type === "hs" || type === "highshelf" ? "highshelf" : "peaking",
      row[3] !== 0,
    );
  });
  // Before 2.0 every curve took the place of the earbuds' own sound.
  return { name: cleanSoundName(n), bands: complete(bands), onTop: false, madeOn: null };
}

/** The code in a link, a message around it, or the bare code. A full stop or bracket right after it is no part of it. */
function codeIn(text: string): string | null {
  const linked = /[#&]eq=(2\.[\w-]+)/.exec(text)?.[1] ?? /AIRREPS-EQ1:[\w+/=-]+/.exec(text)?.[0] ?? text.trim();
  return linked.startsWith(PREFIX_V1) || /^2\.[\w-]+$/.test(linked) ? linked : null;
}

/** Reads a code or a whole Studio link. */
export function decodeSound(text: string): SharedSound {
  const code = codeIn(text);
  if (!code) throw new StudioError("sound.errNotACode");
  if (code.length > MAX_CODE_CHARS) throw new StudioError("sound.errBrokenCode");
  return code.startsWith(PREFIX_V1) ? decodeV1(code.slice(PREFIX_V1.length)) : decodeV2(code.slice(PREFIX_V2.length));
}

export interface ImportedSound extends SharedSound {
  source: "studio" | "file";
  /** `Preamp:` of an equalizer file in dB. Studio sets the level itself. */
  preampDb: number | null;
  /** Filters or points in the file when Studio had to redraw the curve with ten bands. */
  redrawnFrom: number | null;
  /** How far the redrawn curve is from the file at most, in dB. */
  errorDb: number;
  /** Filters left out because the earbuds have no such type (low-pass, notch and so on). */
  skipped: number;
}

export const MAX_EQ_IMPORT_CHARS = 128 * 1024;

function parseLocaleFloat(token: string): number {
  return Number(token.replace(",", "."));
}

function trimEdgeHyphens(s: string): string {
  let start = 0;
  let end = s.length;
  while (start < end && (s[start] === "-" || /\s/.test(s[start]))) start++;
  while (end > start && (s[end - 1] === "-" || /\s/.test(s[end - 1]))) end--;
  return s.slice(start, end);
}

function stripInlineComment(line: string): string {
  const hashIdx = line.indexOf("#");
  const slashIdx = line.indexOf("//");
  let cut = -1;
  if (hashIdx !== -1 && slashIdx !== -1) cut = Math.min(hashIdx, slashIdx);
  else if (hashIdx !== -1) cut = hashIdx;
  else if (slashIdx !== -1) cut = slashIdx;
  return (cut === -1 ? line : line.slice(0, cut)).trim();
}

/** The model or curve name in a file name or comment, without the app's own words. */
function nameFromFile(raw: string | null | undefined): string {
  if (!raw) return "";
  const cleaned = raw
    .replace(/\.txt$/i, "")
    .replace(/_+/g, " ")
    .replace(/\b(Parametric\s*EQ|Graphic\s*EQ|Auto\s*Eq|Equalizer\s*APO|PEQ)\b/gi, "")
    .replace(/\s+-\s+/g, " ")
    .replace(/\s+/g, " ");
  return cleanSoundName(trimEdgeHyphens(cleaned));
}

/** The curve drawn again with ten ordinary bands. */
function redrawn(curve: (freqs: readonly number[]) => number[], known: EqBand[]) {
  const { bands, errorDb } = fitBands(curve, known);
  const rounded = bands.map((b) => ({
    ...b,
    freq: Math.round(b.freq),
    gain: Math.round(b.gain * 10) / 10,
    q: Math.round(b.q * 100) / 100,
  }));
  return { bands: rounded, errorDb };
}

/** `GraphicEQ: 20 -1.2; 25 -0.8; …` as the curve through those points. */
function graphicEqPoints(line: string): Array<[number, number]> {
  return line
    .replace(/^GraphicEQ\s*:/i, "")
    .split(";")
    .map((pair) => pair.trim().split(/\s+/).map(parseLocaleFloat))
    .filter(([hz, db]) => hz > 0 && Number.isFinite(db))
    .map(([hz, db]): [number, number] => [hz, clamp(db, -60, 60)])
    .sort((a, b) => a[0] - b[0]);
}

const curveThrough = (points: Array<[number, number]>) => (freqs: readonly number[]) =>
  freqs.map((f) => {
    const next = points.findIndex(([hz]) => hz >= f);
    if (next === 0) return points[0][1];
    if (next < 0) return points[points.length - 1][1];
    const [[f0, d0], [f1, d1]] = [points[next - 1], points[next]];
    return d0 + ((d1 - d0) * Math.log(f / f0)) / Math.log(f1 / f0);
  });

/**
 * Reads the text files of AutoEq, Squiglink, Equalizer APO and Peace. A file with more than
 * ten filters, or a `GraphicEQ:` line, is redrawn with ten bands.
 *
 * Supports standard lines such as:
 *   `Preamp: -4.2 dB`
 *   `Filter 1: ON PK Fc 250 Hz Gain -1.0 dB Q 1.41`
 *   `Filter 2: ON LSC Fc 105 Hz Gain 3.5 dB Q 0.71`
 *   `Filter 3: ON HSC Fc 8000 Hz Gain -1.5 dB Q 0.70`
 */
export function decodeEqFile(text: string, fallbackName?: string): ImportedSound {
  const lines = text.replace(/\r\n?/g, "\n").split("\n");
  let preampDb: number | null = null;
  let commentName = "";
  let points: Array<[number, number]> = [];
  let skipped = 0;

  const parsed: EqBand[] = [];

  for (const rawLine of lines) {
    const trimmed = rawLine.trim();
    if (!trimmed) continue;

    if (trimmed.startsWith("#") || trimmed.startsWith("//")) {
      if (!commentName) {
        const candidate = trimmed.replace(/^(?:#+|\/\/)\s*/, "").trim();
        if (
          candidate &&
          !/^[-=*_]+$/.test(candidate) &&
          !/^https?:\/\//i.test(candidate)
        ) {
          commentName = nameFromFile(candidate);
        }
      }
      continue;
    }

    // Strip inline comments linearly (no quadratic regex backtracking)
    const line = stripInlineComment(trimmed);
    if (!line) continue;

    if (/^GraphicEQ\s*:/i.test(line)) {
      points = graphicEqPoints(line);
      continue;
    }

    const preampMatch =
      /^Preamp\s*:\s*([+-]?(?:\d+(?:[.,]\d+)?|[.,]\d+))\s*(?:dB)?$/i.exec(line);
    if (preampMatch) {
      const val = parseLocaleFloat(preampMatch[1]);
      if (Number.isFinite(val)) preampDb = Math.round(val * 10) / 10;
      continue;
    }

    const filterMatch =
      /^Filter(?:\s+\d+)?\s*:\s*(ON|OFF)\s+([A-Za-z_]+)(?:\s+(?:\d+(?:[.,]\d+)?|[.,]\d+)\s*dB)?\s*(.*)$/i.exec(
        line,
      );
    if (!filterMatch) continue;

    const enabled = filterMatch[1].toUpperCase() === "ON";
    const typeToken = filterMatch[2].toUpperCase();
    const rest = filterMatch[3] ?? "";

    if (typeToken === "NONE") continue;

    let type: BandFilterType;
    if (typeToken === "PK" || typeToken === "PEQ" || typeToken === "PEAKING") {
      type = "peaking";
    } else if (
      typeToken === "LS" ||
      typeToken === "LSC" ||
      typeToken === "LSQ" ||
      typeToken === "LOWSHELF" ||
      typeToken === "LOW_SHELF"
    ) {
      type = "lowshelf";
    } else if (
      typeToken === "HS" ||
      typeToken === "HSC" ||
      typeToken === "HSQ" ||
      typeToken === "HIGHSHELF" ||
      typeToken === "HIGH_SHELF"
    ) {
      type = "highshelf";
    } else {
      skipped += 1;
      continue;
    }

    const fcMatch =
      /\bFc\s+([+-]?(?:\d+(?:[.,]\d+)?|[.,]\d+))\s*(k)?(?:Hz)?(?=\s|$)/i.exec(
        rest,
      );
    const gainMatch =
      /\bGain\s+([+-]?(?:\d+(?:[.,]\d+)?|[.,]\d+))\s*(?:dB)?(?=\s|$)/i.exec(
        rest,
      );
    const qMatch =
      /\bQ\s+([+-]?(?:\d+(?:[.,]\d+)?|[.,]\d+))(?=\s|$)/i.exec(rest);
    const bwMatch =
      /\bBW\s+Oct\s+([+-]?(?:\d+(?:[.,]\d+)?|[.,]\d+))(?=\s|$)/i.exec(rest);

    if (!fcMatch || !gainMatch) continue;

    const rawFreq = parseLocaleFloat(fcMatch[1]);
    const freq = fcMatch[2] ? rawFreq * 1000 : rawFreq;
    const gain = parseLocaleFloat(gainMatch[1]);
    const rawQ = qMatch ? parseLocaleFloat(qMatch[1]) : NaN;
    const rawBw = bwMatch ? parseLocaleFloat(bwMatch[1]) : NaN;
    if (!Number.isFinite(freq) || !Number.isFinite(gain)) continue;

    const defaultQ = type === "peaking" ? 1.41 : 0.71;
    let q = defaultQ;
    if (Number.isFinite(rawQ) && rawQ > 0) {
      q = rawQ;
    } else if (Number.isFinite(rawBw) && rawBw > 0) {
      const twoPowBw = Math.pow(2, rawBw);
      const denom = twoPowBw - 1;
      if (Number.isFinite(twoPowBw) && denom > 1e-6) {
        const computed = Math.sqrt(twoPowBw) / denom;
        if (Number.isFinite(computed)) q = computed;
      }
    }

    parsed.push({
      freq: Math.max(20, Math.min(20000, Math.round(freq))),
      gain: Math.max(-12, Math.min(12, Math.round(gain * 10) / 10)),
      q: Math.max(0.3, Math.min(10, Math.round(q * 100) / 100)),
      type,
      enabled,
    });
  }

  const file = { name: nameFromFile(fallbackName) || commentName, onTop: null, madeOn: null, source: "file" as const, preampDb, skipped };
  const [on, off] = [parsed.filter((b) => b.enabled), parsed.filter((b) => !b.enabled)];
  if (on.length > MAX_FIT_BANDS) {
    return { ...file, ...redrawn((freqs) => computeFrequencyResponse(on, freqs), on), redrawnFrom: on.length };
  }
  const asItIs = { ...file, errorDb: 0, redrawnFrom: null };
  if (parsed.length > MAX_FIT_BANDS) return { ...asItIs, bands: [...on, ...off].slice(0, MAX_FIT_BANDS) };
  if (parsed.length > 0) return { ...asItIs, bands: parsed };
  if (points.length > 1) return { ...file, ...redrawn(curveThrough(points), []), redrawnFrom: points.length };
  throw new StudioError(skipped > 0 ? "sound.errOnlyOtherFilters" : "sound.errNotACode");
}

/** Whatever somebody pasted or picked: a Studio link or code, or an equalizer file. */
export function decodeEqImport(input: string, fallbackName?: string): ImportedSound {
  if (input.length > MAX_EQ_IMPORT_CHARS) throw new StudioError("sound.errTooLarge");
  if (!codeIn(input)) {
    if (/[#&]setup=/.test(input)) throw new StudioError("sound.errSetup");
    return decodeEqFile(input, fallbackName);
  }
  return { ...decodeSound(input), source: "studio", preampDb: null, redrawnFrom: null, errorDb: 0, skipped: 0 };
}
