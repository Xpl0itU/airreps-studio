import type { ConnectFailureReason } from "../lib/connectGuidance";
import { readStore, writeStore } from "../util";

/**
 * On a Mac the browser itself only ever reached AirPods Pro copies, and of those only some
 * (Pro 3 V7 TB and Pro 2 V5.3 TB in the reports). Everything else needs the Bridge.
 */
export type MacRoute = "webserial" | "bridge";

/** What an owner can tell by looking. The version of a Pro is not among it. */
export type MacEarbuds = "pro" | "max" | "other" | "unsure";

const KEY = "airreps.macRoute";

export function routeFor(earbuds: MacEarbuds): MacRoute {
  return earbuds === "pro" ? "webserial" : "bridge";
}

export function readMacRoute(): MacRoute | null {
  const v = readStore(KEY);
  return v === "webserial" || v === "bridge" ? v : null;
}

export function rememberMacRoute(route: MacRoute): void {
  writeStore(KEY, route);
}

/**
 * macOS refused the port, or gave the browser a channel nobody answers on: only the Bridge is left.
 * Earbuds this browser has reached before and that are elsewhere now need no other way.
 */
export function needsBridge(reason: ConnectFailureReason, knownEntry: boolean): boolean {
  return reason === "port-open" || reason === "handshake" || (reason === "earbuds-away" && !knownEntry);
}
