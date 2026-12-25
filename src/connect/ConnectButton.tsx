import { Bluetooth } from "lucide-react";
import { Button } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";
import { useSession } from "../session";
import { useMainRoute } from "./useMainRoute";

/** Connects from any section but Home, whose start page has a button and explanations of its own. */
export function ConnectButton({ size, className, label }: { size?: "sm"; className?: string; label?: MessageKey }) {
  const { connectVia, connecting, connectPaused } = useSession();
  const { t } = useI18n();
  const { route } = useMainRoute();
  return (
    <Button
      size={size}
      variant="primary"
      icon={Bluetooth}
      className={className}
      loading={connecting !== null}
      disabled={connectPaused}
      data-connect
      onClick={() => void connectVia(route)}
    >
      {t(label ?? (route === "reconnect" ? "connect2.connectAgain" : "connect.connectEarbuds"))}
    </Button>
  );
}
