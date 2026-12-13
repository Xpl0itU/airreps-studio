import { useEffect, useRef, useState } from "react";
import {
  ArrowLeftRight,
  Ear,
  Headphones,
  PhoneOff,
  RotateCcw,
  SlidersHorizontal,
} from "lucide-react";
import { asYfy, useSession, type YfySession } from "../session";
import {
  ANC_BUTTON_LABELS,
  DIGITAL_CROWN_LABELS,
  END_CALL_LABELS,
  IN_EAR_SENSITIVITY_DEFAULT,
  MAX2_COLOR_LABELS,
  MAX_COLOR_LABELS,
  type AncButtonMode,
  type DigitalCrownDirection,
  type EndCallMode,
  type YfyDevice,
  type YfySettings,
} from "../lib/yfy";
import { cx } from "../util";
import { useI18n } from "../i18n";
import { BudGlyph } from "./Earbuds";
import {
  Button,
  Card,
  RangeSlider,
  Segmented,
  Select,
  ToggleRow,
  type SegOption,
  type SelectOption,
} from "./ui";

const END_CALL_OPTIONS: SegOption<EndCallMode>[] = [
  { value: 0, label: END_CALL_LABELS[0], hint: "Single press ends an active call" },
  { value: 1, label: END_CALL_LABELS[1], hint: "Double press ends an active call" },
];

const CROWN_OPTIONS: SegOption<DigitalCrownDirection>[] = [
  { value: 0, label: DIGITAL_CROWN_LABELS[0] },
  { value: 1, label: DIGITAL_CROWN_LABELS[1] },
];

const ANC_BUTTON_OPTIONS: SelectOption<AncButtonMode>[] = ANC_BUTTON_LABELS.map(
  (label, value) => ({ value: value as AncButtonMode, label }),
);

export interface YfyExtrasProps {
  /** Optional explicit YFY session; defaults to the active session from useSession(). */
  session?: YfySession;
  /** Optional extra classes forwarded to rendered Card elements. */
  className?: string;
  /** Render Left/Right Ear Adapt (setting 35) here when not rendered elsewhere. */
  showLeftRightAdapt?: boolean;
}

/**
 * Self-contained FlyCC parity controls for TigerBuilder / Airoha (YFY) devices.
 *
 * Exposes verified controls gated strictly on firmware capability / non-0xFF flags
 * so unsupported features never appear as ghost controls:
 *   - Setting 26: Call Control / End Call (Press Once vs Press Twice)
 *   - Settings 31 & 32: In-Ear Detection Sensitivity L & R (0–100%, reset to 40%)
 *   - Settings 24, 25 & 27: AirPods Max Digital Crown, ANC Button cycle & Headset Style
 *   - Optional Setting 35: Left/Right Ear Adapt (with FlyCC English prompt flag)
 */
export function YfyExtras({
  session: sessionProp,
  className,
  showLeftRightAdapt = false,
}: YfyExtrasProps) {
  const { session: ctxSession, act, setSettings, pending, toast } = useSession();
  const { t } = useI18n();
  const activeSession =
    sessionProp ?? (ctxSession?.chipset === "yfy" ? ctxSession : null);

  const settings = activeSession?.settings ?? null;

  const [inEarL, setInEarL] = useState(
    settings?.inEarSensitivityL ?? IN_EAR_SENSITIVITY_DEFAULT,
  );
  const [inEarR, setInEarR] = useState(
    settings?.inEarSensitivityR ?? IN_EAR_SENSITIVITY_DEFAULT,
  );
  const timersRef = useRef<Record<string, number>>({});
  const pendingWritesRef = useRef<Record<string, () => void>>({});

  useEffect(() => {
    if (!settings) return;
    setInEarL(settings.inEarSensitivityL);
    setInEarR(settings.inEarSensitivityR);
  }, [settings?.inEarSensitivityL, settings?.inEarSensitivityR]);

  useEffect(() => {
    const timers = timersRef.current;
    const pendingWrites = pendingWritesRef.current;
    return () => {
      Object.values(timers).forEach((t) => window.clearTimeout(t));
      Object.values(pendingWrites).forEach((run) => run());
    };
  }, []);

  if (!activeSession || !settings) return null;

  const showCall = settings.endCallSupported;
  const showInEarSens = settings.inEarSensitivitySupported;
  const showLrAdapt = Boolean(showLeftRightAdapt && settings.leftRightAdaptSupported);
  const showCrown = settings.digitalCrownSupported;
  const showAncBtn = settings.ancButtonSupported;
  const showMaxColor = settings.maxColorSupported;

  const hasPrimary = showCall || showInEarSens || showLrAdapt;
  const hasMax = showCrown || showAncBtn || showMaxColor;
  if (!hasPrimary && !hasMax) return null;

  const write = async (
    key: string,
    fn: (y: YfyDevice) => Promise<YfySettings>,
  ) => {
    const next = await act(key, (s) => fn(asYfy(s).yfy));
    if (next) setSettings(next);
    return next;
  };

  const scheduleInEarSens = (side: "L" | "R", value: number) => {
    if (side === "L") setInEarL(value);
    else setInEarR(value);
    const key = `inEarSens${side}`;
    window.clearTimeout(timersRef.current[key]);
    const run = () => {
      delete pendingWritesRef.current[key];
      void write(key, (y) => y.setInEarSensitivity(side, value));
    };
    pendingWritesRef.current[key] = run;
    timersRef.current[key] = window.setTimeout(run, 450);
  };

  /** Pointer-up / key-up on the slider: write right away instead of waiting for the debounce. */
  const flushInEarSens = (side: "L" | "R") => {
    const key = `inEarSens${side}`;
    const run = pendingWritesRef.current[key];
    if (!run) return;
    window.clearTimeout(timersRef.current[key]);
    run();
  };

  const resetInEarSide = (side: "L" | "R") => {
    const key = `inEarSens${side}`;
    window.clearTimeout(timersRef.current[key]);
    delete pendingWritesRef.current[key];
    if (side === "L") setInEarL(IN_EAR_SENSITIVITY_DEFAULT);
    else setInEarR(IN_EAR_SENSITIVITY_DEFAULT);
    void write(key, (y) => y.resetInEarSensitivity(side)).then(
      (res) =>
        res &&
        toast({
          tone: "success",
          title: settings.isAirPodsMax
            ? `Head detection reset to ${IN_EAR_SENSITIVITY_DEFAULT}%`
            : `${side === "L" ? "Left" : "Right"} in-ear sensitivity reset to ${IN_EAR_SENSITIVITY_DEFAULT}%`,
        }),
    );
  };

  const primaryEyebrowParts: string[] = [];
  if (showCall) primaryEyebrowParts.push("setting 26");
  if (showInEarSens) primaryEyebrowParts.push("settings 31 & 32");
  if (showLrAdapt) primaryEyebrowParts.push("setting 35");

  const maxEyebrowParts: string[] = [];
  if (showCrown) maxEyebrowParts.push("24");
  if (showAncBtn) maxEyebrowParts.push("25");
  if (showMaxColor) maxEyebrowParts.push("27");

  const colorLabels = settings.maxColorIsGen2 ? MAX2_COLOR_LABELS : MAX_COLOR_LABELS;
  const colorOptions: SelectOption<number>[] = colorLabels.map((label, value) => ({
    value,
    label,
  }));

  const inEarSides: ReadonlyArray<readonly ["L" | "R", string, number]> =
    settings.isAirPodsMax
      ? ([["L", "Head detection", inEarL]] as const)
      : ([
          ["L", "Left bud", inEarL],
          ["R", "Right bud", inEarR],
        ] as const);

  return (
    <>
      {hasPrimary && (
        <Card
          className={cx(hasMax ? "lg:col-span-7" : "lg:col-span-12", className)}
          icon={showInEarSens ? SlidersHorizontal : PhoneOff}
          eyebrow={`FlyCC · ${primaryEyebrowParts.join(" & ")}`}
          title={
            showCall && showInEarSens
              ? t("extras.callAndInEarTitle")
              : showInEarSens
                ? t("extras.inEarSensTitle")
                : showCall
                  ? t("extras.callControlTitle")
                  : t("extras.earAdaptTitle")
          }
        >
          <div
            className={cx(
              "grid gap-6",
              showCall && showInEarSens && !hasMax && "lg:grid-cols-2 lg:gap-10",
            )}
          >
            {(showCall || showLrAdapt) && (
              <div className="grid content-start gap-5">
                {showCall && (
                  <div>
                    <div className="eyebrow mb-2.5 flex items-center gap-1.5">
                      <PhoneOff size={12} /> {t("extras.endCallGesture")}
                    </div>
                    <Segmented
                      label="End call gesture"
                      options={END_CALL_OPTIONS}
                      value={settings.endCall}
                      pending={pending.endCall}
                      onChange={(v) => void write("endCall", (y) => y.setEndCall(v))}
                    />
                    <p className="mt-2 text-[12.5px] leading-snug text-ink-3">
                      {settings.endCall === 0
                        ? "Press the stem once to hang up during a phone call."
                        : "Press the stem twice to hang up, preventing accidental disconnects."}
                    </p>
                  </div>
                )}

                {showLrAdapt && (
                  <div className={cx(showCall && "border-t border-line pt-3")}>
                    <ToggleRow
                      icon={ArrowLeftRight}
                      title="Left / Right Ear Adapt"
                      desc="Automatically adapts audio channels if buds are swapped."
                      checked={settings.leftRightAdapt}
                      pending={pending.lrAdapt}
                      onChange={(v) =>
                        void write("lrAdapt", (y) => y.setLeftRightAdapt(v, true))
                      }
                    />
                  </div>
                )}
              </div>
            )}

            {showInEarSens && (
              <div
                className={cx(
                  showCall && (hasMax ? "border-t border-line pt-5" : "border-t border-line pt-5 lg:border-t-0 lg:border-l lg:pt-0 lg:pl-8"),
                )}
              >
                <div className="eyebrow mb-1.5 flex items-center gap-1.5">
                  <Ear size={12} /> {t("extras.inEarSensorSens")}
                </div>
                <p className="text-[13px] leading-relaxed text-ink-2">
                  Adjusts the proximity sensor threshold for wear detection. Default is{" "}
                  {IN_EAR_SENSITIVITY_DEFAULT}%.
                </p>
                <div className="mt-4 grid gap-5">
                  {inEarSides.map(([side, label, val]) => {
                    const busy = Boolean(pending[`inEarSens${side}`]);
                    return (
                      <div key={side}>
                        <div className="mb-2 flex items-center justify-between gap-2">
                          <span className="flex min-w-0 items-center gap-2.5 text-[13.5px] font-medium">
                            {!settings.isAirPodsMax && (
                              <span className="grid size-7 flex-none place-items-center rounded-lg border border-line bg-well text-ink-2">
                                <BudGlyph side={side} size={16} />
                              </span>
                            )}
                            {label}
                          </span>
                          <span className="flex flex-none items-center gap-2">
                            <span className="font-mono text-[13px] tabular-nums text-ink-2">
                              {busy && (
                                <span className="mr-1.5 text-[11px] text-ink-3">
                                  {t("common.saving")}
                                </span>
                              )}
                              {val}%
                            </span>
                            <Button
                              size="sm"
                              variant="ghost"
                              icon={RotateCcw}
                              disabled={busy || val === IN_EAR_SENSITIVITY_DEFAULT}
                              title={`Reset ${label.toLowerCase()} to ${IN_EAR_SENSITIVITY_DEFAULT}%`}
                              onClick={() => resetInEarSide(side)}
                            >
                              {t("common.reset")}
                            </Button>
                          </span>
                        </div>
                        <RangeSlider
                          label={`${label} in-ear sensitivity`}
                          min={0}
                          max={100}
                          value={val}
                          onChange={(v) => scheduleInEarSens(side, v)}
                          onCommit={() => flushInEarSens(side)}
                        />
                        <div className="mt-1 flex justify-between gap-2 text-[11px] text-ink-3">
                          <span>Less sensitive (0%)</span>
                          <span>Default ({IN_EAR_SENSITIVITY_DEFAULT}%)</span>
                          <span>More sensitive (100%)</span>
                        </div>
                      </div>
                    );
                  })}
                </div>
              </div>
            )}
          </div>
        </Card>
      )}

      {hasMax && (
        <Card
          className={cx(hasPrimary ? "lg:col-span-5" : "lg:col-span-12", className)}
          icon={Headphones}
          eyebrow={`AirPods Max · settings ${maxEyebrowParts.join(", ")}`}
          title={t("extras.maxControlsTitle")}
        >
          <div className="grid gap-5">
            {showCrown && (
              <div>
                <div className="eyebrow mb-2.5">Digital Crown · setting 24</div>
                <Segmented
                  label="Digital Crown volume direction"
                  options={CROWN_OPTIONS}
                  value={settings.digitalCrown}
                  pending={pending.crown}
                  onChange={(v) => void write("crown", (y) => y.setDigitalCrown(v))}
                />
                <p className="mt-1.5 text-[12px] leading-snug text-ink-3">
                  Rotation direction to increase volume.
                </p>
              </div>
            )}

            {showAncBtn && (
              <div className={cx(showCrown && "border-t border-line pt-4")}>
                <div className="eyebrow mb-2.5">ANC Button Cycle · setting 25</div>
                <Select
                  label="Noise control button cycle"
                  value={settings.ancButton}
                  options={ANC_BUTTON_OPTIONS}
                  pending={pending.ancBtn}
                  onChange={(v) => void write("ancBtn", (y) => y.setAncButton(v))}
                />
                <p className="mt-1.5 text-[12px] leading-snug text-ink-3">
                  Modes cycled when pressing the noise control button.
                </p>
              </div>
            )}

            {showMaxColor && (
              <div
                className={cx(
                  (showCrown || showAncBtn) && "border-t border-line pt-4",
                )}
              >
                <div className="eyebrow mb-2.5">Headset Style · setting 27</div>
                <Select
                  label="AirPods Max headset style"
                  value={settings.maxColor}
                  options={colorOptions}
                  pending={pending.maxColor}
                  onChange={(v) => void write("maxColor", (y) => y.setMaxColor(v))}
                />
              </div>
            )}
          </div>
        </Card>
      )}
    </>
  );
}
