import { Smartphone } from "lucide-react";
import { dismissAppleModeHint, useAppleModeHintDismissed } from "../appleModeHintStore";
import { describeSession } from "../deviceView";
import { useI18n } from "../i18n";
import { canRepairAppleModeOn } from "../lib/iphoneIdentity";
import { useSession } from "../session";
import { IDENTITY_CHECK_ID } from "./IPhoneIdentityCard";
import { Button } from "./ui";

/**
 * Says that Apple mode is off, on every page, until it is switched on or the hint is put away.
 * Many pairs leave the factory that way, and their owners only notice that features are missing
 * on the iPhone. Shown only where the identity check can also switch it on.
 */
export function AppleModeHint() {
  const { session, fotaLock, setTab } = useSession();
  const { t } = useI18n();
  const dismissed = useAppleModeHintDismissed();
  if (dismissed || fotaLock || session?.chipset !== "yfy" || !session.info.appleModeOff) return null;
  const project = describeSession(session).model?.yfyProject;
  if (!canRepairAppleModeOn(project, session.info.firmwareVersion)) return null;
  return (
    <div className="notice notice-info" role="status" data-testid="apple-mode-hint">
      <Smartphone size={16} className="mt-0.5 flex-none" />
      <div className="min-w-0 flex-1 text-[13px]">
        <div className="font-medium">{t("appleModeHint.title")}</div>
        <p className="mt-1">{t("appleModeHint.body")}</p>
        <div className="mt-2 flex flex-wrap items-center gap-2">
          <Button
            size="sm"
            variant="secondary"
            onClick={() => {
              setTab("identity");
              requestAnimationFrame(() =>
                document.getElementById(IDENTITY_CHECK_ID)?.scrollIntoView(),
              );
            }}
          >
            {t("appleModeHint.open")}
          </Button>
          <Button size="sm" variant="ghost" onClick={dismissAppleModeHint}>
            {t("common.dismiss")}
          </Button>
        </div>
      </div>
    </div>
  );
}
