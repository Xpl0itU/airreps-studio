import { useKeepOutOfCase } from "../firmware/pausedUpdate";
import { isBridgeOutdated } from "../lib/bridge";
import { connectGuidance, type ConnectGuidance } from "../lib/connectGuidance";
import { useSession, type ConnectFailure } from "../session";

/** What `connectGuidance()` has to say about this failure on the current host. */
export function useGuidance(failure: ConnectFailure): ConnectGuidance {
  const { host, support, bleSupport, bridgeDetected } = useSession();
  const keepOutOfCase = useKeepOutOfCase();
  return connectGuidance({
    os: host.os,
    brave: host.brave,
    transport: failure.transport,
    reason: failure.reason,
    serialSupported: support.supported,
    bleSupported: bleSupport.supported,
    bridgeRunning: bridgeDetected !== null,
    bridgeOutdated: bridgeDetected !== null && isBridgeOutdated(bridgeDetected.version, failure.reason),
    serialEntry: failure.serialEntry,
    serialTbOnly: failure.serialTbOnly,
    knownEntry: failure.knownEntry,
    bridgeOther: failure.bridgeOther !== undefined,
    keepOutOfCase,
  });
}
