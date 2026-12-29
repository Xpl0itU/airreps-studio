import type { MessageKey } from "../i18n/en";
import type { TextParams } from "../i18n/format";
import { type Said, StudioError, say, textKey } from "./say";

/**
 * The firmware engines speak to two readers. The owner gets a plain sentence in their own
 * language (`text`). Support also needs the step, address and status code that failed: that
 * `detail` only goes into the English `message`, which ends up in logs and problem reports.
 */
const withDetail = (message: string, detail?: string) =>
  detail ? `${message} (${detail})` : message;

/** `say()` for a line of which the log should know more than the screen. */
export function sayWith(detail: string | undefined, key: MessageKey, params?: TextParams): Said {
  const said = say(key, params);
  return { ...said, message: withDetail(said.message, detail) };
}

/** Why an update, a file or a firmware read stopped. */
export class FlashError extends StudioError {
  constructor(
    key: MessageKey,
    params?: TextParams,
    readonly detail?: string,
  ) {
    super(key, params);
    this.name = "FlashError";
    this.message = withDetail(this.message, detail);
  }
}

/**
 * The errors whose text says to reconnect and send the update again. A connection that still
 * looks open leads nowhere then, so the screen offers a new one first.
 */
const NEEDS_NEW_LINK =
  /^flash\.(noAnswer|refused|checkFailed|badReply|commit\.refused|hl\.partway|hl\.checkFailed|hl\.notRestarted|hl\.otherLow)\.|^flash\.(linkDropped|notReady|(gone|needBoth)\.headset|(swapped|unsure|sideUnknown|sideChanged)(\.headset)?)$|^flash\.commit\.(notSent|(notPassedOn|oneOnly|oneUnknown|refusedOne(Battery)?)(\.headset)?)$|^flash\.hl\.(noUpdateReply|layoutUnreadable|finishLow)$|^flash\.bt\.(damaged|partnerLost|paused|stopped|cancelled|linkDropped|noAnswer)$/;

export const asksToReconnect = (error: unknown): boolean => NEEDS_NEW_LINK.test(textKey(error) ?? "");

/** Why something is refused before it starts: `reason` for the log, `text` for the screen. */
export interface Refusal {
  reason: string;
  text: Said["text"];
}

export function refusal(key: MessageKey, params?: TextParams, detail?: string): Refusal {
  const { message, text } = sayWith(detail, key, params);
  return { reason: message, text };
}

export type EarbudName = "left" | "right" | "first" | "second";

/** What a line is about. `both` is a pair that is written together. */
export type FlashTarget = EarbudName | "both" | "headset";

type EarbudNames = ["left", "right"] | ["right", "left"] | ["first", "second"];

/** What to call the connected earbud and the other one. The side is not always known. */
export function earbudNames(connectedSide: "left" | "right" | null | undefined): EarbudNames {
  if (!connectedSide) return ["first", "second"];
  return connectedSide === "left" ? ["left", "right"] : ["right", "left"];
}

/** What an error from the link says, for the `detail` of a `FlashError`. */
export const whyOf = (e: unknown): string => (e instanceof Error ? e.message : String(e));

export const hexStatus = (status: number | undefined): string =>
  status === undefined ? "empty reply" : `status 0x${status.toString(16)}`;

export const hexAddress = (addr: number): string => `0x${addr.toString(16)}`;

/** The same refusal as an error, where an engine has to stop. */
export function refusalError({ reason, text }: Refusal): FlashError {
  const error = new FlashError(text.key, text.params);
  error.message = reason;
  return error;
}

/** A command without a usable answer: the link is gone, or the earbuds went quiet. */
export function noAnswer(
  link: { connected: boolean },
  target: FlashTarget,
  step: string,
  e: unknown,
): FlashError {
  const detail = `${step}: ${whyOf(e)}`;
  return new FlashError(
    link.connected ? `flash.noAnswer.${target}` : "flash.linkDropped",
    {},
    detail,
  );
}

/** A command that was answered with an error status. */
export function refusedStep(
  target: FlashTarget,
  step: string,
  status: number | undefined,
): FlashError {
  return new FlashError(`flash.refused.${target}`, {}, `${step}: ${hexStatus(status)}`);
}
