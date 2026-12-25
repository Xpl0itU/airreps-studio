import { Bluetooth } from "lucide-react";
import { Button, EmptyState, type IconType } from "../components/ui";
import { useI18n } from "../i18n";
import { useSession } from "../session";
import { ConnectProgress } from "./ConnectProgress";
import { useQuickConnect } from "./useQuickConnect";

/** In place of a section that is nothing without earbuds. */
export function NeedsEarbuds({ icon, section }: { icon: IconType; section: string }) {
  const { connecting, reconnecting, stopReconnecting } = useSession();
  const { t } = useI18n();
  const { label, press } = useQuickConnect();
  const title = t("tabs.needsDeviceTitle", { tab: section });
  if (reconnecting) {
    return (
      <EmptyState
        icon={icon}
        title={title}
        body={t("connect2.reconnectingTo", { name: reconnecting.name })}
        action={<Button onClick={stopReconnecting}>{t("connect2.stop")}</Button>}
      />
    );
  }
  return (
    <EmptyState
      icon={icon}
      title={title}
      body={t("tabs.needsDeviceBody")}
      action={
        connecting !== null ? (
          <ConnectProgress />
        ) : (
          <Button variant="primary" icon={Bluetooth} onClick={press}>
            {t(label)}
          </Button>
        )
      }
    />
  );
}
