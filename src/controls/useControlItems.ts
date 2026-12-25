import { useCallback, useState } from "react";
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

/** Asks the earbuds again for their settings, for the ones that did not answer. */
export function useReadAgain(): { reading: boolean; readAgain: () => void } {
  const { act, setSettings, patchHlSettings, patchHrSettings } = useSession();
  const [reading, setReading] = useState(false);
  const readAgain = useCallback(async () => {
    setReading(true);
    await act("readSettings", async (s) => {
      if (s.chipset === "yfy") {
        const next = await s.yfy.readSettings();
        if (next) setSettings(next);
      } else if (s.chipset === "huilian") {
        patchHlSettings(await s.hl.readSettings());
      } else if (s.chipset === "hr") {
        patchHrSettings(await s.hr.readSettings());
      }
    });
    setReading(false);
  }, [act, setSettings, patchHlSettings, patchHrSettings]);
  return { reading, readAgain: () => void readAgain() };
}
