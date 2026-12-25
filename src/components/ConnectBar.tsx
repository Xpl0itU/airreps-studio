import { Bluetooth } from "lucide-react";
import { ConnectProgress } from "../connect/ConnectProgress";
import { useQuickConnect } from "../connect/useQuickConnect";
import { useI18n } from "../i18n";
import { useSession } from "../session";
import { Button, Spinner } from "./ui";

/**
 * Sound, Firmware and the Lab also open without earbuds. This slim bar takes the place of the
 * whole start page there.
 */
export function ConnectBar({ hint }: { hint: string }) {
  const { connecting, reconnecting, stopReconnecting } = useSession();
  const { t } = useI18n();
  const { label, press } = useQuickConnect();
  const waiting = <Spinner size={16} className="flex-none text-warn" />;
  let content;
  if (connecting !== null) {
    content = (
      <>
        {waiting}
        <ConnectProgress className="min-w-0 flex-1 justify-between !text-[13px]" />
      </>
    );
  } else if (reconnecting) {
    content = (
      <>
        {waiting}
        <p className="min-w-0 flex-1 text-[13px] leading-snug text-ink-2" role="status">
          {t("connect2.reconnectingTo", { name: reconnecting.name })}
        </p>
        <Button size="sm" onClick={stopReconnecting}>
          {t("connect2.stop")}
        </Button>
      </>
    );
  } else {
    content = (
      <>
        <p className="min-w-0 flex-1 text-[13px] leading-snug text-ink-2">
          <b className="font-medium text-ink">{t("header.notConnected")}.</b> {hint}
        </p>
        <Button size="sm" variant="primary" icon={Bluetooth} onClick={press}>
          {t(label)}
        </Button>
      </>
    );
  }
  return <div className="card flex min-h-14 items-center gap-3 !rounded-2xl py-2 pe-2 ps-4">{content}</div>;
}
