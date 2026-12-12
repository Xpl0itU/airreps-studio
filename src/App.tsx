import { useRef, type KeyboardEvent } from "react";
import {
  Boxes,
  CircleCheck,
  CircleX,
  FlaskConical,
  Fingerprint,
  HardDriveDownload,
  Info,
  SlidersHorizontal,
  SlidersVertical,
  TriangleAlert,
  X,
} from "lucide-react";
import {
  MAIN_TAB_IDS,
  SessionProvider,
  useSession,
  type TabId,
  type ToastTone,
} from "./session";
import { ConnectPanel } from "./components/ConnectPanel";
import { DeviceHero } from "./components/DeviceHero";
import { ModelsDrawer } from "./components/ModelsDrawer";
import { QcCardModal } from "./components/QcCard";
import { EmptyState, type IconType } from "./components/ui";
import { ControlsTab } from "./tabs/ControlsTab";
import { IdentityTab } from "./tabs/IdentityTab";
import { EqTab } from "./tabs/EqTab";
import { FirmwareTab } from "./tabs/FirmwareTab";
import { LabTab } from "./tabs/LabTab";
import { cx } from "./util";
import { BrandMark } from "./components/BrandMark";

const TABS: Record<
  TabId,
  { label: string; icon: IconType; needsDevice: boolean }
> = {
  controls: { label: "Controls", icon: SlidersHorizontal, needsDevice: true },
  eq: { label: "Equalizer", icon: SlidersVertical, needsDevice: false },
  identity: { label: "Identity", icon: Fingerprint, needsDevice: true },
  firmware: { label: "Firmware", icon: HardDriveDownload, needsDevice: false },
  lab: { label: "Advanced Lab", icon: FlaskConical, needsDevice: false },
};

/** Shared page gutter — wide enough that cards feel substantial on desktop. */
const SHELL = "mx-auto w-full max-w-[1320px] px-4 sm:px-6 lg:px-10";

function OfflineTools() {
  const { setTab, tab } = useSession();
  return (
    <nav aria-label="Studio tools" className="flex items-center gap-6">
      {(["eq", "firmware"] as const).map((id) => (
        <button
          key={id}
          type="button"
          className="cursor-pointer py-2 text-[14px] text-[#c5c6ca] hover:text-white aria-pressed:text-white"
          aria-pressed={tab === id}
          onClick={() => {
            setTab(id);
            requestAnimationFrame(() =>
              document.getElementById("studio-tools")?.scrollIntoView(),
            );
          }}
        >
          {TABS[id].label}
        </button>
      ))}
    </nav>
  );
}

function Header() {
  const { session, setModelsOpen, setTab, fotaLock } = useSession();
  return (
    <header className="sticky top-0 z-40 border-b border-line bg-canvas/75 backdrop-blur-xl">
      <div className={cx(SHELL, "flex h-16 items-center gap-3")}>
        <button
          type="button"
          className="brand-hover flex min-w-0 cursor-pointer items-center gap-2.5"
          disabled={fotaLock}
          onClick={() => {
            setTab("controls");
            window.scrollTo({ top: 0 });
          }}
          aria-label="AirReps Studio home"
        >
          <BrandMark
            size={36}
            className="drop-shadow-[0_4px_12px_rgba(236,100,93,0.28)]"
          />
          <span className="text-[16px] font-semibold tracking-[-0.035em] sm:text-[18px]">
            AirReps <span className="font-normal text-[#bababe]">Studio</span>
          </span>
        </button>
        <div className="flex-1" />
        {!session && (
          <div className="hidden items-center gap-6 sm:flex">
            <OfflineTools />
            <span className="h-4 w-px bg-line-strong" />
          </div>
        )}
        {session && (
          <span
            className={cx(
              "badge hidden sm:inline-flex",
              session.kind === "demo" || session.kind === "emulator"
                ? "badge-warn"
                : "badge-ok",
            )}
            aria-live="polite"
          >
            {session.kind === "emulator" ? (
              "Emulator · virtual device"
            ) : session.kind === "demo" ? (
              "Demo mode"
            ) : (
              <>
                <span className="dot dot-live" /> Connected ·{" "}
                {session.chipset === "huilian"
                  ? "Huilian"
                  : session.chipset === "hr"
                    ? "HR"
                    : "TigerBuilder"}
              </>
            )}
          </span>
        )}
        <button
          type="button"
          className="btn btn-ghost btn-sm"
          onClick={() => setModelsOpen(true)}
        >
          <Boxes size={15} />{" "}
          <span className="hidden sm:inline">Compatible models</span>
          <span className="sm:hidden">Models</span>
        </button>
      </div>
    </header>
  );
}

function TabBar() {
  const { tab, setTab, session, fotaLock } = useSession();
  const refs = useRef<Record<string, HTMLButtonElement | null>>({});
  const onKey = (e: KeyboardEvent) => {
    if (fotaLock) return;
    const i = MAIN_TAB_IDS.indexOf(tab);
    let next: number | null = null;
    if (e.key === "ArrowRight")
      next = (Math.max(i, 0) + 1) % MAIN_TAB_IDS.length;
    if (e.key === "ArrowLeft")
      next = (Math.max(i, 0) - 1 + MAIN_TAB_IDS.length) % MAIN_TAB_IDS.length;
    if (next !== null) {
      e.preventDefault();
      setTab(MAIN_TAB_IDS[next]);
      refs.current[MAIN_TAB_IDS[next]]?.focus();
    }
  };
  const inLab = tab === "lab";
  return (
    <div className="flex items-center gap-3">
      <nav
        role="tablist"
        aria-label="Sections"
        onKeyDown={onKey}
        className="no-scrollbar flex min-w-0 flex-1 gap-1 overflow-x-auto rounded-[16px] border border-line bg-surface/70 p-1 sm:flex-none"
      >
        {MAIN_TAB_IDS.map((id) => {
          const t = TABS[id];
          const Icon = t.icon;
          const locked = t.needsDevice && !session;
          const selected = tab === id;
          const frozen = fotaLock && id !== "firmware";
          return (
            <button
              key={id}
              ref={(el) => {
                refs.current[id] = el;
              }}
              type="button"
              role="tab"
              id={`tab-${id}`}
              aria-selected={selected}
              aria-controls={`panel-${id}`}
              tabIndex={selected || (inLab && id === "controls") ? 0 : -1}
              className={cx(
                "tab flex-1 justify-center !px-2 !text-[13px] sm:flex-none sm:!px-3.5 sm:!text-[14px]",
                locked && !selected && "opacity-60",
                frozen && "cursor-not-allowed !opacity-40",
              )}
              disabled={frozen}
              title={
                frozen
                  ? "Finish or cancel the firmware update first"
                  : undefined
              }
              onClick={() => setTab(id)}
            >
              <Icon size={16} className="hidden sm:block" />
              {t.label}
            </button>
          );
        })}
      </nav>
      <div className="hidden flex-1 sm:block" />
      <button
        type="button"
        disabled={fotaLock}
        aria-pressed={inLab}
        aria-label="Advanced Lab"
        title="Advanced Lab: firmware dumper, NVKEY inspector, packet console"
        onClick={() => setTab(inLab ? "controls" : "lab")}
        className={cx(
          "btn btn-sm flex-none",
          inLab
            ? "border border-teal/40 bg-teal/[0.12] text-[#9bd6e6]"
            : "btn-ghost text-ink-3 hover:text-ink-2",
        )}
      >
        <FlaskConical size={14} />
        <span className="hidden sm:inline">Advanced</span>
      </button>
    </div>
  );
}

function TabPanel() {
  const { tab, session } = useSession();
  const t = TABS[tab];
  let content;
  if (t.needsDevice && !session) {
    content = (
      <EmptyState
        icon={t.icon}
        title={`${t.label} needs your earbuds`}
        body="Connect your earbuds above to unlock live controls. Equalizer and Firmware work without a connection."
      />
    );
  } else {
    content =
      tab === "controls" ? (
        <ControlsTab />
      ) : tab === "identity" ? (
        <IdentityTab />
      ) : tab === "eq" ? (
        <EqTab />
      ) : tab === "firmware" ? (
        <FirmwareTab />
      ) : (
        <LabTab />
      );
  }
  return (
    <div
      role="tabpanel"
      id={`panel-${tab}`}
      aria-labelledby={tab === "lab" ? undefined : `tab-${tab}`}
      aria-label={tab === "lab" ? "Advanced Lab" : undefined}
      key={tab}
    >
      {content}
    </div>
  );
}

const TOAST_ICON: Record<ToastTone, { icon: IconType; cls: string }> = {
  success: { icon: CircleCheck, cls: "text-ok" },
  error: { icon: CircleX, cls: "text-bad" },
  warning: { icon: TriangleAlert, cls: "text-warn" },
  info: { icon: Info, cls: "text-teal" },
};

function Toasts() {
  const { toasts, dismissToast } = useSession();
  return (
    <div
      className="pointer-events-none fixed inset-x-0 bottom-0 z-[60] flex flex-col items-center gap-2 p-4 sm:items-end sm:p-6"
      aria-live="polite"
    >
      {toasts.map((t) => {
        const { icon: Icon, cls } = TOAST_ICON[t.tone];
        return (
          <div
            key={t.id}
            role={t.tone === "error" ? "alert" : "status"}
            className="card rise pointer-events-auto flex w-full max-w-[380px] items-start gap-3 !rounded-2xl px-4 py-3 !shadow-[0_18px_40px_-12px_rgba(0,0,0,0.8)]"
          >
            <Icon size={18} className={cx("mt-px flex-none", cls)} />
            <div className="min-w-0 flex-1">
              <div className="text-[13.5px] font-medium">{t.title}</div>
              {t.body && (
                <div className="mt-0.5 text-[12.5px] leading-snug text-ink-3">
                  {t.body}
                </div>
              )}
            </div>
            <button
              type="button"
              className="icon-btn !size-6"
              aria-label="Dismiss"
              onClick={() => dismissToast(t.id)}
            >
              <X size={13} />
            </button>
          </div>
        );
      })}
    </div>
  );
}

function Shell() {
  const { session, setTab, tab, fotaLock } = useSession();
  const home = !session && tab === "controls";
  return (
    <>
      <Header />
      <div className="overflow-x-clip">
        <main
          className={cx(
            SHELL,
            "grid grid-cols-1 gap-6 pb-12",
            session && "pt-6 sm:pt-8",
          )}
        >
          {session ? <DeviceHero /> : <ConnectPanel />}
          {home ? (
            <div className="sm:hidden">
              <OfflineTools />
            </div>
          ) : (
            <div
              id="studio-tools"
              className="grid min-w-0 scroll-mt-20 grid-cols-1 gap-6"
            >
              <TabBar />
              <TabPanel />
            </div>
          )}
        </main>
      </div>
      <footer
        className={cx(SHELL, "pb-10 text-[12px] leading-relaxed text-ink-3")}
      >
        <div className="divider mb-5" />
        <div className="flex flex-wrap items-center justify-between gap-3">
          <span>
            AirReps Studio · built by the AirReps community. Not affiliated with
            Apple, Airoha, FlyCC, StarFun or BullSuper.
          </span>
          <div className="flex items-center gap-4">
            <button
              type="button"
              disabled={fotaLock}
              onClick={() => {
                setTab("lab");
                requestAnimationFrame(() =>
                  document.getElementById("studio-tools")?.scrollIntoView(),
                );
              }}
              className="inline-flex items-center gap-1.5 text-ink-2 hover:text-ink disabled:cursor-not-allowed disabled:opacity-40"
            >
              <FlaskConical size={12} /> Advanced Lab
            </button>
            <a
              href="https://github.com/airpodsreplicas/airreps-studio"
              target="_blank"
              rel="noreferrer"
              className="text-ink-2 hover:text-ink"
            >
              Source on GitHub
            </a>
          </div>
        </div>
      </footer>
      <ModelsDrawer />
      <QcCardModal />
      <Toasts />
    </>
  );
}

export default function App() {
  return (
    <SessionProvider>
      <Shell />
    </SessionProvider>
  );
}
