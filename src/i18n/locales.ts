import type { MessageKey } from "./en";

/** A translation may lag behind English; whatever is missing falls back to it. */
export type Dictionary = Partial<Record<MessageKey, string>>;

interface LocaleInfo {
  /** The language's own name, as its speakers look for it. */
  name: string;
  /** `lang` attribute, which also picks hyphenation and CJK glyphs. */
  htmlLang: string;
  /** Loads the dictionary on demand. English is built in and has none. */
  load?: () => Promise<Dictionary>;
}

export const LOCALES = {
  en: { name: "English", htmlLang: "en" },
  zh: {
    name: "简体中文",
    htmlLang: "zh-CN",
    load: () => import("./zh").then((m) => m.ZH),
  },
  de: {
    name: "Deutsch",
    htmlLang: "de",
    load: () => import("./de").then((m) => m.DE),
  },
  es: {
    name: "Español",
    htmlLang: "es",
    load: () => import("./es").then((m) => m.ES),
  },
  it: {
    name: "Italiano",
    htmlLang: "it",
    load: () => import("./it").then((m) => m.IT),
  },
  ru: {
    name: "Русский",
    htmlLang: "ru",
    load: () => import("./ru").then((m) => m.RU),
  },
  vi: {
    name: "Tiếng Việt",
    htmlLang: "vi",
    load: () => import("./vi").then((m) => m.VI),
  },
} as const satisfies Record<string, LocaleInfo>;

export type Locale = keyof typeof LOCALES;

export const LOCALE_IDS = Object.keys(LOCALES) as Locale[];

export const localeInfo = (locale: Locale): LocaleInfo => LOCALES[locale];

export function isLocale(value: unknown): value is Locale {
  return typeof value === "string" && Object.hasOwn(LOCALES, value);
}

/** Matches a browser language tag ("de-AT", "zh-Hant-TW", "pt-PT") to a language we have. */
export function matchLocale(tag: string | null | undefined): Locale | null {
  const primary = (tag ?? "").toLowerCase().split("-")[0];
  return LOCALE_IDS.find((id) => id.toLowerCase().split("-")[0] === primary) ?? null;
}
