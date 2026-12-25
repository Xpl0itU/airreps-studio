import { english, type TextParams } from "../i18n/format";
import type { MessageKey } from "../i18n/en";

/**
 * Text that comes out of a library: progress while flashing, or the reason something failed.
 * `message` is English and goes into logs and problem reports, so support can read every
 * report. The screen shows `text` in the owner's language, through `textOf()`.
 */
export interface Said {
  message: string;
  text: { key: MessageKey; params?: TextParams };
}

/** `onProgress({ stage, percent, ...say("flash.copying", { done, total }) })` */
export function say(key: MessageKey, params?: TextParams): Said {
  return { message: english(key, params), text: { key, params } };
}

/** An error an owner may see. `throw new StudioError("flash.batteryLow", { percent })` */
export class StudioError extends Error implements Said {
  readonly text: Said["text"];

  constructor(key: MessageKey, params?: TextParams) {
    super(english(key, params));
    this.name = "StudioError";
    this.text = { key, params };
  }
}

/**
 * An error that tells the log more than the screen: `message` says in English what failed, and
 * the owner reads the text of `key`.
 */
export class DetailedError extends Error implements Said {
  readonly text: Said["text"];

  constructor(message: string, key: MessageKey, params?: TextParams) {
    super(message);
    this.name = "DetailedError";
    this.text = { key, params };
  }
}

/** The earbuds did not answer in time. `message` says to what, for the log. */
export const noReply = (message: string) => new DetailedError(message, "session.noAnswer");

/** Which text belongs to anything thrown, where it has one. */
export const textKey = (e: unknown): MessageKey | undefined => (e as Partial<Said> | null)?.text?.key;

export const isNoReply = (e: unknown) => textKey(e) === "session.noAnswer";

type Translate = (key: MessageKey, params?: TextParams) => string;

/** What to show for a progress object or anything thrown; plain English when it has no key. */
export function textOf(t: Translate, x: unknown): string {
  const said = x as Partial<Said> | null | undefined;
  if (said?.text?.key) return t(said.text.key, said.text.params);
  return typeof said?.message === "string" ? said.message : String(x);
}

/** The reason for a failed change. An error without a text is meant for developers, so only the log has it. */
export const reasonOf = (t: Translate, e: unknown): string =>
  textKey(e) ? textOf(t, e) : t("session.unfinished");
