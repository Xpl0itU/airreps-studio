import { Bookmark, ChevronRight } from "lucide-react";
import { useI18n } from "../i18n";
import { useSession } from "../session";
import { SETUPS_PAGE } from "./entry";
import { mySetups } from "./library";
import { readyFor } from "./ready";
import { openSetup } from "./state";
import { UndoRow } from "./UndoRow";
import { useHasSetups, useSettings } from "./useSetups";

/** The owner's newest setups come first, but not in front of all the others. */
const MINE_ON_HOME = 2;

/** One tap to a setup, or rather to what it would change. */
export function HomeSetups() {
  const { t } = useI18n();
  const { setTab } = useSession();
  const settings = useSettings();
  const mine = mySetups.use().slice(0, MINE_ON_HOME);
  const ready = settings ? readyFor(settings) : [];
  const any = useHasSetups();
  if (!settings || !any) return null;
  const Icon = SETUPS_PAGE.icon;
  const chip = "btn btn-secondary !h-10 !px-3.5";
  return (
    <section aria-label={t("setups.title")} className="card home-setups rise">
      <button type="button" className="home-setups-title" onClick={() => setTab("controls", SETUPS_PAGE.id)}>
        <Icon size={17} aria-hidden className="flex-none text-ink-2" />
        <span className="flex-1 text-[15px] font-semibold tracking-[-0.01em]">{t("setups.title")}</span>
        <ChevronRight size={17} aria-hidden className="flex-none text-ink-3 rtl:rotate-180" />
      </button>
      <div className="scroll-row flex gap-2 empty:hidden sm:flex-wrap">
        {mine.map((s) => (
          <button key={s.id} type="button" className={chip} onClick={() => openSetup({ kind: "mine", id: s.id })}>
            <Bookmark size={16} className="flex-none text-ink-2" /> {s.name}
          </button>
        ))}
        {ready.map(({ id, icon: Picture, titleKey }) => (
          <button key={id} type="button" className={chip} onClick={() => openSetup({ kind: "ready", id })}>
            <Picture size={16} className="flex-none text-ink-2" /> {t(titleKey)}
          </button>
        ))}
      </div>
      <UndoRow settings={settings} className="home-setups-undo" />
    </section>
  );
}
