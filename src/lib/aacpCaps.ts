/**
 * AACP caps discipline (PA-10): the .CUSTOM options for what
 * the firmware advertises in its opcode-0x0002 feature list.
 *
 * These definitions mirror the bud-side evaluation module
 * `decomp/src/rust/aacp_caps.rs` exactly: same flag names,
 * same bit positions, same defaults. The default word
 * reproduces the stock advertised set element for element;
 * the trim flag is opt-in only — enabling it changes what
 * hosts are told, so it belongs on the maintainer's flag
 * list, not in a default.
 *
 * The bud-side module only evaluates the set today; the
 * stock blob replay site is unconverted, so these options
 * do not yet reach a built package (see NOTES-B3).
 */
import type { MessageKey } from "../i18n/en";

/** Enable flag: case-tone enable, control identifier 0x31. */
export const AACP_CAPS_FLAG_CASE_TONE_ENABLE = 1 << 0;
/** Enable flag: case-tone volume, control identifier 0x40. */
export const AACP_CAPS_FLAG_CASE_TONE_VOLUME = 1 << 1;
/** Opt-in trim: advertise only what the live handler services. */
export const AACP_CAPS_FLAG_TRIM_TO_SERVICED = 1 << 2;

/** Every defined flag bit; bits outside this mask are ignored. */
export const AACP_CAPS_FLAGS_KNOWN =
  AACP_CAPS_FLAG_CASE_TONE_ENABLE |
  AACP_CAPS_FLAG_CASE_TONE_VOLUME |
  AACP_CAPS_FLAG_TRIM_TO_SERVICED;

/** Default flags: both serviced features on, no trim (= stock set). */
export const AACP_CAPS_FLAGS_DEFAULT =
  AACP_CAPS_FLAG_CASE_TONE_ENABLE | AACP_CAPS_FLAG_CASE_TONE_VOLUME;

/** The trim preset: exactly the serviced subset of the stock set. */
export const AACP_CAPS_FLAGS_TRIM_TO_SERVICED_SET =
  AACP_CAPS_FLAGS_DEFAULT | AACP_CAPS_FLAG_TRIM_TO_SERVICED;

export interface AacpCapsFlag {
  /** Stable option id, used as the .CUSTOM option name. */
  id: string;
  /** The flag word bit (mirrors the Rust module). */
  bit: number;
  /** On in AACP_CAPS_FLAGS_DEFAULT. */
  defaultOn: boolean;
  /** Label key in the `aacpCaps.*` i18n namespace. */
  labelKey: MessageKey;
  /** What the flag changes, in the `aacpCaps.*` namespace. */
  descriptionKey: MessageKey;
}

/** The PA-10 flag surface, in display order. */
export const AACP_CAPS_FLAGS: readonly AacpCapsFlag[] = [
  {
    id: "caseToneEnable",
    bit: AACP_CAPS_FLAG_CASE_TONE_ENABLE,
    defaultOn: true,
    labelKey: "aacpCaps.caseToneEnable",
    descriptionKey: "aacpCaps.caseToneEnable.description",
  },
  {
    id: "caseToneVolume",
    bit: AACP_CAPS_FLAG_CASE_TONE_VOLUME,
    defaultOn: true,
    labelKey: "aacpCaps.caseToneVolume",
    descriptionKey: "aacpCaps.caseToneVolume.description",
  },
  {
    id: "trimToServiced",
    bit: AACP_CAPS_FLAG_TRIM_TO_SERVICED,
    defaultOn: false,
    labelKey: "aacpCaps.trimToServiced",
    descriptionKey: "aacpCaps.trimToServiced.description",
  },
];

/**
 * The stock advertised set: (identifier, value) pairs of the
 * stock opcode-0x0002 blob, in stock stream order. Transcribed
 * from the programme's own dissection of the stock image; the
 * Rust module's STOCK_ADVERTISED is the same table.
 */
export const AACP_STOCK_ADVERTISED: readonly (readonly [number, number])[] = [
  [0x0e, 0x02], [0x02, 0x04], [0x01, 0x00], [0x00, 0x00], [0x10, 0x02], [0x40, 0x01],
  [0x03, 0x02], [0x00, 0x00], [0x00, 0x06], [0x04, 0x00], [0x00, 0x00], [0x0a, 0x01],
  [0x0f, 0x01], [0x09, 0x01], [0x0b, 0x01], [0x07, 0x01], [0x00, 0x00], [0x00, 0x30],
  [0x01, 0x00], [0x00, 0x00], [0x50, 0x02], [0xa0, 0x02], [0x90, 0x01], [0xb0, 0x01],
  [0x18, 0x02], [0xc0, 0x02], [0xd0, 0x02], [0x60, 0x01], [0x11, 0x01], [0xf0, 0x01],
  [0xe0, 0x02], [0x12, 0x01], [0x13, 0x01], [0x14, 0x01], [0x15, 0x01], [0x17, 0x01],
  [0x23, 0x01], [0x24, 0x01], [0x25, 0x01], [0x21, 0x01], [0x22, 0x01], [0x19, 0x01],
  [0x28, 0x01], [0x26, 0x01], [0x29, 0x01], [0x31, 0x01],
];

/** Control identifiers the live bud-side handler services today. */
export const AACP_SERVICED_CONTROL_IDS: readonly number[] = [0x31, 0x40];

const SERVICED_FLAG_BY_ID: ReadonlyMap<number, number> = new Map([
  [0x31, AACP_CAPS_FLAG_CASE_TONE_ENABLE],
  [0x40, AACP_CAPS_FLAG_CASE_TONE_VOLUME],
]);

/**
 * The TS mirror of the Rust `evaluate()`: the advertised pairs
 * for a flag word, in stock order. A serviced identifier is
 * advertised only while its own flag is on; any other
 * identifier is advertised unless the trim flag is on.
 */
export function evaluateAacpCaps(flags: number): [number, number][] {
  const out: [number, number][] = [];
  for (const [id, value] of AACP_STOCK_ADVERTISED) {
    const servicedBit = SERVICED_FLAG_BY_ID.get(id);
    if (servicedBit !== undefined) {
      if (flags & servicedBit) out.push([id, value]);
    } else if (!(flags & AACP_CAPS_FLAG_TRIM_TO_SERVICED)) {
      out.push([id, value]);
    }
  }
  return out;
}
