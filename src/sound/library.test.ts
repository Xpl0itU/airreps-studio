import { afterEach, beforeEach, describe, expect, it, vi } from "vitest";
import { createDefaultBands } from "../lib/peq";
import { fakeStorage, type FakeStorage } from "../testing/soundSessions";
import { MAX_MY_SOUNDS, duplicateSound, keepSound, library, readLibrary, removeSound, renameSound } from "./library";

const curve = (first: number) => createDefaultBands([first, 0, 0, 0, 0, 0, 0, 0, 0, 0]);
const names = () => library.get().map((s) => s.name);

let stored: FakeStorage;
beforeEach(() => {
  stored = fakeStorage(vi.stubGlobal);
});
afterEach(() => vi.unstubAllGlobals());

describe("My sounds", () => {
  it("keeps the newest first, and the same curve only once", () => {
    keepSound({ name: "One", bands: curve(1), onTop: true });
    keepSound({ name: "Two", bands: curve(2), onTop: true });
    expect(keepSound({ name: "Other", bands: curve(1), onTop: true })).toEqual({ name: "One" });
    expect(names()).toEqual(["Two", "One"]);
  });

  it("gives a changed curve its own name instead of replacing the first", () => {
    keepSound({ name: "Mine", bands: curve(1), onTop: true });
    expect(keepSound({ name: "Mine", bands: curve(2), onTop: true })).toEqual({ name: "Mine 2" });
    expect(keepSound({ name: "Mine", bands: curve(2), onTop: false })).toEqual({ name: "Mine 3" });
    expect(names()).toEqual(["Mine 3", "Mine 2", "Mine"]);
  });

  it("renames, but not to nothing", () => {
    keepSound({ name: "One", bands: curve(1), onTop: true });
    const [{ id }] = library.get();
    renameSound(id, "  ");
    expect(names()).toEqual(["One"]);
    renameSound(id, "Evening");
    expect(names()).toEqual(["Evening"]);
  });

  it("numbers copies next to the original", () => {
    keepSound({ name: "Rock", bands: curve(1), onTop: true });
    keepSound({ name: "Last", bands: curve(2), onTop: true });
    const rock = library.get()[1].id;
    duplicateSound(rock);
    duplicateSound(rock);
    expect(names()).toEqual(["Last", "Rock", "Rock 3", "Rock 2"]);
  });

  it("brings a deleted sound back to its place", () => {
    for (const n of [1, 2, 3]) keepSound({ name: `S${n}`, bands: curve(n), onTop: true });
    const undo = removeSound(library.get()[1].id);
    expect(names()).toEqual(["S3", "S1"]);
    undo!();
    expect(names()).toEqual(["S3", "S2", "S1"]);
  });

  it("says when there is no room instead of dropping one", () => {
    const step = (n: number) => curve((n % 24) / 2 - 6 + (n < 24 ? 0 : 0.1) + (n < 48 ? 0 : 0.1));
    for (let n = 0; n < MAX_MY_SOUNDS; n++) expect(keepSound({ name: `S${n}`, bands: step(n), onTop: true })).toEqual({ name: `S${n}` });
    expect(keepSound({ name: "More", bands: curve(11), onTop: true })).toEqual({ problem: "full" });
    expect(duplicateSound(library.get()[0].id)).toEqual({ problem: "full" });
    expect(library.get()).toHaveLength(MAX_MY_SOUNDS);
  });

  it("does not bring a deleted sound back at the cost of another one", () => {
    for (let n = 0; n < MAX_MY_SOUNDS; n++) keepSound({ name: `S${n}`, bands: curve((n % 24) / 2 - 6 + Math.floor(n / 24) / 10), onTop: true });
    const undo = removeSound(library.get()[3].id);
    keepSound({ name: "New", bands: curve(11), onTop: true });
    const full = names();
    expect(full).toHaveLength(MAX_MY_SOUNDS);
    undo!();
    expect(names()).toEqual(full);
    expect(full).toContain("S0");
  });

  it("keeps nothing, and says so, while the browser stores nothing", () => {
    keepSound({ name: "One", bands: curve(1), onTop: true });
    const [{ id }] = library.get();
    const undo = removeSound(id)!;
    stored.refuses = true;
    expect(undo()).toBe(false);
    expect(names()).toEqual([]);
    stored.refuses = false;
    expect(undo()).toBe(true);

    stored.refuses = true;
    expect(keepSound({ name: "Two", bands: curve(2), onTop: true })).toEqual({ problem: "refused" });
    expect(duplicateSound(id)).toEqual({ problem: "refused" });
    expect(renameSound(id, "Evening")).toBe(false);
    expect(removeSound(id)).toBeNull();
    // What the page shows is what a reload would find.
    expect(names()).toEqual(["One"]);
    expect(readLibrary(stored.get("airreps.eq.library.v1")!)).toEqual(library.get());
  });

  it("keeps nothing where the page may not use the storage at all", () => {
    vi.stubGlobal("window", {
      get localStorage(): Storage {
        throw new DOMException("Access is denied for this document.", "SecurityError");
      },
    });
    expect(keepSound({ name: "One", bands: curve(1), onTop: true })).toEqual({ problem: "refused" });
    expect(names()).toEqual([]);
  });

  it("skips damaged entries and keeps the rest", () => {
    const good = { id: "a", name: "Good", bands: curve(1), onTop: false };
    expect(readLibrary(JSON.stringify([good, null, { ...good, bands: "x" }, { ...good, name: 3 }]))).toEqual([good]);
    expect(readLibrary("{")).toEqual([]);
    expect(readLibrary('{"a":1}')).toEqual([]);
  });
});
