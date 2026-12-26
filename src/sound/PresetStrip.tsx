import { useEffect, useRef } from "react";
import { LayoutGrid } from "lucide-react";
import { MiniCurve } from "../components/EqGraph";
import { useI18n } from "../i18n";
import { cx } from "../util";
import { isUntouched, loadSound, type Draft } from "./draft";
import { FEATURED } from "./gallery";
import { galleryTitle } from "./titles";

/** The sounds to start with. Tapping one puts it in the editor; nothing is sent by that. */
export function PresetStrip({ draft, onTop, onMore }: { draft: Draft; onTop: boolean; onMore: () => void }) {
  const { t } = useI18n();
  const strip = useRef<HTMLDivElement>(null);
  const chosen = isUntouched(draft) ? draft.origin : null;
  useEffect(() => {
    const chip = strip.current?.querySelector<HTMLElement>("[aria-pressed=true]");
    // Only sideways: `scrollIntoView` would also move the page.
    if (chip) strip.current!.scrollTo({ left: chip.offsetLeft - 16 });
  }, []);
  return (
    <div
      ref={strip}
      role="group"
      aria-label={t("sound.presets")}
      className="no-scrollbar relative -mx-4 flex snap-x scroll-px-4 gap-2.5 overflow-x-auto px-4 sm:-mx-6 sm:scroll-px-6 sm:px-6 lg:mx-0 lg:scroll-px-0 lg:px-0 xl:grid xl:grid-cols-7 xl:overflow-visible"
    >
      {FEATURED.map(({ id, bands }) => (
        <button
          key={id}
          type="button"
          aria-pressed={chosen === id}
          onClick={() => loadSound({ origin: id, bands })}
          className={cx("sound-chip xl:w-full", chosen === id && "sound-chip-on")}
        >
          <MiniCurve bands={bands} width={92} height={26} />
          <span>{galleryTitle(t, id, onTop)}</span>
        </button>
      ))}
      <button type="button" className="sound-chip xl:w-full" onClick={onMore}>
        <span className="grid h-[26px] place-items-center text-ink-3">
          <LayoutGrid size={18} />
        </span>
        <span>{t("sound.allSounds")}</span>
      </button>
    </div>
  );
}
