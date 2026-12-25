import { renderToStaticMarkup } from "react-dom/server";
import { afterEach, describe, expect, it, vi } from "vitest";
import { I18nProvider } from "../i18n";
import { earbudState, readEarbudSounds, readHuilianEq } from "../sound/earbudSounds";
import { chooseHuilianStyle } from "../sound/send";
import { MESSAGES } from "../testing/messages";
import { closeSessions, huilianSession, yfySession } from "../testing/soundSessions";
import { EqTab } from "./EqTab";

const app = vi.hoisted(() => ({
  session: null as unknown,
  pending: {},
  connecting: null,
  bleSupport: { supported: true },
  act: async () => undefined,
  toast: () => {},
}));
vi.mock("../session", () => ({ useSession: () => app, isIosHost: () => false }));

afterEach(closeSessions);

const LOCALES = ["en", "zh"] as const;
function page(locale: "en" | "zh", session: unknown): string {
  app.session = session;
  return renderToStaticMarkup(
    <I18nProvider initialLocale={locale}>
      <EqTab />
    </I18nProvider>,
  );
}

describe("Huilian earbuds that don't say whether they have an equalizer", () => {
  it("are not called earbuds without one, and can be asked again", async () => {
    const { session } = await huilianSession();
    const ask = vi.spyOn(session.hl, "readCustomEqCapabilities").mockResolvedValue(null);
    await readHuilianEq(session);
    expect(ask).toHaveBeenCalledTimes(2);
    for (const locale of LOCALES) {
      const html = page(locale, session);
      expect(html).toContain(MESSAGES[locale]["sound.curveUnclear"]);
      expect(html).toMatch(new RegExp(`<button type="button"[^>]*>(<svg.*?</svg>)?${MESSAGES[locale]["common.checkAgain"]}`));
      expect(html).not.toContain(MESSAGES[locale]["sound.noCurveHuilian"]);
    }
  });

  it("are called that only after they said so", async () => {
    const { session } = await huilianSession();
    const none = { freqCount: 0, paramTypes: [], supportsPreGain: false, supportsFilterType: false };
    vi.spyOn(session.hl, "readCustomEqCapabilities").mockResolvedValue(none);
    await readHuilianEq(session);
    for (const locale of LOCALES) {
      const html = page(locale, session);
      expect(html).toContain(MESSAGES[locale]["sound.noCurveHuilian"]);
      expect(html).not.toContain(MESSAGES[locale]["common.checkAgain"]);
      // Their results could never reach these earbuds.
      expect(html).not.toContain(MESSAGES[locale]["sound.find.title"]);
      expect(html).not.toContain(MESSAGES[locale]["sound.hearing.title"]);
    }
  });

  it("get the level of the owner's curve only while that curve plays", async () => {
    const { session } = await huilianSession();
    await readHuilianEq(session);
    await chooseHuilianStyle(session, 170);
    expect(page("en", session)).toContain(MESSAGES.en["sound.level"]);
    await chooseHuilianStyle(session, 2);
    expect(page("en", session)).not.toContain(MESSAGES.en["sound.level"]);
  });
});

describe("a list of sounds that can't be read", () => {
  it("is said, with a way to look again, and no slot is called empty", async () => {
    const { session } = await yfySession();
    vi.spyOn(session.race, "readNvkey").mockResolvedValue(null);
    await readEarbudSounds(session, "all");
    expect(earbudState(session).sounds).toBe("unreadable");
    for (const locale of LOCALES) {
      const html = page(locale, session);
      expect(html).toContain(MESSAGES[locale]["sound.listUnread"]);
      expect(html).toContain(MESSAGES[locale]["common.checkAgain"]);
      expect(html).not.toContain(`>${MESSAGES[locale]["sound.empty"]}<`);
    }
  });
});
