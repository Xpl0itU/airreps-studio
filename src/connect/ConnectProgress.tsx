import { useEffect, useState } from "react";
import { Button } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";
import { useSession } from "../session";

/** Seconds after which the usual wait is over and people start to wonder. */
const LONG_WAIT = { bridge: 5, ios: 15 } as const;

/** What is going on between the click and the earbuds, with a way to stop. */
export function ConnectProgress() {
  const { connecting, connectStage, bridgeAccess, host, cancelConnect } = useSession();
  const { t } = useI18n();
  const [seconds, setSeconds] = useState(0);
  useEffect(() => {
    setSeconds(0);
    const timer = window.setInterval(() => setSeconds((s) => s + 1), 1000);
    return () => window.clearInterval(timer);
  }, [connectStage]);

  let text: MessageKey = "connect2.stageOpening";
  if (connectStage === "choosing") text = "connect2.stageChoosing";
  else if (connectStage === "reading") text = "connect2.stageReading";
  else if (connecting === "bridge") {
    if (bridgeAccess === "prompt") text = "connect2.stageAllow";
    else if (seconds >= LONG_WAIT.bridge) text = "connect2.stageWaking";
  } else if (host.os === "ios" && seconds >= LONG_WAIT.ios) text = "connect2.stageIosSlow";

  return (
    <div className="studio-progress">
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
