import {
  ConnectError,
  classifyConnectError,
  pickerNeverShown,
  type ConnectFailureReason,
  type HostOs,
} from "../lib/connectGuidance";

/** What the error itself doesn't say: how long things took, and what went before. */
export interface AttemptFacts {
  os: HostOs;
  /** From the click to the failure. */
  ms: number;
  /** Bluetooth LE: from picking the earbuds to the failure, or null when nothing was picked. */
  sincePickMs: number | null;
  /** An earlier Bluetooth LE connection on this page was given up, by Studio's limit or by Cancel. */
  gaveUpBefore: boolean;
}

/** Bluefy says no within a moment. A connection that fails later was really tried. */
const REFUSED_MS = 3_000;

/** Why an attempt failed, with everything Studio knows about it. */
export function failureReason(e: unknown, linkOpened: boolean, f: AttemptFacts): ConnectFailureReason {
  const reason = classifyConnectError(e, linkOpened, f.os);
  if ((reason === "picker-dismissed" || reason === "ble-nothing-found") && pickerNeverShown(f.ms, f.os)) {
    return f.os === "ios" ? "ios-list-never-opened" : "picker-not-shown";
  }
  // Only what Bluefy itself answered: Studio's limit and a link that dropped have errors of their own.
  const byBrowser = e instanceof ConnectError && e.text.key === "connect2.errBleConnect";
  const atOnce = f.sincePickMs !== null && f.sincePickMs < REFUSED_MS;
  return f.os === "ios" && f.gaveUpBefore && byBrowser && atOnce ? "ble-refused" : reason;
}
