/**
 * The maker's own sound on Huilian earbuds, so that a curve from Studio can be added to it instead
 * of replacing it (#141). It lies in the partition EQ2P, in the same kind of file as the owner's
 * curve but with one list of values for each built-in sound. Only read, with the flash read that
 * also makes the firmware copies.
 */
import { HUILIAN_EQ_PARAM_TYPE as KIND, crc16Ccitt, decodeHuilianFilterType, type HuilianClient } from "./huilian";
import { readHuilianFlashRange, readHuilianLivePartitionTable } from "./huilianFota";
import { computeFrequencyResponse, type BandFilterType, type EqBand } from "./peq";
import type { StoredCurve } from "./peqDecode";

/** The page for music; the others are microphones and noise cancelling. */
const MUSIC = 0;
/** Enough for the head of a file with every built-in sound StarFun knows. */
const HEAD_BYTES = 100;
const MAX_VALUES = 400;

/**
 * Where the first list lies: the standard sound. The one after it repeats it and the rest are the
 * styles (firmware 2509171546, read by its owner in #141). Null when this isn't such a file.
 */
function firstList(head: Uint8Array): { start: number; end: number } | null {
  if (head.length < 16 || String.fromCharCode(...head.subarray(0, 4)) !== "SLEQ") return null;
  const view = new DataView(head.buffer, head.byteOffset, head.byteLength);
  const lists = head[5];
  const sumsAt = 10 + 2 * lists;
  const start = view.getUint16(8, true);
  if (lists < 1 || sumsAt + 4 > head.length || start < sumsAt + 4) return null;
  if (view.getUint16(sumsAt, true) !== crc16Ccitt(0xffff, head.subarray(0, sumsAt))) return null;
  const count = view.getUint16(10, true);
  return count > 0 && count <= MAX_VALUES ? { start, end: start + count * 8 } : null;
}

const within = (value: number | undefined, low: number, high: number): value is number =>
  value !== undefined && value >= low && value <= high;

/**
 * The standard sound of such a file, or null when anything in it is not what Studio knows: half
 * understood, it would be worse than no sound to build on.
 */
export function parseHuilianMaker(file: Uint8Array): StoredCurve | null {
  const list = firstList(file);
  if (!list || list.end > file.length) return null;
  const view = new DataView(file.buffer, file.byteOffset, file.byteLength);
  const found = new Map<number, Record<number, number>>();
  let gainDb = 0;
  for (let at = list.start; at < list.end; at += 8) {
    const [page, kind, band] = file.subarray(at, at + 3);
    if (page !== MUSIC) continue;
    const value = view.getFloat32(at + 4, true);
    if (kind === KIND.INPUT_VOLUME) gainDb = value;
    if (kind <= KIND.FILTER_TYPE || kind === KIND.ENABLE) found.set(band, { ...found.get(band), [kind]: value });
  }
  if (!within(gainDb, -30, 12)) return null;

  const all = [...found].sort(([a], [b]) => a - b).map(([, values]) => values);
  // Earbuds whose filters are all plain peaks say 0 for every one, which would be a low shelf.
  const onlyPeaks = all.every((values) => !values[KIND.FILTER_TYPE]);
  const bands: EqBand[] = [];
  for (const values of all) {
    if (values[KIND.ENABLE] === 0) continue;
    const code = values[KIND.FILTER_TYPE];
    const type = onlyPeaks || code === undefined ? "peaking" : decodeHuilianFilterType(code);
    // A low-pass or high-pass works without a gain, and Studio can't draw one.
    if (typeof type !== "string") return null;
    const { [KIND.FREQ]: freq, [KIND.Q]: q, [KIND.GAIN]: gain = 0 } = values;
    if (gain === 0) continue;
    if (!within(freq, 10, 24000) || !within(q, 0.05, 50) || !within(gain, -24, 24)) return null;
    bands.push({ freq, q, gain, type: type satisfies BandFilterType, enabled: true });
  }
  if (bands.length === 0) return null;
  return {
    coefs: new Uint8Array(),
    bands,
    other: { 44100: [], 48000: [] },
    gainDb,
    responseDb: (freqs) => computeFrequencyResponse(bands, freqs),
  };
}

/** Reads it from the connected earbuds: about ten short answers. Throws when they don't give any. */
export async function readHuilianMaker(client: HuilianClient): Promise<StoredCurve | null> {
  // Some may not answer this at all, and nothing here is worth holding up the page for.
  const patience = { timeoutMs: 1500, maxRetries: 1 };
  const { eq2p } = await readHuilianLivePartitionTable(client, patience);
  if (!eq2p) return null;
  const head = await readHuilianFlashRange(client, eq2p.offset, Math.min(HEAD_BYTES, eq2p.length), patience);
  const list = firstList(head);
  if (!list || list.end > eq2p.length) return null;
  const file = new Uint8Array(Math.max(list.end, head.length));
  file.set(head);
  file.set(await readHuilianFlashRange(client, eq2p.offset + head.length, list.end - head.length, patience), head.length);
  return parseHuilianMaker(file);
}
