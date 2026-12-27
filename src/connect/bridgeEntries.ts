import type { BridgeDeviceInfo } from "../lib/bridge";
import type { BridgeEntryKind } from "./known";

/** One pair often shows up as several channels. The Bridge lists the most promising one first. */
export interface BridgePair {
  name: string;
  entries: BridgeDeviceInfo[];
}

export function bridgePairs(devices: readonly BridgeDeviceInfo[]): BridgePair[] {
  const pairs: Array<BridgePair & { address: string | null }> = [];
  for (const d of devices) {
    const name = d.name.trim();
    // Bluetooth LE hides the address behind an id of its own, so there only the name can tell.
    const address = d.mode === "rfcomm" ? d.address : null;
    const pair = pairs.find((p) => p.name === name && (!p.address || !address || p.address === address));
    if (pair) {
      pair.entries.push(d);
      pair.address ??= address;
    } else pairs.push({ name, entries: [d], address });
  }
  return pairs.map(({ name, entries }) => ({ name, entries }));
}

/** The entry to open without asking, or null when there are different earbuds to choose from. */
export function bestEntry(
  devices: readonly BridgeDeviceInfo[],
  known?: BridgeEntryKind,
): BridgeDeviceInfo | null {
  const pairs = bridgePairs(devices);
  if (pairs.length !== 1) return null;
  const { entries } = pairs[0];
  return (
    entries.find((e) => known && e.mode === known.mode && e.protocol === known.protocol && e.channel === known.channel) ??
    entries[0]
  );
}

/**
 * The entry that was open before, in a new list: the same channel, or else another one of the very
 * same earbuds. Never other earbuds, whoever else is listed.
 */
export function sameEntry(devices: readonly BridgeDeviceInfo[], opened: BridgeDeviceInfo): BridgeDeviceInfo | null {
  return (
    devices.find((d) => d.id === opened.id) ??
    devices.find((d) => d.mode === "rfcomm" && opened.mode === "rfcomm" && d.address !== null && d.address === opened.address) ??
    null
  );
}

/**
 * The next channel Studio may open without asking. Only the address makes sure that it leads to the
 * same earbuds: a Bluetooth LE entry has none, and two pairs can have the same name.
 */
export function nextChannel(
  devices: readonly BridgeDeviceInfo[],
  tried: readonly string[],
): BridgeDeviceInfo | null {
  const last = devices.find((d) => d.id === tried.at(-1));
  if (last?.mode !== "rfcomm" || last.address === null) return null;
  return devices.find((d) => d.mode === "rfcomm" && d.address === last.address && !tried.includes(d.id)) ?? null;
}

/** Another channel of the pair that was tried last, first one not tried yet. */
export function nextEntry(
  devices: readonly BridgeDeviceInfo[],
  tried: readonly string[],
): BridgeDeviceInfo | null {
  const last = devices.find((d) => d.id === tried.at(-1));
  if (!last) return null;
  const pair = bridgePairs(devices).find((p) => p.entries.includes(last));
  return pair?.entries.find((e) => !tried.includes(e.id)) ?? null;
}
