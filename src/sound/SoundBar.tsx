import { useEffect, useRef, useState, type RefObject } from "react";
import { Bluetooth, ChevronDown, Ear, Headphones, Pause, Play, Save } from "lucide-react";
import { ActionBar, Button, Menu, Spinner } from "../components/ui";
import { useMainRoute } from "../connect/useMainRoute";
import { useI18n } from "../i18n";
import { useSession } from "../session";
import { cx } from "../util";
import { draftBands } from "./draft";
import { listenTo, playMusic, setMusicCurve, stopMusic } from "./music";
import { SLOTS } from "./pairMemory";
import { withTuning } from "./tuning";
import type { Sound } from "./useSound";

/** A press shorter than this is a tap: the original stays until the next tap. */
const TAP_MS = 250;

/** Held down it plays the original, released it brings the curve back. A tap switches. */
function HoldButton({ button, on, onHold }: { button: RefObject<HTMLButtonElement | null>; on: boolean; onHold: (on: boolean) => void }) {
  const { t } = useI18n();
  const downAt = useRef<number | null>(null);
  const wasOn = useRef(false);
  const [down, setDown] = useState(false);
  // The time of the event, not of the handler: starting the music can keep the page busy.
  const press = (at: number) => {
    if (downAt.current !== null) return;
    downAt.current = at;
    setDown(true);
    wasOn.current = on;
    if (!on) onHold(true);
  };
  const release = ({ timeStamp }: { timeStamp: number }) => {
    if (downAt.current === null) return;
    const tapped = timeStamp - downAt.current < TAP_MS;
    downAt.current = null;
    setDown(false);
    if (!tapped || wasOn.current) onHold(false);
  };
  return (
    <button
      ref={button}
      type="button"
      className={cx("btn min-w-0 flex-1 touch-none select-none [-webkit-touch-callout:none]", on ? "btn-teal" : "btn-secondary")}
      onPointerDown={(e) => {
        if (e.button !== 0) return;
        e.currentTarget.setPointerCapture(e.pointerId);
        press(e.timeStamp);
      }}
      onPointerUp={release}
      onPointerCancel={release}
      onContextMenu={(e) => e.preventDefault()}
      onKeyDown={(e) => {
        if (e.key !== " " && e.key !== "Enter") return;
        e.preventDefault();
        press(e.timeStamp);
      }}
      onKeyUp={(e) => (e.key === " " || e.key === "Enter") && release(e)}
      onBlur={release}
    >
      <Ear size={16} className="flex-none max-sm:hidden" />
      <span>{t(!on ? "sound.hold" : down && !wasOn.current ? "sound.holding" : "sound.backToMine")}</span>
    </button>
  );
}

export function SoundBar({ sound }: { sound: Sound }) {
  const { t } = useI18n();
  const { connectVia, connecting, connectPaused, toast } = useSession();
  const { route } = useMainRoute();
  const { reach, where, onEarbuds, canHold, editor, tuned, inBrowser, music } = sound;
  const bands = inBrowser ? withTuning(draftBands(editor.now), tuned) : null;
  // While a slider moves, the music follows.
  useEffect(() => setMusicCurve(bands), [inBrowser, editor.now, tuned]);
  useEffect(() => stopMusic, []);

  const start = (side: "a" | "b") =>
    void playMusic(bands, side).catch(() => toast({ tone: "warning", title: t("sound.errNoAudio") }));
  const holdInBrowser = (on: boolean) => (on && music.state === "off" ? start("a") : listenTo(on ? "a" : "b"));

  const canSave = reach === "slots" || reach === "one";
  const middle = inBrowser || where === "original" || (onEarbuds && canHold) ? "hold" : onEarbuds ? null : "try";
  const saveLabel = reach === "slots" ? t("sound.saveToSlot", { n: sound.freeSlot }) : t("sound.save");
  const save = () => (reach === "slots" ? sound.saveSlot(sound.freeSlot) : sound.saveOne());
  const saveTone = onEarbuds ? "btn-primary" : "btn-secondary";

  // "Try" makes way for another button. Somebody at the keyboard goes on from that one.
  const holdButton = useRef<HTMLButtonElement>(null);
  const saveButton = useRef<HTMLButtonElement>(null);
  const tried = useRef(false);
  useEffect(() => {
    if (middle === "try" || !tried.current) return;
    tried.current = false;
    if (document.activeElement === document.body) (holdButton.current ?? saveButton.current)?.focus({ preventScroll: true });
  }, [middle]);

  return (
    <ActionBar label={t("sound.actions")}>
      <Button
        icon={music.state === "off" ? Play : Pause}
        loading={music.state === "loading"}
        aria-pressed={music.state === "playing"}
        aria-label={t("sound.music")}
        className={middle ? "flex-none" : "flex-1"}
        onClick={() => (music.state === "off" ? start("b") : stopMusic())}
      >
        <span className="max-[359px]:hidden">{t("sound.music")}</span>
      </Button>

      {middle === "hold" && <HoldButton button={holdButton} on={sound.holding} onHold={inBrowser ? holdInBrowser : sound.hold} />}
      {middle === "try" && (
        <Button
          variant="primary"
          icon={Headphones}
          className={cx("min-w-0 flex-1", !sound.trying && "max-sm:[&>svg]:hidden")}
          loading={sound.trying}
          onClick={() => {
            tried.current = true;
            sound.tryIt();
          }}
        >
          <span>{t(sound.mustUseSlot ? "sound.tryInSlot" : "sound.try")}</span>
        </Button>
      )}

      {reach === "none" && (
        <Button
          variant="primary"
          icon={Bluetooth}
          loading={connecting !== null}
          disabled={connectPaused}
          className="max-sm:flex-1 max-sm:[&>svg]:hidden sm:flex-none"
          onClick={() => void connectVia(route)}
        >
          {t("sound.connectToSave")}
        </Button>
      )}
      {canSave && (
        <div className="flex flex-none">
          <button
            ref={saveButton}
            type="button"
            className={cx("btn", saveTone, reach === "slots" && "!rounded-e-none !pe-3")}
            aria-label={saveLabel}
            // Not `disabled`: that would drop the keyboard focus in the middle of a save.
            aria-disabled={sound.saving}
            onClick={() => !sound.saving && save()}
          >
            {sound.saving ? <Spinner size={16} /> : <Save size={16} className="max-sm:hidden" />}
            <span className="max-sm:hidden">{saveLabel}</span>
            <span className="sm:hidden">{t("sound.save")}</span>
          </button>
          {reach === "slots" && (
            <Menu
              label={t("sound.chooseSlot")}
              triggerClassName={cx("btn !rounded-s-none !border-s !border-black/20 !px-2.5", saveTone)}
              trigger={<ChevronDown size={16} />}
              items={SLOTS.map((n) => ({
                icon: Save,
                label: t("sound.slotWith", { n, name: sound.slotName(n) }),
                onSelect: () => sound.saveSlot(n),
              }))}
            />
          )}
        </div>
      )}
    </ActionBar>
  );
}
