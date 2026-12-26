import { MESSAGES as LOADED, type Locale, type MessageKey } from "../i18n";

/** Every dictionary, loaded by `setup.ts` and complete (`i18n.test.ts` checks that). */
export const MESSAGES = LOADED as Record<Locale, Record<MessageKey, string>>;
