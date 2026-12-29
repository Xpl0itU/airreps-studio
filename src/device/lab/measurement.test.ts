import { describe, expect, it } from "vitest";
import { fromHex } from "../../lib/race";
import { parseTwoDevicesLine } from "../../lib/twoDevices";
import { ATTACHMENT_KINDS, isPlainText } from "../../report/schema";
import { KEEP_ENTRIES, Measurement } from "./measurement";

const START = new Date(2026, 11, 26, 14, 3, 11, 120).getTime();
const ABOUT = { firmware: "V310.1.705.59.ULTRA.v1.8T12", studio: "2.1.0" };

function add(to: Measurement, number: number, ms: number, at = START + ms, rest = "05 01 00 2e 79 e5 c5 00 8f 01 00") {
  const time = [ms, ms >> 8, ms >> 16].map((b) => (b & 0xff).toString(16).padStart(2, "0")).join(" ");
  const payload = fromHex(`0d 44 03 ${number.toString(16).padStart(2, "0")} ${time} ${rest}`);
  return to.add(parseTwoDevicesLine(payload)!, payload, at);
}

describe("the measurement", () => {
  it("has both clocks, the words and the bytes of every line, and what was noted in between", () => {
    const m = new Measurement();
    add(m, 7, 1000);
    m.note("HEARD: all good", START + 1500);
    add(m, 8, 2345);
    expect(m.text(ABOUT).split("\n")).toEqual([
      "AirReps Studio: two devices test",
      "Earbuds: V310.1.705.59.ULTRA.v1.8T12. Studio: 2.1.0.",
      "Lines: 2. Lost: 0. Older entries left out: 0.",
      `First entry: ${new Date(START + 1000).toISOString()}. The times below are local.`,
      "",
      "Time | seconds since the earbud started | step | connected devices | sound and other earbud | repairs | line in hex",
      "14:03:12.120 | 1.000 | device 1 (0x792E) gets the sound | 1 playing open decoded | 2 playing open | sound 1, other earbud 1 | A off, C off, D off | 0d440307e803000501002e79e5c5008f0100",
      "14:03:12.620 | HEARD: all good",
      "14:03:13.465 | 2.345 | device 1 (0x792E) gets the sound | 1 playing open decoded | 2 playing open | sound 1, other earbud 1 | A off, C off, D off | 0d4403082909000501002e79e5c5008f0100",
      "",
    ]);
  });

  it("leaves out bytes that have no meaning in a line", () => {
    const m = new Measurement();
    add(m, 7, 1000, undefined, "05 01 00 2e 79 e5 c5 00 8f 01 00 41 42 43");
    expect(m.text(ABOUT)).toMatch(/\| 0d440307e803000501002e79e5c5008f0100\n$/);
  });

  it("counts lines that never arrived, also over the end of the count", () => {
    const m = new Measurement();
    expect(add(m, 254, 1000)).toBe(false);
    expect(add(m, 255, 1100)).toBe(true);
    expect(add(m, 0, 1200)).toBe(true);
    expect(m.lost).toBe(0);
    expect(add(m, 3, 1300)).toBe(true);
    expect(m).toMatchObject({ lines: 4, lost: 2 });
    expect(m.text(ABOUT)).toContain("| Lines lost here: 2\n");
  });

  it("does not take the other earbud, a restart or a time without Studio for lost lines", () => {
    const m = new Measurement();
    add(m, 100, 60_000, START);
    // The other earbud: a clock and a count of its own.
    expect(add(m, 4, 900_000, START + 50)).toBe(false);
    // It has restarted a moment ago, and both clocks are close, but the count is not.
    add(m, 150, 1000, START + 2000);
    expect(add(m, 0, 1100, START + 2100)).toBe(false);
    m.pause("Studio is disconnected");
    expect(add(m, 90, 40_000, START + 41_000)).toBe(false);
    expect(m.lost).toBe(0);
    expect(m.text(ABOUT).match(/Another earbud sends the lines now, or it has started again/g)).toHaveLength(3);
  });

  it("keeps some thousand entries and says how many are gone", () => {
    const m = new Measurement();
    for (let i = 0; i < KEEP_ENTRIES + 10; i++) add(m, i & 0xff, i * 50);
    const rows = m.text(ABOUT).trimEnd().split("\n").slice(6);
    expect(rows).toHaveLength(KEEP_ENTRIES);
    expect(m.text(ABOUT)).toContain(`Lines: ${KEEP_ENTRIES + 10}. Lost: 0. Older entries left out: 10.`);
  });

  it("leaves out the oldest entries when a report has no room for all of them", () => {
    const m = new Measurement();
    const full = "06 01 52 2e 79 b5 9f 9f 8f 01 07";
    for (let i = 0; i < KEEP_ENTRIES; i++) add(m, i & 0xff, i * 50, undefined, full);
    // The count of older entries gets longer than the number of those it still has.
    const older = new Measurement();
    for (let i = 0; i < 4 * KEEP_ENTRIES; i++) add(older, i & 0xff, i * 50, undefined, full);
    for (let room = 5000; room < 5300; room++) expect(older.text(ABOUT, room).length).toBeLessThanOrEqual(room);
    const { maxBytes } = ATTACHMENT_KINDS.measurement;
    const bytes = new TextEncoder().encode(m.text(ABOUT, maxBytes));
    expect(bytes.length).toBeLessThanOrEqual(maxBytes);
    expect(bytes.length).toBeGreaterThan(maxBytes - 500);
    const text = new TextDecoder().decode(bytes);
    const kept = text.trimEnd().split("\n").slice(6);
    // The longest lines there are. Even then it holds a whole test of four rounds.
    expect(kept.length).toBeGreaterThan(1650);
    expect(text).toContain(`Older entries left out: ${KEEP_ENTRIES - kept.length}.`);
    expect(m.text(ABOUT).endsWith(kept.at(-1)! + "\n")).toBe(true);
    // In a file there is room for everything.
    expect(m.text(ABOUT).trimEnd().split("\n")).toHaveLength(KEEP_ENTRIES + 6);
    // What the server lets through.
    expect(isPlainText(bytes)).toBe(true);
  });
});
