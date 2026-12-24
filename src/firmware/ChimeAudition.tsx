import { Play, Volume2 } from "lucide-react";
import { useI18n } from "../i18n";
import type { ChimePreview } from "../lib/models";
import type { ChimePlayer } from "../useChimePlayer";

export function ChimeAudition({
  previews,
  player,
}: {
  previews: ChimePreview[];
  player: ChimePlayer;
}) {
  const { t } = useI18n();
  return (
    <div className="mt-3.5">
      <div className="eyebrow mb-2 flex items-center gap-1.5">
        <Volume2 size={12} /> {t("firmware.auditionChimes")}
      </div>
      <div className="flex flex-wrap gap-1.5">
        {previews.map((c) => {
          const on = player.playing === c.url;
          return (
            <button
              key={c.url}
              type="button"
              className="chime-pill"
              aria-pressed={on}
              aria-label={`${on ? "Stop" : "Play"} the ${c.label} chime`}
              title={on ? "Stop" : `Play “${c.label}”`}
              onClick={() => player.toggle(c.url)}
            >
              <span className="chime-pill-icon">
                {on ? (
                  <span className="eq-bars">
                    <i />
                    <i />
                    <i />
                  </span>
                ) : (
                  <Play size={9} className="translate-x-[0.5px] fill-current" />
                )}
              </span>
              {c.label}
            </button>
          );
        })}
      </div>
    </div>
  );
}
