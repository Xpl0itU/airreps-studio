import { EN, type MessageKey } from "./en";

export type TextParams = Record<string, string | number>;

export function fill(template: string, params?: TextParams): string {
  if (!params) return template;
  for (const [k, v] of Object.entries(params)) {
    template = template.replaceAll(`{${k}}`, String(v));
  }
  return template;
}

/** The English text of a key: for logs, reports and command line tools. */
export function english(key: MessageKey, params?: TextParams): string {
  return fill(EN[key] ?? key, params);
}
