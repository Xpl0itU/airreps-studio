import { describe, expect, it } from "vitest";
import type { MessageKey } from "../i18n/en";
import { S52_EN } from "../i18n/parts/s52.en";
import { MESSAGES } from "../testing/messages";
import { KNOWN_VERSIONS } from "./files";

const KEYS = Object.keys(S52_EN) as (keyof typeof S52_EN)[];

describe.each(Object.keys(MESSAGES) as (keyof typeof MESSAGES)[])("the guided page in %s", (locale) => {
  const text = (key: MessageKey) => MESSAGES[locale][key];

  it("speaks plainly", () => {
    for (const key of KEYS) expect(text(key), key).not.toMatch(/[—!！¡]|\bbuds\b/i);
  });

  it("says from which version it was done, and that nobody has started from another one", () => {
    for (const key of ["s52.agree.tried", "s52.offer.body"] as const) {
      expect(text(key), key).toMatch(/\.128.*\.11.*\.27.*\.29/);
    }
    expect(text("s52.agree.first")).toMatch(/\{from\}.*\.128.*\.11/);
    expect(text("s52.agree.tick.first")).toContain("{from}");
    expect(text("s52.agree.noWayBackFrom")).toMatch(/\.128.*\{from\}/);
    for (const version of KNOWN_VERSIONS) {
      expect(text("s52.check.title.version")).toContain(version.slice(version.lastIndexOf(".")));
    }
  });
});
