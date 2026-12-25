import { useI18n } from "../i18n";
import { useSession } from "../session";

/** After a drop: Studio is trying to get back by itself, or has stopped trying. */
export function useReconnectLine(): string | null {
  const { reconnecting, gaveUp, host } = useSession();
  const { t } = useI18n();
  if (reconnecting) return t("connect2.reconnectingTo", { name: reconnecting.name });
  if (!gaveUp) return null;
  // Studio does not try by itself there.
  if (host.os === "ios") return t(gaveUp.headset ? "connect2.lostHeadset" : "connect2.lostIos");
  return t(gaveUp.headset ? "connect2.gaveUpHeadset" : "connect2.gaveUp", { name: gaveUp.name });
}
