import { useState } from "react";
import { RangeSlider, Spinner } from "../components/ui";
import { useI18n } from "../i18n";
import { useSession, type HuilianSession } from "../session";
import { formatDb } from "../util";
import { hasCustomEq } from "./earbudSounds";
import { setHuilianLevel } from "./send";
import { HuilianEffectPicker, HuilianEqPresetPicker } from "./Styles";
import type { Sound } from "./useSound";

/** The maker's presets and effects on Huilian earbuds. They lead the page without a custom EQ. */
export function HuilianSoundCard({ sound, session }: { sound: Sound; session: HuilianSession }) {
  const { t } = useI18n();
  const { act } = useSession();
  const { huilian } = sound.state;
  const eq = huilian && huilian !== "reading" ? huilian : null;
  const [level, setLevel] = useState<number | null>(null);
  const shown = level ?? eq?.preGainDb ?? 0;
  const custom = eq !== null && hasCustomEq(eq);
  return (
    <section className="card rise grid gap-3 px-4 pt-4 pb-5 sm:px-6 sm:pt-5" aria-labelledby="huilian-sounds">
      <h2 id="huilian-sounds" className="text-[16px] font-semibold tracking-[-0.015em]">
        {t("sound.stylesTitle")}
      </h2>
      {!eq && <Spinner size={18} className="text-ink-3" />}
      {eq?.presets && (
        <HuilianEqPresetPicker
          presets={eq.presets}
          allowCustom={custom}
          pending={sound.choosing}
          onChoose={sound.chooseStyle}
        />
      )}
      {eq && !eq.presets && <p className="text-[13px] leading-snug text-ink-3">{t("sound.stylesUnread")}</p>}
      {custom && eq.caps?.supportsPreGain && (
        <div className="flex min-h-11 items-center gap-3 text-[13.5px]">
          <span className="flex-none">{t("sound.level")}</span>
          <RangeSlider
            label={t("sound.level")}
            valueText={t("sound.db", { value: formatDb(shown) })}
            min={-12}
            max={12}
            step={0.5}
            value={shown}
            onChange={setLevel}
            onCommit={(db) =>
              void act("hlLevel", (s) => setHuilianLevel(s as HuilianSession, db), { errorTitle: t("sound.tryFailed") }).then(() =>
                setLevel(null),
              )
            }
          />
          <span className="w-11 flex-none text-end font-mono tabular-nums">{formatDb(shown)}</span>
        </div>
      )}
      <h3 className="mt-2 text-[14px] font-medium">{t("sound.effects")}</h3>
      <HuilianEffectPicker session={session} />
    </section>
  );
}
