import { afterEach, describe, expect, it, vi } from "vitest";
import { createDefaultBands } from "../lib/peq";
import { emptyThresholds, thresholdsToCurve, type StoredTuning } from "../lib/personalTuning";
import { closeSessions, fakeStorage, yfySession } from "../testing/soundSessions";
import type { YfySession } from "../session";
import { createKeptStore } from "./store";

afterEach(async () => {
  vi.unstubAllGlobals();
  await closeSessions();
});

/** Studio open twice: what it stores is shared, what it remembers is not. */
async function twoTabs<T>(open: () => Promise<T>): Promise<[T, T]> {
  const tab = () => {
    vi.resetModules();
    return open();
  };
  const both: [T, T] = [await tab(), await tab()];
  fakeStorage(vi.stubGlobal);
  return both;
}

const curve = (gain: number) => createDefaultBands([gain]);
const names = (all: ReadonlyArray<{ name: string }>) => all.map((s) => s.name);

describe("two open tabs", () => {
  it("keep each other's sounds, whichever changes the list", async () => {
    const [a, b] = await twoTabs(() => import("./library"));
    const keep = (tab: typeof a, name: string, gain: number) => tab.keepSound({ name, bands: curve(gain), onTop: true });
    keep(a, "Mine", 1);
    expect(names(b.library.get())).toEqual(["Mine"]);
    keep(b, "From a friend", 2);
    keep(a, "Night", 3);
    expect(names(b.library.get())).toEqual(["Night", "From a friend", "Mine"]);

    // Each of these used to write the list as the tab once knew it.
    a.renameSound(a.library.get()[2].id, "Old");
    keep(b, "Day", 4);
    a.duplicateSound(a.library.get()[0].id);
    const undo = a.removeSound(a.library.get()[1].id);
    b.renameSound(b.library.get()[0].id, "Noon");
    expect(names(a.library.get())).toEqual(["Noon", "Night", "From a friend", "Old"]);
    keep(b, "Last", 5);
    undo!();
    expect(names(b.library.get())).toEqual(["Last", "Day 2", "Noon", "Night", "From a friend", "Old"]);
  });

  it("keep each other's setups", async () => {
    const [a, b] = await twoTabs(() => import("../setups/library"));
    const setup = (name: string) => ({ name, values: { siri: [true] } });
    a.keepSetup(setup("Mine"));
    b.keepSetup({ ...setup("From a friend"), shared: true });
    a.renameSetup(a.mySetups.get().at(-1)!.id, "Usual");
    a.keepSetup(setup("Night"));
    b.removeSetup(b.mySetups.get().at(-1)!.id);
    for (const { mySetups } of [a, b]) expect(names(mySetups.get())).toEqual(["Night", "From a friend"]);
  });

  it("keep what the other one noted about the sounds of a pair", async () => {
    const [a, b] = await twoTabs(() => import("./pairMemory"));
    const { session } = await yfySession();
    const real: YfySession = { ...session, kind: "webserial", info: { ...session.info, serial: "TESTPAIR0004" } };
    const sound = (name: string) => ({ sig: name, name, bands: null, base: null, coefs: "AQL/" });
    a.rememberSlot(real, 1, sound("Evening"));
    b.rememberSlot(real, 2, sound("Morning"));
    a.rememberSide(real, 3, "left");
    expect(b.pairMemory(real)).toMatchObject({
      slots: { 1: { name: "Evening" }, 2: { name: "Morning" } },
      oneSided: { 3: "left" },
    });
  });

  it("know the hearing test that was done in the other one", async () => {
    const [a, b] = await twoTabs(() => import("./tuning"));
    const heard = (measuredAt: number): StoredTuning => {
      const thresholds = emptyThresholds();
      return { v: 1, measuredAt, thresholds, curve: thresholdsToCurve(thresholds), enabled: true, amount: 1 };
    };
    a.resultFor("pair").set(heard(1));
    expect(b.resultFor("pair").get()).toEqual(heard(1));
    b.resultFor("pair").set(heard(2));
    expect(a.resultFor("pair").get()?.measuredAt).toBe(2);
  });
});

describe("a value that every tab can change", () => {
  it("counts the changes of the others, and not its own", () => {
    const stored = fakeStorage(vi.stubGlobal);
    stored.set("k", "[1]");
    const list = createKeptStore("k", (text) => JSON.parse(text!) as number[]);
    expect(list.get()).toEqual([1]);
    list.set([2]);
    list.hold([3]);
    expect(list.get()).toEqual([3]);
    expect(list.changedElsewhere()).toBe(0);
    stored.set("k", "[4]");
    expect(list.get()).toEqual([4]);
    list.set([5]);
    expect(list.changedElsewhere()).toBe(1);
  });
});

describe("a value the browser does not store", () => {
  it("counts until the page is closed, or until another tab stores one", () => {
    const stored = fakeStorage(vi.stubGlobal);
    const list = createKeptStore("k", (text) => (text ? (JSON.parse(text) as number[]) : []));
    stored.refuses = true;
    expect(list.set([1])).toBe(false);
    expect(list.get()).toEqual([]);
    list.hold([1]);
    expect(list.get()).toEqual([1]);
    expect(list.isHeld()).toBe(true);
    stored.set("k", "[2]");
    expect(list.get()).toEqual([2]);
    expect(list.isHeld()).toBe(false);
    stored.refuses = false;
    expect(list.set([3])).toBe(true);
    expect(stored.get("k")).toBe("[3]");
  });
});
