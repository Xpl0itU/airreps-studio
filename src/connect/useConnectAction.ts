import { Bluetooth, Laptop, ListFilter, RotateCw, Terminal } from "lucide-react";
import type { IconType } from "../components/ui";
import type { MessageKey } from "../i18n";
import type { ConnectAction, ConnectTransport } from "../lib/connectGuidance";
import { useSession, type ConnectFailure } from "../session";

const ICON: Record<ConnectAction, IconType> = {
  serial: Bluetooth,
  known: Bluetooth,
  "serial-tb": ListFilter,
  ble: Bluetooth,
  "ble-all": ListFilter,
  "ble-same": Bluetooth,
  bridge: Terminal,
  "bridge-other": Terminal,
  reload: RotateCw,
  "other-device": Laptop,
};

const LABEL: Record<ConnectAction, MessageKey> = {
  serial: "connect.connectEarbuds",
  known: "connect2.connectAgain",
  "serial-tb": "connect.filterTbOnly",
  ble: "connect.connectBle",
  "ble-all": "connect.showAllDevices",
  "ble-same": "guide.tryAgain",
  bridge: "connect.connectBridge",
  "bridge-other": "connect2.tryChannel",
  reload: "connect2.reload",
  "other-device": "connect2.handoffTitle",
};

const TRANSPORT: Partial<Record<ConnectAction, ConnectTransport>> = {
  serial: "webserial",
  known: "webserial",
  ble: "webbluetooth",
  "ble-same": "webbluetooth",
  bridge: "bridge",
};

/** What each button of the help does after this failure, what it says and whether it can be pressed. */
export function useConnectAction(failure: ConnectFailure) {
  const { connect, connectPicked, reconnectLast, connecting, connectPaused, support, bleSupport } = useSession();

  const run = (action: ConnectAction): void => {
    switch (action) {
      case "serial":
        return void connect("webserial");
      case "known":
        return void reconnectLast();
      case "serial-tb":
        return void connect("webserial", { target: "airoha" });
      case "ble":
        // Reopens the same kind of list.
        return void connect("webbluetooth", failure.bleScan ? { bleScan: failure.bleScan } : {});
      case "ble-all":
        return void connect("webbluetooth", { bleScan: "all" });
      case "ble-same":
        return void connectPicked();
      case "bridge":
        return void connect("bridge");
      case "bridge-other":
        return void connect("bridge", { bridgeDeviceId: failure.bridgeOther });
      case "reload":
        return window.location.reload();
      case "other-device":
        // Has its own card with the link.
        return;
    }
  };

  const disabled = (action: ConnectAction): boolean => {
    if (action === "reload") return false;
    if ((action.startsWith("serial") || action === "known") && !support.supported) return true;
    if (action.startsWith("ble") && !bleSupport.supported) return true;
    return connecting !== null || connectPaused;
  };

  return {
    run,
    disabled,
    icon: (action: ConnectAction) => ICON[action],
    /**
     * Whether the action is what just failed, once more. The full list is something new after a list
     * of TigerBuilder earbuds only, and after going straight to earbuds the browser already allows.
     */
    repeats: (action: ConnectAction) =>
      TRANSPORT[action] === failure.transport &&
      !failure.serialTbOnly &&
      !(action === "serial" && failure.knownEntry),
    label: LABEL,
  };
}
