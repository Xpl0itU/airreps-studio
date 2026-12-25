import { useEffect, useState } from "react";
import { Pause, Play } from "lucide-react";
import { EqGraph } from "../components/EqGraph";
import { Button, Segmented } from "../components/ui";
import { useI18n } from "../i18n";
import type { SharedSound } from "../lib/eqShare";
import { SUPPORTED_MODELS } from "../lib/models";
import { padBandsToTen } from "../lib/peq";
import { useSession } from "../session";
import { listenTo, playMusic, stopMusic, useMusic } from "./music";

/** A sound from somebody else, to look at and listen to before it goes anywhere. */
export function SharedPreview({ sound, madeOn }: { sound: SharedSound; madeOn: string | null }) {
  const { t } = useI18n();
  const { toast } = useSession();
  const { state } = useMusic();
  const [side, setSide] = useState<"a" | "b">("b");
  useEffect(() => stopMusic, [sound]);
  const model = SUPPORTED_MODELS.find((m) => m.id === sound.madeOn);
  const bands = padBandsToTen(sound.bands);
  const play = () => {
    if (state !== "off") return stopMusic();
    void playMusic(bands, side).catch(() => toast({ tone: "warning", title: t("sound.errNoAudio") }));
  };
  return (
    <div>
      <div className="well overflow-hidden">
        <EqGraph
          bands={bands}
          height={140}
          flat={side === "a" && state === "playing"}
          label={t("sound.graph", { name: sound.name || t("sound.ownCurve") })}
          words={[t("sound.tone.bass"), t("sound.tone.voices"), t("sound.tone.treble")]}
        />
      </div>
      {model && (
        <p className="mt-2 text-[13px] leading-snug text-ink-3">
          {t(sound.onTop && madeOn && madeOn !== model.id ? "sound.madeOnOther" : "sound.madeOn", { model: model.name })}
        </p>
      )}
      <div className="mt-3 flex items-center gap-2">
        <Button icon={state === "off" ? Play : Pause} loading={state === "loading"} className="!h-11 flex-none" onClick={play}>
          {t(state === "off" ? "sound.listen" : "sound.stop")}
        </Button>
        <Segmented
          className="min-w-0 flex-1"
          label={t("sound.compare")}
          options={[
            { value: "a", label: t("sound.before") },
            { value: "b", label: t("sound.after") },
          ]}
          value={side}
          onChange={(next) => {
            setSide(next);
            listenTo(next);
          }}
        />
      </div>
      <p className="mt-2 text-[12.5px] leading-snug text-ink-3">{t("sound.listenHelp")}</p>
    </div>
  );
}
