import fs from "node:fs";
import path from "node:path";
import { describe, expect, it } from "vitest";

const sources = (fs.readdirSync("src", { recursive: true }) as string[])
  .filter((f) => /\.(tsx?|css)$/.test(f) && !/\.test\./.test(f))
  .map((f) => path.join("src", f));

describe("pictures", () => {
  // A picture that is gone from public/ only shows as an empty spot on the page.
  it("has a file for every picture a page asks for", () => {
    const missing = sources.flatMap((file) =>
      [...fs.readFileSync(file, "utf8").matchAll(/["'(]\.?\/?(buds\/[\w-]+\.\w+)/g)]
        .filter(([, picture]) => !fs.existsSync(path.join("public", picture)))
        .map(([, picture]) => `${picture} (${file})`),
    );
    expect(missing).toEqual([]);
  });
});
