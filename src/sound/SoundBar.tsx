import { useEffect, useRef, useState } from "react";
import { Bluetooth, ChevronDown, Ear, Headphones, Pause, Play, Save } from "lucide-react";
import { ActionBar, Button, Menu, Spinner } from "../components/ui";
import { useI18n } from "../i18n";
import { useSession } from "../session";
import { cx } from "../util";
import { draftBands } from "./draft";
import { listenTo, playMusic, setMusicCurve, stopMusic, useMusic } from "./music";
import { SLOTS } from "./pairMemory";
import { soundTitle } from "./titles";
import { withTuning } from "./tuning";
import type { Sound } from "./useSound";

/** A press shorter than this is a tap: the original stays until the next tap. */
const TAP_MS = 250;

/** Held down it plays the original, released it brings the curve back. A tap switches. */
function HoldButton({ on, onHold }: { on: boolean; onHold: (on: boolean) => void }) {
  const { t } = useI18n();
  const downAt = useRef<number | null>(null);
  const wasOn = useRef(false);
  const press = () => {
    if (downAt.current !== null) return;
    downAt.current = performance.now();
    wasOn.current = on;
    if (!on) onHold(true);
  };
  const release = () => {
    if (downAt.current === null) return;
    const tapped = performance.now() - downAt.current < TAP_MS;
    downAt.current = null;
    if (!tapped || wasOn.current) onHold(false);
  };
  return (
    <button
      type="button"
      aria-pressed={on}
      className={cx("btn min-w-0 flex-1 touch-none select-none [-webkit-touch-callout:none]", on ? "btn-teal" : "btn-secondary")}
      onPointerDown={(e) => {
        if (e.button !== 0) return;
        e.currentTarget.setPointerCapture(e.pointerId);
        press();
      }}
      onPointerUp={release}
      onPointerCancel={release}
      onContextMenu={(e) => e.preventDefault()}
      onKeyDown={(e) => {
        if (e.key !== " " && e.key !== "Enter") return;
        e.preventDefault();
        press();
      }}
      onKeyUp={(e) => (e.key === " " || e.key === "Enter") && release()}
      onBlur={release}
    >
      <Ear size={16} className="flex-none max-sm:hidden" />
      <span>{on ? t("sound.holding") : t("sound.hold")}</span>
    </button>
  );
}

export function SoundBar({ sound }: { sound: Sound }) {
  const { t } = useI18n();
  const { setTab, connecting, toast } = useSession();
  const { reach, where, canHold, editor, tuning } = sound;
  const music = useMusic();
  const [original, setOriginal] = useState(false);
  /** The earbuds don't apply the curve, so the browser does it in its own music. */
  const inBrowser = reach === "none" || reach === "styles";
  const bands = inBrowser ? withTuning(draftBands(editor.now), tuning?.result ?? null) : null;
  // While a slider moves, the music follows.
  useEffect(() => setMusicCurve(bands), [inBrowser, editor.now, tuning]);
  useEffect(() => stopMusic, []);

  const start = (side: "a" | "b") =>
    void playMusic(bands, side).catch(() => toast({ tone: "warning", title: t("sound.errNoAudio") }));
  const holdInBrowser = (on: boolean) => {
    setOriginal(on);
    if (on && music === "off") start("a");
    else listenTo(on ? "a" : "b");
  };

  const sent = where === "trying" || where === "saved" || where === "oneSide";
  const canSave = reach === "slots" || reach === "one";
  const saveLabel = reach === "slots" ? t("sound.saveToSlot", { n: sound.freeSlot }) : t("sound.save");
  const save = () => (reach === "slots" ? sound.saveSlot(sound.freeSlot) : sound.saveOne());
  const saveTone = sent ? "btn-primary" : "btn-secondary";

  return (
    <ActionBar label={t("sound.actions")}>
      <Button
        icon={music === "off" ? Play : Pause}
        loading={music === "loading"}
        aria-pressed={music === "playing"}
        aria-label={t("sound.music")}
        className="flex-none"
        onClick={() => (music === "off" ? start(original ? "a" : "b") : stopMusic())}
      >
        <span className="max-[359px]:hidden">{t("sound.music")}</span>
      </Button>

      {inBrowser ? (
        <HoldButton on={original} onHold={holdInBrowser} />
      ) : canHold && sent ? (
        <HoldButton on={sound.holding} onHold={sound.hold} />
      ) : (
        <Button
          variant="primary"
          icon={Headphones}
          className={cx("min-w-0 flex-1", !sound.trying && "max-sm:[&>svg]:hidden")}
          loading={sound.trying}
          disabled={reach === "checking" || sent}
          onClick={sound.tryIt}
        >
          <span>{t(sound.mustUseSlot ? "sound.tryInSlot" : "sound.try")}</span>
        </Button>
      )}

      {reach === "none" && (
        <Button variant="primary" icon={Bluetooth} loading={connecting !== null} className="max-sm:flex-1 max-sm:[&>svg]:hidden sm:flex-none" onClick={() => setTab("home")}>
          {t("sound.connectToSave")}
        </Button>
      )}
      {canSave && (
        <div className="flex flex-none">
          <button
            type="button"
            className={cx("btn", saveTone, reach === "slots" && "!rounded-e-none !pe-3")}
            aria-label={saveLabel}
            disabled={sound.saving}
            onClick={save}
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
              items={SLOTS.map((n) => {
                const there = sound.inSlot(n);
                const name = there ? soundTitle(t, there, sound.memory) : t("sound.empty");
                return { icon: Save, label: t("sound.slotWith", { n, name }), onSelect: () => sound.saveSlot(n) };
              })}
            />
          )}
        </div>
      )}
    </ActionBar>
  );
}
