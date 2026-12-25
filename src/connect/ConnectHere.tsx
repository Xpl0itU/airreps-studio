import { Button } from "../components/ui";
import { useI18n } from "../i18n";
import { useSession } from "../session";
import { ConnectButton } from "./ConnectButton";
import { ConnectProgress } from "./ConnectProgress";

/** The button that connects without leaving this place, or what is going on instead and how to stop it. */
export function ConnectHere({ className }: { className?: string }) {
  const { connecting, reconnecting, stopReconnecting } = useSession();
  const { t } = useI18n();
  if (connecting !== null) return <ConnectProgress />;
  if (reconnecting) {
    return (
      <Button className={className} onClick={stopReconnecting}>
        {t("connect2.stop")}
      </Button>
    );
  }
  return <ConnectButton className={className} />;
}
