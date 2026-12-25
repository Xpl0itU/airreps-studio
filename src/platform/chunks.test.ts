import fs from "node:fs";
import path from "node:path";
import { describe, expect, it } from "vitest";
import { reachableFrom } from "./modules";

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

  it("starts without the demo earbuds, the iPhone check, the notes of the builds and the masking of reports", () => {
    const later = ["src/connect/demoEarbuds.ts", "src/lib/demo/airoha.ts", "src/lib/iphoneIdentity.ts", "src/lib/buildNotes.ts", "src/report/redact.ts"];
    for (const file of later) {
      expect(fs.existsSync(file), file).toBe(true);
      expect(start, file).not.toContain(file);
    }
    // Only `?demo=` fetches the demo earbuds: no other part may bring them along.
    expect([...firmware].filter((f) => f.startsWith("src/lib/demo/"))).toEqual([]);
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
