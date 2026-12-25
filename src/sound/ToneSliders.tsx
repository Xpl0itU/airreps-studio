import { RangeSlider } from "../components/ui";
import { useI18n } from "../i18n";
import { formatDb } from "../util";
import { TONE_KEYS, TONE_LIMIT_DB, type ToneMix } from "./tone";

/** Bass, Voices, Treble. A double tap puts one back to zero. */
export function ToneSliders({ mix, onMove, onEnd }: { mix: ToneMix; onMove: (mix: ToneMix) => void; onEnd: () => void }) {
  const { t } = useI18n();
  return (
    <div className="grid gap-1">
      {TONE_KEYS.map((key) => (
        <div
          key={key}
          className="flex min-h-11 items-center gap-3"
          onDoubleClick={() => {
            onMove({ ...mix, [key]: 0 });
            onEnd();
          }}
        >
          <span className="w-[4.5rem] flex-none text-[14.5px]">{t(`sound.tone.${key}`)}</span>
          <RangeSlider
            label={t(`sound.tone.${key}`)}
            valueText={t("sound.db", { value: formatDb(mix[key]) })}
            min={-TONE_LIMIT_DB}
            max={TONE_LIMIT_DB}
            step={0.5}
            value={mix[key]}
            onChange={(v) => onMove({ ...mix, [key]: v })}
            onCommit={onEnd}
          />
          <span className="w-10 flex-none text-end font-mono text-[13px] tabular-nums">
            {mix[key] === 0 ? "0" : formatDb(mix[key])}
          </span>
        </div>
      ))}
    </div>
  );
}
