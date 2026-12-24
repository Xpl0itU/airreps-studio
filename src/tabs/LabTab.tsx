import { Subpage } from "../components/ui";
import { FirmwareDumper } from "../device/lab/FirmwareDumper";
import { NvkeyInspector } from "../device/lab/NvkeyInspector";
import { PacketConsole } from "../device/lab/PacketConsole";
import { useI18n } from "../i18n";
import { useSession } from "../session";

/** For modders. Protocol names, keys and addresses are the point here, so they are always shown. */
export function LabTab() {
  const { setTab } = useSession();
  const { t } = useI18n();
  return (
    <Subpage
      title={t("lab.title")}
      intro={t("lab.subtitle")}
      onBack={() => setTab("identity")}
      backLabel={t("tabs.device")}
    >
      <div className="grid grid-cols-1 items-start gap-3 sm:gap-5 xl:grid-cols-2">
        <FirmwareDumper />
        <NvkeyInspector />
      </div>
      <PacketConsole />
    </Subpage>
  );
}
