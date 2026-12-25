import { ListChecks } from "lucide-react";
import type { MessageKey } from "../i18n";

/** Setups among the pages of Controls: `?tab=controls&section=setups`. */
export const SETUPS_PAGE = {
  id: "setups",
  icon: ListChecks,
  titleKey: "setups.title",
  introKey: "setups.intro",
  keywordsKey: "setups.find",
} as const satisfies { titleKey: MessageKey; introKey: MessageKey; keywordsKey: MessageKey } & Record<string, unknown>;
