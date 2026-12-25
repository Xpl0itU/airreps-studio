import { Button } from "../components/ui";
import { useI18n } from "../i18n";

/** Two connections and "switches by itself" with one press. */
export function SwitchSetup({ busy, onSetUp }: { busy: boolean; onSetUp: () => void }) {
  const { t } = useI18n();
  return (
    <div className="flex flex-wrap items-center gap-x-4 gap-y-2.5 rounded-2xl border border-teal/25 bg-teal/[0.06] px-4 py-3">
      <p className="min-w-0 flex-1 basis-52 text-[13px] leading-snug text-ink-2">{t("controls.switchingSetupDesc")}</p>
      <Button size="sm" variant="teal" loading={busy} onClick={onSetUp}>
        {t("controls.setUpSwitching")}
      </Button>
    </div>
  );
}
