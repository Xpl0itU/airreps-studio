/**
 * What the session log collects about the earbuds so that a report can mask it. Apart from the
 * masking (`redact.ts`), which only comes with the report form. Pure TypeScript, like it.
 */

export interface KnownIdentifiers {
  /** Bluetooth addresses in any notation (`AA:BB:CC:DD:EE:FF`, `aabbccddeeff`, …). */
  addresses: string[];
  serials: string[];
  /** Custom (non-factory) Bluetooth names. */
  names: string[];
}

/** Normalize any MAC notation to twelve upper-case hex digits, or null. */
export function normalizeAddress(input: string): string | null {
  const hex = input.replace(/%3[Aa]/g, "").replace(/[^0-9A-Fa-f]/g, "");
  return hex.length === 12 ? hex.toUpperCase() : null;
}

/** Names that say nothing about the owner. Anything else is treated as personal. */
const GENERIC_NAME =
  /^(?:airpods(?: (?:pro|max))?(?: ?(?:[2-4]|\(?(?:2nd|3rd|4th) gen(?:eration)?\)?))?|cc ultimate|airpods replica)$/i;

export function isGenericDeviceName(name: string | null | undefined): boolean {
  if (!name || !name.trim()) return true;
  return GENERIC_NAME.test(name.trim());
}
