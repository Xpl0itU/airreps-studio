import { useEffect, useState } from "react";
import { Button } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";
import { useSession } from "../session";
import { cx } from "../util";
import "./connect.css";

/** Seconds after which the usual wait is over and people start to wonder. */
const LONG_WAIT = { bridge: 5, ios: 15 } as const;

/** What is going on between the click and the earbuds, in one line. */
function useProgressText(): MessageKey {
  const { connecting, connectStage, bridgeAccess, host } = useSession();
  const [seconds, setSeconds] = useState(0);
  useEffect(() => {
    setSeconds(0);
    const timer = window.setInterval(() => setSeconds((s) => s + 1), 1000);
    return () => window.clearInterval(timer);
  }, [connectStage]);

  if (connectStage === "choosing") return "connect2.stageChoosing";
  if (connectStage === "reading") return "connect2.stageReading";
  if (connecting === "bridge") {
    if (bridgeAccess === "prompt") return "connect2.stageAllow";
    if (seconds >= LONG_WAIT.bridge) return "connect2.stageWaking";
  }
  return host.os === "ios" && seconds >= LONG_WAIT.ios ? "connect2.stageIosSlow" : "connect2.stageOpening";
}

/** The progress line with a way to stop. */
export function ConnectProgress({ className }: { className?: string }) {
  const { connectStage, cancelConnect } = useSession();
  const { t } = useI18n();
  const text = useProgressText();
  return (
    <div className={cx("connect-progress", className)}>
      <p role="status">{t(text)}</p>
      {/* While the browser's own list is open, closing that is the way to stop. */}
      {connectStage !== "choosing" && (
        <Button size="sm" variant="ghost" onClick={cancelConnect}>
          {t("connect2.cancel")}
        </Button>
      )}
    </div>
  );
}
