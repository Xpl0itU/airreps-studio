import { useEffect, useState } from "react";
import { useAppleModeHintDismissed } from "../appleModeHintStore";
import { describeSession } from "../deviceView";
import { lacksPopup, useInstalledCheck } from "../firmware/installedCheck";
import { useFlashRun } from "../firmware/run";
import { useSettingsOffer } from "../firmware/useSettingsOffer";
import { useNewsForPair } from "../help/useNewsForPair";
import type { HuilianExtraInfo } from "../lib/huilian";
import { asHl, useSession } from "../session";
import { usePendingTesterResult } from "../testerResultStore";
import type { AttentionFacts } from "./attention";

/** Asked once per connection: whether an update is unfinished and whether both sides match. */
function useHuilianStatus(): HuilianExtraInfo | null {
  const { session, act } = useSession();
  const hl = session?.chipset === "huilian" ? session.hl : null;
  const [status, setStatus] = useState<HuilianExtraInfo | null>(null);
  useEffect(() => {
    setStatus(null);
    if (!hl) return;
    let live = true;
    void act("hlExtraInfo", (s) => asHl(s).hl.readExtraInfo(), { quiet: true }).then(
      (next) => live && setStatus(next ?? null),
    );
    return () => {
      live = false;
    };
  }, [hl, act]);
  return status;
}

export function useAttentionFacts(): Omit<AttentionFacts, "putAway"> {
  const { session, fotaLock } = useSession();
  return {
    session,
    view: session && describeSession(session),
    huilian: useHuilianStatus(),
    // The same question `PostFlashRestore` asks, so this place is never taken by an empty note.
    settingsReset: useSettingsOffer() !== null,
    updateWaits: useFlashRun()?.open === false,
    appleModeDismissed: useAppleModeHintDismissed(),
    lacksPopup: lacksPopup(session, useInstalledCheck(session)),
    testerBuild: usePendingTesterResult() !== null,
    news: useNewsForPair() !== null,
    fotaLock,
  };
}
