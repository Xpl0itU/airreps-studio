import { AudioLines } from "lucide-react";
import { asHr, useSession } from "../session";
import { HR_EQ_CUSTOM_ID, HR_EQ_PRESETS } from "../lib/hr";
import { Card, Select } from "./ui";
import { useI18n } from "../i18n";

/** The sounds built into HR earbuds (`AT+CH=0..5`). */
export function HrEqPresetPicker({ className }: { className?: string }) {
  const { session, act, patchHrSettings, pending, toast } = useSession();
  const { t } = useI18n();
  if (session?.chipset !== "hr") return null;
  const { eqPreset } = session.settings;
  const presets = HR_EQ_PRESETS.map((p) => ({ value: p.id as number, label: p.label as string }));
  const options =
    eqPreset === HR_EQ_CUSTOM_ID ? [{ value: HR_EQ_CUSTOM_ID, label: t("controls2.builtInSoundCustom") }, ...presets] : presets;

  const pick = async (id: number) => {
    if (id === HR_EQ_CUSTOM_ID) return;
    const answer = await act("hrEq", (s) => asHr(s).hr.setEqPreset(id), {
      errorTitle: t("controls.hrUpdateFailed"),
    });
    if (answer === undefined) return;
    const now = answer?.eqPreset ?? id;
    patchHrSettings({ eqPreset: now });
    if (!answer) toast({ tone: "info", title: t("controls2.mark.sent") });
    else if (now !== id) toast({ tone: "warning", title: t("controls2.kept"), body: t("controls2.keptBody") });
    else toast({ tone: "success", title: t("extras.hrEqSet", { name: HR_EQ_PRESETS[id]?.label ?? String(id) }) });
  };

  return (
    <Card className={className} icon={AudioLines} tech="AT+CH" title={t("eq.builtInEqPreset")}>
      {eqPreset === null ? (
        <p className="text-[14px] text-ink-3">{t("common.notReported")}</p>
      ) : (
        <Select
          label={t("eq.builtInEqPreset")}
          value={eqPreset}
          options={options}
          pending={pending.hrEq}
          onChange={(id) => void pick(id)}
        />
      )}
    </Card>
  );
}
