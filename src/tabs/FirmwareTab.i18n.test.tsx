import fs from "node:fs";
import { renderToStaticMarkup } from "react-dom/server";
import { describe, expect, it, vi } from "vitest";
import { I18nProvider, type MessageKey } from "../i18n";
import { MESSAGES } from "../testing/messages";
import { CheckList } from "../firmware/CheckList";
import { useFlashers } from "../firmware/flashers";

const state = vi.hoisted(() => ({
  session: null as object | null,
  pending: {},
  fotaLock: false,
}));
vi.mock("../session", () => ({
  useSession: () => state,
  asHuilian: (s: unknown) => s,
  asBluetrum: (s: unknown) => s,
}));

const SOURCES = [
  "src/tabs/FirmwareTab.tsx",
  ...fs
    .readdirSync("src/firmware")
    .filter((name) => /(?<!\.test)\.tsx?$/.test(name))
    .map((name) => `src/firmware/${name}`),
  "src/components/HuilianExtras.tsx",
];

/** The checks before an update, for whatever is connected. */
function Checks() {
  return <CheckList checks={useFlashers().current!.checks} />;
}

describe("firmware tab and Huilian EQ panel messages are translated", () => {
  it("has no English-only toast, status or error literal left in these files", () => {
    for (const file of SOURCES) {
      const lines = fs.readFileSync(file, "utf8").split("\n");
      const offenders = lines
        .map((line, i) => ({ line, n: i + 1 }))
        .filter(
          ({ line }) =>
            // A toast or status field, or a thrown error, given as a string or template literal.
            // The key of a message is neither: it has dots and no spaces.
            /\b(?:title|body|errorTitle|message|success):\s*["`](?!\w+(?:\.\w+)+")/.test(line) ||
            /new Error\(\s*["`]/.test(line),
        )
        .map(({ line, n }) => `${file}:${n} ${line.trim()}`);
      expect(offenders, file).toEqual([]);
    }
  });

  it("gives every new message a real Chinese translation", () => {
    const en = MESSAGES.en;
    const zh = MESSAGES.zh;
    const added = (Object.keys(en) as MessageKey[]).filter((key) =>
      /^(?:fw\.|firmware\.(?:toast|statusCancelled|err|batteryLevel)|hlEq\.)/.test(
        key,
      ),
    );
    // All of the firmware pages, and 22 on the Huilian EQ panel.
    expect(added.filter((k) => k.startsWith("fw.")).length).toBeGreaterThan(250);
    expect(added.filter((k) => k.startsWith("hlEq.")).length).toBe(22);
    for (const key of added) {
      // A pure "{label} {value}" pattern is the same in both languages.
      if (key === "firmware.batteryLevel") continue;
      expect(zh[key], key).not.toBe(en[key]);
      expect(zh[key], key).toMatch(/[一-鿿]/);
    }
  });

  it("renders the checks before an update in Chinese with no English text", () => {
    const render = (locale: "en" | "zh") =>
      renderToStaticMarkup(
        <I18nProvider initialLocale={locale}>
          <Checks />
        </I18nProvider>,
      ).replaceAll("&amp;", "&");
    const families: [object, number, MessageKey[]][] = [
      [
        { id: 1, chipset: "yfy", kind: "webserial", settings: {}, info: { buildInfo: [], peer: null } },
        20,
        ["fw.check.buds", "fw.check.oneBud", "fw.check.battery", "fw.check.batteryUnread", "fw.check.model", "fw.check.file"],
      ],
      [
        { id: 1, chipset: "hr", kind: "webserial", info: {} },
        20,
        ["fw.check.buds", "fw.check.battery", "fw.check.batteryUnread", "fw.check.model", "fw.check.file"],
      ],
      [{ id: 1, chipset: "huilian", kind: "webserial", info: {} }, 50, ["fw.check.battery", "fw.check.file"]],
    ];
    for (const [session, min, keys] of families) {
      const filled = (locale: "en" | "zh", key: MessageKey) =>
        MESSAGES[locale][key].replace("{min}", String(min));
      state.session = session;
      const en = render("en");
      const zh = render("zh");
      for (const key of keys) {
        expect(en, key).toContain(filled("en", key));
        expect(zh, key).toContain(filled("zh", key));
        expect(zh, key).not.toContain(filled("en", key));
      }
    }
  });
});
