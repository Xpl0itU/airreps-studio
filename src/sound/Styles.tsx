import { useI18n } from "../i18n";
import { HR_EQ_CUSTOM_ID, HR_EQ_PRESETS } from "../lib/hr";
import { HUILIAN_AUDIO_PRESETS, HUILIAN_EQ_CUSTOM_ID, type HuilianEqPresets } from "../lib/huilian";
import { useSession, type HrSession, type HuilianSession } from "../session";
import { Select } from "../components/ui";
import { ChoiceGrid } from "./ChoiceGrid";
import { styleTitle } from "./titles";

/** The six sound styles of HR earbuds. */
export function HrEqPresetPicker({ session }: { session: HrSession }) {
  const { act, pending, patchHrSettings } = useSession();
  const { t } = useI18n();
  const { eqPreset } = session.settings;
  const options = HR_EQ_PRESETS.map(({ id }) => ({ value: id as number, label: styleTitle(t, "hr", id) }));
  const choose = async (id: number) => {
    const ok = await act("hrEq", async (s) => {
      await (s as HrSession).hr.setEqPreset(id);
      return true;
    }, { errorTitle: t("sound.chooseFailed") });
    if (ok) patchHrSettings({ eqPreset: id });
  };
  return (
    <>
      <ChoiceGrid label={t("sound.styles")} options={options} value={eqPreset} pending={pending.hrEq} onChange={(id) => void choose(id)} />
      {eqPreset === HR_EQ_CUSTOM_ID && <p className="mt-2 text-[12.5px] text-ink-3">{t("sound.hrOwnPlaying")}</p>}
    </>
  );
}

/**
 * The equalizer presets of Huilian earbuds. "Custom" is only offered where they take a curve
 * of the owner's.
 */
export function HuilianEqPresetPicker({
  presets,
  allowCustom,
  pending,
  onChoose,
}: {
  presets: HuilianEqPresets;
  allowCustom: boolean;
  pending: boolean;
  onChoose: (id: number) => void;
}) {
  const { t } = useI18n();
  const options = presets.ids
    .filter((id) => allowCustom || id !== HUILIAN_EQ_CUSTOM_ID || id === presets.current)
    .map((id) => ({ value: id, label: styleTitle(t, "huilian", id) }));
  const shared = { label: t("sound.styles"), options, value: presets.current, pending, onChange: onChoose };
  // Next to an editor of the owner's own they take one line, without one they are the page.
  return allowCustom ? <Select {...shared} /> : <ChoiceGrid {...shared} />;
}

/** The four surround effects of Huilian earbuds, next to the equalizer. */
export function HuilianEffectPicker({ session }: { session: HuilianSession }) {
  const { act, pending, patchHlSettings } = useSession();
  const { t } = useI18n();
  const options = HUILIAN_AUDIO_PRESETS.map(({ code }) => ({ value: code as number, label: t(`sound.effect.${code}`) }));
  const choose = async (code: number) => {
    const ok = await act("hlAudioPreset", async (s) => {
      await (s as HuilianSession).hl.setAudioPreset(code);
      return true;
    }, { errorTitle: t("sound.chooseFailed") });
    if (ok) patchHlSettings({ audioPreset: code });
  };
  return (
    <ChoiceGrid
      label={t("sound.effects")}
      options={options}
      value={session.settings.audioPreset}
      pending={pending.hlAudioPreset}
      onChange={(code) => void choose(code)}
    />
  );
}
