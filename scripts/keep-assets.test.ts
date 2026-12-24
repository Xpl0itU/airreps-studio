import { createHash } from "node:crypto";
import fs from "node:fs";
import os from "node:os";
import path from "node:path";
import { afterEach, describe, expect, it } from "vitest";
import { KEEP_DAYS, MAX_KEPT, filesToKeep, keepAssets, readList } from "./keep-assets.mjs";

const sha = (text: string) => createHash("sha256").update(text).digest("hex");
const NOW = new Date("2027-02-01T12:00:00Z");
const daysAgo = (days: number) => new Date(NOW.getTime() - days * 86_400_000).toISOString();

describe("filesToKeep", () => {
  it("counts the 30 days from the deploy that replaced a file, not from its first one", () => {
    // Live for months, replaced now: people have it open today.
    expect(filesToKeep({ "a-1.js": { sha256: "x" } }, {}, NOW)).toEqual({
      "a-1.js": { sha256: "x", unusedSince: NOW.toISOString() },
    });
  });

  it("drops what nobody can need any more, and what is in the new build", () => {
    const kept = filesToKeep(
      {
        "old.js": { sha256: "1", unusedSince: daysAgo(KEEP_DAYS + 1) },
        "recent.js": { sha256: "2", unusedSince: daysAgo(KEEP_DAYS - 1) },
        "current.js": { sha256: "3" },
      },
      { "current.js": { sha256: "3" } },
      NOW,
    );
    expect(Object.keys(kept)).toEqual(["recent.js"]);
  });

  it("keeps the newest when there are too many", () => {
    const many = Object.fromEntries(
      Array.from({ length: MAX_KEPT + 10 }, (_, i) => [`f${i}.js`, { sha256: "x", unusedSince: daysAgo(20 - i / 1000) }]),
    );
    const kept = filesToKeep(many, {}, NOW);
    expect(Object.keys(kept)).toHaveLength(MAX_KEPT);
    expect(kept["f0.js"]).toBeUndefined();
    expect(kept[`f${MAX_KEPT + 9}.js`]).toBeDefined();
  });
});

describe("keepAssets", () => {
  let dist = "";
  afterEach(() => fs.rmSync(dist, { recursive: true, force: true }));

  function build(files: Record<string, string>) {
    dist = fs.mkdtempSync(path.join(os.tmpdir(), "keep-assets-"));
    fs.mkdirSync(path.join(dist, "assets"));
    for (const [name, text] of Object.entries(files)) fs.writeFileSync(path.join(dist, "assets", name), text);
  }
  const live = (files: Record<string, string>) => async (url: URL) => {
    // The plain address must never be asked for: see the note in _headers about /assets/.
    expect(url.search).toMatch(/^\?fresh=.+/);
    const text = files[url.pathname.slice(1)];
    return new Response(text ?? "<h1>This page doesn't exist</h1>", { status: text === undefined ? 404 : 200 });
  };
  const run = (fetch: unknown) =>
    keepAssets({ site: "https://studio.example/", dist, now: NOW, fetch: fetch as typeof globalThis.fetch, log: () => {} });
  const list = () => JSON.parse(fs.readFileSync(path.join(dist, "old-assets.json"), "utf8")).files;

  it("copies replaced files into the new build and remembers since when", async () => {
    build({ "main-2.js": "new" });
    await run(
      live({
        "old-assets.json": JSON.stringify({ files: { "main-1.js": { sha256: sha("old") } } }),
        "assets/main-1.js": "old",
      }),
    );
    expect(fs.readFileSync(path.join(dist, "assets/main-1.js"), "utf8")).toBe("old");
    expect(list()).toEqual({
      "main-2.js": { sha256: sha("new") },
      "main-1.js": { sha256: sha("old"), unusedSince: NOW.toISOString() },
    });
  });

  it("refuses a file with other content, such as an error page", async () => {
    build({ "main-2.js": "new" });
    await run(
      live({
        "old-assets.json": JSON.stringify({ files: { "main-1.js": { sha256: sha("old") } } }),
        "assets/main-1.js": "<!doctype html>",
      }),
    );
    expect(fs.existsSync(path.join(dist, "assets/main-1.js"))).toBe(false);
    expect(Object.keys(list())).toEqual(["main-2.js"]);
  });

  it("deploys as before when there is no list yet or the site is down", async () => {
    build({ "main-2.js": "new" });
    await run(live({}));
    expect(Object.keys(list())).toEqual(["main-2.js"]);
    await run(async () => {
      throw new Error("offline");
    });
    expect(Object.keys(list())).toEqual(["main-2.js"]);
  });

  it("ignores names that would leave the folder", () => {
    const ok = { sha256: "a".repeat(64) };
    expect(readList({ files: { "../index.html": ok, "a/b.js": ok, ".env": ok, "ok-1.js": ok, "bad.js": { sha256: "x" } } })).toEqual({
      "ok-1.js": ok,
    });
  });
});
