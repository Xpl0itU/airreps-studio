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

type Translate = (key: MessageKey, params?: TextParams) => string;

/** What to show for a progress object or anything thrown; plain English when it has no key. */
export function textOf(t: Translate, x: unknown): string {
  const said = x as Partial<Said> | null | undefined;
  if (said?.text?.key) return t(said.text.key, said.text.params);
  return typeof said?.message === "string" ? said.message : String(x);
}
