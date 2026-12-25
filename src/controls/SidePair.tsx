import { useState } from "react";
import { RangeSlider } from "../components/ui";
import { BudGlyph } from "../components/Earbuds";
import { useI18n } from "../i18n";
import { oneAtATime, useDeviceValue } from "./deviceValue";

interface SliderProps {
  label: string;
  /** What the earbuds hold. */
  stored: number;
  min: number;
  max: number;
  step?: number;
  /** The words at the two ends. */
  ends: readonly [string, string];
  format?: (v: number) => string;
  disabled?: boolean;
  /** Updates the stored value and never rejects. */
  write: (v: number) => Promise<unknown>;
}

/** A slider for a value that lives in the earbuds: written once, when the finger lets go. */
export function DeviceSlider({ label, stored, min, max, step, ends, format = String, disabled, write }: SliderProps) {
  const { value, onChange, onCommit } = useDeviceValue(stored, write);
  return (
    // The words go under the track: next to it, longer ones would make a shorter slider.
    <div className="grid grid-cols-[minmax(0,1fr)_auto] items-center gap-x-3 text-[13px] text-ink-3">
      <RangeSlider
        label={label}
        min={min}
        max={max}
        step={step}
        value={value}
        valueText={format(value)}
        disabled={disabled}
        onChange={onChange}
        onCommit={onCommit}
      />
      <output className="w-[56px] text-end whitespace-nowrap font-mono text-[13px] tabular text-ink-2">{format(value)}</output>
      <div className="flex justify-between gap-3 leading-snug">
        <span>{ends[0]}</span>
        <span className="text-end">{ends[1]}</span>
      </div>
    </div>
  );
}

/** The sides to change. One that is missing stays as the earbuds have it. */
export type SideChange = { left?: number; right?: number };

/**
 * One slider for both earbuds, or one for each. It opens as two when the earbuds hold different
 * values: one slider can't show those.
 */
export function SidePair({
  label,
  left,
  right,
  standard,
  write,
  ...slider
}: Omit<SliderProps, "stored" | "write"> & {
  left: number;
  right: number;
  /** The factory value, when it is known. */
  standard?: number;
  /** Updates the stored values and never rejects. Not called again before it is done. */
  write: (change: SideChange) => Promise<unknown>;
}) {
  const { t } = useI18n();
  const [split, setSplit] = useState(left !== right);
  const [writing, setWriting] = useState(false);
  // While both are written one after the other they differ for a moment.
  const two = split || (left !== right && !writing);

  const [turn] = useState(oneAtATime);
  const send = (change: SideChange) =>
    turn(async () => {
      setWriting(true);
      await write(change);
      setWriting(false);
    });
  const both = (v: number) => send({ left: v, right: v });
  const link = () => {
    setSplit(false);
    if (left !== right) void send({ right: left });
  };
  const format = slider.format ?? String;
  const atStandard = standard === undefined || (left === standard && right === standard);
  const textButton = "min-h-10 cursor-pointer text-start text-ink-2 underline decoration-ink-3/60 underline-offset-4 hover:text-ink";

  return (
    <div className="grid grid-cols-1 gap-1">
      {two ? (
        (["L", "R"] as const).map((side) => (
          <div key={side} className="py-1.5">
            <div className="mb-1 flex items-center gap-2 text-[14px] font-medium text-ink">
              <BudGlyph side={side} size={16} className="text-ink-3" />
              {side === "L" ? t("common.left") : t("common.right")}
            </div>
            <DeviceSlider
              {...slider}
              label={t(side === "L" ? "controls2.pair.leftAria" : "controls2.pair.rightAria", { setting: label })}
              stored={side === "L" ? left : right}
              write={(v) => send(side === "L" ? { left: v } : { right: v })}
            />
          </div>
        ))
      ) : (
        <DeviceSlider {...slider} label={label} stored={left} write={both} />
      )}
      <div className="flex flex-wrap items-center gap-x-4 text-[13px]">
        <button type="button" className={textButton} onClick={() => (two ? link() : setSplit(true))}>
          {two ? t("controls2.pair.link") : t("controls2.pair.split")}
        </button>
        {!atStandard && (
          <button type="button" className={textButton} onClick={() => void both(standard)}>
            {t("controls2.pair.standard", { value: format(standard) })}
          </button>
        )}
      </div>
    </div>
  );
}
