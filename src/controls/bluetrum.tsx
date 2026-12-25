import { Mic, SlidersHorizontal, Waves } from "lucide-react";
import type { BluetrumSession } from "../session";
import type { MessageKey } from "../i18n";
import { CallMicrophone } from "./CallMicrophone";
import { noiseModes } from "./options";
import { DeviceSlider } from "./SidePair";
import { choice, labelOf, type ControlItem } from "./types";
import { bluetrumWriter, type ControlsApi } from "./writers";

/** The gains travel as steps of 0.2 dB, −6 to +6 dB. */
const TRIM_LIMIT = 30;
const TRIM_DB_PER_STEP = 0.2;

export function formatTrimDb(steps: number): string {
  const db = steps * TRIM_DB_PER_STEP;
  if (Math.abs(db) < 0.05) return "0.0 dB";
  return `${db > 0 ? "+" : "−"}${Math.abs(db).toFixed(1)} dB`;
}

export function bluetrumItems(api: ControlsApi, session: BluetrumSession): ControlItem[] {
  const { t } = api;
  const { settings, info } = session;
  const write = bluetrumWriter(api);

  const trim = (
    id: string,
    key: string,
    titleKey: MessageKey,
    field: "ancFfTrimSteps" | "ancFbTrimSteps",
    tech: string,
  ): ControlItem => {
    const about = {
      id,
      key,
      group: "expert",
      icon: SlidersHorizontal,
      titleKey,
      keywordsKey: "controls2.find.fineLevel",
      tech,
    } as const;
    // The levels go out together with a mode. Before that nobody knows what they are.
    if (settings.ancMode === null) {
      return { ...about, help: t("controls2.trimUnknown"), value: null, writeOnly: true, control: { kind: "note" } };
    }
    const usable = settings.ancMode !== "off";
    return {
      ...about,
      help: t(usable ? "bt.trimDesc" : "bt.trimNeedsMode"),
      value: formatTrimDb(settings[field]),
      control: {
        kind: "custom",
        body: (
          <DeviceSlider
            key={session.id}
            label={t(titleKey)}
            min={-TRIM_LIMIT}
            max={TRIM_LIMIT}
            stored={settings[field]}
            ends={[t("controls2.weaker"), t("controls2.stronger")]}
            format={formatTrimDb}
            disabled={!usable}
            write={(v) => write(key, { [field]: v })}
          />
        ),
      },
    };
  };

  const items: ControlItem[] = [];
  if (info.ancSupported) {
    const modes = noiseModes(t, ["off", "anc", "transparency"]);
    items.push({
      id: "noise",
      key: "btAnc",
      group: "noise",
      icon: Waves,
      titleKey: "controls.noiseControlMode",
      help: t(settings.ancMode === null ? "controls2.noiseUnknown" : "bt.ancNoReadback"),
      keywordsKey: "controls2.find.noise",
      tech: "ANC",
      value: labelOf(modes, settings.ancMode),
      writeOnly: true,
      control: choice(modes, settings.ancMode, (m) => void write("btAnc", { ancMode: m }), { tall: true }),
      card: true,
    });
  } else {
    items.push({
      id: "noise",
      key: "btAnc",
      group: "noise",
      icon: Waves,
      titleKey: "controls.noiseControlMode",
      help: t("bt.ancUnsupported"),
      keywordsKey: "controls2.find.noise",
      value: "",
      control: { kind: "note" },
    });
  }
  items.push(
    settings.aec
      ? {
          id: "callMicrophone",
          key: "callMicrophone",
          group: "expert",
          icon: Mic,
          titleKey: "bt.aecTitle",
          help: t("bt.aecDesc"),
          keywordsKey: "controls2.find.microphone",
          tech: "SCO / AEC",
          value: "",
          control: { kind: "custom", body: <CallMicrophone key={session.id} aec={settings.aec} /> },
          card: true,
        }
      : {
          id: "callMicrophone",
          key: "callMicrophone",
          group: "expert",
          icon: Mic,
          titleKey: "bt.aecTitle",
          help: t("bt.aecUnsupported"),
          keywordsKey: "controls2.find.microphone",
          value: "",
          control: { kind: "note" },
        },
  );
  // Below the microphone, because they only explain themselves until a mode was chosen.
  if (info.ancSupported) {
    items.push(
      trim("outerMics", "btTrimFf", "bt.trimFf", "ancFfTrimSteps", "FF · adjust0"),
      trim("innerMics", "btTrimFb", "bt.trimFb", "ancFbTrimSteps", "FB · adjust1"),
    );
  }
  return items;
}
