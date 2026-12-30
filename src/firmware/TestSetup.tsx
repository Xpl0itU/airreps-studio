import { FlaskConical } from "lucide-react";
import { Button } from "../components/ui";
import { useI18n } from "../i18n";
import { isNodTestBuild, isTwoDevicesBuild } from "../lib/testBuild";
import { useSession, type Session } from "../session";

/**
 * What these test builds add does nothing until the owner sets it. Somebody who took one from the
 * list, without the steps on GitHub, only found that nothing had changed (AR-KEDRE6).
 */
export function TestSetup({ session, onOpen }: { session: Session | null; onOpen?: () => void }) {
  const { t } = useI18n();
  const { setTab, fotaLock } = useSession();
  const version = session?.chipset === "yfy" ? session.info.firmwareVersion : null;
  if (!isNodTestBuild(version) && !isTwoDevicesBuild(version)) return null;
  return (
    <div className="grid gap-3">
      <p className="text-[14px] leading-relaxed text-ink-2">{t("fw.test.startsOff", { place: t("tabs.lab") })}</p>
      <Button
        icon={FlaskConical}
        className="justify-self-start"
        disabled={fotaLock}
        onClick={() => {
          onOpen?.();
          setTab("lab");
        }}
      >
        {t("fw.test.setUp")}
      </Button>
    </div>
  );
}
