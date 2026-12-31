import {
  ArrowLeftRight,
  AudioLines,
  Bell,
  BellOff,
  BellRing,
  Crown,
  Ear,
  Gamepad2,
  Gauge,
  Hand,
  Headphones,
  MessageCircle,
  Mic,
  MonitorSmartphone,
  Palette,
  PhoneOff,
  Rotate3d,
  Ruler,
  SlidersHorizontal,
  Smartphone,
  Sparkles,
  Timer,
  TouchpadOff,
  Waves,
  Wind,
} from "lucide-react";
import type { YfySession } from "../session";
import { projectOf } from "../lib/identityGuard";
import {
  HEY_SIRI_DROPS,
  IN_EAR_SENSITIVITY_DEFAULT,
  PRESS_SENSITIVITY_DEFAULT,
  YFY_865_10_NOOP_SETTING_IDS,
  YFY_SETTING_ID,
  isYfy86510,
  type AncButtonMode,
  type AncMode,
  type HeadTrackingMode,
  type YfySettings,
} from "../lib/yfy";
import { lacksPopup } from "../firmware/installedCheck";
import type { MessageKey } from "../i18n";
import type { IconType } from "../components/ui";
import { GestureMap, type Gesture, type Side } from "./GestureMap";
import { DeviceSlider, SidePair, type SideChange } from "./SidePair";
import { gestureHoldings, levels, namedChoice } from "./holdings";
import { bothSides, noiseModes, onOff, options } from "./options";
import { PopupBelow } from "./PopupPreview";
import { SwitchSetup } from "./SwitchSetup";
import { ChimeVolume, FineLevel, FitTest, OutsideNoise, SoundDelay, chimeVolumeHolding } from "./tigerBuilderExpert";
import { AncDeltaEditor } from "./AncDeltaEditor";
import { choice, labelOf, type ControlGroupId, type ControlItem } from "./types";
import { pressRefused, yfyWriter, type ControlsApi } from "./writers";

type T = ControlsApi["t"];

/**
 * 865.10-family builds (incl. S865 and ULTRA variants) keep 2–3 device multipoint and iCloud
 * Connect permanently active and answer 0xFF for setting 36: there is no switch to show.
 */
const MULTIPOINT_BUILTIN_FW = /865\.10\b|\bS865/i;

function isMultipointBuiltIn(info: YfySession["info"]): boolean {
  const tags = [info.firmwareVersion, info.fotaCompany, info.modelNumber, ...(info.buildInfo ?? [])];
  return MULTIPOINT_BUILTIN_FW.test(tags.filter(Boolean).join(" "));
}

const DOUBLE_PRESS = [
  [0, "controls.actVoiceControl"],
  [1, "controls.actPlayPause"],
  [2, "controls.actNextTrack"],
  [3, "controls.actPrevTrack"],
  [4, "controls2.gesture.nothing"],
] as const satisfies ReadonlyArray<readonly [number, MessageKey]>;
const LONG_PRESS = [
  [0, "controls.actVoiceControl"],
  [1, "controls.actAncTrans"],
  [2, "controls.actAncOffTrans"],
  [3, "controls.actOffTransAdaptive"],
  [11, "controls.actCycleAll4"],
] as const satisfies ReadonlyArray<readonly [number, MessageKey]>;
const TRIPLE_PRESS = [
  [0, "controls2.gesture.nothing"],
  [1, "controls.actAncTrans"],
  [2, "controls.actAncOffTrans"],
] as const satisfies ReadonlyArray<readonly [number, MessageKey]>;
const FIVE_PRESS = [
  [0, "controls2.gesture.nothing"],
  [1, "controls.actToggleGameMode"],
] as const satisfies ReadonlyArray<readonly [number, MessageKey]>;

/** Setting 25 on AirPods Max. */
const NOISE_BUTTON = [
  [0, "controls2.noiseButton.ancOff"],
  [1, "controls2.noiseButton.transOff"],
  [2, "controls2.noiseButton.ancTrans"],
  [3, "controls2.noiseButton.all"],
] as const satisfies ReadonlyArray<readonly [AncButtonMode, MessageKey]>;
/** Setting 27: the first generation has the first five. */
const MAX_STYLES = [
  [0, "controls2.style.black"],
  [1, "controls2.style.white"],
  [2, "controls2.style.green"],
  [3, "controls2.style.blue"],
  [4, "controls2.style.pink"],
  [5, "controls2.style.midnight"],
  [6, "controls2.style.starlight"],
  [7, "controls2.style.blue2"],
  [8, "controls2.style.orange"],
  [9, "controls2.style.purple"],
] as const satisfies ReadonlyArray<readonly [number, MessageKey]>;

/** Settings 4–7 and 12–15: field, setting number, and the name of the write. */
const PRESSES = [
  { id: "double", pattern: 2, titleKey: "controls.doubleTap", table: DOUBLE_PRESS, fields: ["doubleTapL", "doubleTapR"], first: 4, keys: ["dtL", "dtR"] },
  { id: "hold", pattern: "hold", titleKey: "controls.pressHold", table: LONG_PRESS, fields: ["pressL", "pressR"], first: 6, keys: ["lpL", "lpR"] },
  { id: "triple", pattern: 3, titleKey: "controls.tripleTap", table: TRIPLE_PRESS, fields: ["tripleTapL", "tripleTapR"], first: 12, keys: ["ttL", "ttR"] },
  { id: "five", pattern: 5, titleKey: "controls.fiveTaps", table: FIVE_PRESS, fields: ["fiveTapL", "fiveTapR"], first: 14, keys: ["ftL", "ftR"] },
] as const;

/** Each side is a setting of its own. Stops when the first one was refused. */
async function eachSide(
  { left, right }: SideChange,
  write: (side: Side, v: number) => Promise<boolean>,
): Promise<boolean> {
  if (left !== undefined && !(await write("L", left))) return false;
  return right === undefined || write("R", right);
}

const setting = (t: T, ...ids: number[]) => t("controls2.tech.setting", { id: ids.join(", ") });

export function yfyItems(api: ControlsApi, session: YfySession): ControlItem[] {
  const { t, studio } = api;
  const { settings, info, yfy } = session;
  const write = yfyWriter(api);
  /** Settings without a flag of their own say 0xFF, or nothing, when the firmware does not have them. */
  const has = (id: number) => settings.raw.length > id && settings.raw[id] !== 0xff;
  /** 865.10 answers these as if all was well and does nothing. */
  const ignores = (id: number) => isYfy86510(info.firmwareVersion) && YFY_865_10_NOOP_SETTING_IDS.includes(id);

  /** A plain on/off setting. */
  const toggle = (
    id: string,
    group: ControlGroupId,
    icon: IconType,
    key: string,
    field: { [K in keyof YfySettings]: YfySettings[K] extends boolean ? K : never }[keyof YfySettings],
    settingId: number,
    texts: Pick<ControlItem, "titleKey" | "keywordsKey" | "help">,
    set: (on: boolean) => Promise<boolean> = (on) =>
      write(key, (y) => y.setSetting(settingId, on ? 1 : 0), (next) => next[field] === on),
  ): ControlItem => ({
    id,
    key,
    group,
    icon,
    ...texts,
    tech: setting(t, settingId),
    value: onOff(t, settings[field]),
    control: { kind: "switch", checked: settings[field], set },
    holds: ignores(settingId) ? [] : undefined,
  });

  // In the order of the pages; the functions below are one page each.
  return [
    ...noiseItems(),
    ...touchItems(),
    ...callItems(),
    ...deviceItems(),
    ...wearItems(),
    ...expertItems(),
  ];

  function noiseItems(): ControlItem[] {
    const modes = noiseModes(t, ["off", "anc", "transparency", "adaptive"]);
    const setMode = (m: AncMode) =>
      write("anc", (y) => y.setAncMode(m), (next) => next.ancMode === m, {
        refusal: (next) => ({
          title: t("controls.ancNotSwitched", { label: labelOf(modes, m) ?? m }),
          body: t(next.inEarDetection ? "controls.ancNotSwitchedInEar" : "controls.ancNotSwitchedKept"),
        }),
      });
    const wind = options(t, [
      [0, "controls.windSensLow"],
      [1, "controls.windSensMedium"],
      [2, "controls.windSensHigh"],
    ]);
    const types = options(
      t,
      yfy.capabilities?.isAb157xAncScene
        ? [
            [1, "controls.ancSceneDefault"],
            [2, "controls.ancSceneIndoor"],
            [3, "controls.ancSceneOutdoor"],
          ]
        : [
            [1, "controls.ancSceneDeep"],
            [2, "controls.ancSceneBalanced"],
            [3, "controls.ancSceneMild"],
          ],
    );
    const items: ControlItem[] = [];
    if (has(YFY_SETTING_ID.ANC_MODE)) {
      items.push({
        id: "noise",
        key: "anc",
        group: "noise",
        icon: Waves,
        titleKey: "controls.noiseControlMode",
        keywordsKey: "controls2.find.noise",
        tech: setting(t, YFY_SETTING_ID.ANC_MODE),
        value: labelOf(modes, settings.ancMode),
        control: choice(modes, settings.ancMode, setMode, { tall: true }),
        card: true,
      });
    }
    if (settings.adaptiveAncSupported) {
      items.push(
        toggle("adaptiveAnc", "noise", Sparkles, "adaptiveAnc", "adaptiveAnc", YFY_SETTING_ID.ADAPTIVE_ANC, {
          titleKey: "controls.adaptiveAnc",
          help: t("controls.adaptiveAncDesc"),
          keywordsKey: "controls2.find.adaptiveAnc",
        }),
      );
    }
    if (settings.vividTransparencySupported) {
      items.push(
        toggle("vivid", "noise", Ear, "vivid", "vividTransparency", YFY_SETTING_ID.VIVID_TRANSPARENCY, {
          titleKey: "controls.vividTransparency",
          help: t("controls.vividTransparencyDesc"),
          keywordsKey: "controls2.find.vivid",
        }),
      );
    }
    if (settings.windNoiseSupported) {
      items.push(
        toggle("wind", "noise", Wind, "wind", "windNoiseReduction", YFY_SETTING_ID.WIND_NOISE, {
          titleKey: "controls.windNoise",
          help: t("controls.windNoiseDesc"),
          keywordsKey: "controls2.find.wind",
        }),
      );
    }
    if (settings.windSensitivitySupported) {
      items.push({
        id: "windStrength",
        key: "windSens",
        minor: true,
        group: "noise",
        icon: Wind,
        titleKey: "controls.windSensitivity",
        help: settings.windNoiseReduction ? undefined : t("controls2.windNeedsSwitch"),
        keywordsKey: "controls2.find.wind",
        tech: setting(t, YFY_SETTING_ID.WIND_NOISE_SENSITIVITY),
        value: labelOf(wind, settings.windSensitivity),
        disabled: !settings.windNoiseReduction,
        control: choice(wind, settings.windSensitivity, (v) =>
          write("windSens", (y) => y.setWindSensitivity(v), (next) => next.windSensitivity === v),
        ),
      });
    }
    if (settings.conversationAwarenessSupported) {
      items.push(
        toggle(
          "conversation",
          "noise",
          MessageCircle,
          "conv",
          "conversationAwareness",
          YFY_SETTING_ID.CONVERSATION_AWARENESS,
          {
            titleKey: "controls.conversationAwareness",
            help: t("controls.conversationAwarenessDesc"),
            keywordsKey: "controls2.find.conversation",
          },
          (on) =>
            write("conv", (y) => y.setConversationAwareness(on), (next) => next.conversationAwareness === on, {
              refusal: () => ({
                title: t("controls.conversationAwarenessFailed"),
                body: t("controls.conversationAwarenessKept"),
              }),
            }),
        ),
      );
    }
    if (!settings.adaptiveAnc && has(YFY_SETTING_ID.ANC_FILTER)) {
      const setType = (v: number) =>
        write("ancFilter", (y) => y.setAncFilter(v as 1 | 2 | 3), (next) => next.ancFilter === v, {
          refusal: () => ({
            title: t("controls.ancSceneNotChanged"),
            body: t("controls.ancSceneNotChangedBody"),
          }),
        });
      items.push({
        id: "ancType",
        key: "ancFilter",
        group: "noise",
        icon: SlidersHorizontal,
        titleKey: "controls.ancScene",
        help: t("controls.ancSceneHint"),
        keywordsKey: "controls2.find.ancType",
        tech: setting(t, YFY_SETTING_ID.ANC_FILTER),
        value: labelOf(types, settings.ancFilter),
        control: choice(types, settings.ancFilter, setType),
        // The same number is another type on another chip.
        holds: [
          namedChoice({ id: "ancType", title: t("controls.ancScene") }, types, [settings.ancFilter], (_, v) => setType(v)),
        ],
      });
    }
    return items;
  }

  function touchItems(): ControlItem[] {
    const presses = PRESSES.filter(
      ({ id, first }) => has(first) && has(first + 1) && (id !== "five" || settings.fiveTapSupported),
    );
    const gestures = presses.map(
      ({ id, pattern, titleKey, table, fields, first, keys }): Gesture<number> => ({
        id,
        pattern,
        title: t(titleKey),
        options: options<number>(t, table),
        left: settings[fields[0]],
        right: settings[fields[1]],
        busy: Boolean(studio.pending[keys[0]] || studio.pending[keys[1]]),
        set: (side: Side, value) => {
          const at = side === "L" ? 0 : 1;
          return write(keys[at], (y) => y.setSetting(first + at, value), (next) => next[fields[at]] === value, {
            mark: "gestures",
            refusal: () => pressRefused(t, side),
          });
        },
      }),
    );
    const items: ControlItem[] = [];
    if (gestures.length) {
      items.push({
        id: "gestures",
        key: "gestures",
        group: "touch",
        icon: Hand,
        titleKey: "controls2.gesture.title",
        keywordsKey: "controls2.find.gestures",
        tech: setting(t, ...presses.flatMap((p) => [p.first, p.first + 1])),
        value: "",
        control: { kind: "custom", body: <GestureMap key={session.id} gestures={gestures} /> },
        holds: gestureHoldings(gestures.filter((_, i) => !ignores(presses[i].first))),
        below: <p className="text-[13px] leading-snug text-ink-3">{t("controls.remapCaveat")}</p>,
        card: true,
      });
    }
    if (settings.pressSensitivitySupported) {
      const percent = (v: number) => t("controls2.percent", { value: v });
      // 1% = firmest press, 100% = lightest press (FlyCC, verified on Pro 3 V7 TB).
      const range = { min: 1, max: 100, format: percent, ends: [t("controls.firm"), t("controls.light")] } as const;
      const title = t("controls.pressSensTiming");
      const side = (which: Side, v: number) => {
        const field = which === "L" ? "pressSensitivityL" : "pressSensitivityR";
        return write(`press${which}`, (y) => y.setPressSensitivity(which, v), (next) => next[field] === v, {
          mark: "press",
          refusal: (next) => ({
            title: t("controls.pressNotApplied", { side: t(which === "L" ? "common.left" : "common.right") }),
            body: t("controls.pressNotAppliedBody", { value: next[field] }),
          }),
        });
      };
      items.push({
        id: "pressStrength",
        key: "press",
        group: "touch",
        icon: AudioLines,
        titleKey: "controls.pressSensTiming",
        help: t("controls.pressSensDesc"),
        keywordsKey: "controls2.find.pressStrength",
        tech: setting(t, YFY_SETTING_ID.PRESS_SENSITIVITY_L, YFY_SETTING_ID.PRESS_SENSITIVITY_R),
        value: bothSides(t, settings.pressSensitivityL, settings.pressSensitivityR, percent),
        control: {
          kind: "custom",
          body: (
            <SidePair
              key={session.id}
              {...range}
              label={title}
              left={settings.pressSensitivityL}
              right={settings.pressSensitivityR}
              standard={PRESS_SENSITIVITY_DEFAULT}
              write={(change) => eachSide(change, side)}
            />
          ),
        },
        holds: [
          levels({ id: "pressStrength", title }, [settings.pressSensitivityL, settings.pressSensitivityR], range, (change) =>
            eachSide(change, side),
          ),
        ],
        card: true,
      });
    }
    if (settings.pressTimingSupported) {
      const speeds = options(t, [
        [0, "controls.speedDefault"],
        [1, "controls.speedSlow"],
        [2, "controls.speedSlowest"],
      ]);
      const holds = options(t, [
        [0, "controls.holdDefault"],
        [1, "controls.holdShorter"],
        [2, "controls.holdShortest"],
      ]);
      items.push(
        {
          id: "pressSpeed",
          key: "pressTiming",
          group: "touch",
          icon: Timer,
          titleKey: "controls.pressSpeed",
          help: t("controls.pressSpeedHint"),
          keywordsKey: "controls2.find.pressSpeed",
          tech: setting(t, YFY_SETTING_ID.PRESS_TIMING),
          value: labelOf(speeds, settings.pressSpeed),
          // Both halves of one setting: one change has to be stored before the next.
          busyWith: "holdTime",
          control: choice(speeds, settings.pressSpeed, (v) =>
            write("pressTiming", (y, now) => y.setPressTiming(v, now.holdDuration), (next) => next.pressSpeed === v),
          ),
        },
        {
          id: "holdTime",
          key: "holdTime",
          minor: true,
          group: "touch",
          icon: Timer,
          titleKey: "controls.pressHoldDuration",
          keywordsKey: "controls2.find.pressSpeed",
          tech: setting(t, YFY_SETTING_ID.PRESS_TIMING),
          value: labelOf(holds, settings.holdDuration),
          busyWith: "pressTiming",
          control: choice(holds, settings.holdDuration, (v) =>
            write("holdTime", (y, now) => y.setPressTiming(now.pressSpeed, v), (next) => next.holdDuration === v),
          ),
        },
      );
    }
    if (settings.touchWhileWornSupported) {
      items.push(
        toggle("touchWorn", "touch", TouchpadOff, "touchWorn", "touchWhileWorn", YFY_SETTING_ID.TOUCH_WHILE_WORN, {
          titleKey: "controls.touchOnlyWhenWorn",
          help: t("controls.touchOnlyWhenWornDesc"),
          keywordsKey: "controls2.find.touchWorn",
        }),
      );
    }
    return items;
  }

  function callItems(): ControlItem[] {
    const items: ControlItem[] = [];
    if (settings.headGesturesSupported) {
      const accept = options(t, [
        ["nod", "controls.nodAccepts"],
        ["shake", "controls.shakeAccepts"],
      ]);
      const answer = settings.headGestureAcceptShake ? "shake" : "nod";
      items.push(
        {
          ...toggle(
            "headGestures",
            "calls",
            Hand,
            "headGestures",
            "headGestures",
            YFY_SETTING_ID.HEAD_GESTURES,
            {
              titleKey: "controls.headGestures",
              help: t("controls.headGesturesDesc"),
              keywordsKey: "controls2.find.headGestures",
            },
            (on) =>
              write(
                "headGestures",
                (y, now) => y.setHeadGestures(on, now.headGesturesRaw),
                (next) => next.headGestures === on,
              ),
          ),
          // Both halves of one setting: one change has to be stored before the next.
          busyWith: "gestureAccept",
        },
        {
          id: "headAnswer",
          key: "gestureAccept",
          minor: true,
          group: "calls",
          icon: Hand,
          titleKey: "controls.answerCallsWith",
          help: t(settings.headGestures ? "controls.otherMotionDeclines" : "controls2.headNeedsSwitch"),
          keywordsKey: "controls2.find.headGestures",
          tech: setting(t, YFY_SETTING_ID.HEAD_GESTURES),
          value: labelOf(accept, answer),
          busyWith: "headGestures",
          disabled: !settings.headGestures,
          control: choice(accept, answer, (v) =>
            write(
              "gestureAccept",
              (y, now) => y.setHeadGestureAccept(v === "shake", now.headGesturesRaw),
              (next) => next.headGestureAcceptShake === (v === "shake"),
            ),
          ),
        },
      );
    }
    if (settings.endCallSupported) {
      const presses = options(t, [
        [0, "extras.endCallOnce"],
        [1, "extras.endCallTwice"],
      ]);
      items.push({
        id: "endCall",
        key: "endCall",
        group: "calls",
        icon: PhoneOff,
        titleKey: "extras.endCallGesture",
        help: t(settings.endCall === 0 ? "extras.endCallOnceDesc" : "extras.endCallTwiceDesc"),
        keywordsKey: "controls2.find.endCall",
        tech: setting(t, YFY_SETTING_ID.END_CALL),
        value: labelOf(presses, settings.endCall),
        control: choice(presses, settings.endCall, (v) =>
          write("endCall", (y) => y.setEndCall(v === 1 ? 1 : 0), (next) => next.endCall === v),
        ),
      });
    }
    if (settings.heySiriSupported) {
      items.push(
        toggle("siri", "calls", Mic, "siri", "heySiri", YFY_SETTING_ID.HEY_SIRI, {
          titleKey: "controls.heySiri",
          help: t(HEY_SIRI_DROPS.has(projectOf(info) ?? "") ? "controls2.siri.drops" : "controls.heySiriDesc"),
          keywordsKey: "controls2.find.siri",
        }),
      );
    }
    return items;
  }

  function deviceItems(): ControlItem[] {
    const builtIn = settings.empEnabled === null && isMultipointBuiltIn(info);
    const noPopup = lacksPopup(session);
    const items: ControlItem[] = [
      {
        id: "popup",
        key: "popup",
        group: "devices",
        icon: Smartphone,
        titleKey: "controls.popupTitle",
        help: t("controls2.popup.help"),
        keywordsKey: "controls2.find.popup",
        tech: setting(t, YFY_SETTING_ID.POPUP_OFF),
        value: onOff(t, settings.popupEnabled),
        control: {
          kind: "switch",
          checked: settings.popupEnabled,
          set: (on) =>
            write("popup", async (y) => (await y.setPopup(on)).settings, (next) => next.popupEnabled === on, {
              refusal: noPopup
                ? () => ({ title: t("controls.popupIgnoredToast"), body: t("controls.popupUnpatchedBody") })
                : undefined,
            }),
        },
        blocked: noPopup ? { state: t("controls2.popup.needsUpdate"), open: "firmware" } : undefined,
        card: true,
        below: <PopupBelow markKey="popup" on={settings.popupEnabled} unpatched={noPopup} />,
      },
      {
        id: "twoDevices",
        key: "emp",
        group: "devices",
        icon: MonitorSmartphone,
        titleKey: "controls.multipoint",
        help: t(
          settings.empSwitchSupported
            ? "controls.multipointDesc"
            : builtIn
              ? "controls.empBuiltInNotice"
              : "controls.empUnknownNotice",
        ),
        keywordsKey: "controls2.find.twoDevices",
        tech: setting(t, YFY_SETTING_ID.EMP_MULTIPOINT),
        value: settings.empSwitchSupported
          ? onOff(t, settings.empEnabled)
          : t(builtIn ? "controls.empAlwaysOn" : "common.notReported"),
        busyWith: "switchSetup",
        control: settings.empSwitchSupported
          ? {
              kind: "switch",
              checked: settings.empEnabled,
              set: (on) => write("emp", (y) => y.setEmpMultipoint(on), (next) => next.empEnabled === on),
            }
          : {
              kind: "note",
              badge: (
                <span className={builtIn ? "badge badge-ok whitespace-nowrap" : "badge whitespace-nowrap"}>
                  {t(builtIn ? "controls.empAlwaysOn" : "common.notReported")}
                </span>
              ),
            },
        // One press for both steps, offered while something is left to switch on.
        below:
          settings.empSwitchSupported && settings.empEnabled === false && settings.empModeSupported ? (
            <SwitchSetup
              busy={Boolean(studio.pending.switchSetup)}
              onSetUp={() =>
                void write("switchSetup", (y) => y.configureSmartSwitching(), (next) => next.empEnabled === true, {
                  mark: "emp",
                })
              }
            />
          ) : undefined,
      },
    ];
    if (settings.empModeSupported) {
      const off = settings.empSwitchSupported && settings.empEnabled === false;
      const modes = options(t, [
        ["smart", "controls.smartEmp"],
        ["normal", "controls.normalEmp"],
      ]);
      items.push({
        id: "switching",
        key: "empMode",
        minor: true,
        group: "devices",
        icon: ArrowLeftRight,
        titleKey: "controls.switchingMode",
        help: t(
          off
            ? "controls2.switchingNeedsTwo"
            : settings.empMode === "smart"
              ? "controls.smartEmpHint"
              : "controls.normalEmpHint",
        ),
        keywordsKey: "controls2.find.twoDevices",
        tech: setting(t, YFY_SETTING_ID.EMP_MODE),
        value: labelOf(modes, settings.empMode),
        busyWith: "switchSetup",
        disabled: off,
        control: choice(modes, settings.empMode, (m) =>
          write("empMode", (y) => y.setEmpMode(m === "smart" ? "smart" : "normal"), (next) => next.empMode === m),
        ),
      });
    }
    return items;
  }

  function wearItems(): ControlItem[] {
    const items: ControlItem[] = [];
    if (settings.headTrackingSupported) {
      const modes = options<HeadTrackingMode>(t, [
        ["off", "common.off"],
        ["head-tracked", "controls.htHeadTracked"],
        ["fixed", "controls.htFixed"],
      ]);
      const set = (m: HeadTrackingMode) =>
        write("ht", (y) => y.setHeadTracking(m), (next) => next.headTracking === m, {
          refusal: (next) => ({
            title: t("controls.htNotSwitched", { label: labelOf(modes, m) ?? m }),
            body: t("controls.htNotSwitchedBody", { kept: labelOf(modes, next.headTracking) ?? next.headTracking }),
          }),
        });
      items.push({
        id: "spatial",
        key: "ht",
        group: "wear",
        icon: Rotate3d,
        titleKey: "controls.spatialAudio",
        help: t("controls.htBothBudsHint"),
        keywordsKey: "controls2.find.spatial",
        tech: setting(t, YFY_SETTING_ID.SPATIAL_HEAD_TRACKING),
        value: labelOf(modes, settings.headTracking),
        control: choice(modes, settings.headTracking, set),
        tile: {
          checked: settings.headTracking !== "off",
          set: (on) => set(on ? "head-tracked" : "off"),
        },
      });
    }
    if (settings.gameModeSupported) {
      items.push(
        toggle("game", "wear", Gamepad2, "game", "gameMode", YFY_SETTING_ID.GAME_MODE, {
          titleKey: "controls.gameMode",
          help: t("controls.gameModeDesc"),
          keywordsKey: "controls2.find.game",
        }),
      );
    }
    if (settings.inEarDetectionSupported) {
      items.push(
        toggle("inEar", "wear", Ear, "inEar", "inEarDetection", YFY_SETTING_ID.IN_EAR_DETECTION, {
          titleKey: "controls.inEarDetection",
          help: t(settings.isAirPodsMax ? "controls.inEarDetectionDesc.headset" : "controls.inEarDetectionDesc"),
          keywordsKey: "controls2.find.inEar",
        }),
      );
    }
    if (settings.inEarSensitivitySupported) items.push(earSensorItem());
    if (settings.caseChimeSupported) {
      items.push(
        toggle("caseSound", "wear", Bell, "chime", "caseChime", YFY_SETTING_ID.CASE_CHIME, {
          titleKey: "controls.caseChime",
          help: t("controls.caseChimeDesc"),
          keywordsKey: "controls2.find.caseSound",
        }),
      );
    } else {
      items.push({
        id: "caseSound",
        key: "chime",
        group: "wear",
        icon: BellOff,
        titleKey: "controls.caseChime",
        help: t("controls2.caseSoundNone"),
        keywordsKey: "controls2.find.caseSound",
        value: "",
        control: { kind: "note" },
      });
    }
    items.push({
      id: "chimeVolume",
      key: "chimeVolume",
      group: "wear",
      icon: BellRing,
      titleKey: "dsp.chimeTitle",
      help: t("dsp.chimeDesc"),
      keywordsKey: "controls2.find.chimeVolume",
      tech: "NVKEY 0xE084",
      value: "",
      control: { kind: "custom", body: <ChimeVolume key={session.id} session={session} /> },
      holds: [chimeVolumeHolding(api, session)],
    });
    if (settings.leftRightAdaptSupported) {
      items.push(
        toggle(
          "eitherLeads",
          "wear",
          ArrowLeftRight,
          "lr",
          "leftRightAdapt",
          YFY_SETTING_ID.LEFT_RIGHT_ADAPT,
          {
            titleKey: "controls.autoSwitchLr",
            help: t("controls.autoSwitchLrDesc"),
            keywordsKey: "controls2.find.eitherLeads",
          },
          (on) => write("lr", (y) => y.setLeftRightAdapt(on, true), (next) => next.leftRightAdapt === on),
        ),
      );
    }
    return [...items, ...maxItems()];
  }

  function earSensorItem(): ControlItem {
    const percent = (v: number) => t("controls2.percent", { value: v });
    const title = t("extras.inEarSensTitle");
    const side = (which: Side, v: number) => {
      const field = which === "L" ? "inEarSensitivityL" : "inEarSensitivityR";
      return write(`inEarSens${which}`, (y) => y.setInEarSensitivity(which, v), (next) => next[field] === v, {
        mark: "inEarSens",
      });
    };
    const range = { min: 0, max: 100, format: percent, ends: [t("extras.lessSensitive"), t("extras.moreSensitive")] } as const;
    const slider = { ...range, label: title };
    const { inEarSensitivityL: left, inEarSensitivityR: right } = settings;
    return {
      id: "earSensor",
      key: "inEarSens",
      minor: true,
      group: "wear",
      icon: Gauge,
      titleKey: "extras.inEarSensTitle",
      help: t(settings.isAirPodsMax ? "extras.inEarSensDesc.headset" : "extras.inEarSensDesc", {
        value: IN_EAR_SENSITIVITY_DEFAULT,
      }),
      keywordsKey: "controls2.find.inEar",
      tech: setting(t, YFY_SETTING_ID.IN_EAR_SENSITIVITY_L, YFY_SETTING_ID.IN_EAR_SENSITIVITY_R),
      // Headphones have one sensor, stored as the left one.
      value: settings.isAirPodsMax ? percent(left) : bothSides(t, left, right, percent),
      control: {
        kind: "custom",
        body: settings.isAirPodsMax ? (
          <DeviceSlider key={session.id} {...slider} stored={left} write={(v) => side("L", v)} />
        ) : (
          <SidePair
            key={session.id}
            {...slider}
            left={left}
            right={right}
            standard={IN_EAR_SENSITIVITY_DEFAULT}
            write={(change) => eachSide(change, side)}
          />
        ),
      },
      holds: ignores(YFY_SETTING_ID.IN_EAR_SENSITIVITY_L)
        ? []
        : [
            levels({ id: "earSensor", title }, settings.isAirPodsMax ? [left] : [left, right], range, (change) =>
              eachSide(change, side),
            ),
          ],
    };
  }

  function maxItems(): ControlItem[] {
    const items: ControlItem[] = [];
    if (settings.digitalCrownSupported) {
      const ways = options(t, [
        [0, "extras.crownBackToFront"],
        [1, "extras.crownFrontToBack"],
      ]);
      items.push({
        id: "crown",
        key: "crown",
        group: "wear",
        icon: Crown,
        titleKey: "extras.crownEyebrow",
        help: t("extras.crownDesc"),
        keywordsKey: "controls2.find.crown",
        tech: setting(t, YFY_SETTING_ID.DIGITAL_CROWN),
        value: labelOf(ways, settings.digitalCrown),
        control: choice(ways, settings.digitalCrown, (v) =>
          write("crown", (y) => y.setDigitalCrown(v === 1 ? 1 : 0), (next) => next.digitalCrown === v),
        ),
      });
    }
    if (settings.ancButtonSupported) {
      const cycles = options<AncButtonMode>(t, NOISE_BUTTON);
      items.push({
        id: "noiseButton",
        key: "ancBtn",
        group: "wear",
        icon: Headphones,
        titleKey: "extras.ancBtnEyebrow",
        help: t("extras.ancBtnDesc"),
        keywordsKey: "controls2.find.noiseButton",
        tech: setting(t, YFY_SETTING_ID.ANC_BUTTON),
        value: labelOf(cycles, settings.ancButton),
        control: choice(
          cycles,
          settings.ancButton,
          (v) => write("ancBtn", (y) => y.setAncButton(v), (next) => next.ancButton === v),
          { list: true },
        ),
      });
    }
    if (settings.maxColorSupported) {
      const styles = options<number>(t, settings.maxColorIsGen2 ? MAX_STYLES : MAX_STYLES.slice(0, 5));
      items.push({
        id: "headsetStyle",
        key: "maxColor",
        group: "wear",
        icon: Palette,
        titleKey: "extras.maxStyleEyebrow",
        help: t("extras.maxStyleAria"),
        keywordsKey: "controls2.find.headsetStyle",
        tech: setting(t, YFY_SETTING_ID.MAX_COLOR),
        value: labelOf(styles, settings.maxColor),
        control: choice(
          styles,
          settings.maxColor,
          (v) => write("maxColor", (y) => y.setMaxColor(v), (next) => next.maxColor === v),
          { list: true },
        ),
      });
    }
    return items;
  }

  function expertItems(): ControlItem[] {
    const expert = (
      item: Pick<ControlItem, "id" | "icon" | "titleKey" | "help" | "keywordsKey" | "tech"> & { body: ControlItem["below"] },
    ): ControlItem => {
      const { body, ...rest } = item;
      return { ...rest, key: item.id, group: "expert", value: "", control: { kind: "custom", body }, card: true };
    };
    return [
      expert({
        id: "fineLevel",
        icon: SlidersHorizontal,
        titleKey: "dsp.gainTitle",
        help: t("dsp.gainDesc"),
        keywordsKey: "controls2.find.fineLevel",
        tech: "NVKEY 0xE1E0",
        body: <FineLevel key={session.id} session={session} />,
      }),
      expert({
        id: "ancDelta",
        icon: SlidersHorizontal,
        titleKey: "ancDelta.title",
        help: t("ancDelta.desc"),
        keywordsKey: "controls2.find.fineLevel",
        tech: "NVKEY 0xFC23",
        body: <AncDeltaEditor key={session.id} session={session} />,
      }),
      expert({
        id: "soundDelay",
        icon: Gauge,
        titleKey: "dsp.latencyTitle",
        help: t("dsp.latencyDesc"),
        keywordsKey: "controls2.find.soundDelay",
        tech: "A2DP · NVKEY 0xE440",
        body: <SoundDelay key={session.id} session={session} />,
      }),
      expert({
        id: "fitTest",
        icon: Ear,
        titleKey: "dsp.fitTitle",
        help: t("dsp.fitDesc"),
        keywordsKey: "controls2.find.fitTest",
        tech: "RACE 0x0E13",
        body: <FitTest key={session.id} session={session} />,
      }),
      expert({
        id: "outsideNoise",
        icon: Ruler,
        titleKey: "controls2.outsideNoise.title",
        help: t("controls2.outsideNoise.help"),
        keywordsKey: "controls2.find.outsideNoise",
        tech: "RACE 0x0E15",
        body: <OutsideNoise key={session.id} session={session} />,
      }),
    ];
  }
}
