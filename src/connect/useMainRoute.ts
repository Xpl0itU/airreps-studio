import { useSession } from "../session";
import { readMacRoute } from "./macRoute";
import { mainRoute, type MainRoute } from "./mainRoute";

/** What the Connect button does here, on every page. `fresh`: the way in for a pair Studio does not know. */
export function useMainRoute(): { route: MainRoute; fresh: MainRoute } {
  const { host, support, bleSupport, bridgeDetected, known, canReconnect } = useSession();
  const here = {
    os: host.os,
    serial: support.supported,
    ble: bleSupport.supported,
    bridgeRunning: bridgeDetected !== null,
  };
  return {
    route: mainRoute({ ...here, known, canReconnect, macRoute: readMacRoute() }),
    fresh: mainRoute({ ...here, known: null, canReconnect: false, macRoute: null }),
  };
}
