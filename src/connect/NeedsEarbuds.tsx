import { Button, EmptyState, type IconType } from "../components/ui";
import { useI18n } from "../i18n";
import { useSession } from "../session";
import { ConnectButton } from "./ConnectButton";
import { ConnectProgress } from "./ConnectProgress";
import { useReconnectLine } from "./useReconnectLine";

/** In place of a section that is nothing without earbuds. */
export function NeedsEarbuds({ icon, section }: { icon: IconType; section: string }) {
  const { connecting, reconnecting, stopReconnecting } = useSession();
  const { t } = useI18n();
  const line = useReconnectLine();
  let action = <ConnectButton />;
  if (connecting !== null) action = <ConnectProgress />;
  else if (reconnecting) action = <Button onClick={stopReconnecting}>{t("connect2.stop")}</Button>;
  return (
    <EmptyState
      icon={icon}
      title={t("tabs.needsDeviceTitle", { tab: section })}
      body={<span role="status">{line ?? t("tabs.needsDeviceBody")}</span>}
      action={action}
    />
  );
}
