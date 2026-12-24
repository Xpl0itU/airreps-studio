import {
  createContext,
  useCallback,
  useContext,
  useEffect,
  useMemo,
  useRef,
  useState,
  type ReactNode,
} from "react";
import { ChevronDown, Languages } from "lucide-react";
import { fetchPart } from "./lazyView";
import { cx } from "./util";
import { EN, type MessageKey } from "./i18n/en";
import { fill, type TextParams } from "./i18n/format";
import {
  LOCALE_IDS,
  isLocale,
  localeInfo,
  matchLocale,
  type Dictionary,
  type Locale,
} from "./i18n/locales";

export { LOCALE_IDS };
export type { Locale, MessageKey };

export const LOCALE_STORAGE_KEY = "airreps.locale";

/**
 * Dictionaries in memory. English is always here; the others arrive through `loadLocale()`,
 * so nobody downloads languages they don't read.
 */
export const MESSAGES: { en: Record<MessageKey, string> } & Partial<Record<Locale, Dictionary>> = {
  en: EN,
};

const loading = new Map<Locale, Promise<void>>();

/** Loads a language. Rejects when it can't be fetched; the caller keeps the language it had. */
export function loadLocale(locale: Locale): Promise<void> {
  const load = localeInfo(locale).load;
  if (MESSAGES[locale] || !load) return Promise.resolve();
  let job = loading.get(locale);
  if (!job) {
    job = fetchPart(load)
      .then((dict) => {
        MESSAGES[locale] = dict as Record<MessageKey, string>;
      })
      .finally(() => loading.delete(locale));
    loading.set(locale, job);
  }
  return job;
}

export function translate(
  locale: Locale,
  key: MessageKey,
  params?: TextParams,
): string {
  return fill(MESSAGES[locale]?.[key] || MESSAGES.en[key] || key, params);
}

export function detectInitialLocale(opts?: {
  storage?: Pick<Storage, "getItem"> | null;
  navigatorLanguage?: string | null;
  navigatorLanguages?: readonly string[] | null;
}): Locale {
  const storage =
    opts && "storage" in opts
      ? opts.storage
      : typeof window !== "undefined"
        ? (() => {
            try {
              return window.localStorage;
            } catch {
              return null;
            }
          })()
        : null;

  if (storage) {
    try {
      const saved = storage.getItem(LOCALE_STORAGE_KEY);
      if (isLocale(saved)) return saved;
    } catch {
      // ignore storage errors
    }
  }

  const navLang =
    opts && "navigatorLanguage" in opts
      ? opts.navigatorLanguage
      : typeof navigator !== "undefined"
        ? navigator.language
        : null;
  const navLangs =
    opts && "navigatorLanguages" in opts
      ? opts.navigatorLanguages
      : typeof navigator !== "undefined"
        ? navigator.languages
        : null;

  // The first language the reader lists that we have, so "da, de" gets German, not English.
  for (const tag of [navLang, ...(navLangs ?? [])]) {
    const match = matchLocale(tag);
    if (match) return match;
  }
  return "en";
}

export interface I18nContextValue {
  locale: Locale;
  setLocale: (next: Locale) => void;
  /** The language being fetched, while the page still shows the old one. */
  loadingLocale: Locale | null;
  t: (key: MessageKey, params?: TextParams) => string;
}

const DEFAULT_CTX: I18nContextValue = {
  locale: "en",
  setLocale: () => {},
  loadingLocale: null,
  t: (key, params) => translate("en", key, params),
};

const I18nContext = createContext<I18nContextValue>(DEFAULT_CTX);

export function I18nProvider({
  children,
  initialLocale,
}: {
  children: ReactNode;
  /** Load it first (`loadLocale`), or the page starts in English and changes when it arrives. */
  initialLocale?: Locale;
}) {
  const [initial] = useState(() => initialLocale ?? detectInitialLocale());
  const [locale, setLocaleState] = useState<Locale>(() => (MESSAGES[initial] ? initial : "en"));
  const [loadingLocale, setLoadingLocale] = useState<Locale | null>(null);
  const wantedRef = useRef(locale);

  /** Resolves to whether this is now the language on screen. */
  const show = useCallback(async (next: Locale): Promise<boolean> => {
    wantedRef.current = next;
    setLoadingLocale(MESSAGES[next] ? null : next);
    const loaded = await loadLocale(next).then(
      () => true,
      // Offline, or this version's files are gone after an update: keep the current language.
      () => false,
    );
    // A second pick while this one was loading wins.
    if (wantedRef.current !== next) return false;
    if (loaded) setLocaleState(next);
    setLoadingLocale(null);
    return loaded;
  }, []);

  const setLocale = useCallback(
    async (next: Locale) => {
      if (!(await show(next))) return;
      try {
        window.localStorage.setItem(LOCALE_STORAGE_KEY, next);
      } catch {
        // ignore storage errors
      }
    },
    [show],
  );

  useEffect(() => {
    if (!MESSAGES[initial]) void show(initial);
  }, [initial, show]);

  useEffect(() => {
    if (typeof document !== "undefined") {
      document.documentElement.lang = localeInfo(locale).htmlLang;
    }
  }, [locale]);

  const t = useCallback(
    (key: MessageKey, params?: TextParams) =>
      translate(locale, key, params),
    [locale],
  );

  const value = useMemo<I18nContextValue>(
    () => ({ locale, setLocale, loadingLocale, t }),
    [locale, setLocale, loadingLocale, t],
  );

  return <I18nContext.Provider value={value}>{children}</I18nContext.Provider>;
}

export function useI18n(): I18nContextValue {
  return useContext(I18nContext);
}

/**
 * Language picker for the header bar. A native select on top of our own label: the phone's
 * own picker opens on touch, and keyboards and screen readers work without extra code.
 */
export function LanguageMenu({ className }: { className?: string }) {
  const { locale, setLocale, loadingLocale, t } = useI18n();
  return (
    <label
      className={cx(
        "relative inline-flex flex-none cursor-pointer items-center gap-1.5 rounded-full border border-line bg-surface/80 px-2.5 py-1.5 text-[12.5px] leading-none font-medium text-ink-2 transition-colors hover:text-ink focus-within:outline-2 focus-within:outline-offset-2 focus-within:outline-teal pointer-coarse:py-2.5",
        loadingLocale && "opacity-60",
        className,
      )}
    >
      <Languages size={14} aria-hidden="true" />
      <span aria-hidden="true">{localeInfo(loadingLocale ?? locale).short}</span>
      <ChevronDown size={12} aria-hidden="true" className="text-ink-3" />
      <select
        aria-label={t("header.languageAria")}
        aria-busy={loadingLocale !== null}
        value={loadingLocale ?? locale}
        onChange={(e) => {
          if (isLocale(e.target.value)) setLocale(e.target.value);
        }}
        className="absolute inset-0 h-full w-full cursor-pointer appearance-none rounded-full text-[16px] opacity-0"
      >
        {LOCALE_IDS.map((id) => (
          <option key={id} value={id} lang={localeInfo(id).htmlLang}>
            {localeInfo(id).name}
          </option>
        ))}
      </select>
    </label>
  );
}
