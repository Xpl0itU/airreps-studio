import type { HostOs } from "../lib/connectGuidance";
import type { KnownEarbuds } from "./known";
import type { MacRoute } from "./macRoute";

/** What the big button on the start page does. */
export type MainRoute =
  /** Back to the earbuds of the last visit, without a device list. */
  | "reconnect"
  | "webserial"
  | "webbluetooth"
  | "bridge"
  /** A Mac that never connected before: which way works depends on the earbuds. */
  | "mac-question"
  /** iPhone or iPad outside Bluefy: there is no Bluetooth here at all. */
  | "get-bluefy"
  /** This browser can't connect to earbuds. */
  | "none";

/** These have nothing to open: the start page asks or explains first. */
export const needsStartPage = (route: MainRoute) =>
  route === "mac-question" || route === "get-bluefy" || route === "none";

export interface MainRouteInput {
  os: HostOs;
  /** Web Serial works here. */
  serial: boolean;
  /** Web Bluetooth works here. */
  ble: boolean;
  /** The Bridge answered on this Mac. */
  bridgeRunning: boolean;
  known: KnownEarbuds | null;
  /** The browser still allows the known earbuds. */
  canReconnect: boolean;
  /** The way that worked on this Mac last time, or that a failure pointed to. */
  macRoute: MacRoute | null;
}

export function mainRoute(i: MainRouteInput): MainRoute {
  if (i.known && i.canReconnect) return "reconnect";
  if (i.os === "ios") return i.ble ? "webbluetooth" : "get-bluefy";
  if (i.os === "macos") {
    if (i.bridgeRunning) return "bridge";
    if (i.serial) return i.macRoute ?? "mac-question";
    if (i.ble) return "bridge";
  }
  if (i.serial) return "webserial";
  return i.ble ? "webbluetooth" : "none";
}
