import { afterEach, beforeEach, describe, expect, it, vi } from "vitest";
import {
  identityDrift,
  type IdentitySession,
  loadIdentity,
  notThisIdentity,
  rememberIdentity,
  resetValues,
} from "./identityGuard";
import { IDENTITY_KEY as KEY } from "./updateRecords";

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
    loadIdentity(connection(reset))!.finish("restored");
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

  it.each([false, true])("keeps a long serial for matching across updates (name restored: %s)", (restored) => {
    const serial = "TESTSERIAL123";
    rememberIdentity(connection({ serial, firmwareVersion: "31.6.505.109" }));
    const reset = connection({ bluetoothName: "AirPods Pro", serial: "TESTDCGAAAYF", firmwareVersion: "31.6.505.135" });
    expect(notice(reset)).toEqual({ name: "Test pair", serial: null });
    if (restored) {
      loadIdentity(reset)!.finish("restored");
      expect(notice(reset, "Test pair")).toBeNull();
    }
    rememberIdentity(restored ? connection({ ...reset.info, bluetoothName: "Test pair" }) : reset);
    const same = connection({ ...reset.info, serial });
    expect(loadIdentity(same)?.samePair).toBe(true);
    expect(notice(same)).toEqual({ name: "Test pair", serial: null });
  });

  it.each(["restored", "kept"] as const)("does not link another pair on the same package after a name was %s", (result) => {
    const serial = "TESTSERIAL123";
    rememberIdentity(connection({ serial, firmwareVersion: "31.6.505.109" }));
    const reset = { bluetoothName: "AirPods Pro", serial: "TESTDCGAAAYF", firmwareVersion: "31.6.505.135" };
    loadIdentity(connection(reset))!.finish(result);
    rememberIdentity(connection({ ...reset, bluetoothName: "Other pair" }));
    expect(notice(connection({ ...reset, serial }))).toBeNull();
  });

  it("still recovers a writable serial after a manual rename between updates", () => {
    rememberIdentity(connection({ firmwareVersion: "31.6.505.109" }));
    const reset = { bluetoothName: "AirPods Pro", serial: "TESTDCGAAAYF", firmwareVersion: "31.6.505.135" };
    loadIdentity(connection(reset));
    rememberIdentity(connection({ ...reset, bluetoothName: "New name" }));
    expect(notice(connection(reset))).toEqual({ name: "New name", serial: "TESTSERIAL01" });
  });

  it("honours Keep new when storage cannot fit the first post-update reading", () => {
    rememberIdentity(connection({ serial: "TESTSERIAL123" }));
    const reset = connection({ bluetoothName: "AirPods Pro", serial: null });
    vi.spyOn(localStorage, "setItem").mockImplementationOnce(() => { throw new Error("quota"); });
    loadIdentity(reset)!.finish("kept");
    expect(notice(reset)).toBeNull();
  });

  it("recognises an interrupted name restore on the same firmware package", () => {
    const serial = "TESTSERIAL123";
    rememberIdentity(connection({ serial, firmwareVersion: "31.6.505.109" }));
    const reset = { bluetoothName: "AirPods Pro", serial: "TESTDCGAAAYF", firmwareVersion: "31.6.505.135" };
    loadIdentity(connection(reset));
    // The device took the name but Studio closed before finish ran.
    rememberIdentity(connection({ ...reset, bluetoothName: "Test pair" }));
    expect(loadIdentity(connection({ ...reset, serial }))?.samePair).toBe(true);
  });

  it.each(["AirPods Pro", "Test pair"])("does not match a serial-less pair by the name %s alone", (bluetoothName) => {
    rememberIdentity(connection({ serial: "TESTSERIAL123" }));
    const reset = { bluetoothName: "AirPods Pro", serial: null };
    loadIdentity(connection(reset));
    rememberIdentity(connection({ bluetoothName, serial: null }));
    expect(notice(connection({ bluetoothName, serial: "TESTSERIAL123" }))).toBeNull();
    expect(notice(connection({ bluetoothName: "New name", serial: null }))).toEqual({ name: bluetoothName, serial: null });
  });

  it("does not offer a completed name again when the original serial returns", () => {
    const serial = "TESTSERIAL123";
    rememberIdentity(connection({ serial }));
    loadIdentity(connection({ bluetoothName: "AirPods Pro", serial: null }))!.finish("restored");
    expect(notice(connection({ bluetoothName: "Later choice", serial }))).toBeNull();
  });

  it("leaves a newer backup alone when a name restore finishes in another tab", () => {
    rememberIdentity(connection({ serial: "TESTSERIAL123" }));
    const offer = loadIdentity(connection({ bluetoothName: "AirPods Pro", serial: null }))!;
    rememberIdentity(connection({ bluetoothName: "Other pair", serial: "TESTSERIAL02" }));
    offer.finish("restored");
    expect(notice(connection({ bluetoothName: "AirPods Pro", serial: "TESTSERIAL02" }))).toEqual({
      name: "Other pair",
      serial: null,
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

  // Packages of the maker replace the serial number of every pair with the same one. These are made
  // up and have the hashes of the real ones.
  it.each([
    ["S235", "31.6.235.131", "31.6.235.135", "TEST7B50AB58"],
    ["S305", "31.3.305.110", "31.6.305.162", "TEST7B50AB58"],
    ["S505", "31.6.505.109", "31.6.505.135", "TESTDCGAAAYF"],
    ["S45", "31.6.45.144", "31.6.45.152", "TESTT5S1AGYZ"],
    ["S30", "130.6.30.150", "130.6.30.191", "TEST6Q7UAGB0"],
    ["H20", "V152.6.20.125", "V152.6.20.126", "TESTSM55AAGQ"],
  ])("asks whose name it is after a package for %s wrote its own serial number", (_, from, to, brought) => {
    rememberIdentity(connection({ firmwareVersion: from }));
    const reset = { bluetoothName: "cc ultra", serial: brought, firmwareVersion: to };
    // Such a package brings a model number too, which need not be the one of the pair.
    for (const modelNumber of ["A3065", "A2031"]) {
      const session = connection({ ...reset, modelNumber });
      expect(loadIdentity(session)).toMatchObject({ samePair: false });
      expect(notice(session)).toEqual({ name: "Test pair", serial: "TESTSERIAL01" });
    }
    // The next update leaves the owner's own values in the copy.
    rememberIdentity(connection({ ...reset, modelNumber: "A2031" }));
    expect(JSON.parse(store.get(KEY)!)).toMatchObject({ name: "Test pair", serial: "TESTSERIAL01" });
    expect(notice(connection({ ...reset, serial: "TESTSERIAL02" }))).toBeNull();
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

  it("does not store earbuds of an unknown model, nor a name of the firmware", () => {
    rememberIdentity(connection({ firmwareVersion: null }));
    rememberIdentity(connection({ bluetoothName: "cc ultra max", serial: null }));
    expect(store.size).toBe(0);
    rememberIdentity(connection({ bluetoothName: " CC Pro Max " }));
    expect(JSON.parse(store.get(KEY)!)).toMatchObject({ name: null, serial: "TESTSERIAL01" });
  });

  it("waits for the next connection when the name was not read", () => {
    rememberIdentity(connection());
    expect(notice(connection({ bluetoothName: null, serial: null }))).toBeNull();
    expect(notice(connection({ bluetoothName: "cc ultimate" }))?.name).toBe("Test pair");
  });

  it("expires after a month", () => {
    rememberIdentity(connection());
    vi.useFakeTimers({ now: Date.now() + 31 * 24 * 3600 * 1000 });
    expect(notice(connection({ bluetoothName: "cc ultimate" }))).toBeNull();
  });
});

describe("a record of Studio 1, which named no model", () => {
  const leave = (serial: string | null, name = "Test pair") =>
    store.set(KEY, JSON.stringify({ name, serial, savedAt: Date.now() }));
  const reset = { bluetoothName: "cc ultimate" };

  it("is offered to the pair with its serial number", () => {
    leave("TESTSERIAL01");
    const session = connection(reset);
    expect(loadIdentity(session)).toMatchObject({ samePair: true });
    expect(loadIdentity(session)?.project).toBeUndefined();
    expect(notice(session)).toEqual({ name: "Test pair", serial: null });
  });

  it("is a question for a pair without one, and nothing for any other pair", () => {
    leave("TESTSERIAL01");
    expect(notice(connection({ ...reset, serial: "TESTSERIAL02" }))).toBeNull();
    const session = connection({ ...reset, serial: null });
    expect(loadIdentity(session)).toMatchObject({ samePair: false });
    expect(notice(session)).toEqual({ name: "Test pair", serial: "TESTSERIAL01" });
  });

  it("skips an impossible serial-only restore from an older backup", () => {
    leave("TESTSERIAL123");
    expect(notice(connection({ serial: null }))).toBeNull();
  });

  it("offers no values that say nothing: of the demo, or as they come from the factory", () => {
    leave("D499MQFGQ1");
    expect(notice(connection({ ...reset, serial: null }))).toBeNull();
    leave("000000000000", "cc ultimate");
    expect(notice(connection({ bluetoothName: "Mine", serial: null }))).toBeNull();
  });
});

describe("a pair without a serial number that tells it apart", () => {
  const PAIR_A = { bluetoothName: "Pair A", serial: "TESTSERIALAA" };
  const PAIR_B = { bluetoothName: "Pair B", serial: null };
  const NAMELESS = { bluetoothName: "cc ultimate", serial: null };
  const offer = (info: Partial<IdentitySession["info"]>) => {
    const session = connection(info);
    const saved = loadIdentity(session);
    return { session, samePair: saved?.samePair, lost: identityDrift(saved, session.info.bluetoothName, session.info.serial) };
  };

  it("is asked about its own name after its update, never offered the one of the pair before", () => {
    rememberIdentity(connection(PAIR_A));
    rememberIdentity(connection(PAIR_B));
    expect(offer(NAMELESS)).toMatchObject({ samePair: false, lost: { name: "Pair B", serial: null } });
    expect(offer({ ...PAIR_A, bluetoothName: "cc ultimate" }).lost).toBeNull();
  });

  it("is only a question when it was connected, not updated", () => {
    rememberIdentity(connection(PAIR_A));
    const other = offer(PAIR_B);
    expect(other).toMatchObject({ samePair: false, lost: { name: "Pair A", serial: "TESTSERIALAA" } });
    // The answer is no: this pair is not asked again, and the record waits for the right one.
    notThisIdentity(other.session);
    expect(offer(PAIR_B).lost).toBeNull();
    expect(offer(NAMELESS)).toMatchObject({ samePair: false, lost: { name: "Pair A" } });
    expect(offer({ ...PAIR_A, bluetoothName: "cc ultimate" })).toMatchObject({ samePair: true, lost: { name: "Pair A" } });
  });

  it("gets its name back although the serial number is only a placeholder", () => {
    const placeholder = { bluetoothName: "Test pair", serial: "xxxxxxxxxxxx" };
    rememberIdentity(connection(placeholder));
    expect(offer({ ...placeholder, bluetoothName: "cc ultimate" })).toMatchObject({
      samePair: false,
      lost: { name: "Test pair", serial: null },
    });
    expect(offer({ ...placeholder, bluetoothName: "My new name" }).lost).toBeNull();
  });
});

it("counts a value as reset only while it is still what the update left", () => {
  const before = { a: "x", b: "x", c: "x", d: "", e: null };
  const after = { a: "y", b: "y", c: "x", d: "y", e: "y" };
  expect(resetValues<Record<string, string | null>>(before, after, { ...after, b: "z", c: "z" })).toEqual({ a: "x" });
});
