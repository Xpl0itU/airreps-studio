import {
  AudioLines,
  BellOff,
  Check,
  Ear,
  Gamepad2,
  Hand,
  Headphones,
  MessageCircle,
  Mic,
  RefreshCw,
  Smartphone,
  Waves,
} from "lucide-react";
import { useSession, type HrSession } from "../session";
import {
  decodeAncCycleMask,
  encodeAncCycleMask,
  type HrAncCycleModes,
  type HrAncMode,
  type HrClient,
  type HrSettings,
} from "../lib/hr";
import type { MessageKey } from "../i18n";
import { useI18n } from "../i18n";
import type { IconType } from "../components/ui";
import { cx } from "../util";
import { GestureMap, type Gesture, type Side } from "./GestureMap";
import { DeviceSlider, SidePair, type SideChange } from "./SidePair";
import { gestureHoldings, levels } from "./holdings";
import { bothSides, noiseModes, onOff, options } from "./options";
import { PopupBelow } from "./PopupPreview";
import { choice, labelOf, type ControlGroupId, type ControlItem } from "./types";
import { hrWriter, pressRefused, type ControlsApi } from "./writers";

/** Pro stems: what a long press does (`EarKeyActivity.java`). 5 is "change the noise mode". */
export const NOISE_ACTION = 5;
const HOLD = [
  [NOISE_ACTION, "controls2.gesture.changeNoise"],
  [1, "controls.actVoiceControl"],
] as const satisfies ReadonlyArray<readonly [number, MessageKey]>;
/** `02`-series pairs without noise modes: what a double tap does (`EarKey02Activity.java`). */
const DOUBLE_TAP = [
  [1, "controls.actVoiceControl"],
  [2, "controls.actPlayPause"],
  [3, "controls.actNextTrack"],
  [4, "controls.actPrevTrack"],
] as const satisfies ReadonlyArray<readonly [number, MessageKey]>;

type Flag = { [K in keyof HrSettings]: HrSettings[K] extends boolean | null ? K : never }[keyof HrSettings];

/** Which noise modes a long press walks through. At least one has to stay. */
function HoldCycle({ mask, onChange }: { mask: number; onChange: (mask: number) => void }) {
  const { t } = useI18n();
  const { pending, toast } = useSession();
  const modes = decodeAncCycleMask(mask);
  const toggle = (mode: keyof HrAncCycleModes) => {
    const next = { ...modes, [mode]: !modes[mode] };
    if (!Object.values(next).some(Boolean)) {
      toast({ tone: "info", title: t("extras.hrKeepOneMode"), body: t("extras.hrKeepOneModeBody") });
      return;
    }
    onChange(encodeAncCycleMask(next));
  };
  return (
    <div className="grid grid-cols-[repeat(auto-fit,minmax(155px,1fr))] gap-2">
      {noiseModes(t, ["off", "anc", "transparency", "adaptive"]).map(({ value, label, icon: Icon }) => {
        const on = modes[value];
        return (
          <button
            key={value}
            type="button"
            role="checkbox"
            aria-checked={on}
            aria-disabled={pending.hrKeyMask || undefined}
            onClick={() => !pending.hrKeyMask && toggle(value)}
            className={cx(
              "flex min-h-11 cursor-pointer items-center gap-1.5 rounded-xl border px-2.5 py-2 text-start text-[13px] font-medium transition-colors",
              on ? "border-coral/55 bg-coral/[0.08] text-ink" : "border-line bg-well text-ink-2 hover:border-line-strong",
            )}
          >
            {Icon && <Icon size={16} className={on ? "flex-none text-coral" : "flex-none"} />}
            <span className="min-w-0 flex-1">{label}</span>
            <span
              className={cx(
                "grid size-[18px] flex-none place-items-center rounded-md border",
                on ? "border-coral bg-coral text-white" : "border-ink-3/50",
              )}
            >
              {on && <Check size={12} strokeWidth={3} />}
            </span>
          </button>
        );
      })}
    </div>
  );
}

export function hrItems(api: ControlsApi, session: HrSession): ControlItem[] {
  const { t, studio } = api;
  const { settings, info } = session;
  const write = hrWriter(api);
  const percent = (v: number) => t("controls2.percent", { value: v });
  const range = { min: 0, max: 100, format: percent };

  const toggle = (
    id: string,
    group: ControlGroupId,
    icon: IconType,
    key: string,
    field: Flag,
    tech: string,
    texts: Pick<ControlItem, "titleKey" | "keywordsKey" | "help">,
    send: (hr: HrClient, on: boolean) => Promise<Partial<HrSettings> | null>,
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
      set: (on) => write(key, { [field]: on }, (hr) => send(hr, on)),
    },
  });

  // `writeOnly` below: the earbuds have no command that reads these three back.
  const items: ControlItem[] = [];
  if (info.supportsAnc) {
    const modes = noiseModes(t, ["off", "anc", "transparency", "adaptive"]);
    const setMode = (m: HrAncMode) =>
      write(
        "hrAnc",
        { ancMode: m },
        async (hr) => {
          const ancMode = await hr.setAncModeChecked(m);
          return ancMode && { ancMode };
        },
        {
          refusal: (answer) => ({
            title: t("controls.ancNotSwitched", { label: labelOf(modes, m) ?? m }),
            body: t("controls2.noiseStayed", { mode: labelOf(modes, answer.ancMode ?? null) ?? "" }),
          }),
        },
      );
    const strength = (
      id: string,
      icon: IconType,
      key: string,
      field: "ancStrength" | "transparencyStrength",
      titleKey: MessageKey,
      ends: readonly [MessageKey, MessageKey],
      tech: string,
      send: (hr: HrClient, v: number) => Promise<Partial<HrSettings> | null>,
    ): ControlItem => {
      const stored = settings[field];
      const set = (v: number) => write(key, { [field]: v }, (hr) => send(hr, v));
      return {
        id,
        key,
        group: "noise",
        icon,
        titleKey,
        help: t(field === "ancStrength" ? "controls2.hrAncStrengthHelp" : "controls2.hrTransStrengthHelp"),
        keywordsKey: "controls2.find.strength",
        tech,
        value: stored === null ? null : percent(stored),
        control: {
          kind: "custom",
          body: stored !== null && (
            <DeviceSlider
              key={session.id}
              {...range}
              label={t(titleKey)}
              stored={stored}
              ends={[t(ends[0]), t(ends[1])]}
              write={set}
            />
          ),
        },
        holds: [levels({ id, title: t(titleKey) }, stored === null ? null : [stored], range, ({ left }) => set(left!))],
      };
    };
    items.push(
      {
        id: "noise",
        key: "hrAnc",
        group: "noise",
        icon: Waves,
        titleKey: "controls.noiseControlMode",
        keywordsKey: "controls2.find.noise",
        tech: "AT+CE",
        value: labelOf(modes, settings.ancMode),
        control: choice(modes, settings.ancMode, setMode, { tall: true }),
        card: true,
      },
      strength("ancStrength", Headphones, "hrAncStr", "ancStrength", "extras.hrAncStrength", ["extras.hrGentle", "extras.hrMaximum"], "AT+CF", (hr, v) =>
        hr.setAncStrength(v),
      ),
      strength("transStrength", Ear, "hrTransStr", "transparencyStrength", "extras.hrTransLevel", ["extras.hrSubtle", "extras.hrFullPassThrough"], "AT+CG", (hr, v) =>
        hr.setTransparencyStrength(v),
      ),
    );
  }
  if (info.supportsConversationAwareness) {
    items.push({
      ...toggle(
        "conversation",
        "noise",
        MessageCircle,
        "hrVad",
        "conversationAwareness",
        "AT+VAD",
        {
          titleKey: "controls.conversationAwareness",
          help: t("controls.conversationAwarenessHrDesc"),
          keywordsKey: "controls2.find.conversation",
        },
        (hr, on) => hr.setConversationAwareness(on),
      ),
      writeOnly: true,
    });
  }

  const { keyLeft, keyRight, ancCycleMask } = settings;
  const mapped = keyLeft !== null && keyRight !== null && ancCycleMask !== null;
  // On pairs without noise modes a long press has nothing to choose from.
  if (info.isTapLayout || info.supportsAnc) {
    const gesture: Gesture<number> = {
      id: "main",
      pattern: info.isTapLayout ? 2 : "hold",
      title: t(info.isTapLayout ? "controls2.gesture.tapTwice" : "controls.pressHold"),
      options: options<number>(t, info.isTapLayout ? DOUBLE_TAP : HOLD),
      left: mapped ? keyLeft : null,
      right: mapped ? keyRight : null,
      busy: Boolean(studio.pending.hrKeyL || studio.pending.hrKeyR || studio.pending.hrKeyMask),
      set: (side: Side, v) =>
        write(
          `hrKey${side}`,
          side === "L" ? { keyLeft: v } : { keyRight: v },
          (hr, now) =>
            hr.setKeyMapping(side === "L" ? v : now.keyLeft!, side === "R" ? v : now.keyRight!, now.ancCycleMask!),
          { mark: "gestures", refusal: () => pressRefused(t, side) },
        ),
    };
    items.push({
      id: "gestures",
      key: "gestures",
      group: "touch",
      icon: Hand,
      titleKey: "controls2.gesture.title",
      keywordsKey: "controls2.find.gestures",
      tech: "AT+CI",
      value: mapped ? "" : null,
      busyWith: "hrKeyMask",
      control: { kind: "custom", body: <GestureMap key={session.id} gestures={[gesture]} /> },
      holds: gestureHoldings([gesture]),
      card: true,
    });
  }
  if (mapped && !info.isTapLayout && info.supportsAnc && (keyLeft === NOISE_ACTION || keyRight === NOISE_ACTION)) {
    const inCycle = (mask: number) =>
      noiseModes(t, ["off", "anc", "transparency", "adaptive"])
        .filter((m) => decodeAncCycleMask(mask)[m.value])
        .map((m) => m.label)
        .join(t("common.listSep"));
    const setCycle = (mask: number) =>
      write("hrKeyMask", { ancCycleMask: mask }, (hr, now) => hr.setKeyMapping(now.keyLeft!, now.keyRight!, mask));
    items.push({
      id: "holdCycle",
      key: "hrKeyMask",
      minor: true,
      group: "touch",
      icon: RefreshCw,
      titleKey: "extras.hrCycleModes",
      help: t("extras.hrCycleDesc"),
      keywordsKey: "controls2.find.gestures",
      tech: "AT+CI",
      value: inCycle(ancCycleMask),
      control: { kind: "custom", body: <HoldCycle mask={ancCycleMask} onChange={(mask) => void setCycle(mask)} /> },
      // Four modes, one bit each. At least one has to stay.
      holds: [
        levels({ id: "holdCycle", title: t("extras.hrCycleModes") }, [ancCycleMask], { min: 1, max: 15, format: inCycle }, ({ left }) =>
          setCycle(left!),
        ),
      ],
      card: true,
    });
  }
  const { pressSensitivityLeft: pressL, pressSensitivityRight: pressR } = settings;
  const pressTitle = info.isTapLayout ? "extras.hrTapSens" : "controls.pressSensTiming";
  const pressRange = { ...range, ends: [t("controls.firm"), t("controls.light")] } as const;
  const setPress = ({ left, right }: SideChange) =>
    write(
      "hrPress",
      {
        ...(left !== undefined && { pressSensitivityLeft: left }),
        ...(right !== undefined && { pressSensitivityRight: right }),
      },
      // One command holds both sides, so the other one is sent along as it is.
      (hr, now) => hr.setPressSensitivity(left ?? now.pressSensitivityLeft!, right ?? now.pressSensitivityRight!),
    );
  items.push({
    id: "pressStrength",
    key: "hrPress",
    group: "touch",
    icon: AudioLines,
    titleKey: pressTitle,
    help: t("extras.hrSensDesc"),
    keywordsKey: "controls2.find.pressStrength",
    tech: "AT+CJ",
    value: pressL === null || pressR === null ? null : bothSides(t, pressL, pressR, percent),
    control: {
      kind: "custom",
      body: pressL !== null && pressR !== null && (
        <SidePair
          key={session.id}
          {...pressRange}
          label={t(pressTitle)}
          left={pressL}
          right={pressR}
          write={setPress}
        />
      ),
    },
    holds: [
      levels({ id: "pressStrength", title: t(pressTitle) }, pressL === null || pressR === null ? null : [pressL, pressR], pressRange, setPress),
    ],
    card: true,
  });

  if (info.supportsHeadGestures) {
    const accept = options(t, [
      ["nod", "controls.nodAccepts"],
      ["shake", "controls.shakeAccepts"],
    ]);
    items.push(
      {
        ...toggle(
          "headGestures",
          "calls",
          Hand,
          "hrHead",
          "headGestures",
          "AT+HEAD",
          {
            titleKey: "controls.headGestures",
            help: t("controls.headGesturesDesc"),
            keywordsKey: "controls2.find.headGestures",
          },
          (hr, on) => hr.setHeadGestures(on),
        ),
        writeOnly: true,
      },
      {
        id: "headAnswer",
        key: "hrHeadAction",
        minor: true,
        group: "calls",
        icon: Hand,
        titleKey: "controls.answerCallsWith",
        help: t(settings.headGestures === false ? "controls2.headNeedsSwitch" : "controls.otherMotionDeclines"),
        keywordsKey: "controls2.find.headGestures",
        tech: "AT+YES · AT+NO",
        value: labelOf(accept, settings.headGestureAccept),
        writeOnly: true,
        disabled: settings.headGestures === false,
        control: choice(accept, settings.headGestureAccept, (action) =>
          write("hrHeadAction", { headGestureAccept: action }, (hr) => hr.setHeadGestureAccept(action)),
        ),
      },
    );
  }
  items.push(
    toggle(
      "siri",
      "calls",
      Mic,
      "hrVoice",
      "voiceWake",
      "AT+CK",
      {
        titleKey: "controls.heySiri",
        help: t("controls.heySiriDesc"),
        keywordsKey: "controls2.find.siri",
      },
      (hr, on) => hr.setVoiceWake(on),
    ),
    {
      ...toggle(
        "popup",
        "devices",
        Smartphone,
        "hrPopup",
        "popupEnabled",
        "AT+CO",
        {
          titleKey: "controls.popupTitle",
          help: t("controls2.popup.help"),
          keywordsKey: "controls2.find.popup",
        },
        (hr, on) => hr.setPopup(on),
      ),
      card: true,
      below: <PopupBelow markKey="hrPopup" on={settings.popupEnabled} />,
    },
    toggle(
      "game",
      "wear",
      Gamepad2,
      "hrGame",
      "gameMode",
      "AT+CL",
      {
        titleKey: "controls.gameMode",
        help: t("controls.gameModeDesc"),
        keywordsKey: "controls2.find.game",
      },
      (hr, on) => hr.setGameMode(on),
    ),
    toggle(
      "inEar",
      "wear",
      Ear,
      "hrInEar",
      "inEarDetection",
      "AT+CD",
      {
        titleKey: "controls.inEarDetection",
        help: t("controls.inEarDetectionDesc"),
        keywordsKey: "controls2.find.inEar",
      },
      (hr, on) => hr.setInEarDetection(on),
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
  return items;
}
