import { translate, type Locale } from "../i18n";
import type { ControlItem } from "./types";

/** Lower case and without accents: people leave those out when they search. */
const plain = (s: string) => s.toLocaleLowerCase().normalize("NFKD").replace(/\p{M}/gu, "");

/** Written with spaces between the words, unlike Chinese. */
const SPACED = /^[\p{Script=Latin}\p{Script=Cyrillic}\p{Script=Greek}\p{N}]+$/u;

/**
 * Whether the text has the word. In titles anywhere, because German joins words into one. In
 * the rest only where a word starts: "tip" is no reason to find "multipoint".
 */
function has(text: string, word: string, anywhere: boolean): boolean {
  if (anywhere || !SPACED.test(word)) return text.includes(word);
  return text.split(/[^\p{L}\p{N}]+/u).some((w) => w.startsWith(word));
}

/**
 * Settings that match every word typed. The title counts more than the words people use for a
 * setting, and those more than its help text. English always works, whatever the language:
 * people know "ANC" and "Siri" from videos.
 */
export function searchControls(items: ControlItem[], query: string, locale: Locale): ControlItem[] {
  const words = plain(query).split(/\s+/).filter(Boolean);
  if (!words.length) return [];
  const languages: Locale[] = locale === "en" ? ["en"] : [locale, "en"];
  const found: Array<{ item: ControlItem; rank: number }> = [];
  for (const item of items) {
    const layers = [
      languages.map((l) => translate(l, item.titleKey)).join("\n"),
      item.keywordsKey ? languages.map((l) => translate(l, item.keywordsKey!)).join("\n") : "",
      `${typeof item.help === "string" ? item.help : ""}\n${item.tech ?? ""}`,
    ].map(plain);
    const ranks = words.map((w) => layers.findIndex((text, layer) => has(text, w, layer === 0)));
    if (ranks.includes(-1)) continue;
    found.push({ item, rank: Math.max(...ranks) });
  }
  // Stable: settings of one rank stay in the order of the pages.
  return found.sort((a, b) => a.rank - b.rank).map((f) => f.item);
}
