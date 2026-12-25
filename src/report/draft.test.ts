import { afterEach, beforeEach, describe, expect, it, vi } from "vitest";
import { saveDraft, startDraft } from "./draft";

const RESULT = { source: "sound-check", category: "sound", description: "The sounds are gone." } as const;
let saved: Map<string, string>;

beforeEach(() => {
  saved = new Map();
  const sessionStorage = {
    getItem: (key: string) => saved.get(key) ?? null,
    setItem: (key: string, value: string) => void saved.set(key, value),
    removeItem: (key: string) => void saved.delete(key),
  };
  vi.stubGlobal("window", { sessionStorage });
});
afterEach(() => void vi.unstubAllGlobals());

describe("the words a button brings along", () => {
  it("are in the form, and gone again when it is closed as it was", () => {
    const draft = startDraft(RESULT);
    expect(draft).toMatchObject({ category: "sound", description: "The sounds are gone." });
    saveDraft(RESULT, draft);
    expect(startDraft(null).description).toBe("");
  });

  it("stay when somebody added to them", () => {
    const description = "The sounds are gone. Since the last update.";
    saveDraft(RESULT, { ...startDraft(RESULT), description });
    expect(startDraft(RESULT).description).toBe(description);
  });

  it("never replace what somebody wrote before", () => {
    saveDraft(null, { ...startDraft(null), description: "It is too quiet." });
    expect(startDraft(RESULT).description).toBe("It is too quiet.");
  });
});
