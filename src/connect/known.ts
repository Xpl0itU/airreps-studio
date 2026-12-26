import type { Chipset } from "../session";
import type { BridgeDeviceInfo } from "../lib/bridge";
import { readStore, writeStore } from "../util";

/** The kind of Bridge entry that worked, never the address in its id. */
export type BridgeEntryKind = Pick<BridgeDeviceInfo, "mode" | "protocol" | "channel">;

/**
 * The earbuds of the last connection that worked, so a later visit can go straight back to them.
 * Only what kind they are: no address, no serial, no Bluetooth name.
 */
export interface KnownEarbuds {
  chipset: Chipset;
  via: "webserial" | "webbluetooth" | "bridge";
  /** The model as Studio names it, e.g. "AirPods Pro 3 V7 TB". */
  name: string;
  /** Over-ear headset: there is no case and there are no two earbuds to talk about. */
  headset: boolean;
  /** The glyph next to the name. */
  icon: string;
  /** Web Serial: the Bluetooth service of the entry that answered. */
  service?: string;
  bridgeEntry?: BridgeEntryKind;
}

const KEY = "airreps.lastEarbuds";
const CHIPSETS: readonly string[] = ["yfy", "huilian", "hr", "bluetrum"];
const ROUTES: readonly string[] = ["webserial", "webbluetooth", "bridge"];

export function readKnown(): KnownEarbuds | null {
  try {
    const v = JSON.parse(readStore(KEY) ?? "null") as KnownEarbuds | null;
    return v && CHIPSETS.includes(v.chipset) && ROUTES.includes(v.via) && typeof v.name === "string" ? v : null;
  } catch {
    return null;
  }
}

export function rememberKnown(known: KnownEarbuds): void {
  writeStore(KEY, JSON.stringify(known));
}
