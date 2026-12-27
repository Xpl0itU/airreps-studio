/**
 * The measurement of the two devices test: every line of the earbuds and what the owner noted, with the
 * time of both clocks. The session log of a report is too short for it and folds lines that look alike.
 * It is written in English for the people who read it, from the numbers in the lines and from fixed
 * words only: no name, address or serial number can get in.
 */
import { toHex } from "../../lib/race";
import { LINE_BYTES, lineInWords, msBetween, type TwoDevicesLine } from "../../lib/twoDevices";

export const KEEP_ENTRIES = 3000;
/** The earbuds can send a line late, but not this late. Then it is another clock. */
const CLOCKS_APART_MS = 5000;
/** They keep 16 lines until they are sent, so a burst can cost some. More than this is another count. */
const LOST_AT_ONCE = 63;

type Entry = { at: number } & ({ line: TwoDevicesLine; hex: string } | { note: string });

const pad = (n: number, digits = 2) => String(n).padStart(digits, "0");

/** The same on screen as in the file, so that one can be found with the other. */
export function clockTime(at: number): string {
  const d = new Date(at);
  return [d.getHours(), d.getMinutes(), d.getSeconds()].map((n) => pad(n)).join(":");
}

const inText = (e: Entry): string => {
  const at = `${clockTime(e.at)}.${pad(new Date(e.at).getMilliseconds(), 3)}`;
  return "line" in e
    ? `${at} | ${(e.line.ms / 1000).toFixed(3)} | ${lineInWords(e.line)} | ${e.hex}`
    : `${at} | ${e.note}`;
};

export class Measurement {
  /** Lines of the earbuds, also those that are no longer kept. */
  lines = 0;
  /** Lines that never arrived, by the gaps between their numbers. */
  lost = 0;
  private entries: Entry[] = [];
  private last: { line: TwoDevicesLine; at: number } | null = null;
  private forgotten = 0;

  private keep(entry: Entry): void {
    this.entries.push(entry);
    if (this.entries.length <= KEEP_ENTRIES) return;
    this.entries.shift();
    this.forgotten++;
  }

  note(note: string, at = Date.now()): void {
    this.keep({ at, note });
  }

  /** False when the line does not go on from the one before it. */
  add(line: TwoDevicesLine, payload: Uint8Array, at = Date.now()): boolean {
    let goesOn = this.last !== null;
    if (this.last) {
      const missing = (line.number - this.last.line.number - 1) & 0xff;
      const drift = msBetween(this.last.line, line) - (at - this.last.at);
      // Each earbud has a clock and a count of its own.
      if (Math.abs(drift) > CLOCKS_APART_MS || missing > LOST_AT_ONCE) {
        goesOn = false;
        this.note("Another earbud sends the lines now, or it has started again", at);
      } else if (missing) {
        this.lost += missing;
        this.note(`Lines lost here: ${missing}`, at);
      }
    }
    this.last = { line, at };
    this.lines++;
    // Only the bytes that have a meaning, so that nothing unknown gets into a report.
    this.keep({ at, line, hex: toHex(payload.subarray(0, LINE_BYTES)) });
    return goesOn;
  }

  /** What was sent while Studio was away is not lost, so counting starts anew. */
  pause(note: string): void {
    this.last = null;
    this.note(note);
  }

  /** As a text file. With `maxBytes` the oldest entries are left out until it fits. */
  text(about: { firmware: string; studio: string }, maxBytes = Infinity): string {
    const rows = this.entries.map(inText);
    const head = (leftOut: number) =>
      [
        "AirReps Studio: two devices test",
        `Earbuds: ${about.firmware}. Studio: ${about.studio}.`,
        `Lines: ${this.lines}. Lost: ${this.lost}. Older entries left out: ${leftOut}.`,
        ...(this.entries.length ? [`First entry: ${new Date(this.entries[0].at).toISOString()}. The times below are local.`] : []),
        "",
        "Time | seconds since the earbud started | step | connected devices | sound and other earbud | change A and B | line in hex",
        "",
      ].join("\n");
    // Everything in it is ASCII, so a character is a byte.
    let size = head(this.forgotten + this.entries.length).length + rows.reduce((sum, row) => sum + row.length + 1, 0);
    let first = 0;
    while (size > maxBytes && first < rows.length) size -= rows[first++].length + 1;
    return `${head(this.forgotten + first)}${rows.slice(first).join("\n")}\n`;
  }
}
