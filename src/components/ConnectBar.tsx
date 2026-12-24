import { Bluetooth } from "lucide-react";
import { useI18n } from "../i18n";
import { useSession } from "../session";
import { Button, Spinner } from "./ui";

/**
 * Sound, Firmware and the Lab also open without earbuds. This slim bar takes the place of the
 * whole start page there. Earbuds the browser still allows connect right here; everything else
 * goes to the start page, which has the help.
 */
export function ConnectBar({ hint }: { hint: string }) {
  const { connecting, known, canReconnect, reconnectLast, reconnecting, stopReconnecting, setTab } = useSession();
  const { t } = useI18n();
  const again = known !== null && canReconnect;
  const press = () => {
    if (!again) return setTab("home");
    void reconnectLast().then((ok) => {
      if (!ok) setTab("home");
    });
  };
  return (
    <div className="card flex min-h-14 items-center gap-3 !rounded-2xl py-2 pe-2 ps-4">
      {reconnecting ? (
        <>
          <Spinner size={16} className="flex-none text-warn" />
          <p className="min-w-0 flex-1 text-[13px] leading-snug text-ink-2" role="status">
            {t("connect2.reconnectingTo", { name: reconnecting.name })}
          </p>
          <Button size="sm" onClick={stopReconnecting}>
            {t("connect2.stop")}
          </Button>
        </>
      ) : (
        <>
          <p className="min-w-0 flex-1 text-[13px] leading-snug text-ink-2">
            <b className="font-medium text-ink">{t("header.notConnected")}.</b> {hint}
          </p>
          <Button size="sm" variant="primary" icon={Bluetooth} loading={connecting !== null} onClick={press}>
            {t(again ? "connect2.connectAgain" : "connect.connectEarbuds")}
          </Button>
        </>
      )}
    </div>
  );
}
