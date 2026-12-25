import type { MessageKey } from "../i18n";
import { useSession } from "../session";

/**
 * Connecting from anywhere but the start page. Earbuds the browser still allows connect right
 * there. Everything else, a failure included, goes to the start page, which has the help.
 */
export function useQuickConnect(): { label: MessageKey; press(): void } {
  const { known, canReconnect, reconnectLast, setTab } = useSession();
  if (known === null || !canReconnect) {
    return { label: "connect.connectEarbuds", press: () => setTab("home") };
  }
  return {
    label: "connect2.connectAgain",
    press: () =>
      void reconnectLast().then((ok) => {
        if (!ok) setTab("home");
      }),
  };
}
