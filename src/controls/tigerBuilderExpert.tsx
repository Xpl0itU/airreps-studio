import { useCallback, useEffect, useRef, useState, type ComponentProps, type ReactNode } from "react";
import { CircleCheck, Ear, Wind } from "lucide-react";
import { useSession, type YfySession } from "../session";
import {
  A2DP_LATENCY_BOUNDS,
  ANC_GAIN_BOUNDS,
  CHIME_VOLUME_MAX_LEVEL,
  STOCK_A2DP_LATENCY,
  readA2dpLatency,
  readAncRuntimeGain,
  readChimeVolume,
  readEnvironmentDetection,
  runEarTipFitTest,
  setAncRuntimeGain,
  setChimeVolume,
  writeA2dpLatency,
  type A2dpLatencyUpdate,
  type ChimeVolumeConfig,
  type EarTipFitResult,
  type EnvironmentDetectionResult,
} from "../lib/dspControls";
import { Button, Segmented } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";
import { formatDb } from "../util";
import { oneAtATime } from "./deviceValue";
import { levels, type Holding } from "./holdings";
import { setMark } from "./marks";
import { NotThere } from "./NotThere";
import { DeviceSlider } from "./SidePair";
import { keepTable, storedTable, useStoredTables } from "./storedTables";
import type { ControlsApi } from "./writers";

interface Props {
  session: YfySession;
}

/**
 * One of the stored tables that are not part of the settings: read when its row appears. Changes
 * are written one after the other, and each gets what the one before it left behind.
 */
function useStoredTable<T>({ race }: YfySession, key: string, read: () => Promise<T | null>, errorKey: MessageKey) {
  const { t } = useI18n();
  const { act } = useSession();
  useStoredTables();
  const [turn] = useState(oneAtATime);
  // The old table stays until there is a new one: a change that is still on its way builds on it.
  const [asking, setAsking] = useState(true);
  const readRef = useRef(read);
  const reload = useCallback(async () => {
    setAsking(true);
    // Firmware without the table does not answer. That is a normal state, not an error to report.
    keepTable(race, key, await readRef.current().catch(() => null));
    setAsking(false);
  }, [race, key]);
  useEffect(() => void reload(), [reload]);
  const change = (write: (held: T) => Promise<T>) =>
    turn(async () => {
      const now = storedTable<T>(race, key);
      const next = now && (await act(key, () => write(now), { errorTitle: t(errorKey) }));
      if (!next) return;
      keepTable(race, key, next);
      setMark(key, "done");
    });
  return { value: asking ? undefined : storedTable<T>(race, key), reload, change };
}

/** A slider with its name above it, and the way back while it is not at its factory value. */
function NamedSlider({ standard, ...slider }: ComponentProps<typeof DeviceSlider> & { standard?: number }) {
  return (
    <div className="grid grid-cols-1 gap-1">
      <div className="text-[14px] font-medium text-ink">{slider.label}</div>
      <DeviceSlider {...slider} />
      {standard !== undefined && <BackToStandard {...slider} standard={standard} />}
    </div>
  );
}

function BackToStandard({
  stored,
  standard,
  format = String,
  write,
}: Pick<ComponentProps<typeof DeviceSlider>, "stored" | "format" | "write"> & { standard: number }) {
  const { t } = useI18n();
  if (stored === standard) return null;
  return (
    <button
      type="button"
      className="min-h-10 cursor-pointer justify-self-start text-[13px] text-ink-2 underline decoration-ink-3/60 underline-offset-4 hover:text-ink"
      onClick={() => void write(standard)}
    >
      {t("controls2.pair.standard", { value: format(standard) })}
    </button>
  );
}

const decibels = (v: number) => `${formatDb(v)} dB`;

/** Noise cancelling and transparency a little stronger or weaker. */
export function FineLevel({ session }: Props) {
  const { t } = useI18n();
  const { race, info } = session;
  const { value, reload, change } = useStoredTable(session, "fineLevel", () => readAncRuntimeGain(race), "dsp.gainFailed");
  if (!value) return <NotThere value={value} onRetry={() => void reload()} />;
  // Always both: with one alone the earbuds would play it in whichever mode they are in.
  const write = (patch: { ancGainDb?: number; passthruGainDb?: number }) =>
    change(({ ancGainDb, passthruGainDb }) =>
      setAncRuntimeGain(race, info.peer, { ancGainDb, passthruGainDb, ...patch, persist: true }),
    );
  const look = {
    step: 0.5,
    ends: [t("controls2.weaker"), t("controls2.stronger")],
    format: decibels,
    standard: 0,
  } as const;
  return (
    <div className="grid grid-cols-1 gap-3">
      <NamedSlider
        {...look}
        label={t("dsp.ancGain")}
        stored={value.ancGainDb}
        min={ANC_GAIN_BOUNDS.ancMinDb}
        max={ANC_GAIN_BOUNDS.ancMaxDb}
        write={(ancGainDb) => write({ ancGainDb })}
      />
      <NamedSlider
        {...look}
        label={t("dsp.transGain")}
        stored={value.passthruGainDb}
        min={ANC_GAIN_BOUNDS.passthruMinDb}
        max={ANC_GAIN_BOUNDS.passthruMaxDb}
        write={(passthruGainDb) => write({ passthruGainDb })}
      />
    </div>
  );
}

/** The table has an extended value next to each delay, and both are written together. */
const normalDelay = (ms: number) => ({ normalMs: ms, normalExtMs: ms });
const gameDelay = (ms: number) => ({
  gameMs: ms,
  gameExtMs: Math.min(A2DP_LATENCY_BOUNDS.gameExtMaxMs, ms + 20),
});
const DELAY_PRESETS = [
  { id: "stock", labelKey: "dsp.presetStock", delay: STOCK_A2DP_LATENCY },
  { id: "low", labelKey: "dsp.presetLowLatency", delay: { ...normalDelay(120), ...gameDelay(80) } },
  { id: "lowest", labelKey: "dsp.presetUltraGaming", delay: { ...normalDelay(100), ...gameDelay(70) } },
] as const satisfies ReadonlyArray<{ id: string; labelKey: MessageKey; delay: A2dpLatencyUpdate }>;

const milliseconds = (v: number) => `${v} ms`;

/** How long sound waits in the earbuds before it plays. */
export function SoundDelay({ session }: Props) {
  const { t } = useI18n();
  const { pending } = useSession();
  const { race, info } = session;
  const { value, reload, change } = useStoredTable(session, "soundDelay", () => readA2dpLatency(race), "dsp.latencyFailed");
  if (!value) return <NotThere value={value} onRetry={() => void reload()} />;
  const write = (delay: A2dpLatencyUpdate) => change(() => writeA2dpLatency(race, info.peer, delay));
  const preset = DELAY_PRESETS.find(({ delay }) => delay.normalMs === value.normalMs && delay.gameMs === value.gameMs);
  const look = {
    step: 5,
    ends: [t("controls2.shorter"), t("controls2.longer")],
    format: milliseconds,
  } as const;
  return (
    <div className="grid grid-cols-1 gap-4">
      <Segmented
        label={t("dsp.latencyTitle")}
        options={DELAY_PRESETS.map((p) => ({ value: p.id, label: t(p.labelKey) }))}
        value={preset?.id ?? null}
        pending={pending.soundDelay}
        onChange={(id) => void write(DELAY_PRESETS.find((p) => p.id === id)!.delay)}
      />
      <NamedSlider
        {...look}
        label={t("dsp.normalLatency")}
        stored={value.normalMs}
        min={A2DP_LATENCY_BOUNDS.normalMinMs}
        max={A2DP_LATENCY_BOUNDS.normalMaxMs}
        write={(ms) => write(normalDelay(ms))}
      />
      <NamedSlider
        {...look}
        label={t("dsp.gameLatency")}
        stored={value.gameMs}
        min={A2DP_LATENCY_BOUNDS.gameMinMs}
        max={A2DP_LATENCY_BOUNDS.gameMaxMs}
        write={(ms) => write(gameDelay(ms))}
      />
    </div>
  );
}

const STOCK_CHIME_LEVEL = 13;

/** How loud the earbuds' own sounds are. */
export function ChimeVolume({ session }: Props) {
  const { t } = useI18n();
  const { race, info } = session;
  const { value, reload, change } = useStoredTable(session, "chimeVolume", () => readChimeVolume(race), "dsp.chimeFailed");
  if (!value) return <NotThere value={value} onRetry={() => void reload()} />;
  const slider = {
    label: t("dsp.chimeTitle"),
    stored: value.level,
    write: (level: number) => change(() => setChimeVolume(race, info.peer, level)),
  };
  return (
    <div className="grid grid-cols-1 gap-1">
      <DeviceSlider
        {...slider}
        min={0}
        max={CHIME_VOLUME_MAX_LEVEL}
        ends={[t("dsp.chimeQuiet"), t("dsp.chimeLoud")]}
      />
      <BackToStandard {...slider} standard={STOCK_CHIME_LEVEL} />
    </div>
  );
}

/** The same volume for a setup, which reads and writes it without this row on screen. */
export function chimeVolumeHolding({ t, studio }: ControlsApi, { race, info }: YfySession): Holding {
  const table = storedTable<ChimeVolumeConfig>(race, "chimeVolume");
  const keep = (next: ChimeVolumeConfig | null) => {
    keepTable(race, "chimeVolume", next);
    return next && [next.level];
  };
  return {
    ...levels(
      { id: "chimeVolume", title: t("dsp.chimeTitle") },
      table ? [table.level] : null,
      { min: 0, max: table?.maxLevel ?? CHIME_VOLUME_MAX_LEVEL, format: String, ends: [t("dsp.chimeQuiet"), t("dsp.chimeLoud")] },
      async ({ left: level }) => {
        setMark("chimeVolume", null);
        const next = await studio.act("chimeVolume", () => setChimeVolume(race, info.peer, level!), {
          errorTitle: t("dsp.chimeFailed"),
        });
        if (!next) return false;
        keep(next);
        setMark("chimeVolume", "done");
        return true;
      },
    ),
    silent: table === null,
    read: () => readChimeVolume(race).then(keep, () => keep(null)),
  };
}

const FIT_TEXT = { good: "dsp.goodSeal", adjust: "dsp.adjustFit", unknown: "dsp.notDetected" } as const;

/**
 * The seal check built into the chip. The 0x0E13 command is unverified on AB1571AM: a community
 * trace saw it drop the link. So the first press only explains, a second one runs it.
 */
export function FitTest({ session }: Props) {
  const { t } = useI18n();
  const { act, pending } = useSession();
  const [armed, setArmed] = useState(false);
  const [result, setResult] = useState<EarTipFitResult | null>(null);
  const abort = useRef<AbortController | null>(null);
  useEffect(() => () => abort.current?.abort(), []);
  const running = Boolean(pending.fitTest);

  const run = async () => {
    setArmed(false);
    setResult(null);
    const ctrl = new AbortController();
    abort.current = ctrl;
    const next = await act(
      "fitTest",
      () => runEarTipFitTest(session.race, { signal: ctrl.signal, timeoutMs: 12000 }),
      { errorTitle: t("dsp.fitStopped") },
    );
    if (next && !ctrl.signal.aborted) setResult(next);
  };
  const side = (nameKey: MessageKey, status: keyof typeof FIT_TEXT) => (
    <li className="flex items-center gap-2 text-[14px]">
      <CircleCheck size={16} aria-hidden className={status === "good" ? "text-ok" : status === "adjust" ? "text-warn" : "text-ink-3"} />
      <span className="text-ink-2">{t(nameKey)}</span>
      <span className="font-medium text-ink">{t(FIT_TEXT[status])}</span>
    </li>
  );
  return (
    <div className="grid grid-cols-1 gap-3">
      {armed ? (
        <div role="alert" className="notice notice-warn">
          <div className="min-w-0 flex-1">
            {t("dsp.fitExperimental")}
            <div className="mt-3 flex flex-wrap gap-2">
              <Button size="sm" onClick={() => void run()}>
                {t("dsp.fitRunAnyway")}
              </Button>
              {/* The focus of the button that was here. Never on the one that runs the test. */}
              <Button size="sm" variant="ghost" autoFocus onClick={() => setArmed(false)}>
                {t("common.cancel")}
              </Button>
            </div>
          </div>
        </div>
      ) : running ? (
        <div className="flex flex-wrap items-center gap-3 text-[14px] text-ink-2" role="status">
          {t("dsp.testingSeal")}
          <Button size="sm" variant="ghost" onClick={() => abort.current?.abort()}>
            {t("controls2.stop")}
          </Button>
        </div>
      ) : (
        <Button size="sm" icon={Ear} className="justify-self-start" onClick={() => setArmed(true)}>
          {t("dsp.runFitTest")}
        </Button>
      )}
      {result && (
        <ul role="status" className="grid gap-1.5">
          {side("common.left", result.left)}
          {side("common.right", result.right)}
        </ul>
      )}
    </div>
  );
}

/** What the outer microphones measure right now. */
export function OutsideNoise({ session }: Props) {
  const { t } = useI18n();
  const { act, pending } = useSession();
  const [reading, setReading] = useState<EnvironmentDetectionResult | null>(null);
  const read = async () => {
    const next = await act("outsideNoise", () => readEnvironmentDetection(session.race), {
      errorTitle: t("dsp.envFailed"),
    });
    if (next) setReading(next);
  };
  const facts: ReactNode[] = reading?.supported
    ? [
        t("dsp.envLevel", { level: reading.level }),
        reading.ffDb !== undefined && t("dsp.ambientDb", { db: reading.ffDb.toFixed(1) }),
        reading.windDetected !== undefined && t(reading.windDetected ? "dsp.windDetected" : "dsp.calmNoWind"),
      ].filter(Boolean)
    : [];
  return (
    <div className="grid grid-cols-1 gap-3">
      <Button
        size="sm"
        icon={Wind}
        loading={pending.outsideNoise}
        className="justify-self-start"
        onClick={() => void read()}
      >
        {t("dsp.readAmbientWind")}
      </Button>
      {reading && (
        <div role="status" className="text-[14px] leading-relaxed text-ink-2">
          {reading.supported ? (
            <ul className="grid gap-0.5">
              {facts.map((f, i) => (
                <li key={i}>{f}</li>
              ))}
            </ul>
          ) : (
            t("dsp.envUnavailableBody")
          )}
        </div>
      )}
    </div>
  );
}
