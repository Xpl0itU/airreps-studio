import fs from "node:fs";
import path from "node:path";
import ts from "typescript";
import { describe, expect, it } from "vitest";
import { FLASH_EN } from "../i18n/parts/flash.en";
import { FLASH_ZH } from "../i18n/parts/flash.zh";

const ENGINE_FILES = [
  "afterUpdate",
  "bluetrumFota",
  "dumper",
  "firmwareVerify",
  "flashGates",
  "flashText",
  "fota",
  "fotaResume",
  "hrFota",
  "hrRecovery",
  "huilianFota",
  "identityGuard",
  "otaClient",
  "partialDump",
  "postFlashSettings",
  "settingsBackup",
];

const parse = (file: string) =>
  ts.createSourceFile(file, fs.readFileSync(path.join(__dirname, `${file}.ts`), "utf8"), ts.ScriptTarget.Latest, true);

/** The text of a literal, with `*` for every value that is filled in. */
function literalText(node: ts.Node): string | null {
  if (ts.isStringLiteral(node) || ts.isNoSubstitutionTemplateLiteral(node)) return node.text;
  if (!ts.isTemplateExpression(node)) return null;
  return node.head.text + node.templateSpans.map((span) => `*${span.literal.text}`).join("");
}

function literalsIn(file: string): Array<{ text: string; node: ts.Node }> {
  const found: Array<{ text: string; node: ts.Node }> = [];
  const visit = (node: ts.Node) => {
    const text = literalText(node);
    if (text !== null) found.push({ text, node });
    ts.forEachChild(node, visit);
  };
  visit(parse(file));
  return found;
}

describe("the texts of the firmware engines", () => {
  const keys = Object.keys(FLASH_EN);
  const used = [...new Set(ENGINE_FILES.flatMap(literalsIn).map(({ text }) => text))].filter((text) =>
    text.startsWith("flash."),
  );
  const matches = (use: string) => {
    const pattern = new RegExp(`^${use.split("*").map((part) => part.replaceAll(".", "\\.")).join("[^.]*")}$`);
    return keys.filter((key) => pattern.test(key));
  };

  it("has a text for every key an engine uses", () => {
    expect(used.length).toBeGreaterThan(100);
    expect(used.filter((use) => matches(use).length === 0)).toEqual([]);
  });

  it("has no text that nobody uses", () => {
    const reached = new Set(used.flatMap(matches));
    const src = path.join(__dirname, "..");
    const screens = (fs.readdirSync(src, { recursive: true }) as string[])
      .filter((file) => file.endsWith(".tsx") && !file.includes(".test."))
      .map((file) => fs.readFileSync(path.join(src, file), "utf8"))
      .join("\n");
    expect(keys.filter((key) => !reached.has(key) && !screens.includes(`"${key}"`))).toEqual([]);
  });

  it("speaks plainly", () => {
    const unlike = (texts: Record<string, string>, bad: RegExp) =>
      Object.entries(texts).filter(([, text]) => bad.test(text));
    expect(unlike(FLASH_EN, /[—!]|\b(buds?|NVKEY|ROFS|RACE|agent|partner|commit|sector)\b/i)).toEqual([]);
    expect(unlike(FLASH_ZH, /[—！!您]|\b(NVKEY|ROFS|RACE)\b/)).toEqual([]);
  });
});

/** Fields and variables a screen or an error shows as they are. */
const SHOWN = /^(message|reason|title|body|text|hint|warning|note|error)$/;

/** English that no owner reads as it is. Everything else goes through a text key. */
const LOG_ONLY: Record<string, string> = {
  "Huilian flash read target is too small.": "a mistake in the code, not in what the owner did",
  Disconnected: "the simulated earbuds of the demo",
  "Earbuds rejected NVKEY 0x*": "caught: becomes the detail of flash.restore.unconfirmed",
  "Earbuds rejected PEQ group NVKEY 0x*": "caught: becomes the detail of flash.restore.unconfirmed",
  "Read through host route \"*\".":
    "the evidence bundle's manifest detail: read in the downloaded JSON, not on a screen",
  "over the host link, because no viable route exists to attempt.":
    "the last sentence of the evidence manifest's no-route detail (Task BO/CJ): read in the downloaded JSON, not on a screen",
};

/** What a literal is given to: an error, a field that is shown, a list of findings. */
function givenTo(node: ts.Node): "error" | "shown" | "findings" | "other" {
  for (let up = node.parent; up; up = up.parent) {
    if (ts.isNewExpression(up)) {
      return /^(Range|Type)?Error$/.test(up.expression.getText()) ? "error" : "other";
    }
    if (ts.isCallExpression(up)) {
      // The header check of a .fot file lists all it found, for the technical details.
      return up.expression.getText() === "errors.push" ? "findings" : "other";
    }
    if (ts.isPropertyAssignment(up) || ts.isVariableDeclaration(up)) {
      return SHOWN.test(up.name.getText()) ? "shown" : "other";
    }
    if (ts.isBlock(up)) break;
  }
  return "other";
}

describe("hard-coded English in the firmware engines", () => {
  it.each(ENGINE_FILES)("%s.ts shows none", (file) => {
    const shown = literalsIn(file).filter(({ text, node }) => {
      if (text in LOG_ONLY || text.startsWith("flash.")) return false;
      const target = givenTo(node);
      if (target === "findings") return false;
      if (target === "error") return true;
      const words = text.trim().split(/\s+/).length;
      return words >= 2 && (target === "shown" || /[.…!?]$/.test(text.trim()));
    });
    expect(shown.map(({ text }) => text)).toEqual([]);
  });
});
