import { useCallback, useEffect, useRef, useState } from "react";
import { Ear } from "lucide-react";
import { useSession, type HuilianSession } from "../session";
import {
  HUILIAN_HEARING_TUNES,
  hearingGains,
  hearingSliders,
  type HuilianHearing,
} from "../lib/huilian";
import { Button, Segmented, SettingRow, Switch } from "../components/ui";
import { useI18n } from "../i18n";
import { oneAtATime } from "./deviceValue";
import { DoneMark, SentNote } from "./ControlRow";
import { setMark } from "./marks";
import { huilianWriter, refuse } from "./writers";
import { DeviceSlider } from "./SidePair";
import { NotThere } from "./NotThere";

const FAMILIES = ["Balanced", "Volume", "Brightness"] as const;
const STRENGTHS = ["Soft", "Mid", "Strong"] as const;
type Family = (typeof FAMILIES)[number];
type Strength = (typeof STRENGTHS)[number];

const tuneOf = (family: Family, strength: Strength) => HUILIAN_HEARING_TUNES[`${family} · ${strength}`];

/** The earbuds store every number a little rounded. */
const near = (a: number, b: number) => Math.abs(a - b) < 0.01;
const sameCurve = (a: number[], b: number[]) => a.length === b.length && a.every((v, i) => near(v, b[i]));

/** Which of the nine profiles a stored curve is; null for one made elsewhere. */
export function hearingProfile(curve: number[]): { family: Family; strength: Strength } | null {
  for (const family of FAMILIES) {
    for (const strength of STRENGTHS) {
      if (sameCurve(tuneOf(family, strength), curve)) return { family, strength };
    }
  }
  return null;
}

const sameHearing = (a: HuilianHearing, b: HuilianHearing) =>
  (Object.keys(b) as Array<keyof HuilianHearing>).every((k) => {
    const [x, y] = [a[k], b[k]];
    if (Array.isArray(x) && Array.isArray(y)) return sameCurve(x, y);
    return typeof x === "number" && typeof y === "number" ? near(x, y) : x === y;
  });

/** Settings that one row of sliders for both earbuds can't show. */
export const earsDiffer = (h: HuilianHearing) =>
  !near(h.aTone, h.bTone) ||
  !near(h.aAmbientNr, h.bAmbientNr) ||
  h.aConvBoost !== h.bConvBoost ||
  // "Balance" reaches from one ear to the other, but not further.
  Math.abs(h.aGain - h.bGain) > 1.01;

/** Both earbuds like the main one, except for the balance between them. */
export const asOne = (h: HuilianHearing): Partial<HuilianHearing> => ({
  ...hearingGains(hearingSliders(h).amplify, hearingSliders(h).balance),
  bTone: h.aTone,
  bAmbientNr: h.aAmbientNr,
  bConvBoost: h.aConvBoost,
});

const percent = (v: number) => `${Math.round(v * 100)}%`;
/** −1 to 1 around a neutral middle. */
const signed = (v: number) => `${v > 0 ? "+" : v < 0 ? "−" : ""}${Math.abs(Math.round(v * 100))}`;

const EARS = [
  { id: "a", titleKey: "extras.hearingEarA", gain: "aGain", tone: "aTone", noise: "aAmbientNr", voice: "aConvBoost" },
  { id: "b", titleKey: "extras.hearingEarB", gain: "bGain", tone: "bTone", noise: "bAmbientNr", voice: "bConvBoost" },
] as const;

/** Makes voices and quiet sounds around you louder (`C0 16`, `C0 72`, `C0 82`, `C0 0A`). */
export function HearingHelp({ session }: { session: HuilianSession }) {
  const { t } = useI18n();
  const studio = useSession();
  const { act, pending } = studio;
  const { hl, settings } = session;
  /** What the earbuds hold. Undefined while it is read, null when they have no hearing help. */
  const [held, setHeld] = useState<HuilianHearing | null | undefined>(undefined);
  const [bothIn, setBothIn] = useState<boolean | null>(null);
  const [split, setSplit] = useState(false);
  const heldRef = useRef(held);
  const [turn] = useState(oneAtATime);

  const read = useCallback(async () => {
    setHeld(undefined);
    const hearing = await hl.readHearing().catch(() => null);
    heldRef.current = hearing;
    setHeld(hearing);
    setBothIn(await hl.readBothInEar().catch(() => null));
  }, [hl]);
  useEffect(() => void read(), [read]);
  useEffect(
    () => hl.onEvent((ev) => ev.type === "inEarStatus" && setBothIn(ev.bothInEar)),
    [hl],
  );

  if (!held) {
    return (
      <div className="px-4 py-4 sm:px-[22px]">
        <NotThere value={held} onRetry={() => void read()} />
      </div>
    );
  }

  /** One record holds everything, so each change is laid over the last one that arrived. */
  const change = (patch: Partial<HuilianHearing>) =>
    turn(async () => {
      if (!heldRef.current) return;
      const next = { ...heldRef.current, ...patch };
      setMark("hearing", null);
      const told = await act("hlHearing", () => hl.writeHearing(next), { errorTitle: t("extras.hearingNotSaved") });
      if (told === undefined) return;
      heldRef.current = told ?? next;
      setHeld(heldRef.current);
      if (!told) setMark("hearing", "sent");
      else if (sameHearing(told, next)) setMark("hearing", "done");
      else refuse({ studio, t }, "hearing");
    });

  const busy = Boolean(pending.hlHearing);
  const onSwitch = (
    <>
      <SettingRow
        title={
          <span className="min-w-0">
            {t("controls2.hearing.title")}
            <DoneMark markKey="hearing" />
          </span>
        }
        help={t("extras.hearingDesc")}
        tech="0x16 · 0x72 · 0x82"
      >
        <Switch
          label={t("controls2.hearing.title")}
          checked={held.enable}
          pending={busy}
          onChange={(enable) => void change({ enable })}
        />
      </SettingRow>
      <SentNote markKey="hearing" />
    </>
  );
  if (!held.enable) return onSwitch;

  const differ = earsDiffer(held);
  const two = split || differ;
  const separate = (on: boolean) => {
    setSplit(on);
    if (!on && heldRef.current && earsDiffer(heldRef.current)) void change(asOne(heldRef.current));
  };
  const profile = sameCurve(held.aTune, held.bTune) ? hearingProfile(held.aTune) : null;
  const setProfile = (family: Family, strength: Strength) => {
    const curve = tuneOf(family, strength);
    void change({ aTune: [...curve], bTune: [...curve] });
  };
  const both = hearingSliders(held);
  const softLoud = [t("extras.hearingSofter"), t("extras.hearingLouder")] as const;
  const darkBright = [t("extras.hearingDarker"), t("extras.hearingBrighter")] as const;
  const offMax = [t("common.off"), t("extras.hearingMax")] as const;

  return (
    <>
      {onSwitch}
      {settings.noiseMode !== null && settings.noiseMode !== "transparency" && (
        <div className="notice notice-info mx-4 mb-3 flex-wrap items-center sm:mx-[22px]" role="status">
          <span className="min-w-0 flex-1 basis-48">{t("controls2.hearing.needsTransparency")}</span>
          <Button
            size="sm"
            variant="teal"
            loading={pending.hlNoise}
            onClick={() =>
              void huilianWriter({ studio, t })("hlNoise", { noiseMode: "transparency" }, (c) =>
                c.setNoiseMode("transparency"),
              )
            }
          >
            {t("extras.hearingSwitchTrans")}
          </Button>
        </div>
      )}
      {bothIn === false && (
        <div className="notice notice-info mx-4 mb-3 sm:mx-[22px]" role="status">
          <Ear size={16} className="mt-0.5 flex-none" />
          <span>{t("extras.hearingPutBothIn")}</span>
        </div>
      )}
      <SettingRow stack title={t("extras.hearingTuningProfile")}>
        <Segmented
          label={t("extras.hearingTuningProfile")}
          options={[
            { value: "Balanced", label: t("extras.hearingBalanced") },
            { value: "Volume", label: t("extras.hearingVocalRange") },
            { value: "Brightness", label: t("extras.hearingBrightness") },
          ]}
          value={profile?.family ?? null}
          pending={busy}
          onChange={(family: Family) => setProfile(family, profile?.strength ?? "Mid")}
        />
      </SettingRow>
      <SettingRow stack title={t("extras.hearingStrength")}>
        <Segmented
          label={t("extras.hearingStrength")}
          options={[
            { value: "Soft", label: t("extras.hearingSoft") },
            { value: "Mid", label: t("extras.hearingMid") },
            { value: "Strong", label: t("extras.hearingStrong") },
          ]}
          value={profile?.strength ?? null}
          pending={busy}
          onChange={(strength: Strength) => setProfile(profile?.family ?? "Balanced", strength)}
        />
      </SettingRow>
      <SettingRow
        title={t("extras.hearingSplitLr")}
        help={t(differ ? "controls2.hearing.separateOffHelp" : "controls2.hearing.separateHelp")}
      >
        <Switch label={t("extras.hearingSplitLr")} checked={two} pending={busy && two !== split} onChange={separate} />
      </SettingRow>
      {!two ? (
        <>
          <SettingRow stack title={t("extras.hearingAmplification")}>
            <DeviceSlider
              label={t("extras.hearingAmplification")}
              ends={softLoud}
              min={-1}
              max={1}
              step={0.05}
              stored={both.amplify}
              format={signed}
              write={(v) => change(hearingGains(v, hearingSliders(heldRef.current ?? held).balance))}
            />
          </SettingRow>
          <SettingRow stack title={t("extras.hearingBalance")}>
            <DeviceSlider
              label={t("extras.hearingBalance")}
              ends={[t("common.left"), t("common.right")]}
              min={-1}
              max={1}
              step={0.05}
              stored={both.balance}
              format={signed}
              write={(v) => change(hearingGains(hearingSliders(heldRef.current ?? held).amplify, v))}
            />
          </SettingRow>
          <SettingRow stack title={t("extras.hearingTone")}>
            <DeviceSlider
              label={t("extras.hearingTone")}
              ends={darkBright}
              min={-1}
              max={1}
              step={0.05}
              stored={held.aTone}
              format={signed}
              write={(v) => change({ aTone: v, bTone: v })}
            />
          </SettingRow>
          <SettingRow stack title={t("extras.hearingAmbientNr")}>
            <DeviceSlider
              label={t("extras.hearingAmbientNr")}
              ends={offMax}
              min={0}
              max={1}
              step={0.05}
              stored={held.aAmbientNr}
              format={percent}
              write={(v) => change({ aAmbientNr: v, bAmbientNr: v })}
            />
          </SettingRow>
          <SettingRow title={t("extras.hearingConvBoost")} help={t("extras.hearingConvBoostDesc")}>
            <Switch
              label={t("extras.hearingConvBoost")}
              checked={held.aConvBoost}
              pending={busy}
              onChange={(on) => void change({ aConvBoost: on, bConvBoost: on })}
            />
          </SettingRow>
        </>
      ) : (
        EARS.map((ear) => {
          const title = t(ear.titleKey);
          const named = (setting: string) => t("controls2.pair.namedAria", { side: title, setting });
          return (
            <SettingRow key={ear.id} stack title={title}>
              {(
                [
                  [t("extras.hearingAmplification"), softLoud, -1, ear.gain, signed],
                  [t("extras.hearingTone"), darkBright, -1, ear.tone, signed],
                  [t("extras.hearingAmbientNr"), offMax, 0, ear.noise, percent],
                ] as const
              ).map(([label, ends, min, field, format]) => (
                <div key={field}>
                  <div className="mb-1 text-[13px] text-ink-2">{label}</div>
                  <DeviceSlider
                    label={named(label)}
                    ends={ends}
                    min={min}
                    max={1}
                    step={0.05}
                    stored={held[field]}
                    format={format}
                    write={(v) => change({ [field]: v })}
                  />
                </div>
              ))}
              <div className="flex min-h-10 items-center justify-between gap-3 text-[13px] text-ink-2">
                {t("extras.hearingConvBoost")}
                <Switch
                  label={named(t("extras.hearingConvBoost"))}
                  checked={held[ear.voice]}
                  pending={busy}
                  onChange={(on) => void change({ [ear.voice]: on })}
                />
              </div>
            </SettingRow>
          );
        })
      )}
    </>
  );
}
