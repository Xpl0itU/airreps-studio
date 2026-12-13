import { useCallback, useEffect, useRef, useState } from "react";
import {
  CheckCircle2,
  Ear,
  Gauge,
  RefreshCw,
  RotateCcw,
  SlidersHorizontal,
  Volume2,
  Wind,
} from "lucide-react";
import { errorMessage, useSession, type YfySession } from "../session";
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
import { Button, Card, RangeSlider } from "./ui";
import { cx } from "../util";

export function ProDspControls({ session }: { session: YfySession }) {
  const { toast } = useSession();

  const [loaded, setLoaded] = useState(false);
  const [loading, setLoading] = useState(false);

  // 1. ANC & Transparency Gain
  const [ancGainDb, setAncGainDb] = useState(0);
  const [ptGainDb, setPtGainDb] = useState(0);
  const [savingGain, setSavingGain] = useState(false);

  // 2. A2DP Latency (5 ms steps)
  const [normalMs, setNormalMs] = useState<number>(STOCK_A2DP_LATENCY.normalMs);
  const [gameMs, setGameMs] = useState<number>(STOCK_A2DP_LATENCY.gameMs);
  const [savingLatency, setSavingLatency] = useState(false);
  const [latencySupported, setLatencySupported] = useState(true);

  // 3. Global Chime Volume
  const [chimeLevel, setChimeLevel] = useState(13);
  const [savingChime, setSavingChime] = useState(false);
  const [chimeSupported, setChimeSupported] = useState(true);

  // 4. Ear Tip Fit Test & Ambient/Wind Telemetry
  const [fitRunning, setFitRunning] = useState(false);
  const [fitResult, setFitResult] = useState<EarTipFitResult | null>(null);
  const [envReading, setEnvReading] = useState(false);
  const [envResult, setEnvResult] = useState<EnvironmentDetectionResult | null>(
    null,
  );
  const fitAbortRef = useRef<AbortController | null>(null);

  const loadAll = useCallback(async () => {
    setLoading(true);
    try {
      const [gainRes, latRes, chimeRes] = await Promise.allSettled([
        readAncRuntimeGain(session.race),
        readA2dpLatency(session.race),
        readChimeVolume(session.race),
      ]);
      if (gainRes.status === "fulfilled") {
        setAncGainDb(gainRes.value.ancGainDb);
        setPtGainDb(gainRes.value.passthruGainDb);
      }
      if (latRes.status === "fulfilled") {
        setNormalMs(latRes.value.normalMs);
        setGameMs(latRes.value.gameMs);
        setLatencySupported(true);
      } else {
        setLatencySupported(false);
      }
      if (chimeRes.status === "fulfilled") {
        setChimeLevel(chimeRes.value.level);
        setChimeSupported(true);
      } else {
        setChimeSupported(false);
      }
      setLoaded(true);
    } finally {
      setLoading(false);
    }
  }, [session.race]);

  useEffect(() => {
    setLoaded(false);
    setFitResult(null);
    setEnvResult(null);
    void loadAll();
    return () => {
      fitAbortRef.current?.abort();
    };
  }, [session.id, loadAll]);

  const applyGain = async (nextAnc: number, nextPt: number) => {
    setSavingGain(true);
    try {
      const res = await setAncRuntimeGain(session.race, session.info.peer, {
        ancGainDb: nextAnc,
        passthruGainDb: nextPt,
        persist: true,
      });
      setAncGainDb(res.ancGainDb);
      setPtGainDb(res.passthruGainDb);
      toast({
        tone: "success",
        title: "ANC / Transparency gain saved",
        body: `ANC ${res.ancGainDb >= 0 ? "+" : ""}${res.ancGainDb.toFixed(1)} dB · Transparency ${res.passthruGainDb >= 0 ? "+" : ""}${res.passthruGainDb.toFixed(1)} dB`,
      });
    } catch (e) {
      toast({
        tone: "error",
        title: "Couldn’t update gain",
        body: errorMessage(e),
      });
    } finally {
      setSavingGain(false);
    }
  };

  const applyLatency = async (nextNormal: number, nextGame: number) => {
    setSavingLatency(true);
    try {
      const gameExtMs = Math.min(
        A2DP_LATENCY_BOUNDS.gameExtMaxMs,
        Math.max(nextGame, nextGame + 20),
      );
      const res = await writeA2dpLatency(session.race, session.info.peer, {
        normalMs: nextNormal,
        normalExtMs: nextNormal,
        gameMs: nextGame,
        gameExtMs,
      });
      setNormalMs(res.normalMs);
      setGameMs(res.gameMs);
      toast({
        tone: "success",
        title: "A2DP latency updated on both buds",
        body: `Normal ${res.normalMs} ms · Game Mode ${res.gameMs} ms (takes effect on next play/pause or Game Mode toggle).`,
      });
    } catch (e) {
      toast({
        tone: "error",
        title: "Couldn’t update latency",
        body: errorMessage(e),
      });
    } finally {
      setSavingLatency(false);
    }
  };

  const applyChimeVol = async (lvl: number) => {
    setSavingChime(true);
    try {
      const res = await setChimeVolume(session.race, session.info.peer, lvl);
      setChimeLevel(res.level);
      toast({
        tone: "success",
        title: "Chime volume updated",
        body: `Global chime & prompt level set to ${res.level}/${CHIME_VOLUME_MAX_LEVEL} on both buds.`,
      });
    } catch (e) {
      toast({
        tone: "error",
        title: "Couldn’t update chime volume",
        body: errorMessage(e),
      });
    } finally {
      setSavingChime(false);
    }
  };

  const handleFitTest = async () => {
    if (fitRunning) {
      fitAbortRef.current?.abort();
      return;
    }
    const ctrl = new AbortController();
    fitAbortRef.current = ctrl;
    setFitRunning(true);
    setFitResult(null);
    try {
      const res = await runEarTipFitTest(session.race, {
        signal: ctrl.signal,
        timeoutMs: 12000,
      });
      setFitResult(res);
      toast({
        tone:
          res.left === "good" && res.right === "good" ? "success" : "info",
        title: "Ear Tip Fit Test complete",
        body: `Left: ${res.left === "good" ? "Good seal" : res.left === "adjust" ? "Adjust tip" : "Unknown"} · Right: ${res.right === "good" ? "Good seal" : res.right === "adjust" ? "Adjust tip" : "Unknown"}`,
      });
    } catch (e) {
      toast({
        tone: "warning",
        title: "Ear Tip Fit Test stopped",
        body: errorMessage(e),
      });
    } finally {
      setFitRunning(false);
      fitAbortRef.current = null;
    }
  };

  const handleEnvRead = async () => {
    if (envReading) return;
    setEnvReading(true);
    try {
      const res = await readEnvironmentDetection(session.race);
      setEnvResult(res);
      if (!res.supported) {
        toast({
          tone: "info",
          title: "Ambient telemetry unavailable",
          body: "Switch into ANC or Transparency mode with both buds in-ear to read live ambient & wind sensors.",
        });
      }
    } catch (e) {
      toast({
        tone: "warning",
        title: "Couldn’t read ambient sensors",
        body: errorMessage(e),
      });
    } finally {
      setEnvReading(false);
    }
  };

  const fmtDb = (v: number) => `${v >= 0 ? "+" : ""}${v.toFixed(1)} dB`;

  const fitBadge = (label: string, status: "good" | "adjust" | "unknown") => (
    <span
      className={cx(
        "badge",
        status === "good"
          ? "badge-ok"
          : status === "adjust"
            ? "badge-warn"
            : "",
      )}
    >
      <CheckCircle2 size={11} /> {label}:{" "}
      {status === "good"
        ? "Good seal"
        : status === "adjust"
          ? "Adjust fit"
          : "Not detected"}
    </span>
  );

  return (
    <Card
      icon={SlidersHorizontal}
      eyebrow="Pro DSP · Live Tuning"
      title="Transparency, Latency & Acoustic Tools"
      actions={
        <Button
          size="sm"
          variant="ghost"
          icon={RefreshCw}
          loading={loading}
          onClick={() => void loadAll()}
        >
          Refresh
        </Button>
      }
    >
      <div className="grid grid-cols-1 gap-6 lg:grid-cols-2">
        {/* 1 · ANC & Transparency Runtime Gain */}
        <div className="space-y-3.5 rounded-2xl border border-line bg-well p-4">
          <div className="flex items-center justify-between gap-2">
            <div>
              <div className="text-[13.5px] font-semibold text-ink">
                ANC &amp; Transparency Gain Trim
              </div>
              <div className="text-[12px] text-ink-3">
                Additive runtime trim — factory per-unit calibration stays
                untouched. Lower Transparency (−2 to −4 dB) to cut hiss, or
                boost (+2 to +4 dB) for louder ambient pass-through.
              </div>
            </div>
          </div>

          <div className="space-y-3 pt-1">
            <div>
              <div className="mb-1 flex items-center justify-between text-[12.5px]">
                <span className="text-ink-2">Transparency gain</span>
                <span className="font-mono text-ink">{fmtDb(ptGainDb)}</span>
              </div>
              <RangeSlider
                label="Transparency gain in dB"
                min={ANC_GAIN_BOUNDS.passthruMinDb}
                max={ANC_GAIN_BOUNDS.passthruMaxDb}
                step={0.5}
                value={ptGainDb}
                disabled={savingGain}
                onChange={setPtGainDb}
              />
            </div>

            <div>
              <div className="mb-1 flex items-center justify-between text-[12.5px]">
                <span className="text-ink-2">ANC gain trim</span>
                <span className="font-mono text-ink">{fmtDb(ancGainDb)}</span>
              </div>
              <RangeSlider
                label="ANC gain trim in dB"
                min={ANC_GAIN_BOUNDS.ancMinDb}
                max={ANC_GAIN_BOUNDS.ancMaxDb}
                step={0.5}
                value={ancGainDb}
                disabled={savingGain}
                onChange={setAncGainDb}
              />
            </div>
          </div>

          <div className="flex flex-wrap items-center gap-2 pt-1">
            <Button
              size="sm"
              variant="primary"
              loading={savingGain}
              onClick={() => void applyGain(ancGainDb, ptGainDb)}
            >
              Apply &amp; Save
            </Button>
            <Button
              size="sm"
              variant="ghost"
              icon={RotateCcw}
              disabled={savingGain}
              onClick={() => void applyGain(0, 0)}
            >
              Reset 0 dB
            </Button>
          </div>
        </div>

        {/* 2 · Low-Latency A2DP Tuner */}
        <div className="space-y-3.5 rounded-2xl border border-line bg-well p-4">
          <div className="flex items-start justify-between gap-2">
            <div>
              <div className="flex items-center gap-1.5 text-[13.5px] font-semibold text-ink">
                <Gauge size={14} className="text-teal" /> A2DP Audio Latency
                Tuner
              </div>
              <div className="text-[12px] text-ink-3">
                5 ms hardware steps (NVKEY <code className="font-mono">0xE440</code>
                ). Lower Game Mode to <strong>80 ms</strong> (vs ~125 ms retail
                AirPods Pro 3) — minimal range tradeoff.
              </div>
            </div>
          </div>

          {!latencySupported && loaded ? (
            <div className="text-[12.5px] text-ink-3">
              This firmware didn&rsquo;t expose NVKEY 0xE440.
            </div>
          ) : (
            <>
              <div className="flex flex-wrap gap-1.5">
                {[
                  { label: "Stock (140 / 100 ms)", n: 140, g: 100 },
                  { label: "Low Latency (120 / 80 ms)", n: 120, g: 80 },
                  { label: "Ultra Gaming (100 / 70 ms)", n: 100, g: 70 },
                ].map((preset) => (
                  <button
                    key={preset.label}
                    type="button"
                    disabled={savingLatency}
                    className={cx(
                      "rounded-full border px-2.5 py-1 text-[11.5px] font-medium transition-colors",
                      normalMs === preset.n && gameMs === preset.g
                        ? "border-teal/50 bg-teal/15 text-ink"
                        : "border-line bg-raised text-ink-3 hover:text-ink",
                    )}
                    onClick={() => {
                      setNormalMs(preset.n);
                      setGameMs(preset.g);
                    }}
                  >
                    {preset.label}
                  </button>
                ))}
              </div>

              <div className="space-y-3">
                <div>
                  <div className="mb-1 flex items-center justify-between text-[12.5px]">
                    <span className="text-ink-2">Normal mode latency</span>
                    <span className="font-mono text-ink">{normalMs} ms</span>
                  </div>
                  <RangeSlider
                    label="Normal A2DP latency in ms"
                    min={A2DP_LATENCY_BOUNDS.normalMinMs}
                    max={A2DP_LATENCY_BOUNDS.normalMaxMs}
                    step={5}
                    value={normalMs}
                    disabled={savingLatency}
                    onChange={setNormalMs}
                  />
                </div>
                <div>
                  <div className="mb-1 flex items-center justify-between text-[12.5px]">
                    <span className="text-ink-2">Game Mode latency</span>
                    <span className="font-mono text-ink">{gameMs} ms</span>
                  </div>
                  <RangeSlider
                    label="Game Mode A2DP latency in ms"
                    min={A2DP_LATENCY_BOUNDS.gameMinMs}
                    max={A2DP_LATENCY_BOUNDS.gameMaxMs}
                    step={5}
                    value={gameMs}
                    disabled={savingLatency}
                    onChange={setGameMs}
                  />
                </div>
              </div>

              <div className="flex flex-wrap items-center gap-2 pt-1">
                <Button
                  size="sm"
                  variant="primary"
                  loading={savingLatency}
                  onClick={() => void applyLatency(normalMs, gameMs)}
                >
                  Save Latency
                </Button>
                <Button
                  size="sm"
                  variant="ghost"
                  icon={RotateCcw}
                  disabled={savingLatency}
                  onClick={() =>
                    void applyLatency(
                      STOCK_A2DP_LATENCY.normalMs,
                      STOCK_A2DP_LATENCY.gameMs,
                    )
                  }
                >
                  Stock 140/100 ms
                </Button>
              </div>
            </>
          )}
        </div>

        {/* 3 · Global Chime / Prompt Volume */}
        <div className="space-y-3 rounded-2xl border border-line bg-well p-4">
          <div className="flex items-center gap-1.5 text-[13.5px] font-semibold text-ink">
            <Volume2 size={14} className="text-coral" /> Global Chime &amp;
            Prompt Volume
          </div>
          <div className="text-[12px] text-ink-3">
            Adjust loudness of all connect, ANC, and battery chimes live on both
            buds (NVKEY <code className="font-mono">0xE084</code>, stock 13/15).
          </div>
          {!chimeSupported && loaded ? (
            <div className="text-[12.5px] text-ink-3">
              Not reported on this firmware.
            </div>
          ) : (
            <>
              <div>
                <div className="mb-1 flex items-center justify-between text-[12.5px]">
                  <span className="text-ink-2">Chime level</span>
                  <span className="font-mono text-ink">
                    {chimeLevel} / {CHIME_VOLUME_MAX_LEVEL}
                  </span>
                </div>
                <RangeSlider
                  label="Global chime volume"
                  min={0}
                  max={CHIME_VOLUME_MAX_LEVEL}
                  step={1}
                  value={chimeLevel}
                  disabled={savingChime}
                  onChange={setChimeLevel}
                />
              </div>
              <div className="flex flex-wrap items-center gap-2">
                <Button
                  size="sm"
                  variant="secondary"
                  loading={savingChime}
                  onClick={() => void applyChimeVol(chimeLevel)}
                >
                  Save Chime Level
                </Button>
                <Button
                  size="sm"
                  variant="ghost"
                  icon={RotateCcw}
                  disabled={savingChime}
                  onClick={() => void applyChimeVol(13)}
                >
                  Stock (13)
                </Button>
              </div>
            </>
          )}
        </div>

        {/* 4 · Ear Tip Fit Test & Live Ambient / Wind Sensors */}
        <div className="space-y-3 rounded-2xl border border-line bg-well p-4">
          <div className="flex items-center gap-1.5 text-[13.5px] font-semibold text-ink">
            <Ear size={14} className="text-teal" /> Ear Tip Fit Test &amp;
            Ambient Sensors
          </div>
          <div className="text-[12px] text-ink-3">
            Run Airoha&rsquo;s built-in acoustic seal check (keep both buds in
            your ears) or sample live ambient noise &amp; wind detection.
          </div>

          <div className="flex flex-wrap gap-2 pt-1">
            <Button
              size="sm"
              variant="secondary"
              icon={Ear}
              loading={fitRunning}
              onClick={() => void handleFitTest()}
            >
              {fitRunning ? "Testing seal…" : "Run Ear Tip Fit Test"}
            </Button>
            <Button
              size="sm"
              variant="ghost"
              icon={Wind}
              loading={envReading}
              onClick={() => void handleEnvRead()}
            >
              Read Ambient / Wind
            </Button>
          </div>

          {fitResult && (
            <div className="flex flex-wrap gap-1.5 pt-1">
              {fitBadge("Left", fitResult.left)}
              {fitBadge("Right", fitResult.right)}
            </div>
          )}

          {envResult && envResult.supported && (
            <div className="flex flex-wrap gap-1.5 pt-1 text-[11.5px]">
              <span className="badge">Env level {envResult.level}</span>
              {envResult.ffDb !== undefined && (
                <span className="badge font-mono">
                  Ambient {envResult.ffDb.toFixed(1)} dB
                </span>
              )}
              {envResult.windDetected !== undefined && (
                <span
                  className={cx(
                    "badge",
                    envResult.windDetected ? "badge-warn" : "badge-ok",
                  )}
                >
                  {envResult.windDetected ? "Wind detected" : "Calm (no wind)"}
                </span>
              )}
            </div>
          )}
        </div>
      </div>
    </Card>
  );
}
