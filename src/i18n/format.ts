import { EN, type MessageKey } from "./en";

export type TextParams = Record<string, string | number>;

/** All in one go and through a function: a name may hold anything, also `$$` or a placeholder of its own. */
export function fill(template: string, params?: TextParams): string {
  if (!params) return template;
  return template.replace(/\{(\w+)\}/g, (placeholder, key) => (key in params ? String(params[key]) : placeholder));
}

/** The English text of a key: for logs, reports and command line tools. */
export function english(key: MessageKey, params?: TextParams): string {
  return fill(EN[key] ?? key, params);
}
