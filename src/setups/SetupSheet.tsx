import { useEffect } from "react";
import { Sheet } from "../components/ui";
import { useI18n } from "../i18n";
import { useSession } from "../session";
import { holdLink } from "./link";
import { runTitle } from "./outcome";
import { RunView } from "./RunView";
import { AskingEarbuds, BrokenSetup, OfflineSetup, SetupPreview } from "./SetupPreview";
import { closeSetup, isBusy, openSetup, run, sheet, waiting } from "./state";
import { useAsking, useSettings, useSetup } from "./useSetups";

/** One setup, from what it would change to what became of it. Mounted once, over every page. */
export function SetupSheet() {
  const { t } = useI18n();
  const { session, fotaLock } = useSession();
  const { open, source, turn } = sheet.use();
  const now = run.use();
  const next = waiting.use();
  const settings = useSettings();
  const shown = open && !fotaLock;
  const asking = useAsking(shown);
  const setup = useSetup(source, settings);

  // Its turn has come: earbuds are connected and nothing else is open.
  const free = session !== null && !open && !fotaLock && !isBusy(now);
  useEffect(() => {
    if (!free || !next) return;
    waiting.set(null);
    openSetup(next.source);
  }, [free, next]);

  // Deleted in another tab while it was open here.
  const deleted = open && !now && source?.kind === "mine" && !setup;
  useEffect(() => {
    if (deleted) closeSetup();
  }, [deleted]);

  const link = [next?.source, open && !now ? source : null].find((s) => s?.kind === "link");
  const held = link?.kind === "link" ? link.text : null;
  useEffect(() => holdLink(held), [held]);

  const title = now ? runTitle(t, now) : setup?.name;
  return (
    <Sheet open={shown} onClose={closeSetup} title={<span className="wrap-anywhere">{title}</span>}>
      {now ? (
        <RunView run={now} />
      ) : !setup || !source ? null : setup.error ? (
        <BrokenSetup error={setup.error} />
      ) : !settings ? (
        <OfflineSetup setup={setup} source={source} />
      ) : asking ? (
        <AskingEarbuds />
      ) : (
        <SetupPreview key={turn} setup={setup} source={source} settings={settings} />
      )}
    </Sheet>
  );
}
