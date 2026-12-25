import { Play, Volume2 } from "lucide-react";
import { useI18n, type MessageKey } from "../i18n";
import type { ChimeId, ChimePreview } from "../lib/models";
import type { ChimePlayer } from "../useChimePlayer";

const CHIME_TEXT: Record<ChimeId, MessageKey> = {
  connect: "fw.chime.name.connect",
  disconnect: "fw.chime.name.disconnect",
  ancOn: "fw.chime.name.ancOn",
  ancOff: "fw.chime.name.ancOff",
  transparency: "controls.transparency",
  adaptive: "controls.adaptive",
  lowBattery: "fw.chime.name.lowBattery",
  findMy: "fw.chime.name.findMy",
  volumeUp: "fw.chime.name.volumeUp",
  volumeDown: "fw.chime.name.volumeDown",
  volumeMax: "fw.chime.name.volumeMax",
  volumeMin: "fw.chime.name.volumeMin",
  volumeClick: "fw.chime.name.volumeClick",
  coinConnect: "fw.chime.name.coinConnect",
  powerUpAnc: "fw.chime.name.powerUpAnc",
};

export function ChimeAudition({
  previews,
  player,
  className,
}: {
  previews: ChimePreview[];
  player: ChimePlayer;
  className?: string;
}) {
  const { t } = useI18n();
  return (
    <div className={className}>
      <div className="mb-2 flex items-center gap-1.5 text-[13px] text-ink-3">
        <Volume2 size={14} aria-hidden /> {t("firmware.auditionChimes")}
      </div>
      <div className="flex flex-wrap gap-2">
        {previews.map((c) => {
          const on = player.playing === c.url;
          const name = t(CHIME_TEXT[c.chime]);
          return (
            <button
              key={c.url}
              type="button"
              className="chime-pill !h-11 !ps-2.5 !pe-4 !text-[14px]"
              aria-pressed={on}
              aria-label={t(on ? "fw.chime.stop" : "fw.chime.play", { name })}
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
              {name}
            </button>
          );
        })}
      </div>
    </div>
  );
}
