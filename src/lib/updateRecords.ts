/**
 * What an update may reset is stored in this browser: the name and serial numbers of
 * TigerBuilder (`identityGuard.ts`) and HR earbuds (`hrRecovery.ts`), and the settings of
 * TigerBuilder earbuds (`postFlashSettings.ts`). This file knows only where, so that a
 * connection without such a record does not have to load any of them.
 */
export const IDENTITY_KEY = "studio.identityBeforeUpdate";
export const SETTINGS_KEY = "studio.settingsBeforeUpdate";
export const HR_KEY = "airreps.hrOtaRecovery.v2";
/** What Studio 1 stored for HR earbuds. `hrRecovery.ts` moves it over on the first look. */
export const HR_KEY_V1 = "airreps.hrOtaRecovery.v1";
const KEYS = [IDENTITY_KEY, SETTINGS_KEY, HR_KEY, HR_KEY_V1];

/** Whether an update has left something to compare the earbuds with. */
export function hasUpdateRecords(): boolean {
  try {
    return KEYS.some((key) => localStorage.getItem(key) !== null);
  } catch {
    return false;
  }
}

/** The records as they are now. The returned function puts them back exactly like that. */
export function keepUpdateRecords(): () => void {
  try {
    const before = KEYS.map((key) => [key, localStorage.getItem(key)] as const);
    return () => {
      for (const [key, value] of before) {
        if (value === null) localStorage.removeItem(key);
        else localStorage.setItem(key, value);
      }
    };
  } catch {
    // Browser storage may be unavailable: then nothing is stored either.
    return () => {};
  }
}
