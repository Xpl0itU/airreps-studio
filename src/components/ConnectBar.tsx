import { Bluetooth } from "lucide-react";
import { useI18n } from "../i18n";
import { useSession } from "../session";
import { Button } from "./ui";

/**
 * Sound, Firmware and the Lab also open without earbuds. This slim bar takes the place of the
 * whole start page there: the connect button leads to it, with all its help.
 */
export function ConnectBar({ hint }: { hint: string }) {
  const { connecting, setTab } = useSession();
  const { t } = useI18n();
  return (
    <div className="card flex min-h-14 items-center gap-3 !rounded-2xl py-2 pe-2 ps-4">
      <p className="min-w-0 flex-1 text-[13px] leading-snug text-ink-2">
        <b className="font-medium text-ink">{t("header.notConnected")}.</b> {hint}
      </p>
      <Button size="sm" variant="primary" icon={Bluetooth} loading={connecting !== null} onClick={() => setTab("home")}>
        {t("connect.connectEarbuds")}
      </Button>
    </div>
  );
}
