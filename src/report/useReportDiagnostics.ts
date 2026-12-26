import { useCallback, useEffect, useRef, useState } from "react";
import { hrRaceProbeFor } from "../hrRaceProbeStore";
import { identityCheckFor } from "../identityCheckStore";
import { YFY_NVKEY } from "../lib/yfy";
import { maxLayoutFor } from "../maxLayoutStore";
import { useSession, type Session } from "../session";
import { APP_COMMIT, APP_VERSION } from "../platform/version";
import { collectDiagnostics, type CollectedDiagnostics, type DiagnosticsInput } from "./diagnostics";
import { reportLog } from "./sessionLog";

function readEnvironment(): Omit<DiagnosticsInput["env"], "hostOs"> {
  const nav = navigator as Navigator & { serial?: unknown; bluetooth?: unknown };
  return {
    userAgent: nav.userAgent ?? "",
    language: nav.language ?? "",
    viewport: {
      width: window.innerWidth,
      height: window.innerHeight,
      dpr: window.devicePixelRatio || 1,
    },
    touch: (nav.maxTouchPoints ?? 0) > 0,
    online: nav.onLine !== false,
    secureContext: window.isSecureContext === true,
    webSerial: "serial" in nav,
    webBluetooth: "bluetooth" in nav,
  };
}

function decodeFirmwareString(raw: Uint8Array | null): string | null {
  if (!raw || raw.length === 0) return null;
  let out = "";
  for (const b of raw) if (b >= 0x20 && b <= 0x7e) out += String.fromCharCode(b);
  return out.trim() || null;
}

/** What the other earbud runs. It only reads, and is best effort. `unwanted`: nothing may be asked any more. */
function readPartnerFirmware(session: Session | null, unwanted: () => boolean): Promise<string | null> | null {
  if (session?.chipset !== "yfy" || !session.info.peer) return null;
  const { race, info } = session;
  return race
    .currentPeer(info.peer)
    .then((peer) => (peer && !unwanted() ? race.readPeerNvkey(YFY_NVKEY.FW_VERSION, peer) : null))
    .then(decodeFirmwareString)
    .catch(() => null);
}

/** One snapshot of the app's state per form, so the preview is exactly what gets sent. */
export function useReportDiagnostics(): CollectedDiagnostics {
  const live = useRef(useSession());
  const snapshot = useCallback((partnerFirmware?: string | null) => {
    const s = live.current;
    return collectDiagnostics({
      app: {
        version: APP_VERSION,
        commit: APP_COMMIT,
        mode: import.meta.env.MODE,
        path: `${window.location.pathname}${window.location.search}`,
        tab: s.tab,
      },
      env: { ...readEnvironment(), hostOs: s.host.os },
      session: s.session,
      connecting: s.connecting,
      connectError: s.connectError,
      connectFailure: s.connectFailure,
      lastChipset: s.lastChipset,
      bridgeDetected: s.bridgeDetected,
      fotaLock: s.fotaLock,
      partnerFirmware,
      identityCheck: identityCheckFor(s.session?.id),
      hrRace: hrRaceProbeFor(s.session?.id),
      maxLayout: maxLayoutFor(s.session?.id),
      log: reportLog,
    });
  }, []);
  const [collected, setCollected] = useState(() => snapshot());

  useEffect(() => {
    if (live.current.fotaLock) return;
    let cancelled = false;
    void readPartnerFirmware(live.current.session, () => cancelled || live.current.fotaLock)?.then((version) => {
      if (!cancelled) setCollected(snapshot(version));
    });
    return () => {
      cancelled = true;
    };
  }, [snapshot]);

  return collected;
}
