import fs from "node:fs";
import path from "node:path";
import { describe, expect, it } from "vitest";

/** What a file needs before it can run. `import()` and `import type` are not in here. */
function staticImports(file: string): string[] {
  const code = fs.readFileSync(file, "utf8").replace(/\/\*[\s\S]*?\*\/|^\s*\/\/.*$/gm, "");
  return Array.from(code.matchAll(/^(?:import|export)\s(?!type\s)(?:[^"';]*?\sfrom\s+)?"(\.[^"]+)"/gm), (m) => m[1])
    .map((name) => path.join(path.dirname(file), name))
    .map((name) => [name, `${name}.ts`, `${name}.tsx`].find((f) => fs.existsSync(f) && fs.statSync(f).isFile()))
    .filter((f) => f !== undefined && /\.tsx?$/.test(f)) as string[];
}

function reachableFrom(file: string): Set<string> {
  const seen = new Set<string>();
  const visit = (f: string) => {
    if (seen.has(f)) return;
    seen.add(f);
    staticImports(f).forEach(visit);
  };
  visit(file);
  return seen;
}

const engines = fs
  .readdirSync("src/lib")
  .filter((name) => /fota/i.test(name) && !/\.test\./.test(name))
  .map((name) => path.join("src/lib", name));
const start = reachableFrom("src/main.tsx");
const firmware = reachableFrom("src/tabs/FirmwareTab.tsx");

describe("which code is loaded when", () => {
  it("finds the flash engines", () => {
    expect(engines.length).toBeGreaterThan(3);
    expect(start.size).toBeGreaterThan(30);
  });

  it("starts without the flash engines, the sections and the report form", () => {
    // Everyone waits for these files. Move the small helper that something here needs into a
    // file of its own, or open the part through `lazyView`.
    const tooMuch = [...start].filter((f) => engines.includes(f) || f.startsWith("src/tabs/") || /ReportDialog/.test(f));
    expect(tooMuch).toEqual([]);
  });

  it("has all of flashing in memory once Firmware is open", () => {
    // An import() here would be a download in the middle of an update.
    for (const engine of engines) expect(firmware, engine).toContain(engine);
    const late = [...firmware]
      .filter((f) => !start.has(f))
      .filter((f) => /\bimport\(/.test(fs.readFileSync(f, "utf8").replace(/typeof import\(/g, "")));
    expect(late).toEqual([]);
  });

  it("opens Firmware only when every other view is there", () => {
    // After an error or a restart the owner can land in any of them.
    expect(fs.readFileSync("src/App.tsx", "utf8")).toMatch(/import\("\.\/tabs\/FirmwareTab"\)[^\n]*needsAll: true/);
  });
});
