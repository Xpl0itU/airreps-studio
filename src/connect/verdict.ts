import type { MessageKey } from "../i18n";
import type { Attempt, Journal } from "./journal";

/** Closing a list this fast says nothing about what was in it. */
const LOOKED_MS = 1_500;

/** Separate observations that each speak against a chip Studio supports. */
const SIGNS: ReadonlyArray<{ key: MessageKey; seen(a: Attempt, j: Journal): boolean }> = [
  {
    key: "connect2.signSilent",
    // On a Mac the browser may hold the wrong channel, so silence there proves nothing. An echo
    // is no answer either: some entries repeat everything, also on earbuds that do work.
    seen: (a) => a.reason === "handshake" && a.serialEntry === "spp" && !a.echo,
  },
  {
    key: "connect2.signNoTbEntry",
    seen: (a) => a.reason === "picker-dismissed" && a.tbOnly === true && a.ms >= LOOKED_MS,
  },
  {
    key: "connect2.signNotListed",
    seen: (a, j) =>
      a.transport === "webserial" &&
      a.reason === "picker-dismissed" &&
      j.listed.webserial === false &&
      PAIRED_AGAIN.some((k) => j.tried.includes(k)),
  },
  {
    key: "connect2.signBridgeSilent",
    seen: (a) => a.transport === "bridge" && a.reason === "handshake" && !a.echo,
  },
  {
    key: "connect2.signBridgeEmpty",
    seen: (a, j) => a.reason === "bridge-no-devices" && j.tried.includes("guide.bridgeNoDevicesStep"),
  },
  {
    key: "connect2.signNoService",
    seen: (a) => a.reason === "ble-no-service",
  },
];

const PAIRED_AGAIN: readonly MessageKey[] = ["guide.winRepair", "guide.linuxRepair", "guide.androidRepair"];

/**
 * What speaks against these earbuds, once two different observations agree; `null` before that.
 * It stays a likelihood: Studio only knows that nothing answered.
 */
export function likelyUnsupported(journal: Journal, onMac: boolean): MessageKey[] | null {
  const signs = SIGNS.filter(({ key, seen }) =>
    journal.attempts.some((a) => !(onMac && key === "connect2.signSilent") && seen(a, journal)),
  ).map((s) => s.key);
  return signs.length >= 2 ? signs : null;
}
