import { RotateCcw } from "lucide-react";
import { VerticalFader } from "../components/EqGraph";
import { Button, NumberField, RangeSlider, Segmented, Switch, type SegOption } from "../components/ui";
import { useI18n } from "../i18n";
import { createDefaultBands, type BandFilterType, type EqBand } from "../lib/peq";
import { cx, formatDb, formatHz } from "../util";

/** Ten faders side by side, also on a small phone, and every detail of the selected band. */
export function BandEditor({
  bands,
  selected,
  onSelect,
  onMove,
  onEnd,
}: {
  bands: EqBand[];
  selected: number;
  onSelect: (i: number) => void;
  onMove: (i: number, patch: Partial<EqBand>) => void;
  /** The change is finished, or the browser took the touch over (`false`). */
  onEnd: (kept: boolean) => void;
}) {
  const { t } = useI18n();
  const band = bands[selected];
  const change = (patch: Partial<EqBand>) => {
    onMove(selected, patch);
    onEnd(true);
  };
  const types: SegOption<BandFilterType>[] = [
    { value: "lowshelf", label: t("sound.typeLow") },
    { value: "peaking", label: t("sound.typePeak") },
    { value: "highshelf", label: t("sound.typeHigh") },
  ];
  return (
    <div>
      <div className="grid grid-cols-10">
        {bands.map((b, i) => (
          <div
            key={i}
            className={cx("flex min-w-0 flex-col items-center rounded-xl pt-2 pb-1.5", i === selected && "bg-white/[0.05]")}
          >
            <span className={cx("h-4 font-mono text-[11px] tabular-nums", i === selected ? "text-ink" : "text-ink-3 max-sm:invisible")}>
              {formatDb(b.gain)}
            </span>
            <VerticalFader
              label={t("sound.bandGain", { hz: formatHz(b.freq) })}
              valueText={t("sound.db", { value: formatDb(b.gain) })}
              value={b.gain}
              selected={i === selected}
              disabled={!b.enabled}
              onSelect={() => onSelect(i)}
              onChange={(gain) => onMove(i, { gain })}
              onEnd={onEnd}
            />
            <button
              type="button"
              tabIndex={-1}
              aria-hidden
              className="grid h-8 w-full place-items-center font-mono text-[11px] text-ink-2"
              onClick={() => onSelect(i)}
            >
              {formatHz(b.freq)}
            </button>
          </div>
        ))}
      </div>
      <p className="mt-1 text-center text-[12.5px] text-ink-3 sm:hidden">{t("sound.bandHint")}</p>

      <div className="well mt-3 px-4 pt-3 pb-4">
        <div className="flex min-h-10 items-center gap-3">
          <h3 className="min-w-0 flex-1 text-[14px] font-medium">{t("sound.bandTitle", { n: selected + 1 })}</h3>
          <Button size="sm" variant="ghost" icon={RotateCcw} className="!h-10" onClick={() => change(createDefaultBands()[selected])}>
            {t("sound.bandReset")}
          </Button>
          <Switch label={t("sound.bandOn", { n: selected + 1 })} checked={band.enabled} onChange={(enabled) => change({ enabled })} />
        </div>
        <div className="mt-2 grid gap-x-6 gap-y-3 sm:grid-cols-2">
          <label className="flex items-center gap-3 text-[13px] text-ink-2">
            <span className="w-20 flex-none">{t("sound.gain")}</span>
            <RangeSlider
              label={t("sound.gain")}
              valueText={t("sound.db", { value: formatDb(band.gain) })}
              min={-12}
              max={12}
              step={0.5}
              value={band.gain}
              disabled={!band.enabled}
              onChange={(gain) => onMove(selected, { gain })}
              onCommit={() => onEnd(true)}
            />
            <span className="w-11 flex-none text-end font-mono tabular-nums">{formatDb(band.gain)}</span>
          </label>
          <label className="flex items-center gap-3 text-[13px] text-ink-2">
            <span className="w-20 flex-none">{t("sound.width")}</span>
            <RangeSlider
              label={t("sound.width")}
              valueText={t("sound.q", { q: band.q.toFixed(2) })}
              min={0.3}
              max={10}
              step={0.01}
              value={band.q}
              disabled={!band.enabled}
              onChange={(q) => onMove(selected, { q })}
              onCommit={() => onEnd(true)}
            />
            <span className="w-11 flex-none text-end font-mono tabular-nums">{band.q.toFixed(2)}</span>
          </label>
          <div className="flex items-center gap-3 text-[13px] text-ink-2">
            <span className="w-20 flex-none">{t("sound.frequency")}</span>
            <NumberField
              label={t("sound.frequency")}
              unit="Hz"
              className="min-w-0 flex-1"
              min={20}
              max={20000}
              value={Math.round(band.freq)}
              onCommit={(freq) => change({ freq })}
            />
          </div>
          <Segmented label={t("sound.shape")} options={types} value={band.type} onChange={(type) => change({ type })} />
        </div>
      </div>
    </div>
  );
}
