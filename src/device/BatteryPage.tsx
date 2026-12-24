import { RefreshCw, Stethoscope } from "lucide-react";
import { BatteryHistoryPanel } from "../components/BatteryHistory";
import { Button, Card, ListCard, ListRow } from "../components/ui";
import { useI18n } from "../i18n";
import { useSession, type Session } from "../session";
import { useNow, useSessionBattery } from "./battery";

export function BatteryPage({ session }: { session: Session }) {
  const { setTab, refreshBattery, pending, fotaLock } = useSession();
  const { t } = useI18n();
  const now = useNow();
  const { points, clear, estimate, charging } = useSessionBattery(session);
  return (
    <>
      <Card>
        <BatteryHistoryPanel points={points} estimate={estimate} charging={charging} onClear={clear} now={now} />
        <Button
          className="mt-4 max-sm:w-full"
          icon={RefreshCw}
          loading={pending.battery}
          disabled={fotaLock}
          onClick={() => void refreshBattery()}
        >
          {t("device.battery.refresh")}
        </Button>
      </Card>
      <ListCard>
        <ListRow
          icon={Stethoscope}
          title={t("device.battery.checkTitle")}
          sub={t("device.battery.checkSub")}
          onClick={() => setTab("identity", "check")}
        />
      </ListCard>
    </>
  );
}
