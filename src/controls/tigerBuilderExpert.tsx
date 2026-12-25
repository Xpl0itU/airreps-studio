import { useCallback, useEffect, useRef, useState, type ReactNode } from "react";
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
  type EarTipFitResult,
  type EnvironmentDetectionResult,
} from "../lib/dspControls";
import { Button, RangeSlider, Segmented } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";
import { formatDb } from "../util";
import { oneAtATime } from "./deviceValue";
import { setMark } from "./marks";
import { NotThere } from "./NotThere";
import { DeviceSlider } from "./SidePair";

interface Props {
  session: YfySession;
}

const STOCK_CHIME_LEVEL = 13;

/** One of the stored tables that are not part of the settings: read when its row appears. */
function useStoredTable<T>(session: YfySession, read: (s: YfySession) => Promise<T | null>) {
  const [value, setValue] = useState<T | null | undefined>(undefined);
  const readRef = useRef(read);
  const reload = useCallback(async () => {
    setValue(undefined);
    // Firmware without the table does not answer. That is a normal state, not an error to report.
    setValue(await readRef.current(session).catch(() => null));
    // The session object changes with every setting; the connection is what is read from.
    // eslint-disable-next-line react-hooks/exhaustive-deps
  }, [session.race]);
  useEffect(() => void reload(), [reload]);
  return { value, setValue, reload };
}

function DraftSlider(props: {
  label: string;
  value: number;
  min: number;
  max: number;
  step: number;
  format: (v: number) => string;
  onChange: (v: number) => void;
}) {
  const { label, format, ...slider } = props;
  return (
    <div>
      <div className="mb-1 flex items-baseline justify-between gap-3 text-[14px]">
        <span className="text-ink-2">{label}</span>
        <span className="font-mono text-[13px] tabular text-ink">{format(props.value)}</span>
      </div>
      <RangeSlider label={label} valueText={format(props.value)} {...slider} />
    </div>
  );
}

function SaveRow({ busy, dirty, standard, onSave, onStandard }: {
  busy: boolean;
  dirty: boolean;
  /** The factory values are in use. */
  standard: boolean;
  onSave: () => void;
  onStandard: () => void;
}) {
  const { t } = useI18n();
  return (
    <div className="flex flex-wrap items-center gap-2">
      <Button size="sm" variant="primary" loading={busy} disabled={!dirty} onClick={onSave}>
        {t("common.save")}
      </Button>
      <Button size="sm" variant="ghost" disabled={busy || standard} onClick={onStandard}>
        {t("controls2.expert.standard")}
      </Button>
    </div>
  );
}

const decibels = (v: number) => `${formatDb(v)} dB`;

/** Noise cancelling and transparency a little stronger or weaker. */
export function FineLevel({ session }: Props) {
  const { t } = useI18n();
  const { act, pending } = useSession();
  const { value, setValue, reload } = useStoredTable(session, (s) => readAncRuntimeGain(s.race));
  const [draft, setDraft] = useState<{ anc: number; trans: number } | null>(null);
  if (!value) return <NotThere value={value} onRetry={() => void reload()} />;

  const shown = draft ?? { anc: value.ancGainDb, trans: value.passthruGainDb };
  const save = async (anc: number, trans: number) => {
    const next = await act(
      "fineLevel",
      () => setAncRuntimeGain(session.race, session.info.peer, { ancGainDb: anc, passthruGainDb: trans, persist: true }),
      { errorTitle: t("dsp.gainFailed") },
    );
    if (!next) return;
    setValue(next);
    setDraft(null);
    setMark("fineLevel", "done");
  };
  return (
    <div className="grid grid-cols-1 gap-4">
      <DraftSlider
        label={t("dsp.ancGain")}
        min={ANC_GAIN_BOUNDS.ancMinDb}
        max={ANC_GAIN_BOUNDS.ancMaxDb}
        step={0.5}
        value={shown.anc}
        format={decibels}
        onChange={(anc) => setDraft({ ...shown, anc })}
      />
      <DraftSlider
        label={t("dsp.transGain")}
        min={ANC_GAIN_BOUNDS.passthruMinDb}
        max={ANC_GAIN_BOUNDS.passthruMaxDb}
        step={0.5}
        value={shown.trans}
        format={decibels}
        onChange={(trans) => setDraft({ ...shown, trans })}
      />
      <SaveRow
        busy={Boolean(pending.fineLevel)}
        dirty={shown.anc !== value.ancGainDb || shown.trans !== value.passthruGainDb}
        standard={value.ancGainDb === 0 && value.passthruGainDb === 0 && draft === null}
        onSave={() => void save(shown.anc, shown.trans)}
        onStandard={() => void save(0, 0)}
      />
    </div>
  );
}

const DELAY_PRESETS = [
  { id: "stock", labelKey: "dsp.presetStock", normal: 140, game: 100 },
  { id: "low", labelKey: "dsp.presetLowLatency", normal: 120, game: 80 },
  { id: "lowest", labelKey: "dsp.presetUltraGaming", normal: 100, game: 70 },
] as const satisfies ReadonlyArray<{ id: string; labelKey: MessageKey; normal: number; game: number }>;

const milliseconds = (v: number) => `${v} ms`;

/** How long sound waits in the earbuds before it plays. */
export function SoundDelay({ session }: Props) {
  const { t } = useI18n();
  const { act, pending } = useSession();
  const { value, setValue, reload } = useStoredTable(session, (s) => readA2dpLatency(s.race));
  const [draft, setDraft] = useState<{ normal: number; game: number } | null>(null);
  if (!value) return <NotThere value={value} onRetry={() => void reload()} />;

  const shown = draft ?? { normal: value.normalMs, game: value.gameMs };
  const save = async (normal: number, game: number) => {
    const next = await act(
      "soundDelay",
      () =>
        writeA2dpLatency(session.race, session.info.peer, {
          normalMs: normal,
          normalExtMs: normal,
          gameMs: game,
          gameExtMs: Math.min(A2DP_LATENCY_BOUNDS.gameExtMaxMs, game + 20),
        }),
      { errorTitle: t("dsp.latencyFailed") },
    );
    if (!next) return;
    setValue(next);
    setDraft(null);
    setMark("soundDelay", "done");
  };
  const preset = DELAY_PRESETS.find((p) => p.normal === shown.normal && p.game === shown.game);
  return (
    <div className="grid grid-cols-1 gap-4">
      <Segmented
        label={t("dsp.latencyTitle")}
        options={DELAY_PRESETS.map((p) => ({ value: p.id, label: t(p.labelKey) }))}
        value={preset?.id ?? null}
        onChange={(id) => {
          const p = DELAY_PRESETS.find((x) => x.id === id);
          if (p) setDraft({ normal: p.normal, game: p.game });
        }}
      />
      <DraftSlider
        label={t("dsp.normalLatency")}
        min={A2DP_LATENCY_BOUNDS.normalMinMs}
        max={A2DP_LATENCY_BOUNDS.normalMaxMs}
        step={5}
        value={shown.normal}
        format={milliseconds}
        onChange={(normal) => setDraft({ ...shown, normal })}
      />
      <DraftSlider
        label={t("dsp.gameLatency")}
        min={A2DP_LATENCY_BOUNDS.gameMinMs}
        max={A2DP_LATENCY_BOUNDS.gameMaxMs}
        step={5}
        value={shown.game}
        format={milliseconds}
        onChange={(game) => setDraft({ ...shown, game })}
      />
      <SaveRow
        busy={Boolean(pending.soundDelay)}
        dirty={shown.normal !== value.normalMs || shown.game !== value.gameMs}
        standard={
          value.normalMs === STOCK_A2DP_LATENCY.normalMs && value.gameMs === STOCK_A2DP_LATENCY.gameMs && draft === null
        }
        onSave={() => void save(shown.normal, shown.game)}
        onStandard={() => void save(STOCK_A2DP_LATENCY.normalMs, STOCK_A2DP_LATENCY.gameMs)}
      />
    </div>
  );
}

/** How loud the earbuds' own sounds are. */
export function ChimeVolume({ session }: Props) {
  const { t } = useI18n();
  const { act } = useSession();
  const { value, setValue, reload } = useStoredTable(session, (s) => readChimeVolume(s.race));
  const [turn] = useState(oneAtATime);
  if (!value) return <NotThere value={value} onRetry={() => void reload()} />;
  const write = (level: number) =>
    turn(async () => {
      const next = await act("chimeVolume", () => setChimeVolume(session.race, session.info.peer, level), {
        errorTitle: t("dsp.chimeFailed"),
      });
      if (!next) return;
      setValue(next);
      setMark("chimeVolume", "done");
    });
  return (
    <div className="grid grid-cols-1 gap-1">
      <DeviceSlider
        label={t("dsp.chimeTitle")}
        stored={value.level}
        min={0}
        max={CHIME_VOLUME_MAX_LEVEL}
        ends={[t("dsp.chimeQuiet"), t("dsp.chimeLoud")]}
        write={write}
      />
      {value.level !== STOCK_CHIME_LEVEL && (
        <button
          type="button"
          className="min-h-10 cursor-pointer justify-self-start text-[13px] text-ink-2 underline decoration-ink-3/60 underline-offset-4 hover:text-ink"
          onClick={() => void write(STOCK_CHIME_LEVEL)}
        >
          {t("controls2.pair.standard", { value: STOCK_CHIME_LEVEL })}
        </button>
      )}
    </div>
  );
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
