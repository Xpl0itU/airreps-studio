import fs from "node:fs";
import { describe, expect, it } from "vitest";
import { MESSAGES } from "./testing/messages";
import { COMMUNITY_FIRMWARES } from "./lib/models";
import { parseTesterResult, TESTER_RESULT_KEEP_MS } from "./testerResultStore";

const NOW = 1_800_000_000_000;
const stored = (buildId: unknown, at: unknown = NOW - 1000) => JSON.stringify({ buildId, at });

describe("asking a tester for the result later", () => {
  it("remembers the installed tester build for two weeks", () => {
    const h22 = COMMUNITY_FIRMWARES.find((f) => f.id === "h22-22.131-ios27-tester")!;
    expect(parseTesterResult(stored(h22.id), NOW)).toBe(h22);
    expect(parseTesterResult(stored(h22.id, NOW - TESTER_RESULT_KEEP_MS), NOW)).toBe(h22);
    expect(parseTesterResult(stored(h22.id, NOW - TESTER_RESULT_KEEP_MS - 1), NOW)).toBeNull();
  });

  it("asks nothing when the entry is empty, broken, from the future or not a tester build", () => {
    const normal = COMMUNITY_FIRMWARES.find((f) => !f.tester)!;
    for (const raw of [
      null, "", "{", "null", "[]", "5",
      stored("no-such-build"), stored(normal.id), stored(undefined),
      stored("h22-22.131-ios27-tester", NOW + 60_000), stored("h22-22.131-ios27-tester", "today"),
    ]) {
      expect(parseTesterResult(raw, NOW), String(raw)).toBeNull();
    }
  });

  it("is stored after both ways to finish an update, asked on Home and cleared once sent", () => {
    const tab = fs.readFileSync("src/tabs/FirmwareTab.tsx", "utf8");
    expect(tab.match(/await (?:commit\(\)|installUpdate\([^)]*\));\n\s+if \(testerBuild && yfy\??\.kind !== "demo"\) rememberTesterInstall\(testerBuild\.id\);/g)).toHaveLength(2);
    // In the shell, so that it is asked without earbuds too: they restart after an update.
    expect(fs.readFileSync("src/App.tsx", "utf8")).toMatch(/<AttentionSlot \/>[\s\S]*<TabPanel \/>/);
    expect(fs.readFileSync("src/report/ReportForm.tsx", "utf8")).toContain(
      'if (request?.source === "tester-result") clearTesterResult();',
    );
    for (const locale of ["en", "zh"] as const) {
      expect(MESSAGES[locale]["testerResult.title"]).toContain("{build}");
    }
  });
});
