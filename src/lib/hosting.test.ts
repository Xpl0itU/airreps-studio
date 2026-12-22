import fs from "node:fs";
import { describe, expect, it } from "vitest";

describe("hosting on Cloudflare Pages", () => {
  it("answers missing files with a real 404, so a deploy can't leave a page cached as a script", () => {
    // /assets/ is cached for a year. Without 404.html a missing script is index.html with
    // status 200, and that answer would be cached for a year too.
    expect(fs.readFileSync("public/_headers", "utf8")).toMatch(/^\/assets\/\*\n\s+Cache-Control: .*immutable/m);
    expect(fs.existsSync("public/404.html")).toBe(true);
    // It must not look like the app, or a missing file is mistaken for it again.
    expect(fs.readFileSync("public/404.html", "utf8")).not.toMatch(/<script|id="root"/);
  });
});
