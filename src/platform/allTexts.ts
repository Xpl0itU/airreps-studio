/** Every language at once, for `build.ts`. The app itself loads one (i18n.tsx). */
import { EN, type MessageKey } from "../i18n/en";
import { LOCALE_IDS, localeInfo, type Dictionary } from "../i18n/locales";

const load = async (id: (typeof LOCALE_IDS)[number]) => {
  const info = localeInfo(id);
  const texts: Record<MessageKey, string> & Dictionary = { ...EN, ...(await info.load?.()) };
  return { id, htmlLang: info.htmlLang, texts };
};

export const ALL_TEXTS = await Promise.all(LOCALE_IDS.map(load));
