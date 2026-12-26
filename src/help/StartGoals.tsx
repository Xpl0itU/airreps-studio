import { useEffect } from "react";
import {
  AudioLines,
  CircleHelp,
  Hand,
  HardDriveDownload,
  MessageCircleQuestion,
  Smartphone,
  SmartphoneNfc,
  Wrench,
} from "lucide-react";
import type { IconType } from "../components/ui";
import { focusConnect } from "../connect/focusConnect";
import { useI18n, type MessageKey } from "../i18n";
import { pushStep } from "../navigation";
import { isIosHost, useSession } from "../session";
import { cx } from "../util";
import { GOAL_PAGE, pickGoal, useGoal, type GoalId } from "./goals";
import { afterArrival } from "./page";

const GOALS: ReadonlyArray<{ id: GoalId; icon: IconType; tone: string; title: MessageKey; sub: MessageKey }> = [
  { id: "pair", icon: Smartphone, tone: "border-coral/25 bg-coral/14 text-[#ff9a91]", title: "help.goal.pair", sub: "help.goal.pairSub" },
  { id: "popup", icon: SmartphoneNfc, tone: "border-coral/25 bg-coral/14 text-[#ff9a91]", title: "help.p.popup", sub: "help.goal.popupSub" },
  { id: "sound", icon: AudioLines, tone: "border-teal/25 bg-teal/14 text-[#8fd2e3]", title: "help.goal.sound", sub: "help.goal.soundSub" },
  { id: "taps", icon: Hand, tone: "border-hl/25 bg-hl/14 text-[#8cc2ff]", title: "help.goal.taps", sub: "help.goal.tapsSub" },
  { id: "update", icon: HardDriveDownload, tone: "border-tb/25 bg-tb/14 text-[#f8cd73]", title: "help.goal.update", sub: "help.goal.updateSub" },
  { id: "broken", icon: Wrench, tone: "border-line-strong bg-white/[0.06] text-ink-2", title: "help.problems.title", sub: "help.goal.brokenSub" },
];

/** `?section=connect`: the start page with "Can't find your earbuds?" open and in view. */
function useConnectHelpLink(): void {
  const { section } = useSession();
  useEffect(() => {
    if (section !== "connect") return;
    return afterArrival(() => {
      const help = document.querySelector<HTMLDetailsElement>("#connect-help");
      if (!help) return focusConnect();
      help.open = true;
      help.querySelector("summary")?.focus({ preventScroll: true });
      help.scrollIntoView({ block: "start" });
    });
  }, [section]);
}

/** What people come for, on the start page: they start from their problem, not from a feature list. */
export function StartGoals() {
  const { setTab, host } = useSession();
  const { t } = useI18n();
  const { goal } = useGoal();
  useConnectHelpLink();
  const choose = (id: GoalId) => {
    const page = GOAL_PAGE[id];
    // A step of its own either way, so that Back returns to the tiles.
    if (page) setTab("help", page);
    else if (!goal) pushStep();
    pickGoal(id);
  };
  return (
    <section aria-labelledby="goals-heading" className="relative z-[2] pb-9">
      <h2 id="goals-heading" className="text-[19px] font-semibold tracking-[-0.03em]">
        {t("help.start.title")}
      </h2>
      {host.os !== "android" && (
        <p className="mt-1 text-[13.5px] text-balance text-ink-3">{t(isIosHost() ? "help.start.noteIos" : "help.start.note")}</p>
      )}
      <div className="mt-4 grid gap-2.5 sm:grid-cols-2 lg:grid-cols-3 lg:gap-3.5">
        {GOALS.map(({ id, icon: Icon, tone, title, sub }) => (
          <button
            key={id}
            type="button"
            aria-pressed={goal === id}
            onClick={() => choose(id)}
            className={cx(
              "card flex cursor-pointer items-center gap-3.5 !rounded-[18px] p-4 text-start transition-[border-color,transform] hover:border-white/15 motion-safe:hover:-translate-y-0.5 lg:flex-col lg:items-start lg:gap-3.5 lg:p-[18px]",
              goal === id && "!border-coral/60",
            )}
          >
            <span className={cx("grid size-9 flex-none place-items-center rounded-[11px] border", tone)}>
              <Icon size={18} strokeWidth={1.75} />
            </span>
            <span className="min-w-0">
              <span className="block text-[15px] leading-snug font-semibold tracking-[-0.02em]">{t(title)}</span>
              <span className="mt-1 block text-[13.5px] leading-snug text-ink-3">{t(sub)}</span>
            </span>
          </button>
        ))}
      </div>
      <div className="mt-3 flex flex-wrap gap-x-6">
        <MoreLink icon={CircleHelp} label={t("help.which.title")} onClick={() => setTab("help", "which")} />
        <MoreLink icon={MessageCircleQuestion} label={t("help.title")} onClick={() => setTab("help")} />
      </div>
    </section>
  );
}

function MoreLink({ icon: Icon, label, onClick }: { icon: IconType; label: string; onClick: () => void }) {
  return (
    <button
      type="button"
      onClick={onClick}
      className="inline-flex min-h-10 cursor-pointer items-center gap-2 text-[14px] text-ink-2 hover:text-ink"
    >
      <Icon size={16} className="text-ink-3" /> {label}
    </button>
  );
}
