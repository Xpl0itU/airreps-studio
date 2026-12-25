import { Bluetooth } from "lucide-react";
import { useCallback, useEffect, useRef, type ReactNode } from "react";
import { ProgressBar, Subpage } from "../components/ui";
import { describeSession } from "../deviceView";
import { BuildList } from "../firmware/BuildList";
import { buildsForModel, modelName } from "../firmware/builds";
import { reportedVersion } from "../firmware/compatible";
import { FirmwareCopyPage } from "../firmware/FirmwareCopyPage";
import { useFlashers, type Flashers } from "../firmware/flashers";
import { GetReadyPage } from "../firmware/GetReadyPage";
import { InstalledPage } from "../firmware/InstalledPage";
import { rememberInstall } from "../firmware/installs";
import { MakerServerPage } from "../firmware/MakerServerPage";
import { MaxOverrideCard } from "../firmware/MaxOverrideCard";
import { ModelPicker } from "../firmware/ModelPicker";
import { OwnFilePage } from "../firmware/OwnFilePage";
import { judgeUpdate } from "../firmware/receipt";
import { clearRun, isReturn, markBack, useFlashRun, type FlashRun } from "../firmware/run";
import { StatusPage } from "../firmware/StatusPage";
import { useFirmwareStatus } from "../firmware/summary";
import { UpdateLayer } from "../firmware/UpdateLayer";
import { PausedUpdate, SecondEarbudNote } from "../firmware/UpdateNotes";
import { useI18n } from "../i18n";
import { detectHostOs } from "../lib/connectGuidance";
import { stableDeviceKey } from "../lib/deviceKey";
import { COMMUNITY_FIRMWARES, type CommunityFirmwareEntry } from "../lib/models";
import { useSession, type Session } from "../session";
import { useChimePlayer } from "../useChimePlayer";

/** Pages of this section, as in `?section=`. A model without earbuds is `m-` and its id. */
const MODEL_PAGE = "m-";

/** Nothing the earbuds report speaks against the update. */
const tookOver = (run: FlashRun, after: string) =>
  !["old", "other"].includes(
    judgeUpdate({ before: run.device.versionBefore, after, expected: run.result?.expected ?? null }),
  );

/** Notes what the earbuds report once they are back after an update. */
function useReturn(run: FlashRun | null, session: Session | null) {
  const { patchInfo, patchHlInfo } = useSession();
  useEffect(() => {
    if (!run) return;
    if (run.phase === "back" && session?.id !== run.after?.sessionId) {
      // The receipt stays when the connection drops, for example because a headset goes into its
      // case. It ends with the next earbuds, and before a second earbud, which has its own note.
      if (session || run.result?.nextSide) clearRun();
      return;
    }
    if (run.phase !== "restarting" || !session) return;
    if (!isReturn(run, session, describeSession(session).model?.id ?? null)) return;
    let version = reportedVersion(session);
    const { entryId } = run.build;
    const expected = run.result?.expected ?? null;
    if (session.kind === "demo") {
      // There is no demo of every build. Pretend it took, as real earbuds would. While one
      // earbud still waits for its turn, that one answers, with the old version.
      const pretend = { yfy: patchInfo, huilian: patchHlInfo, hr: null, bluetrum: null }[session.chipset];
      if (pretend && expected && !run.result?.nextSide) {
        pretend({ firmwareVersion: expected });
        version = expected;
      }
    } else if (entryId && version && !run.result?.nextSide && tookOver(run, version)) {
      rememberInstall(stableDeviceKey(session), { entryId, reported: version, at: Date.now() });
    }
    markBack(session.id, version);
  }, [run, session, patchInfo, patchHlInfo]);
}

/** Firmware cannot be sent from an iPhone or iPad. Say so before a version is chosen. */
function IosNotice() {
  const { t } = useI18n();
  if (detectHostOs() !== "ios") return null;
  return (
    <div className="notice notice-warn text-[13px]" role="status" data-ios-firmware-notice>
      <Bluetooth size={16} aria-hidden className="mt-0.5 flex-none" />
      <span>{t("firmware.gateBleIos")}</span>
    </div>
  );
}

function HeadsetPage({ tb, onReady }: { tb: Flashers["tb"]; onReady: () => void }) {
  const { fotaLock } = useSession();
  const { maxOverride: max, flasher } = tb;
  if (!max) return null;
  const { loading, problem } = flasher;
  return (
    <>
      <MaxOverrideCard
        target={max.target}
        current={max.current}
        locked={fotaLock}
        checking={max.checking}
        verdict={max.result}
        error={max.error ?? problem}
        optIn={max.optIn}
        onOptIn={max.setOptIn}
        downloading={loading !== null}
        onCheck={() => void max.check()}
        onDownload={async () => {
          if (await max.load()) onReady();
        }}
      />
      {loading?.percent != null && <ProgressBar percent={loading.percent} animated />}
    </>
  );
}

export function FirmwareTab() {
  const { t } = useI18n();
  const { session, section, setTab, goUp, fotaLock, toast } = useSession();
  const flashers = useFlashers();
  const status = useFirmwareStatus(session);
  const run = useFlashRun();
  const chimes = useChimePlayer(
    useCallback((body: string) => toast({ tone: "error", title: t("firmware.toastChimeFailed"), body }), [toast, t]),
  );
  useReturn(run, session);

  const { tb, hr, huilian, current } = flashers;
  const open = (page: string) => setTab("firmware", page);
  const ready = () => open("ready");
  const wanted = useRef<CommunityFirmwareEntry | null>(null);
  const choose = (build: CommunityFirmwareEntry) => {
    if (!current || fotaLock) return;
    wanted.current = build;
    void current.loadBuild(build);
    ready();
  };
  /** The other earbud needs the very same file. */
  const finishPair = () => {
    const { halfDone } = huilian;
    if (halfDone && huilian.flasher.chosen?.sha256 === halfDone.sha256) return ready();
    const build = COMMUNITY_FIRMWARES.find((b) => b.id === halfDone?.entryId);
    if (build) choose(build);
    else open("file");
  };

  const subpage = (page: { title: string; intro?: string; content: ReactNode }) => (
    <Subpage title={page.title} intro={page.intro} onBack={goUp} backLabel={t("tabs.firmware")}>
      {page.content}
    </Subpage>
  );

  const page = (): ReactNode => {
    if (!session || !status) {
      const model = section?.startsWith(MODEL_PAGE) ? section.slice(MODEL_PAGE.length) : null;
      const builds = model ? buildsForModel(model) : [];
      if (!model || builds.length === 0) return <ModelPicker onPick={(id) => open(MODEL_PAGE + id)} />;
      return subpage({
        title: modelName(model),
        intro: t("fw.models.look"),
        content: <BuildList builds={builds} chimes={chimes} />,
      });
    }
    switch (section) {
      case "ready":
        return <GetReadyPage flashers={flashers} onRetry={() => wanted.current && choose(wanted.current)} onBack={goUp} />;
      case "versions":
        if (status.builds.length === 0) break;
        return subpage({
          title: t("fw.row.others"),
          content: (
            <BuildList
              builds={status.builds}
              chimes={chimes}
              installedId={status.check?.result?.matchedEntry?.id ?? status.noted?.build.id ?? null}
              reported={status.reported}
              locked={fotaLock}
              onChoose={choose}
            />
          ),
        });
      case "server":
        if (!current?.maker) break;
        return subpage({
          title: t("fw.row.maker"),
          content: <MakerServerPage maker={current.maker} reported={status.reported} onReady={ready} />,
        });
      case "file":
        if (!current) break;
        return subpage({
          title: t("fw.row.file"),
          intro: t("fw.file.intro"),
          content: <OwnFilePage flasher={current} hr={hr} onReady={ready} />,
        });
      case "installed":
        return subpage({
          title: t("fw.row.check"),
          intro: t("fw.verify.intro"),
          content: <InstalledPage session={session} onChoose={choose} />,
        });
      case "headset":
        if (!tb.maxOverride) break;
        return subpage({ title: t("fw.row.headset"), content: <HeadsetPage tb={tb} onReady={ready} /> });
      case "copy":
        if (session.chipset !== "huilian") break;
        return subpage({
          title: t("fw.row.copy"),
          content: <FirmwareCopyPage session={session} table={huilian.liveTable} />,
        });
    }
    return (
      <StatusPage session={session} status={status} flashers={flashers} chimes={chimes} onChoose={choose} onOpen={open} />
    );
  };

  return (
    <>
      <IosNotice />
      <PausedUpdate />
      {huilian.halfDone && !run && section !== "ready" && (
        <SecondEarbudNote note={huilian.halfDone} locked={fotaLock} onFinish={finishPair} />
      )}
      {page()}
      {run?.open && (
        <UpdateLayer
          run={run}
          session={session}
          onAgain={ready}
          onAnyway={() => void huilian.installAnyway()}
          onNextEarbud={() => {
            clearRun();
            finishPair();
          }}
          onDevice={() => {
            clearRun();
            setTab("identity");
          }}
          onDone={() => {
            clearRun();
            setTab("firmware");
          }}
        />
      )}
    </>
  );
}
