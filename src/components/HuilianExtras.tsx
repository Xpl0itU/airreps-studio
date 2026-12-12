import { useEffect, useRef, useState } from "react";
import { Ear, HeartPulse, Info, MessageCircle } from "lucide-react";
import { useSession } from "../session";
import {
  HUILIAN_EQ_CUSTOM_ID,
  HUILIAN_EQ_PRESET_NAMES,
  HUILIAN_HEARING_TUNES,
  hearingGains,
  hearingSliders,
  type HuilianEqPresets,
  type HuilianHearing,
} from "../lib/huilian";
import { Card, RangeSlider, Select, Spinner, ToggleRow } from "./ui";

type ExtraInfo = Awaited<
  ReturnType<import("../lib/huilian").HuilianClient["readExtraInfo"]>
>;

/** Load something from the connected Huilian once per connection. */
function useHlRead<T>(key: string, fn: (hl: import("../lib/huilian").HuilianClient) => Promise<T>) {
  const { session, act } = useSession();
  const hl = session?.chipset === "huilian" ? session.hl : null;
  const [value, setValue] = useState<T | null | undefined>(undefined);
  useEffect(() => {
    if (!hl) return;
    let live = true;
    setValue(undefined);
    void act(
      key,
      async (s) => (s.chipset === "huilian" ? fn(s.hl) : null),
      { quiet: true },
    ).then((v) => live && setValue(v ?? null));
    return () => {
      live = false;
    };
    // fn is stable per call site
    // eslint-disable-next-line react-hooks/exhaustive-deps
  }, [hl, key]);
  return [value, setValue] as const;
}

const TUNE_OPTIONS = Object.keys(HUILIAN_HEARING_TUNES).map((k) => ({ value: k, label: k }));

function tuneName(t: number[]): string {
  for (const [name, curve] of Object.entries(HUILIAN_HEARING_TUNES)) {
    if (curve.every((v, i) => Math.abs(v - (t[i] ?? 0)) < 0.01)) return name;
  }
  return "Custom";
}

/** StarFun "辅助听觉" (hearing assistance / custom transparency). */
export function HuilianHearingCard({ className }: { className?: string }) {
  const { act, pending } = useSession();
  const [hearing, setHearing] = useHlRead("hlHearingRead", (hl) => hl.readHearing());
  const [bothIn] = useHlRead("hlInEarRead", (hl) => hl.readBothInEar());
  const timer = useRef<number | undefined>(undefined);
  useEffect(() => () => window.clearTimeout(timer.current), []);

  if (hearing === null) return null; // not supported by this firmware

  const push = (next: HuilianHearing, debounce = 0) => {
    setHearing(next);
    window.clearTimeout(timer.current);
    timer.current = window.setTimeout(() => {
      void act(
        "hlHearing",
        async (s) => {
          if (s.chipset !== "huilian") throw new Error("Needs a Huilian connection.");
          await s.hl.writeHearing(next);
          return true;
        },
        { errorTitle: "Hearing settings not saved" },
      );
    }, debounce);
  };

  const h = hearing;
  const sliders = h ? hearingSliders(h) : { amplify: 0, balance: 0 };
  const setGains = (amplify: number, balance: number) =>
    h && push({ ...h, ...hearingGains(amplify, balance) }, 350);

  return (
    <Card
      className={className}
      icon={HeartPulse}
      eyebrow="StarFun · commands 0x16, 0x72, 0x82"
      title="Hearing Assistance"
    >
      {h === undefined ? (
        <div className="flex items-center gap-2 text-[13px] text-ink-3">
          <Spinner size={14} /> Reading hearing settings…
        </div>
      ) : (
        <>
          <p className="text-[13.5px] leading-relaxed text-ink-2">
            Custom transparency: amplify voices and quiet sounds around you, tuned per
            ear. Works in Transparency mode.
          </p>
          {bothIn === false && (
            <div className="notice notice-warn mt-3 flex items-center gap-2 text-[12.5px]">
              <Ear size={14} /> Put both buds in your ears to hear changes as you make them.
            </div>
          )}
          <div className="mt-2 divide-y divide-line">
            <ToggleRow
              icon={HeartPulse}
              title="Custom Transparency"
              desc="Turn on hearing assistance."
              checked={h.enable}
              pending={pending.hlHearing}
              onChange={(v) => push({ ...h, enable: v })}
            />
            <ToggleRow
              icon={MessageCircle}
              title="Conversation Boost"
              desc="Focus on the person talking in front of you."
              checked={h.aConvBoost}
              disabled={!h.enable}
              onChange={(v) => push({ ...h, aConvBoost: v, bConvBoost: v })}
            />
          </div>
          <div className={h.enable ? "mt-4 grid gap-x-10 gap-y-5 sm:grid-cols-2" : "mt-4 grid gap-x-10 gap-y-5 opacity-50 sm:grid-cols-2"}>
            <div className="sm:col-span-2">
              <div className="eyebrow mb-2">Tuning</div>
              <Select
                label="Hearing tuning curve"
                value={tuneName(h.aTune)}
                options={
                  tuneName(h.aTune) === "Custom"
                    ? [{ value: "Custom", label: "Custom (from earbuds)" }, ...TUNE_OPTIONS]
                    : TUNE_OPTIONS
                }
                disabled={!h.enable}
                onChange={(k) => {
                  const t = HUILIAN_HEARING_TUNES[k];
                  if (t) push({ ...h, aTune: [...t], bTune: [...t] });
                }}
              />
            </div>
            {(
              [
                ["Amplification", "Softer", "Louder", -1, 1, sliders.amplify, (v: number) => setGains(v, sliders.balance)],
                ["Balance", "Left", "Right", -1, 1, sliders.balance, (v: number) => setGains(sliders.amplify, v)],
                ["Tone", "Darker", "Brighter", -1, 1, h.aTone, (v: number) => push({ ...h, aTone: v, bTone: v }, 350)],
                ["Ambient noise reduction", "Off", "Max", 0, 1, h.aAmbientNr, (v: number) => push({ ...h, aAmbientNr: v, bAmbientNr: v }, 350)],
              ] as const
            ).map(([label, lo, hi, min, max, val, on]) => (
              <div key={label}>
                <div className="mb-1.5 flex justify-between text-[13px]">
                  <span className="font-medium">{label}</span>
                  <span className="font-mono tabular-nums text-ink-3">{val.toFixed(2)}</span>
                </div>
                <RangeSlider
                  label={label}
                  min={min}
                  max={max}
                  step={0.05}
                  value={val}
                  disabled={!h.enable}
                  onChange={on}
                />
                <div className="mt-1 flex justify-between text-[11px] text-ink-3">
                  <span>{lo}</span>
                  <span>{hi}</span>
                </div>
              </div>
            ))}
          </div>
        </>
      )}
    </Card>
  );
}

/** StarFun built-in EQ list (C090) with the custom curve as the last entry. */
export function HuilianEqPresetPicker() {
  const { act, pending } = useSession();
  const [presets, setPresets] = useHlRead<HuilianEqPresets | null>("hlEqList", (hl) =>
    hl.readEqPresets(),
  );
  if (!presets) return null;
  return (
    <div>
      <div className="eyebrow mb-2.5">Earbud EQ preset · commands 0x90 & 0xA0</div>
      <Select
        label="Earbud EQ preset"
        value={presets.current}
        pending={pending.hlEqPreset}
        options={presets.ids.map((id) => ({
          value: id,
          label: HUILIAN_EQ_PRESET_NAMES[id] ?? `Preset ${id}`,
        }))}
        onChange={(id) =>
          void act(
            "hlEqPreset",
            async (s) => {
              if (s.chipset !== "huilian") throw new Error("Needs a Huilian connection.");
              await s.hl.selectEqPreset(id);
              return true;
            },
            { errorTitle: "Preset switch failed" },
          ).then((ok) => ok && setPresets({ ...presets, current: id }))
        }
      />
      <p className="mt-2 text-[12px] text-ink-3">
        {presets.current === HUILIAN_EQ_CUSTOM_ID
          ? "Custom is active: the 10-band curve above is what you hear."
          : "Pick Custom to make the 10-band curve above the active EQ."}
      </p>
      <div className="divider my-5" />
    </div>
  );
}

/** Extra read-only facts the vendor app shows in its device page. */
export function HuilianInfoStrip() {
  const [x] = useHlRead<ExtraInfo>("hlExtraInfo", (hl) => hl.readExtraInfo());
  if (!x) return null;
  const items: Array<[string, string]> = [];
  if (x.deviceId) items.push(["Device ID", x.deviceId]);
  if (x.product) items.push(["Product", x.product]);
  if (x.productionDate) items.push(["Made", x.productionDate]);
  if (x.otaSupported !== null) items.push(["Firmware updates", x.otaSupported ? "Supported" : "Not supported"]);
  if (x.versionMismatch) items.push(["Warning", "Left and right firmware differ"]);
  if (!items.length) return null;
  return (
    <div className="flex flex-wrap items-center gap-2 text-[12px] lg:col-span-12">
      <Info size={13} className="text-ink-3" />
      {items.map(([k, v]) => (
        <span
          key={k}
          className={
            k === "Warning"
              ? "rounded-md border border-amber-500/40 px-2 py-1 text-amber-300"
              : "rounded-md border border-line bg-well px-2 py-1 font-mono text-ink-2"
          }
        >
          <span className="text-ink-3">{k}</span> {v}
        </span>
      ))}
    </div>
  );
}
