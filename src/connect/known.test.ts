import { afterEach, beforeEach, expect, it, vi } from "vitest";
import { readKnown, rememberKnown, type KnownEarbuds } from "./known";

const known: KnownEarbuds = {
  chipset: "huilian",
  via: "bridge",
  name: "AirPods 4",
  headset: false,
  icon: "./buds/airpods-4.svg",
  bridgeEntry: { mode: "rfcomm", protocol: "spp", channel: 3 },
};

beforeEach(() => {
  const store = new Map<string, string>();
  vi.stubGlobal("window", {
    localStorage: {
      getItem: (k: string) => store.get(k) ?? null,
      setItem: (k: string, v: string) => void store.set(k, v),
    },
  });
});
afterEach(() => vi.unstubAllGlobals());

it("remembers the earbuds of the last connection for the next visit", () => {
  expect(readKnown()).toBeNull();
  rememberKnown(known);
  expect(readKnown()).toEqual(known);
});

it("forgets an entry it can't read, or one from another version", () => {
  for (const bad of ["{", "null", "7", JSON.stringify({ ...known, chipset: "new" }), JSON.stringify({ ...known, via: "usb" })]) {
    window.localStorage.setItem("airreps.lastEarbuds", bad);
    expect(readKnown(), bad).toBeNull();
  }
});
