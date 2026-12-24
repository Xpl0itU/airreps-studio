/**
 * Characters nobody sees when they paste them, and that can make a text show something other
 * than what it says. Pure TypeScript: shared by the web app, the Worker and the CLI.
 */

/** Control characters other than tab and line breaks. Some of them steer a terminal. */
const CONTROLS = /[\u0000-\u0008\u000B\u000C\u000E-\u001F\u007F-\u009F]/g;
/** These make the text after them read in another order than it is stored in. */
const DIRECTION_OVERRIDES = /[\u202A-\u202E\u2066-\u2069]/g;
/** Characters without width, which can hide a word from a filter. The joiners stay: scripts and emoji need them. */
const INVISIBLE = /[\u00AD\u200B\u2060\uFEFF]/g;

export function stripControls(text: string): string {
  return text.replace(CONTROLS, "");
}

/** Without any character that hides text or changes how it reads. */
export function stripDeceptive(text: string): string {
  return stripControls(text).replace(DIRECTION_OVERRIDES, "").replace(INVISIBLE, "");
}

/** Text from a stranger, safe to print: it can't move the cursor or write over a line. */
export function forTerminal(text: string): string {
  return stripDeceptive(text.replace(/\r\n?/g, "\n"));
}
