import {
  BellOff,
  Ear,
  Gamepad2,
  Hand,
  HeartPulse,
  MessageCircle,
  Mic,
  Rotate3d,
  Smartphone,
  Volume1,
  Volume2,
  Waves,
} from "lucide-react";
import type { HuilianSession } from "../session";
import type { HuilianClient, HuilianSettings } from "../lib/huilian";
import type { MessageKey } from "../i18n";
import type { IconType } from "../components/ui";
import { GestureMap, type Gesture, type Side } from "./GestureMap";
import { HearingHelp } from "./HearingHelp";
import { gestureHoldings } from "./holdings";
import { noiseModes, onOff, options } from "./options";
import { PopupBelow } from "./PopupPreview";
import { choice, labelOf, type ControlGroupId, type ControlItem } from "./types";
import { huilianWriter, type ControlsApi } from "./writers";

const DOUBLE_PRESS = [
  ["01", "controls2.gesture.nothing"],
  ["02", "controls.actVoiceControl"],
  ["03", "controls.actPlayPause"],
  ["04", "controls.actNextTrack"],
  ["05", "controls.actPrevTrack"],
] as const satisfies ReadonlyArray<readonly [string, MessageKey]>;

/** What a long press changes depends on what the pair has (`HomeActivity2.java:3084-3177`). */
function huilianLongPress({ info, settings }: HuilianSession): ReadonlyArray<readonly [string, MessageKey]> {
  // Without noise modes there is nothing to change, unless one side is set to it all the same.
  const noise = info.supportsAnc || [settings.longPressLeft, settings.longPressRight].includes("02");
  return [
    ["01", "controls.actVoiceControl"],
    ...(noise ? [["02", info.supportsAdaptive ? "controls.actCycleAll4" : "controls2.gesture.allThree"] as const] : []),
    ["03", info.supportsSpatial ? "controls2.gesture.hlSpatial" : "controls.actToggleGameMode"],
  ];
}

type Flag = { [K in keyof HuilianSettings]: HuilianSettings[K] extends boolean | null ? K : never }[keyof HuilianSettings];

export function huilianItems(api: ControlsApi, session: HuilianSession): ControlItem[] {
  const { t, studio } = api;
  const { settings, info } = session;
  const write = huilianWriter(api);

  const toggle = (
    id: string,
    group: ControlGroupId,
    icon: IconType,
    key: string,
    field: Flag,
    tech: string,
    texts: Pick<ControlItem, "titleKey" | "keywordsKey" | "help">,
    send: (hl: HuilianClient, on: boolean) => Promise<void>,
  ): ControlItem => ({
    id,
    key,
    group,
    icon,
    ...texts,
    tech,
    value: onOff(t, settings[field]),
    control: {
      kind: "switch",
      checked: settings[field],
      set: (on) => write(key, { [field]: on }, (hl) => send(hl, on)),
    },
  });

  const gestures: Gesture<string>[] = [
    {
      id: "double",
      pattern: 2,
      title: t("controls.doubleTap"),
      options: options<string>(t, DOUBLE_PRESS),
      left: settings.doubleTapLeft,
      right: settings.doubleTapRight,
      busy: Boolean(studio.pending.hlDtL || studio.pending.hlDtR),
      set: (side: Side, code) =>
        write(
          `hlDt${side}`,
          side === "L" ? { doubleTapLeft: code } : { doubleTapRight: code },
          (hl) => hl.setDoubleTap(side, code),
          "gestures",
        ),
    },
    {
      id: "hold",
      pattern: "hold",
      title: t("controls.pressHold"),
      options: options<string>(t, huilianLongPress(session)),
      left: settings.longPressLeft,
      right: settings.longPressRight,
      busy: Boolean(studio.pending.hlLpL || studio.pending.hlLpR),
      set: (side: Side, code) =>
        write(
          `hlLp${side}`,
          side === "L" ? { longPressLeft: code } : { longPressRight: code },
          (hl) => hl.setLongPress(side, code),
          "gestures",
        ),
    },
  ];

  const items: ControlItem[] = [];
  if (info.supportsAnc) {
    const modes = noiseModes(
      t,
      info.supportsAdaptive
        ? (["wind", "anc", "transparency", "adaptive"] as const)
        : (["wind", "anc", "transparency"] as const),
    );
    items.push(
      {
        id: "noise",
        key: "hlNoise",
        group: "noise",
        icon: Waves,
        titleKey: "controls.noiseControlMode",
        // This family has no plain "off": wind mode is the one without cancelling.
        help: t("controls.windHint"),
        keywordsKey: "controls2.find.noise",
        tech: "0x69",
        value: labelOf(modes, settings.noiseMode),
        control: choice(
          modes,
          settings.noiseMode,
          (m) => write("hlNoise", { noiseMode: m }, (hl) => hl.setNoiseMode(m)),
          { tall: true },
        ),
        card: true,
      },
      toggle(
        "conversation",
        "noise",
        MessageCircle,
        "hlConv",
        "conversationAwareness",
        "0x86",
        {
          titleKey: "controls.conversationAwareness",
          help: t("controls.conversationAwarenessHlDesc"),
          keywordsKey: "controls2.find.conversation",
        },
        (hl, on) => hl.setConversationAwareness(on),
      ),
      toggle(
        "personalVolume",
        "noise",
        Volume2,
        "hlPvol",
        "personalizedVolume",
        "0x85",
        {
          titleKey: "controls.personalizedVolume",
          help: t("controls.personalizedVolumeDesc"),
          keywordsKey: "controls2.find.personalVolume",
        },
        (hl, on) => hl.setPersonalizedVolume(on),
      ),
      toggle(
        "loudSound",
        "noise",
        Volume1,
        "hlLoud",
        "loudSoundReduction",
        "0x87",
        {
          titleKey: "controls.loudSoundReduction",
          help: t("controls.loudSoundReductionDesc"),
          keywordsKey: "controls2.find.loudSound",
        },
        (hl, on) => hl.setLoudSoundReduction(on),
      ),
    );
  }
  items.push(
    {
      id: "gestures",
      key: "gestures",
      group: "touch",
      icon: Hand,
      titleKey: "controls2.gesture.title",
      keywordsKey: "controls2.find.gestures",
      tech: "0x6A–0x6D",
      value: gestures.every((g) => g.left !== null && g.right !== null) ? "" : null,
      control: { kind: "custom", body: <GestureMap key={session.id} gestures={gestures} /> },
      holds: gestureHoldings(gestures),
      below: <p className="text-[13px] leading-snug text-ink-3">{t("controls.remapCaveat")}</p>,
      card: true,
    },
    toggle(
      "siri",
      "calls",
      Mic,
      "hlVoice",
      "voiceWake",
      "0x62",
      {
        titleKey: "controls.voiceWake",
        help: t("controls.voiceWakeDesc"),
        keywordsKey: "controls2.find.siri",
      },
      (hl, on) => hl.setVoiceWake(on),
    ),
    {
      ...toggle(
        "popup",
        "devices",
        Smartphone,
        "hlPopup",
        "popupEnabled",
        "0x60",
        {
          titleKey: "controls.popupTitle",
          help: t("controls2.popup.help"),
          keywordsKey: "controls2.find.popup",
        },
        (hl, on) => hl.setPopup(on),
      ),
      card: true,
      below: <PopupBelow markKey="hlPopup" on={settings.popupEnabled} />,
    },
  );
  if (info.supportsSpatial) {
    const modes = options(t, [
      ["off", "common.off"],
      ["head-tracked", "controls.htHeadTracked"],
      ["fixed", "controls.htFixed"],
    ]);
    const set = (m: (typeof modes)[number]["value"]) =>
      write("hlSpatial", { spatialMode: m }, (hl) => hl.setSpatialMode(m));
    items.push({
      id: "spatial",
      key: "hlSpatial",
      group: "wear",
      icon: Rotate3d,
      titleKey: "controls.spatialAudio",
      keywordsKey: "controls2.find.spatial",
      tech: "0x68",
      value: labelOf(modes, settings.spatialMode),
      control: choice(modes, settings.spatialMode, set),
      tile: {
        checked: settings.spatialMode === null ? null : settings.spatialMode !== "off",
        set: (on) => set(on ? "head-tracked" : "off"),
      },
    });
  }
  items.push(
    toggle(
      "game",
      "wear",
      Gamepad2,
      "hlGame",
      "gameMode",
      "0x67",
      {
        titleKey: "controls.gameMode",
        help: t("controls.gameModeDesc"),
        keywordsKey: "controls2.find.game",
      },
      (hl, on) => hl.setGameMode(on),
    ),
    toggle(
      "inEar",
      "wear",
      Ear,
      "hlInEar",
      "inEarDetection",
      "0x65",
      {
        titleKey: "controls.inEarDetection",
        help: t("controls.inEarDetectionDesc"),
        keywordsKey: "controls2.find.inEar",
      },
      (hl, on) => hl.setInEar(on),
    ),
    {
      id: "caseSound",
      key: "caseSound",
      group: "wear",
      icon: BellOff,
      titleKey: "controls.caseChime",
      help: t("controls2.caseSoundNone"),
      keywordsKey: "controls2.find.caseSound",
      value: "",
      control: { kind: "note" },
    },
  );
  if (info.supportsHearing) {
    items.push({
      id: "hearing",
      key: "hearing",
      group: "hearing",
      icon: HeartPulse,
      titleKey: "controls2.hearing.title",
      keywordsKey: "controls2.find.hearing",
      value: "",
      control: { kind: "custom", bare: true, body: <HearingHelp key={session.id} session={session} /> },
      card: true,
    });
  }
  return items;
}
