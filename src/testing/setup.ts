import { LOCALE_IDS, loadLocale } from "../i18n";

// Tests render pages in every language without waiting for a dictionary to load.
await Promise.all(LOCALE_IDS.map(loadLocale));
