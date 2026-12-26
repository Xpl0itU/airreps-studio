import { useState } from "react";
import { useInstalledCheck } from "../firmware/installedCheck";
import { useI18n } from "../i18n";
import { useSession, type Session } from "../session";
import { bluetrumItems } from "./bluetrum";
import { hrItems } from "./hr";
import { huilianItems } from "./huilian";
import type { ControlItem } from "./types";
import type { ControlsApi } from "./writers";
import { yfyItems } from "./yfy";

/** The settings of a pair. `api` is where they write to and what they say it with. */
export function controlItems(api: ControlsApi, session: Session): ControlItem[] {
  switch (session.chipset) {
    case "yfy":
      return yfyItems(api, session);
    case "huilian":
      return huilianItems(api, session);
    case "hr":
      return hrItems(api, session);
    case "bluetrum":
      return bluetrumItems(api, session);
  }
}

/** Every setting the connected pair has. Settings it does not support are not in the list. */
export function useControlItems(): ControlItem[] {
  const studio = useSession();
  const { t } = useI18n();
  // Its answer decides whether these earbuds have the popup.
  useInstalledCheck(studio.session);
  return studio.session ? controlItems({ studio, t }, studio.session) : [];
}

/** What no earbuds have said yet: every setting is unknown. */
const unread = <S extends object>(settings: S) => Object.fromEntries(Object.keys(settings).map((k) => [k, null])) as S;

/**
 * Asks the earbuds again how they are set, and shows it. The session that comes back holds only
 * what they said now: a setting without an answer is null there. Null: not a word.
 */
export async function askAgain({ act, setSettings, patchHlSettings, patchHrSettings }: ControlsApi["studio"]): Promise<Session | null> {
  const told = await act("readSettings", async (s): Promise<Session | null> => {
    switch (s.chipset) {
      case "yfy": {
        const settings = await s.yfy.readSettings();
        if (!settings) return null;
        setSettings(settings);
        return { ...s, settings };
      }
      case "huilian": {
        const said = await s.hl.readSettings();
        patchHlSettings(said);
        return { ...s, settings: { ...unread(s.settings), ...said } };
      }
      case "hr": {
        const said = await s.hr.readSettings();
        patchHrSettings(said);
        return { ...s, settings: { ...unread(s.settings), ...said } };
      }
      case "bluetrum":
        return null;
    }
  });
  return told ?? null;
}

/** For the settings that did not answer. */
export function useReadAgain(): { reading: boolean; readAgain: () => void } {
  const studio = useSession();
  const [reading, setReading] = useState(false);
  const readAgain = async () => {
    setReading(true);
    await askAgain(studio);
    setReading(false);
  };
  return { reading, readAgain: () => void readAgain() };
}
