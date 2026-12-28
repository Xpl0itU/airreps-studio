/**
 * Correction of head gestures for Pro 2 V5.3 TB (S705), in ULTRA v1.8T8, v1.9T1, v1.9.0 and v1.9T2.
 * On some pairs iOS does not recognise a straight nod (#76), because each earbud sits in the ear at
 * another angle. These builds can turn the head movement that the earbuds send to the iPhone.
 *
 * How the commands are sent is in `testBuild.ts`. In front of the usual answer the earbuds send a
 * report, `0D 43`. What is set stays in RAM: in the case, or switched off, it is gone. From v1.9T1 on they can also
 * save it in both earbuds. Then only a firmware update resets it.
 */
import { isNodTestBuild, type TestBuild } from "./testBuild";

/** In the order of the numbers they have in a report. */
export const NOD_FORMULAS = ["off", "upright", "matched"] as const;

/**
 * How the earbuds correct the movement by themselves. `upright` turns it so that down is down. `matched`, only
 * in v1.9T2, also allows for the iPhone turning it by the head position that comes along, and belongs with both
 * angles at 0. On real earbuds (#76) both worked while the right one was the main earbud, and failed on the left
 * one: `upright` on two pairs, `matched` on the one that tried it. There an angle of -35 with `off` did it.
 */
export type NodFormula = (typeof NOD_FORMULAS)[number];

/** What can be set. Angles in degrees, by the line on the wearer's own clock: 12:30 to 6:30 is +15. */
export interface NodSetting {
  formula: NodFormula;
  left: number;
  right: number;
}

/** What one earbud has saved. */
export interface NodSaved {
  /** There is a correction. */
  any: boolean;
  /** What it uses is what it has saved, which may be nothing. */
  same: boolean;
  /** The last time it was told to save, it couldn't. */
  failed: boolean;
}

export interface NodReport extends NodSetting {
  /** The main earbud: it answers, and it is the one that sends head movement to the iPhone. */
  side: "left" | "right";
  /** The formula knows where down is. Until then the movement goes out unchanged, whatever the angle. */
  settled: boolean;
  /** Movements this earbud changed since the last command of any kind. */
  changed: number;
  /** Null for a build that can't save. The other earbud is null while it has not said anything. */
  saved: { own: NodSaved; other: NodSaved | null } | null;
}

export const NOD_OFF: NodSetting = { formula: "off", left: 0, right: 0 };
export const NOD_MAX = 60;
export const NOD_STEP = 5;

/** Changes nothing, only answers. The answering earbud also passes its values to the other one again. */
export const NOD_ASK = 0xc0;
/** Both earbuds save what is in use. */
export const NOD_SAVE = 0xc1;
/** Everything off in both earbuds, and nothing saved any more. */
export const NOD_CLEAR = 0xc2;

export const savesNods = (version: string | null | undefined): boolean => /\.v1\.9(T[12]|\.0)$/i.test(version?.trim() ?? "");

/** Whether earbuds with this version know `matched`. The others would take it for off. */
export const matchesNods = (version: string | null | undefined): boolean => /\.v1\.9T2$/i.test(version?.trim() ?? "");

const REPORT = [0x0d, 0x43, 0x01];
const FORMULA = 0x80;
const SETTLED = 8;
const ZERO = { right: 0x4c, left: 0x6c };

/** The command for each part that is given: the formula, then right, then left. */
export function nodCommands(change: Partial<NodSetting>): number[] {
  const angle = (side: "left" | "right") => {
    const degrees = change[side];
    if (degrees === undefined) return [];
    if (Math.abs(degrees) > NOD_MAX || degrees % NOD_STEP !== 0) throw new Error(`No such angle: ${degrees}`);
    return [ZERO[side] + degrees / NOD_STEP];
  };
  const formula = change.formula === undefined ? [] : [FORMULA + NOD_FORMULAS.indexOf(change.formula)];
  return [...formula, ...angle("right"), ...angle("left")];
}

/** The part of `wanted` that the earbuds do not have. */
export function nodDifference(wanted: NodSetting, held: NodSetting): Partial<NodSetting> {
  const parts = (["formula", "right", "left"] as const).filter((part) => wanted[part] !== held[part]);
  return Object.fromEntries(parts.map((part) => [part, wanted[part]]));
}

export const isNodOff = (s: NodSetting): boolean => s.formula === "off" && s.left === 0 && s.right === 0;

const saved = (byte: number): NodSaved => ({
  any: (byte & 0x01) !== 0,
  same: (byte & 0x02) !== 0,
  failed: (byte & 0x80) !== 0,
});

/**
 * `0D 43 01 <side> <formula> <right> <left> <calm> <changed, 2 bytes>`, or null for anything else. From
 * v1.9T1 on also `<saved here> <saved in the other earbud>`, where `FF` means that nobody knows.
 */
export function parseNodReport(payload: Uint8Array): NodReport | null {
  if (payload.length < 10 || REPORT.some((byte, i) => payload[i] !== byte)) return null;
  const signed = (byte: number) => (byte << 24) >> 24;
  return {
    side: payload[3] === 0 ? "left" : "right",
    formula: NOD_FORMULAS[payload[4]] ?? "off",
    right: signed(payload[5]),
    left: signed(payload[6]),
    settled: payload[7] >= SETTLED,
    changed: payload[8] | (payload[9] << 8),
    saved:
      payload.length < 12 ? null : { own: saved(payload[10]), other: payload[11] === 0xff ? null : saved(payload[11]) },
  };
}

export const NOD_TEST: TestBuild<NodReport> = {
  name: "nod",
  runs: isNodTestBuild,
  answer: parseNodReport,
  more: ({ saved }, code) => code >= NOD_ASK && saved?.other === null,
};
