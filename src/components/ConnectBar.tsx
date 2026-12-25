import type { ReactNode } from "react";
import { ConnectButton } from "../connect/ConnectButton";
import { ConnectProgress } from "../connect/ConnectProgress";
import { useReconnectLine } from "../connect/useReconnectLine";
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
  const line = useReconnectLine();
  let content: ReactNode;
  if (connecting !== null) {
    content = <ConnectProgress className="min-w-0 flex-1 justify-between !text-[13px]" />;
  } else {
    content = (
      <>
        <p className="min-w-[8.5rem] flex-1 text-[13px] leading-snug text-ink-2" role="status">
          {line ?? (
            <>
              <b className="font-medium text-ink">{t("connect2.barOffline")}</b> {hint}
            </>
          )}
        </p>
        {reconnecting ? (
          <Button size="sm" onClick={stopReconnecting}>
            {t("common.stop")}
          </Button>
        ) : (
          <ConnectButton size="sm" />
        )}
      </>
    );
  }
  return (
    // A long button goes under the words before it squeezes them into a narrow column.
    <div className="card flex min-h-14 flex-wrap items-center gap-x-3 gap-y-2 !rounded-2xl py-2 pe-2 ps-4">
      {(connecting !== null || reconnecting) && <Spinner size={16} className="flex-none text-warn" />}
      {content}
    </div>
  );
}
