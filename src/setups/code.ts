/** Setups as text: what a `#setup=` link carries, and what "My setups" keeps. */
import { cleanSoundName, fromBase64, toBase64Url } from "../lib/eqShare";
import { StudioError } from "../lib/say";
import { asRecord } from "../sound/storedBands";
import { isPlain, isSettingId, type Values } from "./settings";

export interface NamedValues {
  /** One line of plain text; empty when none was given. */
  name: string;
  values: Values;
}

const VERSION = "1";
/** Every setting there is, with a long name, needs about 900 characters. */
const MAX_CHARS = 4096;

/** `1.<base64url>` of a small JSON object: n name, v values by setting, as one or as [left, right]. */
export function encodeSetup({ name, values }: NamedValues): string {
  const v = Object.fromEntries(Object.entries(values).map(([id, sides]) => [id, sides.length === 1 ? sides[0] : sides]));
  return `${VERSION}.${toBase64Url(JSON.stringify({ n: cleanSoundName(name), v }))}`;
}

const broken = () => new StudioError("setups.errBroken");
const newer = () => new StudioError("setups.errNewer");

/**
 * Values from outside, or an error: a link is taken as a whole or not at all. A setting this
 * version has never heard of comes from a newer one, everything else that is off means damage.
 */
export function readValues(raw: unknown): Values {
  const values: Values = {};
  let unknown = false;
  for (const [id, stored] of Object.entries(asRecord(raw))) {
    if (!/^[a-zA-Z0-9.]{1,24}$/.test(id)) throw broken();
    if (!isSettingId(id)) {
      unknown = true;
      continue;
    }
    const sides: unknown[] = Array.isArray(stored) ? stored : [stored];
    if (sides.length < 1 || sides.length > 2 || !sides.every((side) => isPlain(id, side))) throw broken();
    values[id] = sides;
  }
  if (unknown) throw newer();
  if (!Object.keys(values).length) throw broken();
  return values;
}

function parse(base64: string): Record<string, unknown> {
  try {
    return asRecord(JSON.parse(fromBase64(base64)));
  } catch {
    throw broken();
  }
}

/** Reads a whole link, a message around one, or the bare code. */
export function decodeSetup(text: string): NamedValues {
  const linked = /[#&]setup=((?:\d{1,3}\.[\w-]+)?)/.exec(text)?.[1];
  const code = linked ?? text.trim();
  const [, version, base64] = /^(\d{1,3})\.([\w-]+)$/.exec(code) ?? [];
  // Asking for the link again only helps when there was one.
  if (!version && linked === undefined) {
    throw new StudioError(/[#&]eq=/.test(text) ? "setups.errSound" : "setups.errNoLink");
  }
  if (!version || code.length > MAX_CHARS) throw broken();
  if (version !== VERSION) throw newer();
  const { n, v } = parse(base64);
  return { name: cleanSoundName(n), values: readValues(v) };
}
