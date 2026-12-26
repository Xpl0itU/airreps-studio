import fs from "node:fs";
import { describe, expect, it } from "vitest";
import { EN, type MessageKey } from "../i18n/en";
import { LOCALE_IDS } from "../i18n/locales";
import { dictionaryFiles, keysNamedIn, keysOfTheStart } from "./texts";

describe("texts for the start", () => {
  it("finds keys that are written out and keys that are put together", () => {
    const keys = ["bar.home", "bar.eq", "common.tryAgain", "crash.reload", "lab.title"];
    const code = 't(ready ? "common.tryAgain" : x); t(`bar.${tab}`); // lab';
    expect([...keysNamedIn(code, keys)]).toEqual(["bar.home", "bar.eq", "common.tryAgain"]);
  });

  it("has what the first screens say, and leaves out what only a section says", () => {
    const start = keysOfTheStart(Object.keys(EN));
    const needed: MessageKey[] = ["connect.connectEarbuds", "guide.pickEntry", "common.tryAgain", "offline.title", "header.more"];
    for (const key of needed) expect(start).toContain(key);
    // Everyone waits for these. If this grows, something big became part of the start.
    expect(start.size).toBeLessThan(Object.keys(EN).length / 2);
  });

  it("knows the file of every language", () => {
    const files = dictionaryFiles();
    expect(Object.keys(files).sort()).toEqual([...LOCALE_IDS].sort());
    for (const file of Object.values(files)) expect(fs.existsSync(file), file).toBe(true);
  });
});
