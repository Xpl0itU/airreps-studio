import { useEffect, useRef, useState, type ReactNode } from "react";
import {
  ArrowLeftRight,
  ArrowRight,
  AudioLines,
  Bell,
  Check,
  CircleCheck,
  Crosshair,
  CircleHelp,
  CircleOff,
  Ear,
  EyeOff,
  Gamepad2,
  Hand,
  Headphones,
  Laptop,
  MessageCircle,
  Mic,
  MonitorSmartphone,
  RefreshCw,
  Rotate3d,
  Timer,
  TouchpadOff,
  ShieldCheck,
  Smartphone,
  Sparkles,
  TriangleAlert,
  Volume1,
  Volume2,
  Waves,
  Wind,
} from "lucide-react";
import {
  asHl,
  asHr,
  asYfy,
  useSession,
  type HrSession,
  type HuilianSession,
  type YfySession,
} from "../session";
import type { HrAncMode, HrClient, HrSettings } from "../lib/hr";
import {
  ANC_SCENE_7X_LABELS,
  ANC_SCENE_LABELS,
  HOLD_DURATION_LABELS,
  PRESS_SPEED_LABELS,
  WIND_SENSITIVITY_LABELS,
  YFY_SETTING_ID,
  type AncMode,
  type EmpSwitchMode,
  type HeadTrackingMode,
  type YfyDevice,
  type YfySettings,
} from "../lib/yfy";
import {
  HUILIAN_DOUBLE_TAP_OPTIONS,
  getHuilianLongPressOptions,
  type HuilianClient,
  type HuilianNoiseMode,
  type HuilianSettings,
  type HuilianSpatialMode,
} from "../lib/huilian";
import { HuilianHearingCard, HuilianInfoStrip } from "../components/HuilianExtras";
import { YfyExtras } from "../components/YfyExtras";
import { ProDspControls } from "../components/ProDspControls";
import { HrExtras, HrInfoStrip } from "../components/HrExtras";
import {
  Button,
  Card,
  RangeSlider,
  Segmented,
  Select,
  Spinner,
  Switch,
  ToggleRow,
  type SegOption,
  type SelectOption,
} from "../components/ui";
import { BudGlyph, ProductRender } from "../components/Earbuds";
import { ModelIcon } from "../components/Chipset";
import { IPhonePopup } from "../components/IPhonePopup";
import { describeSession } from "../deviceView";
import { cx } from "../util";

/* ------------------------------------------------------------------ */
/* Option tables                                                       */
/* ------------------------------------------------------------------ */

const ANC_OPTIONS: SegOption<AncMode>[] = [
  { value: "off", label: "Off", icon: CircleOff },
  { value: "anc", label: "ANC", icon: Headphones },
  { value: "transparency", label: "Transparency", icon: Ear },
  { value: "adaptive", label: "Adaptive", icon: Sparkles },
];

const levels = (labels: readonly string[]): SegOption<number>[] =>
  labels.map((label, value) => ({ value, label }));
const PRESS_SPEED_OPTIONS = levels(PRESS_SPEED_LABELS);
const HOLD_OPTIONS = levels(HOLD_DURATION_LABELS);
const WIND_SENS_OPTIONS = levels(WIND_SENSITIVITY_LABELS);
const ANC_SCENE_OPTIONS: SegOption<number>[] = [1, 2, 3].map((value) => ({
  value,
  label: ANC_SCENE_LABELS[value],
}));
const ANC_SCENE_7X_OPTIONS: SegOption<number>[] = [1, 2, 3].map((value) => ({
  value,
  label: ANC_SCENE_7X_LABELS[value],
}));
const GESTURE_ACCEPT_OPTIONS: SegOption<"nod" | "shake">[] = [
  { value: "nod", label: "Nod accepts" },
  { value: "shake", label: "Shake accepts" },
];

const HT_OPTIONS: SegOption<HeadTrackingMode>[] = [
  { value: "off", label: "Off" },
  { value: "head-tracked", label: "Head Tracked" },
  { value: "fixed", label: "Fixed" },
];

const EMP_OPTIONS: SegOption<EmpSwitchMode>[] = [
  {
    value: "smart",
    label: "Smart EMP",
    hint: "Tries to follow whichever connected device starts playing",
  },
  {
    value: "normal",
    label: "Normal EMP",
    hint: "Waits for the active device to pause before switching",
  },
];

/** What the EMP diagram shows: on/off from setting 36, or "unknown" when it reads 0xFF. */
type EmpLinkState = "on" | "off" | "unknown";

const EMP_CAPTION: Record<EmpLinkState, string> = {
  on: "Multipoint on · up to two devices",
  off: "Multipoint off · one device at a time",
  unknown: "Second-device support not reported",
};

/** Verified from FlyCC `arrays.xml`. */
const YFY_DOUBLE_TAP: SelectOption<number>[] = [
  { value: 0, label: "Voice Control" },
  { value: 1, label: "Play / Pause" },
  { value: 2, label: "Next Track" },
  { value: 3, label: "Previous Track" },
  { value: 4, label: "Off" },
];
const YFY_LONG_PRESS: SelectOption<number>[] = [
  { value: 0, label: "Voice Control" },
  { value: 1, label: "ANC ↔ Transparency" },
  { value: 2, label: "ANC → Off → Transparency" },
  { value: 3, label: "Off → Transparency → Adaptive" },
  { value: 11, label: "Cycle all 4 modes" },
];
const YFY_TRIPLE_TAP: SelectOption<number>[] = [
  { value: 0, label: "Off" },
  { value: 1, label: "ANC ↔ Transparency" },
  { value: 2, label: "ANC → Off → Transparency" },
];
const YFY_FIVE_TAP: SelectOption<number>[] = [
  { value: 0, label: "Off" },
  { value: 1, label: "Toggle Game Mode" },
];

const HL_NOISE_OPTIONS: SegOption<HuilianNoiseMode>[] = [
  {
    value: "wind",
    label: "Wind",
    icon: Wind,
    hint: "Wind-noise mode (no active cancellation)",
  },
  { value: "anc", label: "ANC", icon: Headphones },
  { value: "transparency", label: "Transparency", icon: Ear },
  { value: "adaptive", label: "Adaptive", icon: Sparkles },
];

const HL_SPATIAL_OPTIONS: SegOption<HuilianSpatialMode>[] = [
  { value: "off", label: "Off" },
  { value: "fixed", label: "Fixed" },
  { value: "head-tracked", label: "Head Tracked" },
];

const HL_DOUBLE_TAP: SelectOption<string>[] = HUILIAN_DOUBLE_TAP_OPTIONS.map(
  (o) => ({ value: o.code, label: o.label }),
);

/* ------------------------------------------------------------------ */
/* Shared pieces                                                       */
/* ------------------------------------------------------------------ */

function PopupCard({
  enabled,
  pending,
  onToggle,
  eyebrow,
  image,
  warning,
}: {
  enabled: boolean;
  pending?: boolean;
  onToggle: (v: boolean) => void;
  eyebrow: string;
  image: string;
  warning?: ReactNode;
}) {
  return (
    <Card
      className="lg:col-span-12"
      icon={Smartphone}
      eyebrow={eyebrow}
      title="iOS Connect Popup"
      actions={
        <Switch
          label="iOS Connect Popup"
          checked={enabled}
          pending={pending}
          onChange={onToggle}
        />
      }
    >
      <div className="grid items-center gap-6 md:grid-cols-[minmax(0,640px)_minmax(232px,1fr)] lg:gap-10 lg:px-2">
        <div className="grid grid-cols-1 gap-4">
          <div>
            <div className="eyebrow mb-2">What nearby iPhones see</div>
            <div
              className={cx(
                "text-[24px] leading-tight font-semibold tracking-[-0.025em]",
                enabled ? "text-ink" : "text-ink-2",
              )}
            >
              {enabled ? "Popup is on." : "Popup is off."}
            </div>
            <p className="mt-1.5 text-[14px] leading-relaxed text-ink-2">
              {enabled
                ? "Open the case near an iPhone and the “AirPods Pro” connect card slides up, just like genuine AirPods."
                : "The earbuds stay quiet. No connect card appears on nearby iPhones when you open the case."}
            </p>
          </div>
          <div
            role="radiogroup"
            aria-label="iOS popup"
            className="grid grid-cols-1 gap-2.5 sm:grid-cols-2"
          >
            {(
              [
                {
                  v: true,
                  title: "Show popup",
                  desc: "Connect card appears",
                  icon: Smartphone,
                },
                {
                  v: false,
                  title: "Hide popup",
                  desc: "Nothing appears on iPhone",
                  icon: EyeOff,
                },
              ] as const
            ).map((o) => {
              const selected = enabled === o.v;
              const Icon = o.icon;
              return (
                <button
                  key={o.title}
                  type="button"
                  role="radio"
                  aria-checked={selected}
                  disabled={pending}
                  onClick={() => !selected && onToggle(o.v)}
                  className={cx(
                    "flex items-center gap-3 rounded-2xl border px-3.5 py-3 text-left transition-colors disabled:cursor-progress",
                    selected
                      ? "border-coral/55 bg-coral/[0.07] shadow-[inset_0_1px_0_rgb(255_255_255/0.04)]"
                      : "border-line bg-well hover:border-line-strong",
                  )}
                >
                  <span
                    className={cx(
                      "grid size-9 flex-none place-items-center rounded-xl transition-colors",
                      selected
                        ? "bg-coral/15 text-coral"
                        : "bg-white/[0.04] text-ink-3",
                    )}
                  >
                    {pending && !selected ? (
                      <Spinner size={16} />
                    ) : (
                      <Icon size={17} />
                    )}
                  </span>
                  <span className="min-w-0 flex-1">
                    <span className="block text-[14px] font-medium text-ink">
                      {o.title}
                    </span>
                    <span className="block text-[12px] text-ink-3">
                      {o.desc}
                    </span>
                  </span>
                  <span
                    className={cx(
                      "grid size-5 flex-none place-items-center rounded-full border",
                      selected
                        ? "border-coral bg-coral text-white"
                        : "border-ink-3/50",
                    )}
                  >
                    {selected && <Check size={12} strokeWidth={3} />}
                  </span>
                </button>
              );
            })}
          </div>
          <ul className="flex flex-wrap gap-x-5 gap-y-1.5 text-[12.5px] text-ink-2">
            {[
              "Stored inside the earbuds",
              "Survives reboots & re-pairing",
              "Confirmed after every change",
            ].map((t) => (
              <li key={t} className="flex items-center gap-1.5">
                <CircleCheck size={14} className="flex-none text-ok" /> {t}
              </li>
            ))}
          </ul>
          {warning}
        </div>
        <IPhonePopup on={enabled} image={image} />
      </div>
    </Card>
  );
}

/**
 * Connection line in the EMP diagram: solid teal when linked, dashed and dim
 * when off, short grey dots when the firmware doesn't report the state.
 */
function EmpLink({ state }: { state: EmpLinkState }) {
  return (
    <span className="relative h-[2px] w-9 sm:w-11" aria-hidden>
      <span
        className={cx(
          "absolute inset-0 rounded-full bg-teal transition-opacity duration-300",
          state === "on" ? "opacity-100" : "opacity-0",
        )}
      />
      <span
        className={cx(
          "absolute inset-0 transition-opacity duration-300",
          state === "off" ? "opacity-100" : "opacity-0",
        )}
        style={{
          background:
            "repeating-linear-gradient(90deg, rgb(255 255 255 / 0.18) 0 4px, transparent 4px 8px)",
        }}
      />
      <span
        className={cx(
          "absolute inset-0 text-ink-3 transition-opacity duration-300",
          state === "unknown" ? "opacity-100" : "opacity-0",
        )}
        style={{
          background:
            "repeating-linear-gradient(90deg, currentColor 0 2px, transparent 2px 6px)",
        }}
      />
    </span>
  );
}

interface RemapRow<T extends string | number> {
  key: string;
  badge: string;
  title: string;
  desc: string;
  options: SelectOption<T>[];
  left: T;
  right: T;
  onLeft: (v: T) => void;
  onRight: (v: T) => void;
  pendingLeft?: boolean;
  pendingRight?: boolean;
}

function StemRemapper<T extends string | number>({
  eyebrow,
  rows,
  image,
}: {
  eyebrow: string;
  rows: RemapRow<T>[];
  image: string;
}) {
  return (
    <Card
      className="lg:col-span-12"
      icon={Hand}
      eyebrow={eyebrow}
      title="Stem Controls & Remapper"
    >
      <div className="grid gap-6 lg:grid-cols-[220px_minmax(0,1fr)] lg:gap-10">
        <div className="hidden flex-col items-center justify-center gap-3 lg:flex">
          <ProductRender src={image} alt="" size={170} />
          <p className="text-center text-[12.5px] leading-relaxed text-ink-3">
            Pick what each stem does. Changes save to the earbuds instantly and
            stick after reboots.
          </p>
        </div>
        <div className="min-w-0">
          <div className="hidden grid-cols-[minmax(0,1.1fr)_minmax(0,1fr)_minmax(0,1fr)] gap-4 border-b border-line pb-3 sm:grid">
            <div className="eyebrow">Gesture</div>
            <div className="eyebrow flex items-center gap-2">
              <BudGlyph side="L" size={16} className="text-ink-2" /> Left bud
            </div>
            <div className="eyebrow flex items-center gap-2">
              <BudGlyph side="R" size={16} className="text-ink-2" /> Right bud
            </div>
          </div>
          <div className="divide-y divide-line">
            {rows.map((r) => (
              <div
                key={r.key}
                className="grid grid-cols-2 items-center gap-x-3 gap-y-3 py-3.5 sm:grid-cols-[minmax(0,1.1fr)_minmax(0,1fr)_minmax(0,1fr)] sm:gap-4"
              >
                <div className="col-span-2 flex items-center gap-3 sm:col-span-1">
                  <span className="grid h-8 min-w-10 flex-none place-items-center rounded-[10px] border border-line bg-well px-2 font-mono text-[12px] font-medium text-ink-2">
                    {r.badge}
                  </span>
                  <div className="min-w-0">
                    <div className="text-[14px] font-medium text-ink">
                      {r.title}
                    </div>
                    <div className="text-[12px] leading-snug text-ink-3">
                      {r.desc}
                    </div>
                  </div>
                </div>
                <label className="grid gap-1">
                  <span className="text-[11px] text-ink-3 sm:hidden">Left</span>
                  <Select
                    label={`${r.title}, left bud`}
                    value={r.left}
                    options={r.options}
                    pending={r.pendingLeft}
                    onChange={r.onLeft}
                  />
                </label>
                <label className="grid gap-1">
                  <span className="text-[11px] text-ink-3 sm:hidden">
                    Right
                  </span>
                  <Select
                    label={`${r.title}, right bud`}
                    value={r.right}
                    options={r.options}
                    pending={r.pendingRight}
                    onChange={r.onRight}
                  />
                </label>
              </div>
            ))}
          </div>
        </div>
      </div>
    </Card>
  );
}

/* ------------------------------------------------------------------ */
/* TigerBuilder / Airoha (YFY)                                         */
/* ------------------------------------------------------------------ */

function useYfyWriter() {
  const { act, setSettings, pending } = useSession();
  const write = async (
    key: string,
    fn: (y: YfyDevice) => Promise<YfySettings>,
  ) => {
    const next = await act(key, (s) => fn(asYfy(s).yfy));
    if (next) setSettings(next);
    return next;
  };
  return { write, pending };
}

function YfyControls({ session }: { session: YfySession }) {
  const { setTab, toast } = useSession();
  const { write, pending } = useYfyWriter();
  const [popupRejected, setPopupRejected] = useState(false);
  const [switchSetup, setSwitchSetup] = useState<
    "confirmed" | "unconfirmed" | null
  >(null);
  const [pressL, setPressL] = useState(75);
  const [pressR, setPressR] = useState(75);
  const pressTimers = useRef<Record<string, number>>({});
  const settings = session.settings;
  const view = describeSession(session);

  useEffect(() => {
    setPopupRejected(false);
    setSwitchSetup(null);
  }, [session.id]);

  useEffect(() => {
    setPressL(settings.pressSensitivityL);
    setPressR(settings.pressSensitivityR);
  }, [settings.pressSensitivityL, settings.pressSensitivityR]);

  // Pending debounced writes; flushed (not dropped) if the tab unmounts mid-drag.
  const pressPending = useRef<Record<string, () => void>>({});
  useEffect(() => {
    const timers = pressTimers.current;
    const pendingWrites = pressPending.current;
    return () => {
      Object.values(timers).forEach((t) => window.clearTimeout(t));
      Object.values(pendingWrites).forEach((run) => run());
    };
  }, []);

  const unpatched = session.info.isUnpatched86510;

  const setPopup = (enabled: boolean) =>
    write("popup", async (y) => {
      const r = await y.setPopup(enabled);
      if (!r.confirmed) {
        setPopupRejected(true);
        toast({
          tone: "warning",
          title: "The earbuds ignored the popup write",
          body: "Firmware 865.10 doesn’t store the popup flag. Flash a patched build from the Firmware tab.",
        });
      } else {
        setPopupRejected(false);
        toast({
          tone: "success",
          title: enabled ? "Popup turned on" : "Popup turned off",
        });
      }
      return r.settings;
    });

  const bool = (key: string, id: number) => (v: boolean) =>
    void write(key, (y) => y.setSetting(id, v ? 1 : 0));
  const num = (key: string, id: number) => (v: number) =>
    void write(key, (y) => y.setSetting(id, v));

  const schedulePress = (side: "L" | "R", v: number) => {
    if (side === "L") setPressL(v);
    else setPressR(v);
    const key = `press${side}`;
    window.clearTimeout(pressTimers.current[key]);
    const run = () => {
      delete pressPending.current[key];
      const id =
        side === "L"
          ? YFY_SETTING_ID.PRESS_SENSITIVITY_L
          : YFY_SETTING_ID.PRESS_SENSITIVITY_R;
      void write(key, (y) => y.setSetting(id, v));
    };
    pressPending.current[key] = run;
    pressTimers.current[key] = window.setTimeout(run, 450);
  };

  const ancSceneOptions = session.yfy.capabilities?.isAb157xAncScene
    ? ANC_SCENE_7X_OPTIONS
    : ANC_SCENE_OPTIONS;

  // Setting 36 reads 0xFF on builds like 865.10: the firmware doesn't say whether
  // multipoint exists or is on, so show "unknown" rather than a guessed state.
  const empKnown =
    settings.empSwitchSupported && settings.empEnabled !== null;
  const empState: EmpLinkState = !empKnown
    ? "unknown"
    : settings.empEnabled
      ? "on"
      : "off";

  // One-click setup: only offered when Smart EMP exists and something is left to write.
  const multipointOff = settings.empSwitchSupported && settings.empEnabled === false;
  const smartPending = settings.empMode !== "smart";
  const needsSwitchSetup =
    settings.empModeSupported && (smartPending || multipointOff);
  const switchSetupSteps = [
    multipointOff && "turns multipoint on",
    smartPending && "selects Smart EMP",
  ].filter(Boolean);
  const switchBusy = Boolean(
    pending.switchSetup || pending.emp || pending.empMode,
  );
  const setUpSwitching = async () => {
    const next = await write("switchSetup", (y) =>
      y.configureSmartSwitching(),
    );
    if (next) {
      setSwitchSetup(next.empEnabled === true ? "confirmed" : "unconfirmed");
    }
  };
  const showSwitchSetupResult =
    switchSetup !== null && !needsSwitchSetup && settings.empMode === "smart";

  const remapRows: RemapRow<number>[] = [
    {
      key: "dt",
      badge: "2×",
      title: "Double-tap",
      desc: "Tap the stem twice",
      options: YFY_DOUBLE_TAP,
      left: settings.doubleTapL,
      right: settings.doubleTapR,
      onLeft: num("dtL", 4),
      onRight: num("dtR", 5),
      pendingLeft: pending.dtL,
      pendingRight: pending.dtR,
    },
    {
      key: "lp",
      badge: "Hold",
      title: "Press & hold",
      desc: "Squeeze and hold the stem",
      options: YFY_LONG_PRESS,
      left: settings.pressL,
      right: settings.pressR,
      onLeft: num("lpL", 6),
      onRight: num("lpR", 7),
      pendingLeft: pending.lpL,
      pendingRight: pending.lpR,
    },
    {
      key: "tt",
      badge: "3×",
      title: "Triple-tap",
      desc: "Three quick taps",
      options: YFY_TRIPLE_TAP,
      left: settings.tripleTapL,
      right: settings.tripleTapR,
      onLeft: num("ttL", 12),
      onRight: num("ttR", 13),
      pendingLeft: pending.ttL,
      pendingRight: pending.ttR,
    },
    ...(settings.fiveTapSupported
      ? [
          {
            key: "ft",
            badge: "5×",
            title: "Five taps",
            desc: "Quick shortcut",
            options: YFY_FIVE_TAP,
            left: settings.fiveTapL,
            right: settings.fiveTapR,
            onLeft: num("ftL", 14),
            onRight: num("ftR", 15),
            pendingLeft: pending.ftL,
            pendingRight: pending.ftR,
          },
        ]
      : []),
  ];

  return (
    <div className="grid grid-cols-1 gap-6 lg:grid-cols-12">
      <PopupCard
        enabled={settings.popupEnabled}
        pending={pending.popup}
        onToggle={(v) => void setPopup(v)}
        eyebrow="Stored in firmware · setting 3"
        image={view.image}
        warning={
          (unpatched || popupRejected) && (
            <div className="notice notice-warn">
              <TriangleAlert size={17} className="mt-0.5 flex-none" />
              <div className="flex-1">
                <div className="font-medium text-[#f6d48f]">
                  {popupRejected
                    ? "The earbuds ignored that write."
                    : "Firmware 865.10 ignores popup writes."}
                </div>
                <div className="mt-0.5 opacity-85">
                  The stock V310.1.865.10 build accepts the command but never
                  stores the flag. Flash a community-patched 865.10 build, or
                  roll back to 865.8, to make it stick.
                </div>
                <button
                  type="button"
                  onClick={() => setTab("firmware")}
                  className="mt-2.5 inline-flex items-center gap-1.5 text-[13px] font-medium text-warn hover:underline"
                >
                  Open Firmware updater <ArrowRight size={14} />
                </button>
              </div>
            </div>
          )
        }
      />

      {/* Noise control */}
      <Card
        className="lg:col-span-7"
        icon={Waves}
        eyebrow="Setting 9"
        title="Noise Control"
      >
        <Segmented
          tall
          label="Noise control mode"
          options={ANC_OPTIONS}
          value={settings.ancMode}
          pending={pending.anc}
          onChange={(m) =>
            void write("anc", async (y) => {
              const next = await y.setAncMode(m);
              if (next.ancMode !== m) {
                const label =
                  ANC_OPTIONS.find((o) => o.value === m)?.label ?? m;
                toast({
                  tone: "warning",
                  title: `Earbuds didn’t switch to ${label}`,
                  body: next.inEarDetection
                    ? "Put at least one earbud in your ear (or turn off In-Ear Detection below) to switch Noise Control."
                    : "The earbuds kept their current noise control mode.",
                });
              }
              return next;
            })
          }
        />
        <div className="mt-3 grid grid-cols-1 gap-x-8 sm:grid-cols-2">
          <div className="divide-y divide-line">
            {settings.adaptiveAncSupported && (
              <ToggleRow
                icon={Sparkles}
                title="Adaptive ANC"
                desc="Adjusts cancellation to your surroundings."
                checked={settings.adaptiveAnc}
                pending={pending.adaptiveAnc}
                onChange={bool("adaptiveAnc", YFY_SETTING_ID.ADAPTIVE_ANC)}
              />
            )}
            {settings.vividTransparencySupported && (
              <ToggleRow
                icon={Ear}
                title="Vivid Transparency"
                desc="Brighter, more natural pass-through."
                checked={settings.vividTransparency}
                pending={pending.vivid}
                onChange={bool("vivid", YFY_SETTING_ID.VIVID_TRANSPARENCY)}
              />
            )}
            {!settings.adaptiveAncSupported &&
              !settings.vividTransparencySupported &&
              settings.windNoiseSupported && (
                <ToggleRow
                  icon={Wind}
                  title="Wind Noise Reduction"
                  desc="Cuts wind rumble on the outer mics."
                  checked={settings.windNoiseReduction}
                  pending={pending.wind}
                  onChange={bool("wind", YFY_SETTING_ID.WIND_NOISE)}
                />
              )}
          </div>
          <div className="divide-y divide-line border-t border-line sm:border-t-0">
            {(settings.adaptiveAncSupported ||
              settings.vividTransparencySupported) &&
              settings.windNoiseSupported && (
              <ToggleRow
                icon={Wind}
                title="Wind Noise Reduction"
                desc="Cuts wind rumble on the outer mics."
                checked={settings.windNoiseReduction}
                pending={pending.wind}
                onChange={bool("wind", YFY_SETTING_ID.WIND_NOISE)}
              />
            )}
            {settings.conversationAwarenessSupported && (
              <ToggleRow
                icon={MessageCircle}
                title="Conversation Awareness"
                desc="Lowers media when you start talking."
                checked={settings.conversationAwareness}
                pending={pending.conv}
                onChange={(v) =>
                  void write("conv", async (y) => {
                    const next = await y.setConversationAwareness(v);
                    if (next.conversationAwareness !== v) {
                      toast({
                        tone: "warning",
                        title: "Earbuds didn’t apply Conversation Awareness",
                        body: "This firmware kept Conversation Awareness unchanged.",
                      });
                    }
                    return next;
                  })
                }
              />
            )}
          </div>
        </div>
        {(settings.windSensitivitySupported || !settings.adaptiveAnc) && (
          <div className="mt-4 grid gap-4 border-t border-line pt-4 sm:grid-cols-2">
            {settings.windSensitivitySupported && (
              <div>
                <div className="eyebrow mb-2.5">Wind sensitivity · setting 22</div>
                <Segmented
                  label="Wind noise sensitivity"
                  options={WIND_SENS_OPTIONS}
                  value={settings.windSensitivity}
                  pending={pending.windSens}
                  disabled={!settings.windNoiseReduction}
                  onChange={(v) => void write("windSens", (y) => y.setWindSensitivity(v))}
                />
              </div>
            )}
            {!settings.adaptiveAnc && (
              <div>
                <div className="eyebrow mb-2.5">ANC scene · setting 8</div>
                <Segmented
                  label="ANC scene"
                  options={ancSceneOptions}
                  value={settings.ancFilter}
                  pending={pending.ancFilter}
                  onChange={(v) =>
                    void write("ancFilter", async (y) => {
                      const next = await y.setAncFilter(v as 1 | 2 | 3);
                      if (next.ancFilter !== v) {
                        toast({
                          tone: "warning",
                          title: "Earbuds didn’t change ANC scene",
                          body: "Switch to ANC mode with buds worn, or this firmware locks the scene.",
                        });
                      }
                      return next;
                    })
                  }
                />
                <p className="mt-1.5 text-[11.5px] leading-snug text-ink-3">
                  Matches FlyCC’s ANC profile tuning for different environments.
                </p>
              </div>
            )}
          </div>
        )}
      </Card>

      {/* Multipoint */}
      <Card
        className="lg:col-span-5"
        icon={MonitorSmartphone}
        eyebrow="EMP · settings 21 & 36"
        title="Multipoint"
        actions={
          empKnown ? (
            <Switch
              label="Multipoint"
              checked={settings.empEnabled === true}
              pending={pending.emp}
              disabled={Boolean(pending.switchSetup)}
              onChange={(v) => void write("emp", (y) => y.setEmpMultipoint(v))}
            />
          ) : (
            <span
              className="badge"
              title="Setting 36 reads 0xFF: the firmware doesn’t report multipoint availability or state."
            >
              Not reported
            </span>
          )
        }
      >
        <p className="text-[13.5px] leading-relaxed text-ink-2">
          Lets the earbuds hold two connections at once, say your phone and
          laptop. How audio hands over depends on the firmware and your devices;
          it isn’t Apple’s automatic switching.
        </p>
        <div className="mt-5 mb-2 flex items-center justify-center gap-2.5 text-ink-2">
          <span className="grid size-11 place-items-center rounded-xl border border-line bg-well">
            <Smartphone size={18} />
          </span>
          <EmpLink state={empState} />
          <ModelIcon
            glyph={view.iconSvg}
            family={view.family}
            size={52}
            logo
            label={view.modelName}
          />
          <EmpLink state={empState} />
          <span
            className={cx(
              "relative grid size-11 place-items-center rounded-xl border border-line bg-well transition-opacity",
              empState === "off" && "opacity-35",
              empState === "unknown" && "text-ink-3",
            )}
          >
            <Laptop size={18} />
            {empState === "unknown" && (
              <span
                className="absolute -top-1.5 -right-1.5 grid size-[18px] place-items-center rounded-full border border-line-strong bg-raised font-mono text-[10.5px] font-semibold text-ink-2"
                aria-hidden
              >
                ?
              </span>
            )}
          </span>
        </div>
        <div className="mb-5 text-center text-[12px] text-ink-3">
          {EMP_CAPTION[empState]}
        </div>
        {needsSwitchSetup && (
          <div className="mb-5 flex flex-wrap items-center gap-x-3 gap-y-2.5 rounded-xl border border-teal/25 bg-teal/[0.06] px-3.5 py-3">
            <span className="grid size-8 flex-none place-items-center rounded-[10px] bg-teal/12 text-teal">
              <ArrowLeftRight size={16} />
            </span>
            <div className="min-w-0 flex-1 basis-40">
              <div className="text-[13.5px] font-medium text-ink">
                Switching setup
              </div>
              <div className="mt-0.5 text-[12.5px] leading-snug text-ink-3">
                One click {switchSetupSteps.join(" and ")}. Settings this
                firmware doesn’t expose are skipped.
              </div>
            </div>
            <Button
              size="sm"
              variant="teal"
              loading={pending.switchSetup}
              disabled={switchBusy}
              onClick={() => void setUpSwitching()}
            >
              Set up switching
            </Button>
          </div>
        )}
        {showSwitchSetupResult && (
          <div
            role="status"
            className={cx(
              "notice mb-5 !py-2.5 !text-[13px]",
              switchSetup === "confirmed" ? "notice-ok" : "notice-info",
            )}
          >
            <Check size={15} className="mt-[3px] flex-none" />
            <span>
              {switchSetup === "confirmed"
                ? "Set. The earbuds report multipoint on and Smart EMP selected."
                : "Smart EMP selected. This firmware doesn’t report multipoint, so two connections can’t be confirmed from here."}
            </span>
          </div>
        )}
        {!empKnown && !showSwitchSetupResult && (
          <div className="notice notice-info mb-5">
            <CircleHelp size={16} className="mt-0.5 flex-none" />
            <span>
              This firmware answers 0xFF for setting 36, so it doesn’t say whether
              multipoint is available or on, and there’s nothing to toggle.
              Smart EMP alone can’t confirm two connections; your devices’
              Bluetooth settings show what’s connected.
            </span>
          </div>
        )}
        {settings.empModeSupported ? (
          <>
            <div className="eyebrow mb-2.5">Switching mode</div>
            <Segmented
              label="Switching mode"
              options={EMP_OPTIONS}
              value={settings.empMode}
              pending={pending.empMode}
              disabled={empState === "off" || Boolean(pending.switchSetup)}
              onChange={(m) => void write("empMode", (y) => y.setEmpMode(m))}
            />
            <p className="mt-2.5 text-[12.5px] leading-snug text-ink-3">
              {settings.empMode === "smart"
                ? "Smart EMP: the earbuds try to follow whichever connected device starts playing."
                : "Normal EMP: the earbuds stay with the current device until it pauses."}
              {empState === "unknown"
                ? " Only applies if this firmware has multipoint."
                : settings.empMode === "smart"
                  ? " The mode on its own can’t confirm that two devices are connected."
                  : ""}
            </p>
          </>
        ) : (
          <p className="text-[12.5px] leading-snug text-ink-3">
            This firmware doesn’t expose a switching mode (setting 21).
          </p>
        )}
      </Card>

      <StemRemapper
        eyebrow="FlyCC gestures · settings 4–7 & 12–15"
        rows={remapRows}
        image={view.image}
      />

      {/* Spatial & gestures */}
      <Card
        className={
          settings.pressSensitivitySupported || settings.pressTimingSupported
            ? "lg:col-span-7"
            : "lg:col-span-12"
        }
        icon={Rotate3d}
        eyebrow="Settings 20, 30, 34 & gyro"
        title="Spatial & Features"
      >
        {settings.headTrackingSupported && (
          <>
            <div className="eyebrow mb-2.5">Spatial Audio · Head Tracking</div>
            <Segmented
              label="Head tracking"
              options={HT_OPTIONS}
              value={settings.headTracking}
              pending={pending.ht}
              onChange={(m) => void write("ht", (y) => y.setHeadTracking(m))}
            />
          </>
        )}
        <div
          className={cx(
            "grid grid-cols-1 gap-x-8 sm:grid-cols-2",
            settings.headTrackingSupported && "mt-3",
          )}
        >
          <div className="divide-y divide-line">
            {settings.headGesturesSupported && (
              <ToggleRow
                icon={Hand}
                title="Head Gestures"
                desc="Nod to accept, shake to decline."
                checked={settings.headGestures}
                pending={pending.gestures}
                onChange={(v) =>
                  void write("gestures", (y) =>
                    y.setHeadGestures(v, settings.headGesturesRaw),
                  )
                }
              />
            )}
            {settings.gameModeSupported && (
              <ToggleRow
                icon={Gamepad2}
                title="Game Mode"
                desc="Low-latency audio."
                checked={settings.gameMode}
                pending={pending.game}
                onChange={bool("game", YFY_SETTING_ID.GAME_MODE)}
              />
            )}
            {settings.inEarDetectionSupported && (
              <ToggleRow
                icon={Ear}
                title="In-Ear Detection"
                desc="Pause when you take a bud out."
                checked={settings.inEarDetection}
                pending={pending.inEar}
                onChange={bool("inEar", YFY_SETTING_ID.IN_EAR_DETECTION)}
              />
            )}
          </div>
          <div className="divide-y divide-line border-t border-line sm:border-t-0">
            {settings.heySiriSupported && (
              <ToggleRow
                icon={Mic}
                title="Hey Siri"
                desc="Voice wake on the earbuds."
                checked={settings.heySiri}
                pending={pending.siri}
                onChange={bool("siri", YFY_SETTING_ID.HEY_SIRI)}
              />
            )}
            {settings.caseChimeSupported && (
              <ToggleRow
                icon={Bell}
                title="Case Chime"
                desc="Sound when the case opens or charges. Dock both buds in the case once after changing to sync it to the case speaker."
                checked={settings.caseChime}
                pending={pending.chime}
                onChange={bool("chime", YFY_SETTING_ID.CASE_CHIME)}
              />
            )}
            {settings.leftRightAdaptSupported && (
              <ToggleRow
                icon={ArrowLeftRight}
                title="Auto-Switch L/R"
                desc="Either bud can act as primary."
                checked={settings.leftRightAdapt}
                pending={pending.lr}
                onChange={(v) =>
                  void write("lr", (y) => y.setLeftRightAdapt(v, true))
                }
              />
            )}
            {settings.touchWhileWornSupported && (
              <ToggleRow
                icon={TouchpadOff}
                title="Touch Only When Worn"
                desc="Ignore stem presses while the bud is out of your ear."
                checked={settings.touchWhileWorn}
                pending={pending.touchWorn}
                onChange={(v) => void write("touchWorn", (y) => y.setTouchWhileWorn(v))}
              />
            )}
          </div>
        </div>
        {(settings.headGesturesSupported || settings.headTrackingSupported) && (
          <div className="mt-4 grid gap-4 border-t border-line pt-4 sm:grid-cols-2">
            {settings.headGesturesSupported && (
              <div>
                <div className="eyebrow mb-2.5">Answer calls with</div>
                <Segmented
                  label="Head gesture that accepts a call"
                  options={GESTURE_ACCEPT_OPTIONS}
                  value={settings.headGestureAcceptShake ? "shake" : "nod"}
                  pending={pending.gestureAccept}
                  disabled={!settings.headGestures}
                  onChange={(v) =>
                    void write("gestureAccept", (y) =>
                      y.setHeadGestureAccept(v === "shake", settings.headGesturesRaw),
                    )
                  }
                />
                <p className="mt-1.5 text-[11.5px] leading-snug text-ink-3">
                  The other motion declines.
                </p>
              </div>
            )}
            {settings.headTrackingSupported && (
              <div>
                <div className="eyebrow mb-2.5">Head-tracking gyros</div>
                <div className="flex flex-wrap gap-2">
                  <Button
                    size="sm"
                    icon={Crosshair}
                    loading={pending.gyroCal}
                    onClick={() =>
                      void write("gyroCal", (y) => y.calibrateGyro()).then(
                        (r) => r && toast({ tone: "success", title: "Gyro calibrated", body: "Spatial audio re-centred." }),
                      )
                    }
                  >
                    Calibrate
                  </Button>
                  <Button
                    size="sm"
                    icon={RefreshCw}
                    loading={pending.gyroSync}
                    onClick={() =>
                      void write("gyroSync", (y) => y.syncGyro()).then(
                        (r) => r && toast({ tone: "success", title: "Gyros synced", body: "Both buds share the same centre." }),
                      )
                    }
                  >
                    Sync both buds
                  </Button>
                </div>
                <p className="mt-1.5 text-[11.5px] leading-snug text-ink-3">
                  Lay both buds flat and still, then calibrate. Fixes drifting spatial audio.
                </p>
              </div>
            )}
          </div>
        )}
      </Card>

      {/* Press sensitivity */}
      {(settings.pressSensitivitySupported || settings.pressTimingSupported) && (
        <Card
          className="lg:col-span-5"
          icon={AudioLines}
          eyebrow="Settings 17, 18 & 19"
          title="Press Sensitivity & Timing"
        >
          {settings.pressSensitivitySupported && (
            <>
              <p className="text-[13.5px] leading-relaxed text-ink-2">
                How firmly the stems respond to a squeeze. Saves a moment after you
                stop dragging.
              </p>
              <div className="mt-5 grid gap-6">
                {(
                  [
                    ["L", "Left stem", pressL],
                    ["R", "Right stem", pressR],
                  ] as const
                ).map(([side, label, val]) => (
                  <div key={side}>
                    <div className="mb-2 flex items-center justify-between">
                      <span className="flex items-center gap-2.5 text-[13.5px] font-medium">
                        <span className="grid size-7 place-items-center rounded-lg border border-line bg-well text-ink-2">
                          <BudGlyph side={side} size={16} />
                        </span>
                        {label}
                      </span>
                      <span className="flex items-center gap-2 font-mono text-[13px] tabular-nums text-ink-2">
                        {pending[`press${side}`] && (
                          <span className="text-[11px] text-ink-3">saving…</span>
                        )}
                        {val}%
                      </span>
                    </div>
                    <RangeSlider
                      label={`${label} press sensitivity`}
                      min={1}
                      max={100}
                      value={val}
                      onChange={(v) => schedulePress(side, v)}
                    />
                    <div className="mt-1 flex justify-between text-[11px] text-ink-3">
                      <span>Light</span>
                      <span>Firm</span>
                    </div>
                  </div>
                ))}
              </div>
            </>
          )}
          {settings.pressTimingSupported && (
            <div
              className={cx(
                "grid gap-4",
                settings.pressSensitivitySupported && "mt-5 border-t border-line pt-4",
              )}
            >
              <div>
                <div className="eyebrow mb-2.5 flex items-center gap-1.5">
                  <Timer size={12} /> Press speed · setting 19
                </div>
                <Segmented
                  label="Press speed"
                  options={PRESS_SPEED_OPTIONS}
                  value={settings.pressSpeed}
                  pending={pending.pressTiming}
                  onChange={(v) =>
                    void write("pressTiming", (y) => y.setPressTiming(v, settings.holdDuration))
                  }
                />
                <p className="mt-1.5 text-[11.5px] leading-snug text-ink-3">
                  How quickly double and triple presses must follow each other.
                </p>
              </div>
              <div>
                <div className="eyebrow mb-2.5">Press-and-hold duration</div>
                <Segmented
                  label="Press and hold duration"
                  options={HOLD_OPTIONS}
                  value={settings.holdDuration}
                  pending={pending.pressTiming}
                  onChange={(v) =>
                    void write("pressTiming", (y) => y.setPressTiming(settings.pressSpeed, v))
                  }
                />
              </div>
            </div>
          )}
        </Card>
      )}

      <YfyExtras session={session} />
      <ProDspControls session={session} />
    </div>
  );
}

/* ------------------------------------------------------------------ */
/* Huilian (StarFun)                                                   */
/* ------------------------------------------------------------------ */

function useHlWriter() {
  const { act, patchHlSettings, pending } = useSession();
  const write = async (
    key: string,
    patch: Partial<HuilianSettings>,
    fn: (hl: HuilianClient) => Promise<void>,
    success?: string,
  ) => {
    const ok = await act(
      key,
      async (s) => {
        await fn(asHl(s).hl);
        return true;
      },
      { success },
    );
    if (ok) patchHlSettings(patch);
    return ok;
  };
  return { write, pending };
}

function HuilianControls({ session }: { session: HuilianSession }) {
  const { write, pending } = useHlWriter();
  const { settings, info } = session;
  const view = describeSession(session);

  const noiseOptions = HL_NOISE_OPTIONS.filter(
    (o) => o.value !== "adaptive" || info.supportsAdaptive,
  );
  const hlLongPressOptions: SelectOption<string>[] = getHuilianLongPressOptions(
    info.supportsAdaptive,
    info.supportsSpatial,
  ).map((o) => ({ value: o.code, label: o.label }));

  const remapRows: RemapRow<string>[] = [
    {
      key: "dt",
      badge: "2×",
      title: "Double-tap",
      desc: "Tap the stem twice",
      options: HL_DOUBLE_TAP,
      left: settings.doubleTapLeft,
      right: settings.doubleTapRight,
      onLeft: (v) =>
        void write("hlDtL", { doubleTapLeft: v }, (hl) =>
          hl.setDoubleTap("L", v),
        ),
      onRight: (v) =>
        void write("hlDtR", { doubleTapRight: v }, (hl) =>
          hl.setDoubleTap("R", v),
        ),
      pendingLeft: pending.hlDtL,
      pendingRight: pending.hlDtR,
    },
    {
      key: "lp",
      badge: "Hold",
      title: "Press & hold",
      desc: "Squeeze and hold the stem",
      options: hlLongPressOptions,
      left: settings.longPressLeft,
      right: settings.longPressRight,
      onLeft: (v) =>
        void write("hlLpL", { longPressLeft: v }, (hl) =>
          hl.setLongPress("L", v),
        ),
      onRight: (v) =>
        void write("hlLpR", { longPressRight: v }, (hl) =>
          hl.setLongPress("R", v),
        ),
      pendingLeft: pending.hlLpL,
      pendingRight: pending.hlLpR,
    },
  ];

  return (
    <div className="grid grid-cols-1 gap-6 lg:grid-cols-12">
      <HuilianInfoStrip />
      <PopupCard
        enabled={settings.popupEnabled}
        pending={pending.hlPopup}
        onToggle={(v) =>
          void write(
            "hlPopup",
            { popupEnabled: v },
            (hl) => hl.setPopup(v),
            v ? "Popup turned on" : "Popup turned off",
          )
        }
        eyebrow="StarFun 0xC0 · command 0x60"
        image={view.image}
      />

      {info.supportsAnc && (
        <Card
          className="lg:col-span-7"
          icon={Waves}
          eyebrow="StarFun · command 0x69"
          title="Noise Control"
        >
          <Segmented
            tall
            label="Noise control mode"
            options={noiseOptions}
            value={settings.noiseMode}
            pending={pending.hlNoise}
            onChange={(m) =>
              void write("hlNoise", { noiseMode: m }, (hl) =>
                hl.setNoiseMode(m),
              )
            }
          />
          <div className="mt-3 divide-y divide-line">
            <ToggleRow
              icon={MessageCircle}
              title="Conversation Awareness"
              desc="Lowers media and boosts voices when you start talking."
              checked={settings.conversationAwareness}
              pending={pending.hlConv}
              onChange={(v) =>
                void write("hlConv", { conversationAwareness: v }, (hl) =>
                  hl.setConversationAwareness(v),
                )
              }
            />
            <ToggleRow
              icon={Volume2}
              title="Personalized Volume"
              desc="Fine-tunes media volume to your environment."
              checked={settings.personalizedVolume}
              pending={pending.hlPvol}
              onChange={(v) =>
                void write("hlPvol", { personalizedVolume: v }, (hl) =>
                  hl.setPersonalizedVolume(v),
                )
              }
            />
            <ToggleRow
              icon={Volume1}
              title="Loud Sound Reduction"
              desc="Softens sudden loud noise around you."
              checked={settings.loudSoundReduction}
              pending={pending.hlLoud}
              onChange={(v) =>
                void write("hlLoud", { loudSoundReduction: v }, (hl) =>
                  hl.setLoudSoundReduction(v),
                )
              }
            />
          </div>
        </Card>
      )}

      <Card
        className={info.supportsAnc ? "lg:col-span-5" : "lg:col-span-12"}
        icon={Rotate3d}
        eyebrow="StarFun · commands 0x62–0x68"
        title="Spatial & Features"
      >
        {info.supportsSpatial && (
          <>
            <div className="eyebrow mb-2.5">Spatial Audio</div>
            <Segmented
              label="Spatial audio"
              options={HL_SPATIAL_OPTIONS}
              value={settings.spatialMode}
              pending={pending.hlSpatial}
              onChange={(m) =>
                void write("hlSpatial", { spatialMode: m }, (hl) =>
                  hl.setSpatialMode(m),
                )
              }
            />
          </>
        )}
        <div
          className={cx("divide-y divide-line", info.supportsSpatial && "mt-3")}
        >
          <ToggleRow
            icon={Ear}
            title="In-Ear Detection"
            desc="Pause when you take a bud out."
            checked={settings.inEarDetection}
            pending={pending.hlInEar}
            onChange={(v) =>
              void write("hlInEar", { inEarDetection: v }, (hl) =>
                hl.setInEar(v),
              )
            }
          />
          <ToggleRow
            icon={Mic}
            title="Voice Wake"
            desc="“Hey Siri” wake word on the earbuds."
            checked={settings.voiceWake}
            pending={pending.hlVoice}
            onChange={(v) =>
              void write("hlVoice", { voiceWake: v }, (hl) =>
                hl.setVoiceWake(v),
              )
            }
          />
          <ToggleRow
            icon={Gamepad2}
            title="Game Mode"
            desc="Low-latency audio."
            checked={settings.gameMode}
            pending={pending.hlGame}
            onChange={(v) =>
              void write("hlGame", { gameMode: v }, (hl) => hl.setGameMode(v))
            }
          />
        </div>
      </Card>

      <StemRemapper
        eyebrow="StarFun gestures · commands 0x6A–0x6D"
        rows={remapRows}
        image={view.image}
      />

      <div className="notice notice-info lg:col-span-12">
        <ShieldCheck size={16} className="mt-0.5 flex-none" />
        <span>
          Huilian writes are sent only after the StarFun LFSR handshake verifies
          the earbuds. Each change is acknowledged by the earbuds before it
          shows here.
        </span>
      </div>
      <HuilianHearingCard className="lg:col-span-12" />
    </div>
  );
}

/* ------------------------------------------------------------------ */
/* HR (BullSuper AT)                                                   */
/* ------------------------------------------------------------------ */

const HR_ANC_OPTIONS: SegOption<HrAncMode>[] = [
  { value: "off", label: "Off", icon: CircleOff },
  { value: "anc", label: "ANC", icon: Headphones },
  { value: "transparency", label: "Transparency", icon: Ear },
  { value: "adaptive", label: "Adaptive", icon: Sparkles },
];

function HrControls({ session }: { session: HrSession }) {
  const { act, patchHrSettings, pending } = useSession();
  const { settings, info } = session;

  const write = async (
    key: string,
    patch: Partial<HrSettings>,
    fn: (hr: HrClient) => Promise<void>,
  ) => {
    const ok = await act(
      key,
      async (s) => {
        await fn(asHr(s).hr);
        return true;
      },
      { errorTitle: "HR setting update failed" },
    );
    if (ok) patchHrSettings(patch);
  };

  return (
    <div className="grid grid-cols-1 gap-6 lg:grid-cols-12">
      <HrInfoStrip />
      {info.supportsAnc && (
        <Card
          className="lg:col-span-7"
          icon={Waves}
          eyebrow="BullSuper AT · AT+CE="
          title="Noise Control"
        >
          <Segmented
            tall
            label="HR noise control mode"
            options={HR_ANC_OPTIONS}
            value={settings.ancMode}
            pending={pending.hrAnc}
            onChange={(m) =>
              void write("hrAnc", { ancMode: m }, (hr) => hr.setAncMode(m))
            }
          />
        </Card>
      )}

      <Card
        className={info.supportsAnc ? "lg:col-span-5" : "lg:col-span-12"}
        icon={Headphones}
        eyebrow="BullSuper AT"
        title="Sensors & Features"
      >
        <div className="divide-y divide-line">
          <ToggleRow
            icon={Ear}
            title="In-Ear Detection"
            desc="Pause playback when you remove a bud."
            checked={settings.inEarDetection}
            pending={pending.hrInEar}
            onChange={(v) =>
              void write("hrInEar", { inEarDetection: v }, (hr) =>
                hr.setInEarDetection(v),
              )
            }
          />
          {info.supportsConversationAwareness && (
            <ToggleRow
              icon={MessageCircle}
              title="Conversation Awareness"
              desc="Lower media when you speak."
              checked={settings.conversationAwareness}
              pending={pending.hrVad}
              onChange={(v) =>
                void write("hrVad", { conversationAwareness: v }, (hr) =>
                  hr.setConversationAwareness(v),
                )
              }
            />
          )}
          {info.supportsHeadGestures && (
            <ToggleRow
              icon={Hand}
              title="Head Gestures"
              desc="Nod or shake your head to answer calls."
              checked={settings.headGestures}
              pending={pending.hrHead}
              onChange={(v) =>
                void write("hrHead", { headGestures: v }, (hr) =>
                  hr.setHeadGestures(v),
                )
              }
            />
          )}
        </div>
      </Card>

      <HrExtras />
    </div>
  );
}

export function ControlsTab() {
  const { session } = useSession();
  if (!session) return null;
  if (session.chipset === "huilian")
    return <HuilianControls session={session} />;
  if (session.chipset === "hr") return <HrControls session={session} />;
  return <YfyControls session={session} />;
}
