import { describe, expect, it } from "vitest";
import type { BridgeDeviceInfo } from "../lib/bridge";
import { bestEntry, bridgePairs, nextChannel, nextEntry, sameEntry } from "./bridgeEntries";

function entry(id: string, over: Partial<BridgeDeviceInfo> = {}): BridgeDeviceInfo {
  return {
    id,
    name: "My earbuds",
    address: "pair-1",
    mode: "rfcomm",
    protocol: "airoha",
    channel: 1,
    detail: `RFCOMM ${over.channel ?? 1}`,
    ...over,
  } as BridgeDeviceInfo;
}

const race = entry("a", { channel: 21 });
const spp = entry("b", { protocol: "spp", channel: 3 });
const ble = entry("c", { mode: "ble", address: "0f0f-ble", channel: undefined });
const other = entry("d", { name: "Her earbuds", address: "pair-2" });

describe("bridge entries", () => {
  it("folds the channels of one pair together, its Bluetooth LE entry included", () => {
    const pairs = bridgePairs([race, spp, ble]);
    expect(pairs).toHaveLength(1);
    expect(pairs[0].entries.map((e) => e.id)).toEqual(["a", "b", "c"]);
  });

  it("keeps two pairs of the same name apart by their address", () => {
    expect(bridgePairs([race, entry("e", { address: "pair-9" })])).toHaveLength(2);
  });

  it("opens the most promising channel without asking, or the one that worked before", () => {
    expect(bestEntry([race, spp])?.id).toBe("a");
    expect(bestEntry([race, spp], { mode: "rfcomm", protocol: "spp", channel: 3 })?.id).toBe("b");
    // The remembered channel is gone, e.g. after an update.
    expect(bestEntry([race, spp], { mode: "rfcomm", protocol: "spp", channel: 9 })?.id).toBe("a");
  });

  it("leaves the choice to the owner when different earbuds are connected", () => {
    expect(bestEntry([race, other])).toBeNull();
  });

  it("goes back to the same earbuds only, whoever else is listed", () => {
    expect(sameEntry([other, race, spp], spp)).toBe(spp);
    // The Bridge gave the channels new ids, or the one that was open is gone.
    expect(sameEntry([other, race], spp)).toBe(race);
    expect(sameEntry([other], spp)).toBeNull();
    // Bluetooth LE has no address to tell by, and a name is not enough.
    expect(sameEntry([race, { ...ble, id: "new" }], ble)).toBeNull();
    expect(sameEntry([entry("x", { address: null })], entry("y", { address: null }))).toBeNull();
    expect(sameEntry([], race)).toBeNull();
  });

  it("offers the next channel of the pair that was tried, never another pair", () => {
    const devices = [race, other, spp];
    expect(nextEntry(devices, ["a"])?.id).toBe("b");
    expect(nextEntry(devices, ["a", "b"])).toBeNull();
    expect(nextEntry(devices, ["d"])).toBeNull();
    expect(nextEntry(devices, [])).toBeNull();
  });

  it("goes on by itself only where the address says that it is the same pair", () => {
    expect(nextChannel([race, other, spp, ble], ["a"])?.id).toBe("b");
    expect(nextChannel([race, spp, ble], ["a", "b"])).toBeNull();
    // Two pairs of the same name: from the Bluetooth LE entry of one, the other looks like its channel.
    expect(nextEntry([ble, race], ["c"])?.id).toBe("a");
    expect(nextChannel([ble, race], ["c"])).toBeNull();
    expect(nextChannel([entry("x", { address: null }), entry("y", { address: null })], ["x"])).toBeNull();
  });
});
