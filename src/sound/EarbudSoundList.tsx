import { useMemo, useState } from "react";
import { Ellipsis, PencilLine, RefreshCw, SlidersVertical } from "lucide-react";
import { MiniCurve } from "../components/EqGraph";
import { Button, Menu, Spinner } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";
import { padBandsToTen, type EqBand } from "../lib/peq";
import type { StoredCurve } from "../lib/peqDecode";
import { fitBands } from "../lib/peqFit";
import { useSession, type YfySession } from "../session";
import { cx } from "../util";
import { NameDialog } from "./dialogs";
import { loadSound, renameDraft } from "./draft";
import { buildOn, type EarbudSound } from "./earbudSounds";
import { SLOTS, rememberSlot, type PairMemory, type Slot } from "./pairMemory";
import { soundPicture } from "./playing";
import { refusedToast } from "./refused";
import { forgetLostSlots, lostSlots } from "./send";
import { soundTitle } from "./titles";
import type { Sound } from "./useSound";

/** A stored curve as ten bands: as it is when they are ordinary ones, else drawn again. */
function editableBands(curve: StoredCurve): EqBand[] {
  const plain = curve.other[48000].length === 0 && curve.bands.length <= 10;
  const bands = plain ? curve.bands : fitBands(curve.responseDb, curve.bands).bands;
  return padBandsToTen(
    bands.map((b) => ({ ...b, gain: Math.max(-12, Math.min(12, Math.round(b.gain * 10) / 10)), q: Math.max(0.3, Math.min(10, b.q)) })),
  );
}

/** Puts a slot in the editor: the way it was drawn when this browser saved it. */
function openInEditor(session: YfySession, sound: EarbudSound, memory: PairMemory): void {
  const kept = sound.slot && memory.slots[sound.slot];
  if (kept && kept.sig === sound.sig && kept.bands) {
    const { name, origin, from, bands, base } = kept;
    buildOn(session, sound);
    loadSound({ name, origin, from, bands, onTop: base !== null });
  } else if (sound.curve) loadSound({ bands: editableBands(sound.curve), onTop: false });
}

const SIDE_NOTE = {
  left: "sound.onlyLeft",
  right: "sound.onlyRight",
  unknown: "sound.onlyOne",
} as const satisfies Record<string, MessageKey>;

/** Slots 1 to 4 and the maker's own sounds, with the one that plays marked. */
export function EarbudSoundList({ sound, session, onOpened }: { sound: Sound; session: YfySession; onOpened: () => void }) {
  const { t } = useI18n();
  const { toast } = useSession();
  const { sounds, memory, playing, choosing, choose } = sound;
  const [naming, setNaming] = useState<Slot | null>(null);
  const heading = (
    <h2 id="earbud-sounds" className="flex items-center gap-2 text-[16px] font-semibold tracking-[-0.015em]">
      {t("sound.savedTitle")}
      {(choosing || (!sounds && sound.state.sounds !== "unreadable")) && <Spinner size={14} className="text-ink-3" />}
    </h2>
  );
  const unread = (
    <div className="notice notice-warn mt-3 flex-wrap items-center" role="status">
      <span className="min-w-0 basis-52 grow">{t(sounds ? "sound.someUnread" : "sound.listUnread")}</span>
      <Button icon={RefreshCw} className="!h-10" onClick={sound.checkAgain}>
        {t("common.checkAgain")}
      </Button>
    </div>
  );
  if (!sounds) {
    return (
      <section className="card rise px-4 pt-4 pb-4 sm:px-6 sm:pt-5" aria-labelledby="earbud-sounds">
        {heading}
        {sound.state.sounds === "unreadable" && (
          <>
            {unread}
            <SoundsByNumber sound={sound} session={session} />
          </>
        )}
      </section>
    );
  }

  const chosen = playing?.kind === "curve" ? playing : null;
  const plays = (x: EarbudSound) => chosen?.sound === x && !chosen.temporary;
  const makers = sounds.filter((x) => x.builtIn);
  const lost = lostSlots(session);

  return (
    <>
      <section className="card rise px-4 pt-4 pb-4 sm:px-6 sm:pt-5" aria-labelledby="earbud-sounds">
        {heading}
        {sounds.some((x) => x.curve === null) && unread}

        {lost.length > 0 && (
          <div className="notice notice-info mt-3 flex-wrap items-center">
            <span className="min-w-0 basis-52 grow">{t("sound.lost")}</span>
            <span className="flex flex-wrap gap-2">
              <Button className="!h-10" loading={sound.puttingBack} onClick={sound.putBack}>
                {t("sound.lostPutBack")}
              </Button>
              <Button variant="ghost" className="!h-10" onClick={() => forgetLostSlots(session)}>
                {t("sound.lostForget")}
              </Button>
            </span>
          </div>
        )}

        <ol className="mt-1.5 divide-y divide-line">
          {SLOTS.map((slot) => {
            const there = sounds.find((x) => x.slot === slot);
            const side = memory.oneSided[slot];
            const name = sound.slotName(slot);
            return (
              <li key={slot} className={cx("flex items-center gap-3", there ? "min-h-13" : "min-h-10")}>
                <span className="grid size-6 flex-none place-items-center rounded-md bg-well font-mono text-[12px] text-ink-3" aria-hidden>
                  {slot}
                </span>
                {there ? (
                  <>
                    <button
                      type="button"
                      className="flex min-w-0 flex-1 items-center gap-3 self-stretch py-2 text-start"
                      aria-label={t("sound.playSlot", { n: slot, name })}
                      aria-pressed={plays(there)}
                      disabled={choosing}
                      onClick={() => choose(there)}
                    >
                      <Picture sound={there} memory={memory} className="flex-none max-[359px]:hidden" width={44} />
                      <span className="min-w-0">
                        <span className="block text-[14.5px] leading-tight font-medium wrap-anywhere">{name}</span>
                        {side && <span className="mt-0.5 block text-[12.5px] leading-snug text-warn">{t(SIDE_NOTE[side])}</span>}
                      </span>
                    </button>
                    {plays(there) && <span className="flex-none text-[13px] text-ok">{t("sound.playing")}</span>}
                    <Menu
                      label={t("sound.moreFor", { name })}
                      trigger={<Ellipsis size={18} />}
                      triggerClassName="icon-btn !size-10 -me-2"
                      items={[
                        {
                          icon: SlidersVertical,
                          label: t("sound.openInEditor"),
                          disabled: !there.curve,
                          onSelect: () => {
                            openInEditor(session, there, memory);
                            onOpened();
                          },
                        },
                        { icon: PencilLine, label: t("sound.rename"), onSelect: () => setNaming(slot) },
                      ]}
                    />
                  </>
                ) : (
                  <span className="flex-1 text-[14px] text-ink-3">{name}</span>
                )}
              </li>
            );
          })}
        </ol>

        {makers.length > 0 && (
          <>
            <h3 className="mt-3 mb-2 text-[13px] text-ink-3">{t("sound.makersTitle")}</h3>
            <div className="grid grid-cols-3 gap-2 max-[359px]:grid-cols-2">
              {makers.map((x) => (
                <button
                  key={x.key}
                  type="button"
                  aria-pressed={plays(x)}
                  disabled={choosing}
                  onClick={() => choose(x)}
                  className={cx("sound-chip !min-h-0 w-full !gap-1 !px-2.5 !py-2", plays(x) && "sound-chip-on")}
                >
                  <Picture sound={x} memory={memory} width={72} />
                  <span>{soundTitle(t, x, memory)}</span>
                </button>
              ))}
            </div>
          </>
        )}
      </section>
      <NameDialog
        open={naming !== null}
        name={naming ? (memory.slots[naming]?.name ?? "") : ""}
        onClose={() => setNaming(null)}
        onDone={(name) => {
          const kept = naming && memory.slots[naming];
          if (!kept) return;
          if (!rememberSlot(session, naming, { ...kept, name })) toast(refusedToast(t));
          // The page shows the same curve.
          if (kept.sig === sound.curve.sig) renameDraft(name);
        }}
      />
    </>
  );
}

/** The settings say how many sounds there are and which one is on, also when the list was not read. */
function SoundsByNumber({ sound, session }: { sound: Sound; session: YfySession }) {
  const { t } = useI18n();
  const { eqPresetCount, eqPresetIndex } = session.settings;
  // A curve that Studio sent plays over the chosen sound, and choosing that one again keeps it.
  const covered = sound.state.live !== null;
  return (
    <div className="mt-3 grid grid-cols-3 gap-2">
      {Array.from({ length: eqPresetCount }, (_, presetIndex) => {
        const chosen = presetIndex === eqPresetIndex;
        return (
          <button
            key={presetIndex}
            type="button"
            aria-pressed={chosen && !covered}
            disabled={sound.choosing || (chosen && covered)}
            onClick={() => sound.choose({ presetIndex, curve: undefined })}
            className={cx("sound-chip !min-h-11 w-full !content-center", chosen && !covered && "sound-chip-on")}
          >
            {t("sound.numbered", { n: presetIndex + 1 })}
          </button>
        );
      })}
    </div>
  );
}

function Picture({ sound, memory, width, className }: { sound: EarbudSound; memory: PairMemory; width: number; className?: string }) {
  const response = useMemo(() => soundPicture(sound, memory), [sound, memory]);
  return response && <MiniCurve response={response} width={width} height={22} className={className} />;
}
