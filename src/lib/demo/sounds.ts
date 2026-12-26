/**
 * The list of sounds in the demo earbuds. The five curves are the presets of the Pro 2 V5.2 TB
 * (S505), read from its firmware package: a real tuning, so the demo behaves like real earbuds.
 */
import { PEQ_NVKEY_AB1562, PEQ_NVKEY_AB157X, buildSavePeqCoefPayload, upsertPeqSubsetNvkey, type PeqChipFamily } from "../peq";

/** [level in dB, then per band: Hz, dB, Q] */
const PRESETS: ReadonlyArray<readonly [number, ReadonlyArray<readonly [number, number, number]>]> = [
  [-10.5, [[40, 10, 0.5], [2000, 9, 0.7], [11000, 8, 2], [16000, 8, 1], [7500, 4, 2], [800, 3, 1], [2500, 3, 3], [200, -2, 1.1]]],
  [-10.5, [[2200, 9, 1], [11000, 8, 2], [16000, 8, 1], [36, 2, 0.45], [700, 4, 1], [2700, 3, 3], [7500, 3, 2], [400, 1, 2], [200, -2.5, 0.7], [5100, -5, 3]]],
  [-10.5, [[40, 10, 0.5], [2000, 9, 2], [10000, 8, 1], [15300, 8, 1], [2500, 6, 3], [3800, 6, 3], [7500, 6, 3], [800, 3, 1], [200, -2, 1]]],
  [-8, [[11000, 10, 1.5], [2500, 8, 2.5], [7800, 8, 4], [40, 4, 0.7], [800, 2, 2], [5000, -6, 3], [200, -7.5, 0.7]]],
  [-8, [[3000, 8, 2], [12000, 5, 2], [16000, 6, 3], [1500, -2, 1.9], [95, -3, 1], [145, -3, 0.8], [4500, -3, 5]]],
];

/** The records a pair with these sounds holds: where its list is, the list, one curve per entry. */
export function demoSoundRecords(family: PeqChipFamily): Array<[key: number, value: Uint8Array]> {
  const map = family === "ab1562" ? PEQ_NVKEY_AB1562 : PEQ_NVKEY_AB157X;
  const lowHigh = (v: number) => [v & 0xff, v >> 8];
  let list: Uint8Array | null = null;
  const curves = PRESETS.map(([level, rows], i): [number, Uint8Array] => {
    const key = map.coefBase + i;
    list = upsertPeqSubsetNvkey(list, key).bytes;
    const bands = rows.map(([freq, gain, q]) => ({ freq, gain, q, type: "peaking" as const, enabled: true }));
    return [key, buildSavePeqCoefPayload(bands, level)];
  });
  return [[map.audioPath, new Uint8Array([1, 0, 0, 0, ...lowHigh(map.groupBase)])], [map.groupBase, list!], ...curves];
}
