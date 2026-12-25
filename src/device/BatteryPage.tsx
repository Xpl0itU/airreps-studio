import { RefreshCw, Stethoscope } from "lucide-react";
import { BatteryHistoryPanel } from "../components/BatteryHistory";
import { Button, Card, ListCard, ListRow } from "../components/ui";
import { useI18n } from "../i18n";
import { useSession, type Session } from "../session";
import { useNow, type SessionBattery } from "./battery";
import { useStartCheckup } from "./checkup/CheckupPage";
import { useCheckup, useCheckupState } from "./checkup/store";

export function BatteryPage({ session, battery }: { session: Session; battery: SessionBattery }) {
  const { setTab, refreshBattery, pending, fotaLock } = useSession();
  const { t } = useI18n();
  const now = useNow();
  const { points, clear, estimate, charging } = battery;
  const start = useStartCheckup(session, points);
  const open = useCheckupState(session);
  const verdict = useCheckup(session);
  const checkBattery = () => {
    // Its steps take a night of charging, so an unfinished one goes on where it was left.
    if (open?.problem !== "battery" || verdict) void start("battery");
    setTab("identity", "check");
  };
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
          disabled={fotaLock}
          onClick={checkBattery}
        />
      </ListCard>
    </>
  );
}
