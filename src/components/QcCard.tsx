import { useState } from "react";
import { TriangleAlert } from "lucide-react";
import { usePassedEverything } from "../device/checkup/store";
import { CARD_H, CARD_W, drawQcCard } from "../device/drawQcCard";
import { PictureCard } from "../device/PictureCard";
import { qcCardContent, qcCardText } from "../device/qcCardContent";
import { describeSession } from "../deviceView";
import { otherMissedAt, useInstalledCheck } from "../firmware/installedCheck";
import { earbudsTogether } from "../home/pair";
import { useI18n } from "../i18n";
import { useIdentityCheck } from "../identityCheckStore";
import type { Session } from "../session";
import { Card, SettingRow, Switch } from "./ui";

/** A picture of what the earbuds told, to post or to send. */
export function QcCard({ session }: { session: Session }) {
  const { t, locale } = useI18n();
  // Off every time the page opens: a full serial number can be copied by whoever sees it.
  const [showSerial, setShowSerial] = useState(false);
  const [when] = useState(() => new Date());

  const view = describeSession(session);
  const checked = usePassedEverything(session) ? t("qc.checkedFine") : null;
  const iphone = useIdentityCheck(session.id);
  const silentAt = Math.max(iphone && !iphone.partner ? iphone.checkedAt : 0, otherMissedAt(useInstalledCheck(session)));
  const together = earbudsTogether(session, view, silentAt);
  const content = qcCardContent(view, { showSerial, when, together, checked, locale }, t);
  return (
    <>
      <PictureCard
        text={qcCardText(content, t)}
        draw={() => drawQcCard(view, content, t("qc.checked"))}
        fileName={content.fileName}
        ratio={CARD_W / CARD_H}
      />

      {view.isDemo && (
        <div className="notice notice-warn">
          <TriangleAlert size={17} className="mt-0.5 flex-none" />
          <span>{t("qc.demoNotice")}</span>
        </div>
      )}

      {view.serial && (
        <Card bodyClassName="!p-0">
          <SettingRow title={t("qc.serialTitle")} help={t("qc.serialHelp")}>
            <Switch checked={showSerial} onChange={setShowSerial} label={t("qc.serialTitle")} />
          </SettingRow>
        </Card>
      )}
    </>
  );
}
