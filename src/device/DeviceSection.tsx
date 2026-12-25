import { FlaskConical, Power } from "lucide-react";
import { useFormatDuration } from "../components/BatteryHistory";
import { IPhoneIdentityCard, iphoneRowState } from "../components/IPhoneIdentityCard";
import { QcCard } from "../components/QcCard";
import { SettingsBackupCard } from "../components/SettingsBackupCard";
import { ListCard, ListRow, Subpage } from "../components/ui";
import { describeSession } from "../deviceView";
import { useI18n } from "../i18n";
import { useIdentityCheck } from "../identityCheckStore";
import { ReportThisButton } from "../report/ReportDialog";
import { useSession, type Session } from "../session";
import { useMediaQuery } from "../useMediaQuery";
import { useSessionBattery } from "./battery";
import { BatteryPage } from "./BatteryPage";
import { CheckupPage } from "./checkup/CheckupPage";
import { useCheckup, useCheckupState } from "./checkup/store";
import { DetailsPage } from "./DetailsPage";
import { useStoredName } from "./identityWrites";
import { isUnknownModel, modelLabel } from "./modelLabel";
import { NamePage } from "./NamePage";
import { DEVICE_PAGES, devicePageGroups, iphoneCheckProject, readDevicePage, type DevicePageId } from "./pages";
import { PairArt } from "./PairArt";
import { MAKER_KEYS } from "./qcCardContent";
import { RestoreIdentityNotice } from "./RestoreIdentityNotice";
import { SerialPage } from "./SerialPage";
import { SupportsPage } from "./SupportsPage";

/** Phones show the list, then one page. From 1024 px both stand side by side. */
export function DeviceSection({ session }: { session: Session }) {
  const { section, goUp } = useSession();
  const { t } = useI18n();
  const wide = useMediaQuery("(min-width: 1024px)");
  const [name, setName] = useStoredName(session);
  const chosen = readDevicePage(session, section);
  const page = chosen ?? (wide ? devicePageGroups(session)[0][0] : null);

  const restore = session.chipset === "yfy" && (
    <RestoreIdentityNotice session={session} storedName={name} onStoredName={setName} />
  );
  const content = page && (
    <Subpage
      key={page}
      title={t(DEVICE_PAGES[page].title)}
      intro={DEVICE_PAGES[page].intro && t(DEVICE_PAGES[page].intro)}
      onBack={wide ? undefined : goUp}
    >
      {(page === "name" || page === "serial") && restore}
      <PageContent page={page} session={session} name={name} onName={setName} />
    </Subpage>
  );
  if (!wide && content) return content;

  const list = (
    <div className="grid min-w-0 gap-3 sm:gap-4">
      <DeviceHeader session={session} />
      {!wide && restore}
      <PageList session={session} name={name} current={wide ? page : null} />
    </div>
  );
  if (!wide) return list;
  return (
    <div className="grid grid-cols-[minmax(300px,360px)_minmax(0,720px)] items-start gap-8">
      {/* Only where the whole list fits: a pinned list that is cut off could not be scrolled. */}
      <div className="top-24 [@media(min-height:1120px)]:sticky">{list}</div>
      {content}
    </div>
  );
}

function DeviceHeader({ session }: { session: Session }) {
  const { t } = useI18n();
  const view = describeSession(session);
  const unknown = isUnknownModel(view);
  return (
    <section className="card flex items-center gap-4 p-4 sm:gap-5 sm:p-5">
      <span className="grid w-[112px] flex-none place-items-center">
        <PairArt view={view} height={78} />
      </span>
      <div className="min-w-0 flex-1">
        <h1 className="text-[17px] leading-snug font-semibold tracking-[-0.02em] text-balance">{modelLabel(view, t)}</h1>
        <p className="mt-0.5 text-[13px] leading-snug text-ink-3">{t(MAKER_KEYS[session.chipset])}</p>
        {unknown && (
          <div className="mt-2.5 grid justify-items-start gap-2">
            <p className="text-[13px] leading-snug text-ink-2">{t("device.new")}</p>
            <ReportThisButton
              source="unknown-model"
              category="other"
              message={view.unrecognizedModelCode ?? view.modelNumber ?? ""}
              variant="link"
            />
          </div>
        )}
      </div>
    </section>
  );
}

function PageList({ session, name, current }: { session: Session; name: string | null; current: DevicePageId | null }) {
  const { setTab, disconnect, fotaLock } = useSession();
  const { t } = useI18n();
  const identityCheck = useIdentityCheck(session.id);
  const checkup = useCheckupState(session);
  const verdict = useCheckup(session);
  const { estimate, charging } = useSessionBattery(session);
  const duration = useFormatDuration();
  /** What is worth seeing before the page is opened. */
  const state: Partial<Record<DevicePageId, string>> = {
    name: name ?? undefined,
    iphone: iphoneRowState(session, identityCheck, t),
    check: checkup && !verdict ? t("device.check.open") : undefined,
  };
  /** The time left says more than what the page is about, as soon as it is known. */
  const left = estimate && !charging ? t("battHist.left", { time: duration(estimate.hoursLeft) }) : null;
  return (
    <nav aria-label={t("device.listAria")} className="grid gap-3 sm:gap-4">
      {devicePageGroups(session).map((group) => (
        <ListCard key={group[0]}>
          {group.map((id) => (
            <ListRow
              key={id}
              icon={DEVICE_PAGES[id].icon}
              title={t(DEVICE_PAGES[id].title)}
              sub={(id === "battery" && left) || t(DEVICE_PAGES[id].sub)}
              value={state[id]}
              current={id === current}
              disabled={fotaLock}
              onClick={() => setTab("identity", id)}
            />
          ))}
        </ListCard>
      ))}
      <ListCard>
        <ListRow
          icon={FlaskConical}
          title={t("tabs.lab")}
          sub={t("device.lab.sub")}
          disabled={fotaLock}
          onClick={() => setTab("lab")}
        />
        <ListRow
          icon={Power}
          title={t(session.kind === "demo" ? "header.leaveDemo" : "header.disconnect")}
          disabled={fotaLock}
          trailing={false}
          onClick={() => void disconnect()}
        />
      </ListCard>
    </nav>
  );
}

function PageContent({
  page,
  session,
  name,
  onName,
}: {
  page: DevicePageId;
  session: Session;
  name: string | null;
  onName: (name: string) => void;
}) {
  switch (page) {
    case "name":
      return <NamePage session={session} stored={name} onStored={onName} />;
    case "serial":
      return <SerialPage session={session} />;
    case "iphone": {
      const project = iphoneCheckProject(session);
      return session.chipset === "yfy" && project ? <IPhoneIdentityCard session={session} project={project} /> : null;
    }
    case "check":
      return <CheckupPage session={session} />;
    case "backup":
      return <SettingsBackupCard />;
    case "battery":
      return <BatteryPage session={session} />;
    case "card":
      return <QcCard session={session} />;
    case "supports":
      return <SupportsPage session={session} />;
    case "details":
      return <DetailsPage session={session} />;
  }
}
