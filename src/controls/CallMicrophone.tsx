import { useState } from "react";
import { asBluetrum, useSession } from "../session";
import type { BluetrumAecParams } from "../lib/bluetrum";
import { Button, NumberField, RangeSlider } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";
import { setMark } from "./marks";
import { refuse } from "./writers";

const FIELDS: ReadonlyArray<{
  key: keyof BluetrumAecParams;
  labelKey: MessageKey;
  helpKey: MessageKey;
  max: number;
  /** Too wide a range for a slider. */
  typed?: boolean;
}> = [
  { key: "micAnalogGain", labelKey: "bt.aecAnalog", helpKey: "bt.aecAnalogDesc", max: 31 },
  { key: "micDigitalGain", labelKey: "bt.aecDigital", helpKey: "bt.aecDigitalDesc", max: 63 },
  { key: "micPostGain", labelKey: "bt.aecPost", helpKey: "bt.aecPostDesc", max: 15 },
  { key: "echoLevel", labelKey: "bt.aecEcho", helpKey: "bt.aecEchoDesc", max: 31 },
  { key: "farOffset", labelKey: "bt.aecFarOffset", helpKey: "bt.aecFarOffsetDesc", max: 255 },
  { key: "noiseThreshold", labelKey: "bt.aecNoise", helpKey: "bt.aecNoiseDesc", max: 0xffff, typed: true },
];

/** The earbuds did not take one of the changed values. */
export const micKept = (before: BluetrumAecParams, wanted: BluetrumAecParams, now: BluetrumAecParams) =>
  FIELDS.some(({ key }) => wanted[key] !== before[key] && now[key] !== wanted[key]);

/** Bluetrum's microphone and echo settings for calls. All six are sent together. */
export function CallMicrophone({ aec }: { aec: BluetrumAecParams }) {
  const studio = useSession();
  const { act, patchBluetrumSettings, pending } = studio;
  const { t } = useI18n();
  const [changes, setChanges] = useState<Partial<BluetrumAecParams>>({});
  const draft = { ...aec, ...changes };
  const dirty = FIELDS.some((f) => draft[f.key] !== aec[f.key]);
  const busy = Boolean(pending.btAecWrite);

  const apply = async () => {
    setMark("callMicrophone", null);
    const next = await act("btAecWrite", (s) => asBluetrum(s).bt.writeAec(draft), {
      errorTitle: t("bt.aecWriteFailed"),
    });
    if (!next) return;
    patchBluetrumSettings({ aec: next });
    setChanges({});
    // What comes back is what the earbuds hold now, which can still be an old value.
    if (micKept(aec, draft, next)) refuse({ studio, t }, "callMicrophone");
    else setMark("callMicrophone", "done");
  };

  return (
    <div className="grid grid-cols-1 gap-5">
      <div className="grid grid-cols-1 gap-x-8 gap-y-5 sm:grid-cols-2">
        {FIELDS.map((f) => {
          const label = t(f.labelKey);
          const set = (v: number) => setChanges((c) => ({ ...c, [f.key]: v }));
          return (
            <div key={f.key} className="min-w-0">
              <div className="mb-1 flex items-baseline justify-between gap-3">
                <span className="text-[14px] font-medium text-ink">{label}</span>
                {!f.typed && <span className="font-mono text-[13px] tabular text-ink-2">{draft[f.key]}</span>}
              </div>
              {f.typed ? (
                <NumberField label={label} min={0} max={f.max} value={draft[f.key]} onCommit={(v) => set(Math.round(v))} />
              ) : (
                <RangeSlider label={label} min={0} max={f.max} value={draft[f.key]} onChange={set} />
              )}
              <p className="mt-1 text-[13px] leading-snug text-ink-3">{t(f.helpKey)}</p>
            </div>
          );
        })}
      </div>
      <div className="flex flex-wrap gap-2">
        <Button size="sm" variant="primary" loading={busy} disabled={!dirty} onClick={() => void apply()}>
          {t("bt.aecApply")}
        </Button>
        <Button size="sm" variant="ghost" disabled={!dirty || busy} onClick={() => setChanges({})}>
          {t("bt.aecRevert")}
        </Button>
      </div>
    </div>
  );
}
