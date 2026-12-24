import { afterEach, beforeEach, describe, expect, it, vi } from "vitest";
import {
  clearIdentity,
  identityDrift,
  type IdentitySession,
  loadIdentity,
  rememberIdentity,
  resetValues,
} from "./identityGuard";

const KEY = "studio.identityBeforeUpdate";
let store: Map<string, string>;
let nextId = 100;
beforeEach(() => {
  store = new Map();
  vi.stubGlobal("localStorage", {
    getItem: (k: string) => store.get(k) ?? null,
    setItem: (k: string, v: string) => void store.set(k, v),
    removeItem: (k: string) => void store.delete(k),
  });
});
afterEach(() => {
  vi.useRealTimers();
  vi.unstubAllGlobals();
});

/** One connection. Every new one gets a higher id, as in the app. */
const connection = (info: Partial<IdentitySession["info"]> = {}, kind = "webserial"): IdentitySession => ({
  id: nextId++,
  kind,
  info: {
    bluetoothName: "Test pair",
    serial: "TESTSERIAL01",
    modelNumber: "A3065",
    firmwareVersion: "V310.1.865.10",
    fotaCompany: null,
    ...info,
  },
});

/** What the notice on the Device page shows for a connection. */
const notice = (s: IdentitySession, name = s.info.bluetoothName, serial = s.info.serial) =>
  identityDrift(loadIdentity(s), name, serial);

describe("the offer to put a name or serial number back", () => {
  it("names what an update reset, on every later connection until it is answered", () => {
    rememberIdentity(connection());
    const reset = { bluetoothName: "cc ultimate", serial: null };
    for (let i = 0; i < 2; i++) {
      expect(notice(connection(reset))).toEqual({ name: "Test pair", serial: "TESTSERIAL01" });
    }
    clearIdentity();
    expect(notice(connection(reset))).toBeNull();
  });

  it("stays away on the connection that was updated, which still reports the old values", () => {
    const updated = connection();
    rememberIdentity(updated);
    expect(notice(updated, "Renamed a moment later")).toBeNull();
    expect(store.has(KEY)).toBe(true);
  });

  it("stays away after the owner's own rename", () => {
    rememberIdentity(connection());
    const later = connection();
    expect(notice(later)).toBeNull();
    expect(notice(later, "My new name")).toBeNull();
    expect(notice(connection({ bluetoothName: "My new name" }))).toBeNull();
    // The update reset nothing, so there is nothing left to remember.
    expect(store.has(KEY)).toBe(false);
  });

  it("drops only the part the owner has set again since the update", () => {
    rememberIdentity(connection());
    const reset = { bluetoothName: "AirPods Pro", serial: "xxxxxxxxxxxx" };
    expect(notice(connection(reset))).toEqual({ name: "Test pair", serial: "TESTSERIAL01" });
    expect(notice(connection({ ...reset, bluetoothName: "Another name" }))).toEqual({
      name: null,
      serial: "TESTSERIAL01",
    });
  });

  it("stays away from another pair", () => {
    rememberIdentity(connection());
    const reset = { bluetoothName: "cc ultimate" };
    expect(notice(connection({ ...reset, serial: "TESTSERIAL02" }))).toBeNull();
    expect(notice(connection({ ...reset, serial: null, modelNumber: "A2698" }))).toBeNull();
    expect(notice(connection({ ...reset, serial: null, firmwareVersion: "V310.1.705.59" }))).toBeNull();
    expect(notice(connection(reset))).toEqual({ name: "Test pair", serial: null });
  });

  it("never stores or shows anything in the demo", () => {
    rememberIdentity(connection({}, "demo"));
    expect(store.size).toBe(0);
    rememberIdentity(connection());
    expect(notice(connection({ bluetoothName: "cc ultimate" }, "demo"))).toBeNull();
  });

  it("keeps the owner's name when an update that reset it is followed by another one", () => {
    rememberIdentity(connection());
    const reset = connection({ bluetoothName: "AirPods Pro" });
    rememberIdentity(reset);
    expect(notice(connection({ bluetoothName: "AirPods Pro" }))?.name).toBe("Test pair");
    // A name the owner chose after the first update is the one to keep now.
    rememberIdentity(connection({ bluetoothName: "Second name" }));
    expect(notice(connection({ bluetoothName: "AirPods Pro" }))?.name).toBe("Second name");
  });

  it("does not store a pair it could not recognise, nor a name of the firmware", () => {
    rememberIdentity(connection({ serial: "000000000000" }));
    rememberIdentity(connection({ firmwareVersion: null }));
    expect(store.size).toBe(0);
    rememberIdentity(connection({ bluetoothName: " CC Pro Max " }));
    expect(JSON.parse(store.get(KEY)!)).toMatchObject({ name: null, serial: "TESTSERIAL01" });
  });

  it("waits for the next connection when the name was not read", () => {
    rememberIdentity(connection());
    expect(notice(connection({ bluetoothName: null, serial: null }))).toBeNull();
    expect(notice(connection({ bluetoothName: "cc ultimate" }))?.name).toBe("Test pair");
  });

  it("treats a record without a pair, and an old one, as expired", () => {
    store.set(KEY, JSON.stringify({ name: "Test pair", serial: "TESTSERIAL01", savedAt: Date.now() }));
    expect(notice(connection({ bluetoothName: "cc ultimate" }))).toBeNull();
    rememberIdentity(connection());
    vi.useFakeTimers({ now: Date.now() + 31 * 24 * 3600 * 1000 });
    expect(notice(connection({ bluetoothName: "cc ultimate" }))).toBeNull();
  });
});

it("counts a value as reset only while it is still what the update left", () => {
  const before = { a: "x", b: "x", c: "x", d: "", e: null };
  const after = { a: "y", b: "y", c: "x", d: "y", e: "y" };
  expect(resetValues<Record<string, string | null>>(before, after, { ...after, b: "z", c: "z" })).toEqual({ a: "x" });
});
