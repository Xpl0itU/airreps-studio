import { useEffect, useRef, useState } from "react";
import { Bookmark, Ear, Headphones, RefreshCw, Share2, Sparkles, TriangleAlert } from "lucide-react";
import { Button, ListCard, ListRow } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";
import { CurveCard } from "../sound/CurveCard";
import { Flow, QuestionDialog } from "../sound/dialogs";
import { draftBands, loadSound } from "../sound/draft";
import { EarbudSoundList } from "../sound/EarbudSoundList";
import { FindMySound } from "../sound/FindMySound";
import { HearingTest } from "../sound/HearingTest";
import { HuilianSoundCard } from "../sound/HuilianSoundCard";
import { IncomingSound } from "../sound/IncomingSound";
import { useMySounds } from "../sound/library";
import { stopMusic } from "../sound/music";
import { PresetStrip } from "../sound/PresetStrip";
import { ShareSheet } from "../sound/ShareSheet";
import { SoundBar } from "../sound/SoundBar";
import { SoundsSheet } from "../sound/SoundsSheet";
import { HrEqPresetPicker } from "../sound/Styles";
import { styleTitle } from "../sound/titles";
import { useSound, type Sound } from "../sound/useSound";
import { useSession } from "../session";

type Panel = "sounds" | "share" | "find" | "hearing";

export function EqTab() {
  const { t } = useI18n();
  const { setTab } = useSession();
  const sound = useSound();
  const { reach, session, draft, own, title, madeOn, tuning } = sound;
  const [panel, setPanel] = useState<Panel | null>(null);
  /** With earbuds that only have styles, the editor is one more tap away. */
  const [editing, setEditing] = useState(false);
  const opener = useRef<HTMLButtonElement>(null);
  const editorTitle = useRef<HTMLHeadingElement>(null);
  const wasEditing = useRef(false);
  useEffect(() => {
    if (editing === wasEditing.current) return;
    wasEditing.current = editing;
    // The button that was used is gone, so the keyboard goes on from what took its place.
    if (!editing) return opener.current?.focus();
    editorTitle.current?.focus({ preventScroll: true });
    editorTitle.current?.scrollIntoView({ block: "start" });
  }, [editing]);
  const [listTitle, setListTitle] = useState<MessageKey>("sound.allSounds");
  const mine = useMySounds();
  useEffect(() => {
    // Two pieces of music at once help nobody.
    if (panel) stopMusic();
  }, [panel]);

  const onTop = draft.onTop && own !== null;
  const openList = (title: MessageKey) => {
    setListTitle(title);
    setPanel("sounds");
  };
  const openMine = () => openList("sound.mySounds");
  const close = () => setPanel(null);
  const toTop = () => window.scrollTo({ top: 0, behavior: "smooth" });

  const heading = (
    <h1 tabIndex={-1} className="sr-only">
      {t("tabs.sound")}
    </h1>
  );
  if (reach === "checking") {
    return (
      <>
        {heading}
        <div className="skeleton card h-72" role="status" aria-label={t("sound.state.checking")} />
      </>
    );
  }

  const styles = reach === "styles" && session && (
    <section className="grid gap-3 sm:gap-5" aria-label={t("sound.stylesTitle")}>
      {session.chipset === "huilian" ? (
        <HuilianSoundCard sound={sound} session={session} />
      ) : (
        session.chipset === "hr" && (
          <div className="card rise px-4 pt-4 pb-5 sm:px-6 sm:pt-5">
            <h2 className="mb-3 text-[16px] font-semibold tracking-[-0.015em]">{t("sound.stylesTitle")}</h2>
            <HrEqPresetPicker session={session} />
          </div>
        )
      )}
      <div className="card flex flex-wrap items-center gap-x-4 gap-y-3 px-4 py-4 sm:px-6">
        <p className="min-w-0 flex-1 basis-64 text-[13.5px] leading-relaxed text-ink-2">
          {t(session.chipset === "hr" ? "sound.noCurveHr" : sound.curveUnclear ? "sound.curveUnclear" : "sound.noCurveHuilian")}
        </p>
        <span className="flex flex-wrap gap-2">
          {sound.curveUnclear && (
            <Button icon={RefreshCw} className="!h-11" onClick={sound.checkAgain}>
              {t("sound.checkAgain")}
            </Button>
          )}
          {!editing && (
            <button ref={opener} type="button" className="btn btn-secondary !h-11" onClick={() => setEditing(true)}>
              {t("sound.openEditor")}
            </button>
          )}
        </span>
      </div>
    </section>
  );

  return (
    <>
      {heading}
      {styles}
      {editing && reach === "styles" && (
        <div className="mt-2 flex items-start gap-3">
          <div className="min-w-0 flex-1">
            <h2 ref={editorTitle} tabIndex={-1} className="scroll-mt-24 text-[18px] font-semibold tracking-[-0.015em] outline-none">
              {t("sound.browserTitle")}
            </h2>
            <p className="mt-0.5 text-[13px] leading-snug text-ink-3">{t("sound.browserHelp")}</p>
          </div>
          <Button className="!h-10 flex-none" onClick={() => setEditing(false)}>
            {t("sound.closeEditor")}
          </Button>
        </div>
      )}
      {(reach !== "styles" || editing) && (
        <div className="grid min-w-0 grid-cols-1 gap-3 sm:gap-5 lg:grid-cols-[minmax(0,1fr)_380px]">
          <div className="grid min-w-0 content-start gap-3 sm:gap-5">
            <PresetStrip draft={draft} onTop={onTop} onMore={() => openList("sound.allSounds")} />
            <Notices sound={sound} />
            <CurveCard sound={sound} onOpenMine={openMine} />
            {/* On a computer it stays at the bottom of the window while the card is longer. */}
            <div className="min-w-0 max-lg:contents lg:sticky lg:bottom-3 lg:z-20 lg:-m-2 lg:rounded-2xl lg:bg-canvas/85 lg:p-2 lg:backdrop-blur-xl">
              <SoundBar sound={sound} />
            </div>
          </div>
          <div className="grid min-w-0 content-start gap-3 sm:gap-5">
            {/* What comes out of these tests could never reach earbuds that only have styles. */}
            {reach !== "styles" && (
              <ListCard>
                <ListRow icon={Sparkles} title={t("sound.find.title")} sub={t("sound.find.sub")} onClick={() => setPanel("find")} />
                <ListRow
                  icon={Ear}
                  title={t("sound.hearing.title")}
                  sub={t("sound.hearing.sub")}
                  value={tuning?.result && t(tuning.result.enabled ? "sound.hearing.on" : "sound.hearing.off")}
                  onClick={() => setPanel("hearing")}
                />
                {!session && (
                  <ListRow
                    icon={Headphones}
                    title={t("testSound.title")}
                    sub={t("testSound.rowSub")}
                    onClick={() => setTab("help", "sounds")}
                  />
                )}
              </ListCard>
            )}
            {session?.chipset === "yfy" && <EarbudSoundList sound={sound} session={session} onOpened={toTop} />}
            {session?.chipset === "huilian" && reach === "one" && <HuilianSoundCard sound={sound} session={session} />}
            <ListCard>
              <ListRow
                icon={Bookmark}
                title={t("sound.mySounds")}
                sub={t("sound.mySoundsSub")}
                value={mine.length > 0 && mine.length}
                onClick={openMine}
              />
              <ListRow icon={Share2} title={t("sound.shareTitle")} sub={t("sound.shareSub")} onClick={() => setPanel("share")} />
            </ListCard>
          </div>
        </div>
      )}

      <SoundsSheet
        open={panel === "sounds"}
        onClose={close}
        title={t(listTitle)}
        layers={{ onTop, tuned: sound.tuned !== null }}
        madeOn={madeOn}
      />
      <ShareSheet
        open={panel === "share"}
        onClose={close}
        // What the owner chose, not what these earbuds make of it: the next ones may do more.
        current={{ name: title, bands: draftBands(draft), onTop: draft.onTop, madeOn }}
      />
      <Flow open={panel === "find"} onClose={close} title={t("sound.find.title")}>
        <FindMySound
          onUse={(bands) => {
            loadSound({ name: t("sound.find.name"), bands });
            close();
            toTop();
          }}
        />
      </Flow>
      <Flow open={panel === "hearing"} onClose={close} title={t("sound.hearing.title")}>
        <HearingTest tuning={tuning} />
      </Flow>
      <IncomingSound madeOn={madeOn} reach={reach} onUsed={() => setEditing(reach === "styles")} />
      <QuestionDialog question={sound.question} answer={sound.answer} />
    </>
  );
}

/** Things about these earbuds that change what the buttons do. */
function Notices({ sound }: { sound: Sound }) {
  const { t } = useI18n();
  const { trial, reach, state, where, session } = sound;
  const { styleBefore } = state;
  return (
    <>
      {trial && (
        <div className="notice notice-info flex-wrap items-center" role="status">
          <span className="min-w-0 basis-60 grow">{t("sound.trial", { name: trial.name })}</span>
          <span className="flex flex-wrap gap-2">
            <Button variant="primary" className="!h-10" onClick={trial.keep}>
              {t("sound.trialKeep")}
            </Button>
            <Button className="!h-10" loading={trial.busy} onClick={trial.end}>
              {t("sound.trialEnd")}
            </Button>
          </span>
        </div>
      )}
      {session && styleBefore !== null && where === "trying" && (
        <div className="notice notice-info flex-wrap items-center" role="status">
          <span className="min-w-0 basis-52 grow">{t("sound.styleLeft", { name: styleTitle(t, session.chipset, styleBefore) })}</span>
          <Button className="!h-10" loading={sound.choosing} onClick={() => sound.chooseStyle(styleBefore)}>
            {t("sound.trialEnd")}
          </Button>
        </div>
      )}
      {reach === "one" && state.refused > 0 && (
        <div className="notice notice-warn flex-wrap items-center" role="status">
          <TriangleAlert size={17} className="flex-none" />
          <span className="min-w-0 basis-52 grow">{t("sound.refusedHuilian")}</span>
          <Button icon={RefreshCw} className="!h-10" onClick={sound.checkAgain}>
            {t("sound.checkAgain")}
          </Button>
        </div>
      )}
    </>
  );
}
