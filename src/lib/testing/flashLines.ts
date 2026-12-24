import { expect } from "vitest";
import type { MessageKey } from "../../i18n/en";
import type { Said } from "../say";

/** A progress line or an error as `key | English message`. The key survives rewording. */
export const lineOf = (x: unknown): string => {
  const { text, message } = x as Partial<Said>;
  return `${text?.key} | ${message ?? String(x)}`;
};

/** `await expect(run).rejects.toEqual(saying("flash.linkDropped"))` */
export const saying = (key: MessageKey, detail = "") =>
  expect.objectContaining({
    text: expect.objectContaining({ key }),
    message: expect.stringContaining(detail),
  });
