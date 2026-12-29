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

  // A redirect wins over a file with the same address, so one that is back needs its line removed.
  it("leads every old address to a picture that is there", () => {
    const lines = fs.readFileSync("public/_redirects", "utf8").split("\n").filter((l) => l && !l.startsWith("#"));
    expect(lines.length).toBeGreaterThan(0);
    for (const line of lines) {
      const [from, to, code] = line.split(" ");
      expect(code, line).toBe("301");
      expect(fs.existsSync(path.join("public", from)), from).toBe(false);
      expect(fs.existsSync(path.join("public", to)), to).toBe(true);
    }
  });

  it("carries no sounds that nobody can play", () => {
    const code = sources.map((file) => fs.readFileSync(file, "utf8")).join("\n");
    const unused = (fs.readdirSync("public/chimes", { recursive: true }) as string[])
      .map((f) => f.replaceAll("\\", "/"))
      .filter((f) => f.endsWith(".mp3"))
      .filter((f) => !code.includes(f.startsWith("ultra-v170") ? path.basename(f) : `chimes/${f}`));
    expect(unused).toEqual([]);
  });
});
