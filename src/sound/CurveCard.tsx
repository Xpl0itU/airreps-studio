import { useMemo, useRef, useState } from "react";
import { Bookmark, Check, Ear, Pencil, Undo2, Volume1 } from "lucide-react";
import { EqGraph } from "../components/EqGraph";
import { Button, Segmented, Spinner, Switch } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";
import type { EqBand } from "../lib/peq";
import { useMediaQuery } from "../useMediaQuery";
import { cx, readStore, writeStore } from "../util";
import { BandEditor } from "./BandEditor";
import { INEXACT_DB, QUIET_DB } from "./curve";
import type { EarbudState } from "./earbudSounds";
import { chooseOnTop, draftBands, isUntouched, moveDraft, settleDraft } from "./draft";
import { NameDialog } from "./dialogs";
import { HuilianLevel } from "./HuilianSoundCard";
import { findKept, useMySounds } from "./library";
import { centered, type CurveState } from "./playing";
import { NO_TONE } from "./tone";
import { ToneSliders } from "./ToneSliders";
import { draftAbout, draftTitle, type Translate } from "./titles";
import { withTuning } from "./tuning";
import type { Sound } from "./useSound";

const PILLS: Record<CurveState, { key: MessageKey; tone?: string }> = {
  saved: { key: "sound.state.saved", tone: "badge-ok" },
  oneSide: { key: "sound.state.oneSide", tone: "badge-warn" },
  trying: { key: "sound.state.trying", tone: "badge-teal" },
  original: { key: "sound.state.original" },
  draft: { key: "sound.state.draft" },
  checking: { key: "sound.state.checking" },
  notSent: { key: "sound.state.notSent" },
  browser: { key: "sound.state.browser" },
  offline: { key: "sound.state.offline" },
};

/** Where this curve is right now. Never says more than Studio knows. */
function StatePill({ where }: { where: CurveState }) {
  const { t } = useI18n();
  const { key, tone } = PILLS[where];
  return (
    <span role="status" className={cx("badge !h-[26px] flex-none !px-2.5 !text-[12px]", tone)}>
      {where === "saved" && <Check size={13} />}
      {where === "checking" && <Spinner size={12} />}
      {t(key)}
    </span>
  );
}

type Mode = "simple" | "bands";
const MODE_KEY = "airreps.eq.mode";

/** What the earbuds do with this curve now, in one line; null when the pill says it all. */
function earbudNote(t: Translate, { where, onEarbuds, music, title, playingInstead, reach }: Sound): string | null {
  const elsewhere = where === "draft" || where === "notSent";
  if (elsewhere && music.state === "playing") return t("sound.musicWithout", { name: title });
  if (playingInstead) return t("sound.playingInstead", { name: playingInstead });
  return onEarbuds && where === "trying" && reach !== "temporary" ? t("sound.tryingHint") : null;
}

/** Studio looked for the maker's sound and can't build on it. */
const ownUnread = ({ sounds, huilian }: EarbudState) =>
  sounds === "unreadable" || (huilian !== null && huilian !== "reading" && huilian.maker === null);

export function CurveCard({ sound, onOpenMine }: { sound: Sound; onOpenMine: () => void }) {
  const { t } = useI18n();
  const { editor, where, holding, own, state, session, reach, curve, tuned, inBrowser } = sound;
  const draft = editor.now;
  const [mode, setMode] = useState<Mode>(() => (readStore(MODE_KEY) === "bands" ? "bands" : "simple"));
  const [selected, setSelected] = useState(0);
  const [naming, setNaming] = useState(false);
  const undoButton = useRef<HTMLButtonElement>(null);
  const bands = useMemo(() => draftBands(draft), [draft]);
  const added = useMemo(() => (tuned ? withTuning(bands, tuned) : undefined), [bands, tuned]);
  const kept = findKept(useMySounds(), { bands, onTop: draft.onTop }) !== undefined;
  const wide = useMediaQuery("(min-width: 1024px)");
  // In a low window the bar at the bottom would cover the sliders.
  const high = useMediaQuery("(min-height: 800px)");

  const onTop = draft.onTop && own !== null;
  const ownResponse = useMemo(() => (own?.curve ? centered(own.curve) : undefined), [own]);
  const title = draftTitle(t, draft, onTop);

  const openMode = (next: Mode) => {
    setMode(next);
    writeStore(MODE_KEY, next);
    // The ten bands show the whole curve, so the sliders' share moves into them.
    if (next === "bands") settleDraft({ bands, tone: NO_TONE });
  };
  const moveBand = (i: number, patch: Partial<EqBand>) =>
    moveDraft({ bands: draft.bands.map((b, k) => (k === i ? { ...b, ...patch } : b)) });
  const endBand = (done: boolean) => (done ? settleDraft() : moveDraft({ bands: editor.settled.bands }));

  return (
    <>
      <section className="card rise px-4 pt-4 pb-4 sm:px-6 sm:pt-5 sm:pb-6" aria-label={t("sound.curveCard")}>
        <header className="flex flex-wrap items-start justify-between gap-x-3 gap-y-1">
          <button type="button" className="group relative -my-1 -ms-1 flex min-h-10 min-w-0 items-center gap-1.5 rounded-lg px-1 text-start" onClick={() => setNaming(true)}>
            <h2 className="min-w-0 text-[20px] leading-tight font-semibold tracking-[-0.02em] wrap-anywhere">{title}</h2>
            <Pencil size={14} className="flex-none text-ink-3 group-hover:text-ink" aria-label={t("sound.rename")} />
          </button>
          <StatePill where={where} />
        </header>
        <p className="mt-0.5 max-w-[60ch] text-[13px] leading-snug text-ink-3">{draftAbout(t, draft, { onTop, tuned: tuned !== null })}</p>
        {tuned && (
          <p className="mt-0.5 flex items-center gap-1.5 text-[13px] leading-snug text-teal">
            <Ear size={14} className="flex-none" />
            {t("sound.tuned")}
          </p>
        )}
        {/* Keeps its height when there is nothing to say, so the sliders stay under the finger. */}
        {!inBrowser && (
          <p className="mt-0.5 min-h-[18px] max-w-[60ch] text-[13px] leading-snug text-ink-2 wrap-anywhere">{earbudNote(t, sound)}</p>
        )}

        <div className="well mt-3 overflow-hidden">
          <EqGraph
            bands={bands}
            added={added}
            height={wide && high ? 230 : wide || mode === "simple" ? 150 : 180}
            flat={holding}
            under={mode === "bands" && onTop ? ownResponse : undefined}
            label={t("sound.graph", { name: title })}
            words={mode === "simple" ? [t("sound.tone.bass"), t("sound.tone.voices"), t("sound.tone.treble")] : undefined}
            editing={mode === "bands" ? { selected, onSelect: setSelected, onBandChange: moveBand, onBandEnd: endBand } : undefined}
          />
        </div>

        <div className="mt-3 flex items-center gap-1.5">
          <Segmented
            className="min-w-0 flex-1"
            label={t("sound.mode")}
            options={[
              { value: "simple", label: t("sound.modeSimple") },
              { value: "bands", label: t("sound.modeBands") },
            ]}
            value={mode}
            onChange={openMode}
          />
          <button
            type="button"
            className="icon-btn !size-10 flex-none"
            aria-label={t("sound.undo")}
            title={t("sound.undo")}
            // `disabled` would drop the keyboard focus after the last step.
            aria-disabled={editor.undo.length === 0 || undefined}
            ref={undoButton}
            onClick={sound.undo}
          >
            <Undo2 size={18} />
          </button>
          <button
            type="button"
            className={cx("icon-btn !size-10 flex-none", kept && "!text-coral")}
            aria-label={t(kept ? "sound.keptOpen" : "sound.keep")}
            title={t(kept ? "sound.keptOpen" : "sound.keep")}
            disabled={isUntouched(draft)}
            onClick={kept ? onOpenMine : sound.keep}
          >
            <Bookmark size={18} fill={kept ? "currentColor" : "none"} />
          </button>
        </div>

        <div className="mt-2.5">
          {mode === "simple" ? (
            <ToneSliders mix={draft.tone} onMove={(tone) => moveDraft({ tone })} onEnd={() => settleDraft()} />
          ) : (
            <BandEditor bands={draft.bands} selected={selected} onSelect={setSelected} onMove={moveBand} onEnd={endBand} />
          )}
        </div>
        {/* On top of the original the level follows from the curve. */}
        {session?.chipset === "huilian" && reach === "one" && !onTop && sound.playing?.kind !== "style" && <HuilianLevel sound={sound} />}

        {curve.levelDb < QUIET_DB && (
          <div className="notice notice-info mt-3 flex-wrap items-center" role="status">
            <Volume1 size={17} className="flex-none" />
            <span className="min-w-0 flex-1 basis-52">{t(curve.mayDistort ? "sound.mayDistort" : "sound.quieter")}</span>
            <Button
              className="!h-10"
              onClick={() => {
                sound.reduce();
                // This one goes away with what it was about.
                undoButton.current?.focus({ preventScroll: true });
              }}
            >
              {t("sound.reduceBoost")}
            </Button>
          </div>
        )}
        {!inBrowser && curve.errorDb > INEXACT_DB && (
          <p className="mt-3 text-[12.5px] leading-snug text-ink-3">{t(session?.chipset === "huilian" ? "sound.inexactFixed" : "sound.inexact", { db: curve.errorDb.toFixed(1) })}</p>
        )}
        {/* Simple only shows it while it is off, so that nobody is left there without knowing. */}
        {own && (mode === "bands" || !draft.onTop) && (
          <div className="mt-3 flex items-center gap-4 border-t border-line pt-3">
            <div className="min-w-0 flex-1">
              <div className="text-[14px] font-medium">{t("sound.keepOwn")}</div>
              <div className="mt-0.5 text-[12.5px] leading-snug text-ink-3">{t(draft.onTop ? "sound.keepOwnHelp" : "sound.keepOwnOff")}</div>
            </div>
            <Switch label={t("sound.keepOwn")} checked={draft.onTop} onChange={chooseOnTop} />
          </div>
        )}
        {ownUnread(state) && (
          <p className="mt-3 text-[12.5px] leading-snug text-ink-3">{t("sound.ownUnreadable")}</p>
        )}
        {reach === "temporary" && <p className="mt-3 text-[12.5px] leading-snug text-ink-3">{t("sound.temporaryOnly")}</p>}
      </section>
      <NameDialog
        open={naming}
        name={title}
        onClose={() => setNaming(false)}
        onDone={(name) => name !== title && sound.rename(name)}
      />
    </>
  );
}
