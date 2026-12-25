import { useEffect, useRef } from "react";
import { Flag, Monitor, X } from "lucide-react";
import { useI18n, type MessageKey } from "../i18n";
import { isIosHost, useSession } from "../session";
import { clearGoal, useGoal, type GoalId } from "./goals";
import { shareLink } from "./params";
import { ShareButton } from "./ShareButton";

/** What the Connect button does for this goal. */
const NOTE: Record<GoalId, MessageKey> = {
  pair: "help.note.pair",
  popup: "help.note.popup",
  sound: "help.note.sound",
  taps: "help.note.taps",
  update: "help.note.update",
  broken: "help.note.broken",
};

/** On the start page, next to the Connect button: what happens after connecting, for what was just picked. */
export function GoalNote() {
  const { setTab, support, bleSupport } = useSession();
  const { t } = useI18n();
  const picked = useGoal();
  const { goal, place } = picked;
  const box = useRef<HTMLDivElement>(null);
  // It is picked further down the page or on another one; the button it needs is up here. The
  // focus comes along, or the next Tab key would jump back down.
  useEffect(() => {
    box.current?.focus({ preventScroll: true });
    box.current?.scrollIntoView({ block: "center" });
  }, [picked]);
  if (!goal && !place) return null;
  const needsComputer = goal === "update" && isIosHost();
  const needsBluefy = isIosHost() && !support.supported && !bleSupport.supported;
  const note = needsComputer
    ? "help.note.updateIos"
    : needsBluefy
      ? "help.note.bluefy"
      : goal
        ? NOTE[goal]
        : "help.note.place";
  return (
    <div
      ref={box}
      tabIndex={-1}
      data-testid="goal-note"
      className="card rise mb-5 flex items-start gap-3 !rounded-2xl p-4 text-start !outline-none"
    >
      <Flag size={17} aria-hidden className="mt-0.5 flex-none text-coral" />
      <div className="min-w-0 flex-1">
        <p className="text-[14px] leading-snug text-ink">{t(note)}</p>
        <div className="mt-1 -mb-2 flex flex-wrap gap-x-4 empty:hidden">
          {needsComputer && (
            <ShareButton
              icon={Monitor}
              className="mt-2 mb-2"
              link={shareLink({ tab: "home", section: null }, { goal })}
              label={t("help.share.computer")}
            />
          )}
          {goal === "popup" && needsBluefy && (
            <Aside label={t("help.note.tryPopup")} onClick={() => setTab("help", "popup")} />
          )}
          {goal === "sound" && <Aside label={t("help.note.trySounds")} onClick={() => setTab("eq")} />}
          {goal === "update" && !needsComputer && (
            <Aside label={t("help.note.browse")} onClick={() => setTab("firmware")} />
          )}
        </div>
      </div>
      <button type="button" className="icon-btn -me-2 -mt-2 !size-10" aria-label={t("common.dismiss")} onClick={clearGoal}>
        <X size={15} />
      </button>
    </div>
  );
}

function Aside({ label, onClick }: { label: string; onClick: () => void }) {
  return (
    <button
      type="button"
      className="min-h-10 cursor-pointer text-[13.5px] text-ink-2 underline decoration-white/25 underline-offset-4 hover:text-ink"
      onClick={onClick}
    >
      {label}
    </button>
  );
}
