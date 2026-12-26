import type { Session } from "../session";
import { FlashError } from "./flashText";
import type { InstallResult } from "./fota";
import { loadHrOtaRecovery, saveHrOtaRecovery } from "./hrRecovery";
import { loadIdentity, rememberIdentity } from "./identityGuard";
import { findLostSounds, savePreFlashSettings } from "./postFlashSettings";
import type { SettingsBackupSnapshot } from "./settingsBackup";
import { keepUpdateRecords } from "./updateRecords";
import type { MessageKey } from "../i18n/en";

/** Errors of the install command after which the previous firmware runs for certain. */
const NOTHING_INSTALLED = new Set<MessageKey>([
  "flash.commit.notSent",
  "flash.commit.notPassedOn",
  "flash.commit.notPassedOn.headset",
  "flash.commit.refused.both",
  "flash.commit.refused.headset",
  "flash.commit.refusedLater",
  "flash.commit.batteryLow.both",
  "flash.commit.batteryLow.headset",
]);

const INSTALL_STEP = /^flash\.commit\./;

/** Errors after which only one of the two may have the new version. */
const ONE_OF_TWO = /^flash\.commit\.(oneOnly|oneUnknown|refusedOne|refusedOneBattery)(\.headset)?$/;

/**
 * Whether an error of the install step means that the earbuds still run what they ran before.
 * Before the command there is a last look at both earbuds, and its errors have other names.
 */
export function nothingInstalled(e: unknown): boolean {
  if (!(e instanceof FlashError)) return false;
  const { key } = e.text;
  return !INSTALL_STEP.test(key) || NOTHING_INSTALLED.has(key);
}

export const oneOfTwoInstalled = (e: unknown): boolean => e instanceof FlashError && ONE_OF_TWO.test(e.text.key);

/**
 * Runs `commit`, the last step of an update, and before it stores what the update may reset:
 * the name, the serial numbers and, with a `snapshot`, the settings. Nobody can ask for them
 * afterwards, and an install that ends in an error may have happened all the same. Only an
 * error that rules that out takes the records back.
 */
export async function installUpdate(
  session: Extract<Session, { chipset: "yfy" | "hr" }>,
  commit: () => Promise<InstallResult>,
  snapshot: SettingsBackupSnapshot | null = null,
): Promise<InstallResult & { settingsSaved: boolean }> {
  const putBack = keepUpdateRecords();
  let settingsSaved = false;
  if (session.chipset === "hr") saveHrOtaRecovery(session);
  else {
    rememberIdentity(session);
    if (snapshot) settingsSaved = savePreFlashSettings(snapshot, session.info, Date.now(), session.id);
  }
  try {
    return { ...(await commit()), settingsSaved };
  } catch (e) {
    if (nothingInstalled(e)) putBack();
    throw e;
  }
}

/**
 * Looks at earbuds that have just been connected, in case the last update ran on them. What
 * it reset has to be settled now: later it could be the owner's own change.
 */
export async function lookAfterUpdate(session: Session): Promise<void> {
  if (session.kind === "demo") return;
  if (session.chipset === "hr") loadHrOtaRecovery(session);
  if (session.chipset !== "yfy") return;
  loadIdentity(session);
  await findLostSounds(session);
}
