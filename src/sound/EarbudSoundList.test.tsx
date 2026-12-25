import { renderToStaticMarkup } from "react-dom/server";
import { describe, expect, it, vi } from "vitest";
import { I18nProvider } from "../i18n";
import type { YfySession } from "../session";
import { MESSAGES } from "../testing/messages";
import { EarbudSoundList } from "./EarbudSoundList";
import type { Sound } from "./useSound";

vi.mock("../session", () => ({ useSession: () => ({}) }));

const en = MESSAGES.en;
const settings = { eqPresetCount: 5, eqPresetIndex: 2 };
const list = (state: object) =>
  renderToStaticMarkup(
    <I18nProvider initialLocale="en">
      <EarbudSoundList
        sound={{ sounds: null, playing: null, choosing: false, state } as unknown as Sound}
        session={{ settings } as unknown as YfySession}
        onOpened={() => {}}
      />
    </I18nProvider>,
  );
const chips = (html: string) =>
  [...html.matchAll(/<button type="button" aria-pressed="(\w+)"( disabled="")?[^>]*>([^<]+)</g)].map((m) => [m[3], m[1], Boolean(m[2])]);

describe("sounds on the earbuds that could not be listed", () => {
  it("can still be switched by their number, which the settings know", () => {
    const html = list({ sounds: "unreadable", live: null });
    expect(html).toContain(en["sound.listUnread"]);
    expect(html).toContain(en["common.checkAgain"]);
    expect(chips(html)).toEqual([1, 2, 3, 4, 5].map((n) => [`Sound ${n}`, String(n === 3), false]));
  });

  it("claims none while a curve from Studio plays over the chosen one", () => {
    expect(chips(list({ sounds: "unreadable", live: {} }))[2]).toEqual(["Sound 3", "false", true]);
  });

  it("shows no numbers while the list is still being read", () => {
    expect(chips(list({ sounds: "reading", live: null }))).toEqual([]);
  });
});
