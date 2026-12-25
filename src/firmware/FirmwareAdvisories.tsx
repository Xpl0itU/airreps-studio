import { TriangleAlert } from "lucide-react";
import { useI18n, type MessageKey } from "../i18n";
import { INFO_FIRMWARE_ADVISORIES, type FirmwareAdvisory } from "../lib/models";
import { cx } from "../util";

const ADVISORY_KEYS: Record<FirmwareAdvisory, MessageKey> = {
  icloudBetaUnconfirmed: "firmware.advisoryIcloudBeta",
  emulationOnly: "firmware.advisoryEmulationOnly",
  arcadeLoudChimes: "firmware.advisoryArcadeChimes",
  patchedFallback: "firmware.advisoryPatchedFallback",
  chimesAndNameOnly: "firmware.advisoryChimesAndNameOnly",
  chimesOnly: "firmware.advisoryChimesOnly",
  nameFixOnly: "firmware.advisoryNameFixOnly",
  previousRelease: "firmware.advisoryPreviousRelease",
  testerBuild: "firmware.advisoryTester",
  testerBuildOne: "firmware.advisoryTesterOne",
  testerBuildMax: "firmware.advisoryTesterMax",
  testerBuildMaxFew: "firmware.advisoryTesterMaxFew",
  testerRoughStart: "firmware.advisoryTesterRough",
};

/** Known limits of a catalog build, always visible and never truncated. */
export function FirmwareAdvisories({
  advisories,
  inNotice = false,
  className,
}: {
  advisories: FirmwareAdvisory[] | undefined;
  /** The notice around it has the warning sign already. */
  inNotice?: boolean;
  className?: string;
}) {
  const { t } = useI18n();
  if (!advisories?.length) return null;
  return (
    <ul className={cx("space-y-1", inNotice ? "leading-relaxed" : "text-[12px] leading-snug", className)}>
      {advisories.map((a) => (
        <li
          key={a}
          className={cx(
            "flex items-start gap-1.5",
            INFO_FIRMWARE_ADVISORIES.has(a) ? "text-ink-2" : "text-warn",
          )}
        >
          {!inNotice && !INFO_FIRMWARE_ADVISORIES.has(a) && (
            <TriangleAlert size={12} className="mt-[2px] flex-none" />
          )}
          <span>{t(ADVISORY_KEYS[a])}</span>
        </li>
      ))}
    </ul>
  );
}
