import { Bookmark, ChevronRight } from "lucide-react";
import { useI18n } from "../i18n";
import { useSession } from "../session";
import { SETUPS_PAGE } from "./entry";
import { mySetups } from "./library";
import { readyFor } from "./ready";
import { openSetup } from "./state";
import { UndoRow } from "./UndoRow";
import { useSettings } from "./useSetups";

/** The owner's newest setups come first. The others are one tap further. */
const MINE_ON_HOME = 3;

/** One tap to a setup, or rather to what it would change. */
export function HomeSetups() {
  const { t } = useI18n();
  const { setTab } = useSession();
  const settings = useSettings();
  const mine = mySetups.use().slice(0, MINE_ON_HOME);
  const ready = settings ? readyFor(settings) : [];
  if (!settings || !ready.length) return null;
  const Icon = SETUPS_PAGE.icon;
  const chip = "btn btn-secondary !h-10 flex-none snap-start !px-3.5";
  return (
    <section aria-label={t("setups.title")} className="card home-setups rise">
      <button type="button" className="home-setups-title" onClick={() => setTab("controls", SETUPS_PAGE.id)}>
        <Icon size={17} aria-hidden className="flex-none text-ink-2" />
        <span className="flex-1 text-[15px] font-semibold tracking-[-0.01em]">{t("setups.title")}</span>
        <ChevronRight size={17} aria-hidden className="flex-none text-ink-3 rtl:rotate-180" />
      </button>
      <div className="no-scrollbar -mx-4 flex snap-x scroll-px-4 gap-2 overflow-x-auto px-4 lg:mx-0 lg:flex-wrap lg:overflow-visible lg:px-0">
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
