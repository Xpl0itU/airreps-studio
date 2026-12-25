import { useEffect, useMemo, useState } from "react";
import { useAppleModeHintDismissed } from "../appleModeHintStore";
import { describeSession } from "../deviceView";
import { useNewsForPair } from "../help/useNewsForPair";
import type { HuilianExtraInfo } from "../lib/huilian";
import {
  hasResetSettings,
  loadPreFlashSettings,
  preFlashSettingsMatch,
  SETTINGS_OFFER_CHANGED,
  settingsResetReport,
} from "../lib/postFlashSettings";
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

/** Whether `PostFlashRestore` has something to offer. It says itself when its offer changes. */
function useSettingsReset(): boolean {
  const { session, fotaLock } = useSession();
  const [version, setVersion] = useState(0);
  useEffect(() => {
    const again = () => setVersion((v) => v + 1);
    const events = ["storage", SETTINGS_OFFER_CHANGED];
    events.forEach((e) => window.addEventListener(e, again));
    return () => events.forEach((e) => window.removeEventListener(e, again));
  }, []);
  const yfy = session?.chipset === "yfy" && session.kind !== "demo" ? session : null;
  const id = yfy?.id;
  // Read again for every connection, after an update, and when the offer changes.
  // eslint-disable-next-line react-hooks/exhaustive-deps
  const saved = useMemo(() => (id === undefined ? null : loadPreFlashSettings()), [id, fotaLock, version]);
  return Boolean(
    yfy &&
      saved &&
      preFlashSettingsMatch(saved, yfy.info, yfy.id) &&
      hasResetSettings(settingsResetReport(saved.snapshot, yfy.settings, yfy.info.bluetoothName)),
  );
}

export function useAttentionFacts(): Omit<AttentionFacts, "putAway"> {
  const { session, fotaLock } = useSession();
  return {
    session,
    view: session && describeSession(session),
    huilian: useHuilianStatus(),
    settingsReset: useSettingsReset(),
    appleModeDismissed: useAppleModeHintDismissed(),
    testerBuild: usePendingTesterResult() !== null,
    news: useNewsForPair() !== null,
    fotaLock,
  };
}
