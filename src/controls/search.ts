import { AudioLines, BellRing, HardDriveDownload, Headphones, Minus } from "lucide-react";
import type { IconType } from "../components/ui";
import { iphoneGaps } from "../device/capabilities";
import { translate, type Locale, type MessageKey } from "../i18n";
import type { TabId } from "../navigation";
import type { Session } from "../session";
import type { ControlItem } from "./types";

/** What search can look through: settings, the pages they are on, and the other sections. */
export type Findable = Pick<ControlItem, "id" | "titleKey" | "keywordsKey" | "help" | "tech">;

/** What people look for under Controls although it has a section of its own. */
export const OTHER_SECTIONS = [
  { id: "eq", icon: AudioLines, titleKey: "tabs.sound", subKey: "home.sound.open", keywordsKey: "controls2.find.sound" },
  {
    id: "firmware",
    icon: HardDriveDownload,
    titleKey: "tabs.firmware",
    subKey: "controls2.section.firmware",
    keywordsKey: "controls2.find.firmware",
  },
  {
    id: "identity",
    icon: Headphones,
    titleKey: "tabs.device",
    subKey: "controls2.section.device",
    keywordsKey: "controls2.find.device",
  },
  {
    id: "home",
    icon: BellRing,
    titleKey: "home.find.title",
    subKey: "home.find.button",
    keywordsKey: "controls2.find.lost",
  },
] as const satisfies ReadonlyArray<Findable & { id: TabId; icon: IconType; subKey: MessageKey }>;

/** Features the iPhone shows and these earbuds never have, so that nobody searches on for them. */
export const missingFeatures = (session: Session) =>
  (iphoneGaps(session)?.gaps ?? []).map(({ title }) => ({
    id: title,
    icon: Minus,
    titleKey: title,
    subKey: "device.supports.iphone" as const,
    missing: true,
  }));

/** Lower case, without accents and without the marks where a long word may break: nobody types those. */
const plain = (s: string) => s.toLocaleLowerCase().normalize("NFKD").replace(/[\p{M}\u00AD]/gu, "");

const BETWEEN_WORDS = /[^\p{L}\p{N}]+/u;

/** Written with spaces between the words, unlike Chinese. */
const SPACED = /^[\p{Script=Latin}\p{Script=Cyrillic}\p{Script=Greek}\p{N}]+$/u;

/**
 * Whether the text has the word. In titles anywhere, because German joins words into one. In
 * the rest only where a word starts: "tip" is no reason to find "multipoint". Chinese is typed
 * without the space a title may have: "嘿siri".
 */
function has(text: string, word: string, anywhere: boolean): boolean {
  if (!SPACED.test(word)) return (anywhere ? text.replace(/\s+/g, "") : text).includes(word);
  return anywhere ? text.includes(word) : text.split(BETWEEN_WORDS).some((w) => w.startsWith(word));
}

/**
 * What matches every word typed. The title counts more than the words people use for a thing, and
 * those more than its help text. English always works, whatever the language: people know "ANC"
 * and "Siri" from videos.
 */
export function searchControls<T extends Findable>(items: readonly T[], query: string, locale: Locale): T[] {
  const words = plain(query).split(BETWEEN_WORDS).filter(Boolean);
  if (!words.length) return [];
  const languages: Locale[] = locale === "en" ? ["en"] : [locale, "en"];
  const found: Array<{ item: T; rank: number }> = [];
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
  // Stable: those of one rank stay in the order they came in.
  return found.sort((a, b) => a.rank - b.rank).map((f) => f.item);
}
