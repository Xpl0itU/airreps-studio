import { describe, expect, it } from "vitest";
import { changedSerials, draftsAfter, writeHrSerials, type HrSerialDrafts, type HrSerials } from "./hrSerials";

const stored: HrSerials = { case: "CASE0001", left: "LEFT0001", right: "RIGHT001" };

describe("HR serial numbers", () => {
  it("writes only what was changed, spaces around it do not count", () => {
    expect(changedSerials(stored, {})).toEqual([]);
    expect(changedSerials(stored, { case: " CASE0001 ", right: "RIGHT002" })).toEqual(["right"]);
    // An emptied field is a change. The page refuses to write it, but shows that it differs.
    expect(changedSerials(stored, { left: "" })).toEqual(["left"]);
  });

  it("keeps what was typed into the other fields after one was written", async () => {
    const drafts: HrSerialDrafts = { case: "CASE0002", left: "LEFT0002", right: "RIGHT002" };
    const results = await writeHrSerials(["left"], drafts, async (_field, value) => ({ stored: value }));
    expect(draftsAfter(drafts, results)).toEqual({ case: "CASE0002", right: "RIGHT002" });
  });

  it("stops at the first failed write and keeps that text and the ones after it", async () => {
    const drafts: HrSerialDrafts = { case: "CASE0002", left: "LEFT0002", right: "RIGHT002" };
    const asked: string[] = [];
    const results = await writeHrSerials(changedSerials(stored, drafts), drafts, async (field, value) => {
      asked.push(field);
      return field === "left" ? null : { stored: value };
    });
    expect(asked).toEqual(["case", "left"]);
    expect(draftsAfter(drafts, results)).toEqual({ left: "LEFT0002", right: "RIGHT002" });
  });

  it("keeps the text when the earbuds kept another value", async () => {
    const drafts: HrSerialDrafts = { case: "CASE0002" };
    const results = await writeHrSerials(["case"], drafts, async () => ({ stored: "CASE0001" }));
    expect(results).toEqual([{ field: "case", wanted: "CASE0002", stored: "CASE0001", failed: false }]);
    expect(draftsAfter(drafts, results)).toEqual(drafts);
  });

  it("does not call a number saved when the earbuds did not answer", async () => {
    const drafts: HrSerialDrafts = { case: "CASE0002", left: "LEFT0002" };
    const results = await writeHrSerials(["case", "left"], drafts, async () => ({ stored: null }));
    // Both were sent, and neither of them failed.
    expect(results.map((r) => [r.field, r.stored, r.failed])).toEqual([["case", null, false], ["left", null, false]]);
    expect(draftsAfter(drafts, results)).toEqual(drafts);
  });
});
