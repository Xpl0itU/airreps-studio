import type { MessageKey } from "../i18n";
import type { Attempt, Journal } from "./journal";

/** Closing a list this fast says nothing about what was in it. */
const LOOKED_MS = 1_500;

/**
 * The last of the steps for a list without the earbuds. On Windows another device can empty the whole
 * list, and on Android the browser can miss a new pair until it starts again.
 */
const PAIRED_AGAIN: readonly MessageKey[] = ["guide.winOthers", "guide.linuxRepair", "guide.androidRestart"];
const APPS_CLOSED: readonly MessageKey[] = ["guide.stepCloseApps", "guide.phoneCloseApps"];

const did = (j: Journal, steps: readonly MessageKey[]) => steps.some((k) => j.tried.includes(k));

/**
 * Earbuds Studio does support are silent too while they sleep in the case or a phone app holds
 * them. So silence counts from the second time on, and only once both were taken care of.
 */
const staysSilent = (j: Journal, silent: (a: Attempt) => boolean) =>
  did(j, ["guide.stepBudsOut"]) && did(j, APPS_CLOSED) && j.attempts.filter(silent).length >= 2;

/** An echo is no silence: some entries repeat everything, also on earbuds that do work. */
const standardSilent = (j: Journal) =>
  staysSilent(j, (a) => a.reason === "handshake" && a.serialEntry === "spp" && !a.echo);

/** Separate observations that each speak against a chip Studio supports. */
const SIGNS: ReadonlyArray<{ key: MessageKey; notOnMac?: true; seen(j: Journal): boolean }> = [
  {
    key: "connect2.signSilent",
    // A Mac may give the browser the wrong channel, so silence there proves nothing.
    notOnMac: true,
    seen: standardSilent,
  },
  {
    // Three of the four chips are never in that list. It only says something about earbuds that are
    // here and stay silent on the entry those three answer on.
    key: "connect2.signNoTbEntry",
    notOnMac: true,
    seen: (j) =>
      standardSilent(j) &&
      j.attempts.some((a) => a.reason === "picker-dismissed" && a.tbOnly === true && a.ms >= LOOKED_MS),
  },
  {
    // HR earbuds have an Airoha chip as well, so this is no verdict without the other entry.
    key: "connect2.signOtherAiroha",
    seen: (j) => j.attempts.some((a) => a.otherAiroha === true),
  },
  {
    key: "connect2.signNotListed",
    seen: (j) =>
      j.attempts.some((a) => a.transport === "webserial" && a.reason === "picker-dismissed") &&
      j.listed.webserial === false &&
      did(j, PAIRED_AGAIN),
  },
  {
    key: "connect2.signBridgeSilent",
    seen: (j) =>
      staysSilent(j, (a) => a.transport === "bridge" && a.reason === "handshake" && !a.echo && !a.otherAiroha),
  },
  {
    key: "connect2.signBridgeEmpty",
    seen: (j) =>
      j.attempts.some((a) => a.reason === "bridge-no-devices" || a.reason === "bridge-no-entry") &&
      did(j, ["guide.bridgeNoDevicesStep"]),
  },
  {
    key: "connect2.signNoService",
    seen: (j) => j.attempts.some((a) => a.reason === "ble-no-service"),
  },
];

/**
 * What speaks against these earbuds, once two different observations agree; `null` before that.
 * It stays a likelihood: Studio only knows that nothing answered.
 */
export function likelyUnsupported(journal: Journal, onMac: boolean): MessageKey[] | null {
  const signs = SIGNS.filter((s) => !(onMac && s.notOnMac) && s.seen(journal)).map((s) => s.key);
  return signs.length >= 2 ? signs : null;
}
