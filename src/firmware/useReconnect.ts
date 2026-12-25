import { useRef, useState } from "react";
import { useSession, type DemoProfile } from "../session";
import type { FlashRun } from "./run";

/** Demo earbuds "run" the new version afterwards where there is a demo of it. */
export function demoProfileAfter(run: Pick<FlashRun, "build" | "link">): DemoProfile {
  const before = run.link.demoProfile ?? "865.8";
  if (!run.build.name.startsWith("ULTRA") || run.build.soundsOnly) return before;
  if (before.startsWith("705.59")) return "705.59-ultra";
  return before.startsWith("865.") ? "865.10-ultra" : before;
}

/** Opens the connection the update was sent over again. The browser wants a tap for that. */
export function useReconnect(run: FlashRun) {
  const { session, connect, reconnectLast, canReconnect, disconnect, connecting, pending } = useSession();
  const [tries, setTries] = useState(0);
  const sessionRef = useRef(session);
  sessionRef.current = session;

  const reconnect = async () => {
    // Some earbuds restart without the browser noticing: that connection leads nowhere now.
    if (sessionRef.current) await disconnect();
    const { kind } = run.link;
    if (kind === "demo") await connect(kind, { profile: demoProfileAfter(run) });
    // The same earbuds without the device list. When that keeps failing, the list may still work.
    else if (canReconnect && tries < 2) await reconnectLast();
    else await connect(kind);
    setTries((n) => n + 1);
  };

  // Bluetrum earbuds are asked for their version first. Until then the page does not know they are back.
  return { reconnect, connecting: connecting !== null || Boolean(pending.btRecheck), tries };
}
