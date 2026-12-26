import { useState } from "react";
import { RangeSlider, Spinner } from "../components/ui";
import { useI18n } from "../i18n";
import { useSession, type HuilianSession } from "../session";
import { formatDb } from "../util";
import { hasCustomEq } from "./earbudSounds";
import { setHuilianLevel } from "./send";
import { HuilianEffectPicker, HuilianEqPresetPicker } from "./Styles";
import type { Sound } from "./useSound";

const equalizerOf = ({ state }: Sound) => (state.huilian && state.huilian !== "reading" ? state.huilian : null);

/** How loud the owner's curve plays. The earbuds keep it next to the curve. */
export function HuilianLevel({ sound }: { sound: Sound }) {
  const { t } = useI18n();
  const { act } = useSession();
  const [moving, setMoving] = useState<number | null>(null);
  const eq = equalizerOf(sound);
  if (!eq?.caps?.supportsPreGain) return null;
  const shown = moving ?? eq.preGainDb;
  const value = t("sound.db", { value: formatDb(shown) });
  return (
    <div className="mt-3 border-t border-line pt-3">
      <div className="flex items-baseline justify-between gap-3 text-[14px]">
        <span className="min-w-0">{t("sound.level")}</span>
        <span className="flex-none font-mono text-[13px] whitespace-nowrap tabular-nums">{value}</span>
      </div>
      <div className="flex min-h-11 items-center">
        <RangeSlider
          label={t("sound.level")}
          valueText={value}
          min={-12}
          max={12}
          step={0.5}
          value={shown}
          onChange={setMoving}
          onCommit={(db) =>
            void act("hlLevel", (s) => setHuilianLevel(s as HuilianSession, db), { errorTitle: t("sound.tryFailed") }).then(() =>
              setMoving(null),
            )
          }
        />
      </div>
      <p className="text-[12.5px] leading-snug text-ink-3">{t("sound.levelHelp")}</p>
    </div>
  );
}

/** The maker's presets and effects on Huilian earbuds. They lead the page without a custom EQ. */
export function HuilianSoundCard({ sound, session }: { sound: Sound; session: HuilianSession }) {
  const { t } = useI18n();
  const eq = equalizerOf(sound);
  return (
    <section className="card rise grid gap-3 px-4 pt-4 pb-5 sm:px-6 sm:pt-5" aria-labelledby="huilian-sounds">
      <h2 id="huilian-sounds" className="text-[16px] font-semibold tracking-[-0.015em]">
        {t("sound.stylesTitle")}
      </h2>
      {!eq && <Spinner size={18} className="text-ink-3" />}
      {eq?.presets && (
        <HuilianEqPresetPicker
          presets={eq.presets}
          allowCustom={hasCustomEq(eq)}
          pending={sound.choosing}
          onChoose={sound.chooseStyle}
        />
      )}
      {eq && !eq.presets && <p className="text-[13px] leading-snug text-ink-3">{t("sound.stylesUnread")}</p>}
      <h3 className="mt-2 text-[14px] font-medium">{t("sound.effects")}</h3>
      <HuilianEffectPicker session={session} />
    </section>
  );
}
