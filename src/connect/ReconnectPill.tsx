import { X } from "lucide-react";
import { Spinner } from "../components/ui";
import { useI18n } from "../i18n";
import { useSession } from "../session";
import "./connect.css";

/** In the header while Studio tries to get back to earbuds whose link dropped. */
export function ReconnectPill() {
  const { reconnecting, stopReconnecting } = useSession();
  const { t } = useI18n();
  if (!reconnecting) return null;
  return (
    <span className="reconnect-pill">
      <span role="status" className="flex min-w-0 items-center gap-2">
        <Spinner size={14} className="flex-none text-warn" />
        <span className="truncate">{t("connect2.reconnecting")}</span>
      </span>
      <button type="button" className="icon-btn" aria-label={t("connect2.stopReconnecting")} onClick={stopReconnecting}>
        <X size={15} />
      </button>
    </span>
  );
}
