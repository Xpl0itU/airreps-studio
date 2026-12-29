import type { Session } from "../session";

export interface RestartNote {
  /** The build that was installed, as shown to the user. */
  build: string;
  /** When the restart was requested (epoch ms). */
  since: number;
}

/**
 * Whether a lost connection is that restart. Some earbuds restart without the browser noticing,
 * and a drop minutes later is a real one that deserves its warning.
 */
export const isRestartDrop = (note: RestartNote | null, now = Date.now()): boolean =>
  note !== null && now - note.since < 60_000;

/**
 * Whether the earbuds dropped the link because "Hey Siri" was switched (`HEY_SIRI_DROPS`). They
 * confirm the change first and are gone within a second. Without that nobody knows if it is saved.
 */
export const isHeySiriDrop = (lost: Session, now = Date.now()): boolean =>
  lost.chipset === "yfy" && now - lost.yfy.heySiriSetAt < 4_000;
