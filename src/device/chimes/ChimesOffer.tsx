import { ScanSearch } from "lucide-react";
import { Button } from "../../components/ui";
import { useI18n, type MessageKey } from "../../i18n";
import { useSession, type YfySession } from "../../session";
import { isRunning, useChimeCheck, type ChimeCheck } from "./check";
import { titleOf } from "./verdict";

/** How the check stands, or the question that leads to it as long as nobody ran one. */
function stateOf(check: ChimeCheck | null): { text: MessageKey; button: MessageKey } {
  if (isRunning(check)) return { text: "sounds.checking", button: "sounds.check.open" };
  if (check?.state === "done") return { text: titleOf(check.result), button: "sounds.check.see" };
  if (check?.state === "failed") return { text: "sounds.check.failed", button: "sounds.check.see" };
  return { text: "sounds.check.offer", button: "sounds.check.open" };
}

/** The way from Firmware to "Chimes missing?", next to the reason why these earbuds get no update. */
export function ChimesOffer({ session, locked }: { session: YfySession; locked: boolean }) {
  const { setTab } = useSession();
  const { t } = useI18n();
  const { text, button } = stateOf(useChimeCheck(session));
  return (
    <div className="mt-4 border-t border-line pt-4">
      <p className="text-[14px] leading-relaxed text-ink-2">{t(text)}</p>
      <Button
        icon={ScanSearch}
        className="mt-3 max-sm:w-full"
        disabled={locked}
        onClick={() => setTab("identity", "chimes")}
      >
        {t(button)}
      </Button>
    </div>
  );
}
