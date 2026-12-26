import type { Dictionary, Locale } from "./locales";

/**
 * The texts that no one needs before the first section opens, in files of their own: about
 * three quarters of every dictionary. The build fills this in (src/platform/texts.ts) and
 * leaves only the first quarter in en.ts, zh.ts and so on. In tests and `vite dev` this stays
 * empty and the dictionaries are whole.
 */
export const MORE_TEXTS: Partial<Record<Locale, () => Promise<{ default: Dictionary }>>> = {};
