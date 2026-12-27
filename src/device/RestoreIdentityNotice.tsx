import { useState } from "react";
import { History } from "lucide-react";
import { Button } from "../components/ui";
import { useI18n } from "../i18n";
import { SamePairQuestion } from "../components/SamePairQuestion";
import { identityDrift, loadIdentity, notThisIdentity } from "../lib/identityGuard";
import { useSession, type YfySession } from "../session";
import { useNameWriter, useSerialWriter } from "./identityWrites";

/** After an update that reset the name or the serial number: puts the old ones back. */
export function RestoreIdentityNotice({
  session,
  storedName,
  onStoredName,
}: {
  session: YfySession;
  storedName: string | null;
  onStoredName: (name: string) => void;
}) {
  const { pending, fotaLock } = useSession();
  const { t } = useI18n();
  const writeName = useNameWriter(onStoredName);
  const writeSerial = useSerialWriter();
  const [before, setBefore] = useState(() => loadIdentity(session));
  const drift = identityDrift(before, storedName, session.info.serial ?? null);
  if (!drift) return null;

  const finish = (result: "restored" | "kept") => {
    before?.finish(result);
    setBefore(null);
  };
  const restore = async () => {
    if (drift.name && !(await writeName(session, drift.name))) return;
    if (drift.serial && !(await writeSerial(drift.serial, t("identity.serialRestoreFailed")))) return;
    finish("restored");
  };

  if (before && !before.samePair) {
    return (
      <SamePairQuestion
        name={drift.name}
        serial={drift.serial}
        onAnswer={(same) => {
          if (!same) notThisIdentity(session);
          setBefore(same ? { ...before, samePair: true } : null);
        }}
      />
    );
  }

  return (
    <div className="notice notice-warn">
      <History size={17} className="mt-0.5 flex-none" />
      <div className="min-w-0 flex-1">
        {/* A record of Studio 1 names no model, and nobody noted what that update reset. */}
        <div className="font-medium">{t(before?.project ? "identity.driftNotice" : "identity.savedNotice")}</div>
        <div className="mt-1 grid gap-0.5 [overflow-wrap:anywhere]">
          {drift.name && <span>{t("identity.driftName", { name: drift.name })}</span>}
          {drift.serial && <span>{t("identity.driftSerial", { serial: drift.serial })}</span>}
        </div>
        <div className="mt-3 flex flex-wrap gap-2">
          <Button
            size="sm"
            variant="primary"
            loading={Boolean(pending.name || pending.serial)}
            disabled={fotaLock}
            onClick={() => void restore()}
          >
            {t("identity.putBack")}
          </Button>
          <Button size="sm" variant="ghost" onClick={() => finish("kept")}>
            {t("identity.keepNew")}
          </Button>
        </div>
      </div>
    </div>
  );
}
