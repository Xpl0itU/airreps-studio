import {
  useCallback,
  useEffect,
  useRef,
  useState,
  type DragEvent,
  type ReactNode,
} from "react";
import {
  CircleCheck,
  CloudDownload,
  Copy,
  FileUp,
  FlaskConical,
  HardDriveDownload,
  RefreshCw,
  ShieldAlert,
  ShieldCheck,
  TriangleAlert,
  X,
} from "lucide-react";
import { errorMessage, useSession } from "../session";
import {
  checkStarfunOfficialOta,
  downloadOtaBinary,
  type StarfunOtaCheckResult,
} from "../lib/otaClient";
import {
  HUILIAN_MIN_BATTERY_PERCENT,
  buildDemoHuilianUpPackage,
  checkHuilianOtaPreflight,
  flashHuilianOta,
  parseHuilianUpPackage,
  type HuilianOtaPreflightResult,
  type HuilianOtaProgress,
  type HuilianOtaResult,
  type HuilianUpPackageInfo,
} from "../lib/huilianFota";
import { Button, Card, CheckItem, ProgressBar, Spinner } from "./ui";
import { copyText, cx, formatBytes, hex16, hex32 } from "../util";

type FlashState =
  | { phase: "idle" }
  | { phase: "flashing"; progress: HuilianOtaProgress }
  | { phase: "done"; progress: HuilianOtaProgress; result: HuilianOtaResult }
  | { phase: "error"; message: string; progress: HuilianOtaProgress | null };

const STEPS: Array<{ label: string; stages: HuilianOtaProgress["stage"][] }> = [
  { label: "Preflight", stages: ["preflight", "enter-ota"] },
  { label: "Prepare", stages: ["prepare", "metadata"] },
  { label: "Transfer", stages: ["transfer"] },
  { label: "Verify", stages: ["verify"] },
  { label: "Reboot", stages: ["reboot", "complete"] },
];

function stepIndex(stage: HuilianOtaProgress["stage"]): number {
  return STEPS.findIndex((s) => s.stages.includes(stage));
}

export function HuilianFotaCard() {
  const { session, toast, setFotaLock, patchHlInfo, refreshBattery, pending } =
    useSession();
  const huilian = session?.chipset === "huilian" ? session : null;

  const [file, setFile] = useState<File | null>(null);
  const [pkg, setPkg] = useState<HuilianUpPackageInfo | null>(null);
  const [parsing, setParsing] = useState(false);
  const [parseError, setParseError] = useState<string | null>(null);
  const [dragOver, setDragOver] = useState(false);
  const [ack, setAck] = useState(false);
  const [preflight, setPreflight] = useState<HuilianOtaPreflightResult | null>(
    null,
  );
  const [checkingPreflight, setCheckingPreflight] = useState(false);
  const [preflightError, setPreflightError] = useState<string | null>(null);
  const [otaChecking, setOtaChecking] = useState(false);
  const [otaResult, setOtaResult] = useState<StarfunOtaCheckResult | null>(
    null,
  );
  const [otaError, setOtaError] = useState<string | null>(null);
  const [otaDownloading, setOtaDownloading] = useState<{
    loaded: number;
    total: number;
  } | null>(null);
  const [flash, setFlash] = useState<FlashState>({ phase: "idle" });

  const abortRef = useRef<AbortController | null>(null);
  const inputRef = useRef<HTMLInputElement>(null);

  const busy = flash.phase === "flashing";
  useEffect(() => {
    setFotaLock(busy);
  }, [busy, setFotaLock]);
  useEffect(() => () => setFotaLock(false), [setFotaLock]);

  const runPreflightCheck = useCallback(async () => {
    if (!huilian || busy) return;
    setCheckingPreflight(true);
    setPreflightError(null);
    try {
      const res = await checkHuilianOtaPreflight(huilian.hl, {
        minBatteryPercent: HUILIAN_MIN_BATTERY_PERCENT,
      });
      setPreflight(res);
      patchHlInfo({
        batteryLeft: res.leftBattery,
        batteryRight: res.rightBattery,
        batteryCase: res.caseBattery,
        leftConnected: res.leftConnected,
        rightConnected: res.rightConnected,
      });
    } catch (e) {
      setPreflightError(errorMessage(e));
    } finally {
      setCheckingPreflight(false);
    }
  }, [huilian, busy, patchHlInfo]);

  const sessionId = huilian?.id ?? null;
  useEffect(() => {
    setOtaResult(null);
    setOtaError(null);
    setOtaChecking(false);
    setOtaDownloading(null);
    if (!sessionId) {
      setPreflight(null);
      return;
    }
    void runPreflightCheck();
    // Only auto-run once per Huilian connection
    // eslint-disable-next-line react-hooks/exhaustive-deps
  }, [sessionId]);

  const checkStarfunOta = async () => {
    if (!huilian || busy || otaChecking) return;
    setOtaChecking(true);
    setOtaError(null);
    try {
      const res = await checkStarfunOfficialOta(
        huilian.info.productModel || huilian.info.chipModel || "h2sultra",
        huilian.info.firmwareVersion || "0",
        huilian.info.btAddress,
      );
      setOtaResult(res);
    } catch (e) {
      setOtaError(errorMessage(e));
    } finally {
      setOtaChecking(false);
    }
  };

  const downloadOfficialStarfun = async (res: StarfunOtaCheckResult) => {
    if (!res.file || busy || otaDownloading) return;
    setOtaDownloading({ loaded: 0, total: 0 });
    try {
      const bytes = await downloadOtaBinary(res.file.proxyPath, (loaded, total) =>
        setOtaDownloading({ loaded, total }),
      );
      await loadFile(
        new File([bytes], res.file.filename, {
          type: "application/octet-stream",
        }),
      );
      toast({
        tone: "success",
        title: `Official StarFun ${res.latestVersion ?? ""} .up loaded`,
        body: "Parsed & CRC/SHA-256 verified locally.",
      });
    } catch (e) {
      toast({
        tone: "error",
        title: "StarFun download failed",
        body: errorMessage(e),
      });
    } finally {
      setOtaDownloading(null);
    }
  };

  const loadFile = async (f: File) => {
    if (busy) return;
    setFile(f);
    setPkg(null);
    setParseError(null);
    setFlash({ phase: "idle" });
    setAck(false);
    setParsing(true);
    try {
      const bytes = new Uint8Array(await f.arrayBuffer());
      const parsed = await parseHuilianUpPackage(bytes);
      setPkg(parsed);
    } catch (e) {
      setParseError(errorMessage(e));
    } finally {
      setParsing(false);
    }
  };

  const onDrop = (e: DragEvent) => {
    e.preventDefault();
    setDragOver(false);
    const f = e.dataTransfer.files?.[0];
    if (f) void loadFile(f);
  };

  const clearFile = () => {
    if (busy) return;
    setFile(null);
    setPkg(null);
    setParseError(null);
    setFlash({ phase: "idle" });
    setAck(false);
  };

  const bothConnected =
    preflight !== null
      ? preflight.leftConnected &&
        preflight.rightConnected &&
        !preflight.singleBudOnly
      : Boolean(huilian?.info.leftConnected && huilian?.info.rightConnected);

  const batteryLeft = preflight
    ? preflight.leftBattery
    : (huilian?.info.batteryLeft ?? null);
  const batteryRight = preflight
    ? preflight.rightBattery
    : (huilian?.info.batteryRight ?? null);
  const isCharging = Boolean(
    preflight && (preflight.leftCharging || preflight.rightCharging),
  );
  const batteryOk =
    preflight !== null &&
    !isCharging &&
    batteryLeft !== null &&
    batteryRight !== null &&
    batteryLeft >= HUILIAN_MIN_BATTERY_PERCENT &&
    batteryRight >= HUILIAN_MIN_BATTERY_PERCENT;

  const otaFlagOk = preflight?.otaSupported === true;
  const imageOk = pkg !== null;
  const allOk =
    Boolean(huilian) && bothConnected && batteryOk && otaFlagOk && imageOk;

  const batteryDetail: ReactNode = !huilian ? (
    "Connect Huilian earbuds first."
  ) : checkingPreflight && !preflight ? (
    "Reading live battery from earbuds…"
  ) : isCharging ? (
    <>
      Charging bit active (Left {batteryLeft ?? "?"}% · Right{" "}
      {batteryRight ?? "?"}%). Take both buds out of the case.{" "}
      {!busy && (
        <button
          type="button"
          className="inline-flex items-center gap-1 font-medium text-teal hover:underline disabled:opacity-60"
          disabled={checkingPreflight || pending.battery}
          onClick={() => void runPreflightCheck()}
        >
          Re-check
        </button>
      )}
    </>
  ) : batteryOk ? (
    `Left ${batteryLeft}% · Right ${batteryRight}%`
  ) : (
    <>
      {batteryLeft === null || batteryRight === null
        ? `Left ${batteryLeft === null ? "unknown" : `${batteryLeft}%`} · Right ${batteryRight === null ? "unknown" : `${batteryRight}%`}. Take both buds out of the case.`
        : `Left ${batteryLeft}% · Right ${batteryRight}%. Charge both buds to at least ${HUILIAN_MIN_BATTERY_PERCENT}% before flashing.`}{" "}
      {!busy && (
        <button
          type="button"
          className="inline-flex items-center gap-1 font-medium text-teal hover:underline disabled:opacity-60"
          disabled={checkingPreflight || pending.battery}
          onClick={async () => {
            await refreshBattery();
            await runPreflightCheck();
          }}
        >
          {checkingPreflight ? "Reading…" : "Refresh battery"}
        </button>
      )}
    </>
  );

  const startFlash = async () => {
    if (!huilian || !pkg || !allOk || !ack || busy) return;
    const ctrl = new AbortController();
    abortRef.current = ctrl;
    setFlash({
      phase: "flashing",
      progress: {
        stage: "preflight",
        percent: 0,
        message: "Starting Huilian OTA…",
      },
    });
    let last: HuilianOtaProgress | null = null;
    try {
      const result = await flashHuilianOta(huilian.hl, pkg, {
        signal: ctrl.signal,
        minBatteryPercent: HUILIAN_MIN_BATTERY_PERCENT,
        onProgress: (p) => {
          last = p;
          setFlash((prev) =>
            prev.phase === "flashing" ? { phase: "flashing", progress: p } : prev,
          );
        },
      });
      if (huilian.kind === "demo") {
        patchHlInfo({ firmwareVersion: result.version });
      }
      setFlash({
        phase: "done",
        result,
        progress: last ?? {
          stage: "complete",
          percent: 100,
          activeSide: result.activeSide,
          sideLabel: result.sideLabel,
          message: `${result.sideLabel} updated to v${result.version}.`,
        },
      });
      toast({
        tone: "success",
        title: `${result.sideLabel} updated to v${result.version}`,
        body: result.needsSecondBudPass
          ? "Wait for the bud to reboot, then reconnect and run the same .up file for the second bud."
          : "Place both buds in the case and close the lid for 5 seconds.",
      });
    } catch (e) {
      const cancelled = ctrl.signal.aborted;
      setFlash({
        phase: "error",
        message: cancelled
          ? "Huilian update cancelled. If cancelled before the final index chunk, your previous firmware remains intact."
          : errorMessage(e),
        progress: last,
      });
    } finally {
      abortRef.current = null;
    }
  };

  const progress = flash.phase === "idle" ? null : flash.progress;
  const curStep = progress ? stepIndex(progress.stage) : -1;

  return (
    <Card
      icon={HardDriveDownload}
      eyebrow="Huilian StarFun OTA · 55 AA protocol"
      title="Huilian firmware flasher"
      actions={
        <span className="badge badge-warn">
          <TriangleAlert size={11} /> Discretion Advised
        </span>
      }
    >
      {/* Prominent Discretion Advised safety banner */}
      <div className="notice notice-warn mb-6">
        <TriangleAlert size={18} className="mt-0.5 flex-none" />
        <div className="min-w-0 space-y-1">
          <div className="font-semibold text-[#f6d48f]">
            Discretion Advised · Experimental Huilian Flashing
          </div>
          <p className="text-[12.5px] leading-relaxed opacity-90">
            Huilian OTA flashing carries higher risk than TigerBuilder / Airoha
            FOTA. StarFun flashes Huilian earbuds{" "}
            <strong className="font-medium text-[#f6d48f]">
              one bud at a time sequentially
            </strong>
            : after the first bud finishes and reboots, reconnect and flash the
            second bud with the exact same{" "}
            <code className="font-mono">.up</code> image (unless your firmware
            supports dual-sync). Flashing the wrong{" "}
            <code className="font-mono">.up</code> build, disconnecting
            mid-index write, or letting a bud lose power can brick the earbuds.
          </p>
          <p className="text-[12px] opacity-80">
            Disconnect the earbuds from any other phone/device (multipoint off),
            keep both buds out of the case, and keep this tab open until done.
          </p>
        </div>
      </div>

      <div className="grid grid-cols-1 gap-8 lg:grid-cols-[minmax(0,1.25fr)_minmax(0,1fr)]">
        {/* 1. Huilian .up Package */}
        <div>
          <div className="eyebrow mb-3">1 · Huilian .up image</div>

          {huilian && (
            <div className="mb-3 rounded-xl border border-line bg-well px-3.5 py-3 text-[12px]">
              <div className="flex flex-wrap items-center justify-between gap-2">
                <div className="min-w-0">
                  <div className="font-medium text-ink">
                    Official StarFun OTA server
                  </div>
                  <div className="mt-0.5 truncate font-mono text-[11px] text-ink-3">
                    model={huilian.info.productModel || huilian.info.chipModel} · fw=
                    {huilian.info.firmwareVersion || "—"}
                  </div>
                </div>
                <Button
                  size="sm"
                  variant="secondary"
                  icon={otaResult ? RefreshCw : CloudDownload}
                  loading={otaChecking}
                  disabled={busy || otaChecking || Boolean(otaDownloading)}
                  onClick={() => void checkStarfunOta()}
                >
                  {otaChecking
                    ? "Checking…"
                    : otaResult
                      ? "Re-check"
                      : "Check official update"}
                </Button>
              </div>

              {otaError && (
                <div className="notice notice-bad mt-2.5 text-[12px]">
                  <TriangleAlert size={14} className="mt-0.5 flex-none" />
                  <span>{otaError}</span>
                </div>
              )}

              {otaResult && (
                <div className="mt-2.5 border-t border-line pt-2.5">
                  <div className="flex flex-wrap items-center justify-between gap-2">
                    <span className="font-medium text-ink">
                      {otaResult.isUpdateAvailable && otaResult.file
                        ? `Official update available`
                        : `Already on latest StarFun build`}
                    </span>
                    <span
                      className={cx(
                        "badge",
                        otaResult.isUpdateAvailable && otaResult.file
                          ? "badge-teal"
                          : "badge-ok",
                      )}
                    >
                      {otaResult.latestVersion ?? otaResult.currentVersion}
                    </span>
                  </div>
                  {otaResult.comment && (
                    <p className="mt-1 text-ink-3">{otaResult.comment}</p>
                  )}
                  {otaResult.file && (
                    <div className="mt-2">
                      <Button
                        size="sm"
                        variant="primary"
                        icon={CloudDownload}
                        loading={Boolean(otaDownloading)}
                        disabled={busy || Boolean(otaDownloading)}
                        onClick={() => void downloadOfficialStarfun(otaResult)}
                      >
                        {otaDownloading
                          ? `Downloading${
                              otaDownloading.total > 0
                                ? ` ${Math.round((otaDownloading.loaded / otaDownloading.total) * 100)}%`
                                : "…"
                            }`
                          : `Download & load ${otaResult.file.filename}`}
                      </Button>
                    </div>
                  )}
                  {otaDownloading && (
                    <ProgressBar
                      className="mt-2 !h-1.5"
                      percent={
                        otaDownloading.total > 0
                          ? (otaDownloading.loaded / otaDownloading.total) * 100
                          : 12
                      }
                      animated
                    />
                  )}
                </div>
              )}
            </div>
          )}

          {!file ? (
            <div
              onDragOver={(e) => {
                e.preventDefault();
                setDragOver(true);
              }}
              onDragLeave={() => setDragOver(false)}
              onDrop={onDrop}
              className={cx(
                "grid place-items-center rounded-2xl border border-dashed px-6 py-8 text-center transition-colors",
                dragOver
                  ? "border-teal bg-teal/[0.06]"
                  : "border-line-strong bg-well",
              )}
            >
              <span className="mb-2.5 grid size-10 place-items-center rounded-xl border border-line bg-raised text-ink-2">
                <FileUp size={18} />
              </span>
              <div className="text-[14px] font-medium">
                Drop a Huilian StarFun <code className="font-mono">.up</code>{" "}
                firmware file
              </div>
              <div className="mt-1 text-[12.5px] text-ink-3">
                Verified locally: <code className="font-mono">CONFIG</code>{" "}
                header, partition table (<code className="font-mono">FIRM</code>{" "}
                &amp; <code className="font-mono">OTAP</code>), CRC-16/CCITT and
                SHA-256. Nothing is uploaded.
              </div>
              <div className="mt-4 flex flex-wrap justify-center gap-2">
                <Button
                  size="sm"
                  icon={FileUp}
                  onClick={() => inputRef.current?.click()}
                >
                  Choose .up file
                </Button>
                {huilian?.kind === "demo" && (
                  <Button
                    size="sm"
                    variant="teal"
                    icon={FlaskConical}
                    onClick={async () => {
                      const f = await buildDemoHuilianUpPackage();
                      void loadFile(f);
                    }}
                  >
                    Use small demo .up package
                  </Button>
                )}
              </div>
              <input
                ref={inputRef}
                type="file"
                accept=".up,.bin,application/octet-stream"
                className="hidden"
                onChange={(e) => {
                  const f = e.target.files?.[0];
                  if (f) void loadFile(f);
                  e.target.value = "";
                }}
              />
            </div>
          ) : (
            <div className="well p-4">
              <div className="flex items-start gap-3">
                <span
                  className={cx(
                    "grid size-10 flex-none place-items-center rounded-xl",
                    parseError
                      ? "bg-bad/12 text-bad"
                      : pkg
                        ? "bg-ok/12 text-ok"
                        : "bg-white/5 text-ink-3",
                  )}
                >
                  {parseError ? (
                    <ShieldAlert size={18} />
                  ) : (
                    <ShieldCheck size={18} />
                  )}
                </span>
                <div className="min-w-0 flex-1">
                  <div className="truncate text-[14px] font-medium">
                    {file.name}
                  </div>
                  <div className="flex flex-wrap items-center gap-2 font-mono text-[12px] text-ink-3">
                    {formatBytes(file.size)}
                    {pkg && (
                      <span className="badge badge-hl !font-sans">
                        Huilian .up · v{pkg.version}
                      </span>
                    )}
                  </div>
                </div>
                <button
                  type="button"
                  className="icon-btn"
                  aria-label="Remove firmware file"
                  onClick={clearFile}
                  disabled={busy}
                >
                  <X size={15} />
                </button>
              </div>

              {parsing && (
                <div className="mt-4 flex items-center gap-2 text-[13px] text-ink-3">
                  <Spinner size={14} /> Parsing partitions &amp; computing
                  CRC-16 / SHA-256…
                </div>
              )}

              {parseError && (
                <div className="notice notice-bad mt-4">
                  <ShieldAlert size={16} className="mt-0.5 flex-none" />
                  <span>{parseError}</span>
                </div>
              )}

              {pkg && (
                <>
                  <div className="mt-4 rounded-xl border border-ok/30 bg-ok/[0.06] px-3.5 py-3">
                    <div className="flex items-center justify-between gap-2">
                      <div className="flex items-center gap-2 text-[13px] font-medium text-ok">
                        <CircleCheck size={15} />
                        Valid Huilian .up image ({pkg.magic} header)
                      </div>
                      <Button
                        size="sm"
                        variant="ghost"
                        icon={Copy}
                        title={pkg.sha256}
                        onClick={async () => {
                          if (await copyText(pkg.sha256)) {
                            toast({ tone: "info", title: "SHA-256 copied" });
                          }
                        }}
                      >
                        Copy SHA-256
                      </Button>
                    </div>
                    <div className="mt-1.5 grid gap-0.5 font-mono text-[11px] break-all text-ink-3">
                      <span>
                        <span className="text-ink-3/70">sha-256 </span>
                        {pkg.sha256}
                      </span>
                      <span>
                        <span className="text-ink-3/70">crc-16/ccitt </span>
                        {hex16(pkg.crc16Ccitt)} ({formatBytes(pkg.transferRegionLength)}{" "}
                        indexed region)
                      </span>
                    </div>
                  </div>

                  <dl className="kv mt-4">
                    <dt>Image version</dt>
                    <dd>v{pkg.version}</dd>
                    <dt>File size</dt>
                    <dd>{formatBytes(pkg.fileSize)}</dd>
                    <dt>OTA payload</dt>
                    <dd>
                      {formatBytes(pkg.dataRegionLength)} +{" "}
                      {pkg.indexLength} B index
                    </dd>
                    <dt>Transfer chunks</dt>
                    <dd>{pkg.chunkCount} frames (512 B + index last)</dd>
                    <dt>Index / FIRM / OTAP</dt>
                    <dd className="!text-[11.5px]">
                      {hex32(pkg.indexPosition)} · {hex32(pkg.firmwarePosition)}{" "}
                      · {hex32(pkg.otaPosition)}
                    </dd>
                  </dl>

                  {pkg.partitions.length > 0 && (
                    <div className="mt-4 overflow-x-auto">
                      <table className="w-full font-mono text-[11.5px]">
                        <thead>
                          <tr className="text-left text-ink-3">
                            <th className="pb-1.5 font-normal">#</th>
                            <th className="pb-1.5 font-normal">Partition</th>
                            <th className="pb-1.5 font-normal">Offset</th>
                            <th className="pb-1.5 font-normal">Length</th>
                            <th className="pb-1.5 font-normal">CRC</th>
                          </tr>
                        </thead>
                        <tbody className="text-ink-2">
                          {pkg.partitions.map((p, i) => (
                            <tr key={`${p.tag}-${i}`} className="border-t border-line">
                              <td className="py-1.5 text-ink-3">{i + 1}</td>
                              <td className="font-semibold text-ink">{p.tag}</td>
                              <td>{hex32(p.offset)}</td>
                              <td>{formatBytes(p.length)}</td>
                              <td className="text-ink-3">{hex32(p.crc)}</td>
                            </tr>
                          ))}
                        </tbody>
                      </table>
                    </div>
                  )}
                </>
              )}
            </div>
          )}
        </div>

        {/* 2. Pre-flight + 3. Flash */}
        <div>
          <div className="mb-1 flex items-center justify-between gap-2">
            <div className="eyebrow">2 · Pre-flight</div>
            {huilian && !busy && (
              <button
                type="button"
                className="inline-flex items-center gap-1 text-[12px] font-medium text-teal hover:underline disabled:opacity-60"
                disabled={checkingPreflight}
                onClick={() => void runPreflightCheck()}
              >
                <RefreshCw
                  size={12}
                  className={checkingPreflight ? "spin" : undefined}
                />
                {checkingPreflight ? "Checking…" : "Re-check earbuds"}
              </button>
            )}
          </div>

          {preflightError && (
            <div className="notice notice-bad mb-3 text-[12.5px]">
              <ShieldAlert size={15} className="mt-0.5 flex-none" />
              <span>{preflightError}</span>
            </div>
          )}

          {preflight?.versionMismatch && (
            <div className="notice notice-warn mb-3 text-[12.5px]">
              <TriangleAlert size={15} className="mt-0.5 flex-none" />
              <span>
                Left and right buds report different firmware versions (C012 =
                0x01). This is normal between Bud 1 and Bud 2 passes — finish
                flashing the remaining bud with the same{" "}
                <code className="font-mono">.up</code> file.
              </span>
            </div>
          )}

          <ul className="divide-y divide-line">
            <CheckItem
              ok={bothConnected}
              waiting={!huilian || (checkingPreflight && !preflight)}
              title="Both buds out of the case & connected"
              detail={
                !huilian
                  ? "Connect Huilian earbuds first."
                  : preflight?.singleBudOnly
                    ? "Single-bud status reported (C012 = 0x02). Take both buds out."
                    : bothConnected
                      ? "Left and right buds detected."
                      : "Only one bud is reporting — take both buds out of the case."
              }
            />
            <CheckItem
              ok={batteryOk}
              waiting={!huilian || (checkingPreflight && !preflight)}
              title={`Battery ≥ ${HUILIAN_MIN_BATTERY_PERCENT}% & not charging`}
              detail={batteryDetail}
            />
            <CheckItem
              ok={otaFlagOk}
              waiting={!huilian || (checkingPreflight && !preflight)}
              title="Earbuds report OTA supported (C013)"
              detail={
                !huilian
                  ? "Connect first."
                  : preflight === null
                    ? "Checking C013 capability flag…"
                    : otaFlagOk
                      ? `Supported (C013 = 0x${(preflight.otaSupportRaw ?? 1).toString(16).toUpperCase().padStart(2, "0")})`
                      : preflight.otaSupported === false
                        ? `Device reported OTA unsupported (C013 = 0x${(preflight.otaSupportRaw ?? 0).toString(16).toUpperCase().padStart(2, "0")}).`
                        : "C013 did not reply — refusing to flash blind."
              }
            />
            <CheckItem
              ok={imageOk}
              waiting={!file}
              title="Valid Huilian .up firmware parsed"
              detail={
                pkg
                  ? `v${pkg.version} · CRC-16 ${hex16(pkg.crc16Ccitt)} · ${pkg.chunkCount} chunks`
                  : parseError
                    ? "Selected file failed validation."
                    : "Choose a Huilian .up file."
              }
            />
          </ul>

          {/* Mandatory Discretion Advised acknowledgment checkbox */}
          <label
            className={cx(
              "mt-3 flex cursor-pointer items-start gap-3 rounded-xl border px-3.5 py-3 text-[12.5px] leading-relaxed transition-colors",
              ack
                ? "border-warn/45 bg-warn/[0.08] text-ink"
                : "border-warn/30 bg-well text-ink-2",
            )}
          >
            <input
              type="checkbox"
              className="mt-0.5 size-4 flex-none accent-[#f0b44c]"
              checked={ack}
              disabled={busy}
              onChange={(e) => setAck(e.target.checked)}
            />
            <span>
              <strong className="font-semibold text-[#f6d48f]">
                Discretion advised:
              </strong>{" "}
              I understand Huilian OTA flashing is experimental and riskier than
              TigerBuilder FOTA, that a wrong or interrupted{" "}
              <code className="font-mono">.up</code> flash can brick my earbuds,
              and that I must keep both buds out of the case and reconnect if a
              second bud pass is required.
            </span>
          </label>

          <div className="eyebrow mt-6 mb-3">3 · Flash</div>
          {flash.phase === "idle" && (
            <Button
              variant="primary"
              size="lg"
              icon={HardDriveDownload}
              className="w-full"
              disabled={!allOk || !ack}
              onClick={() => void startFlash()}
            >
              Flash Huilian firmware (Discretion Advised)
            </Button>
          )}

          {progress && (
            <div>
              <div className="mb-2 flex items-baseline justify-between gap-3">
                <span className="text-[13px] text-ink-2">
                  {progress.message}
                </span>
                <span className="font-mono text-[13px] tabular-nums">
                  {progress.percent}%
                </span>
              </div>
              <ProgressBar
                percent={progress.percent}
                tone={
                  flash.phase === "error"
                    ? "bad"
                    : flash.phase === "done"
                      ? "ok"
                      : "brand"
                }
                animated={flash.phase === "flashing"}
              />
              <ol className="mt-3 grid grid-cols-5 gap-1">
                {STEPS.map((s, i) => (
                  <li
                    key={s.label}
                    className="flex flex-col items-center gap-1.5 text-center"
                  >
                    <span
                      className={cx(
                        "h-1 w-full rounded-full",
                        i < curStep || flash.phase === "done"
                          ? "bg-ok"
                          : i === curStep
                            ? flash.phase === "error"
                              ? "bg-bad"
                              : cx(
                                  "bg-warn",
                                  flash.phase === "flashing" && "step-active",
                                )
                            : "bg-white/10",
                      )}
                    />
                    <span
                      className={cx(
                        "text-[10.5px] leading-tight",
                        i === curStep && flash.phase !== "done"
                          ? flash.phase === "error"
                            ? "text-bad"
                            : "text-warn"
                          : i < curStep || flash.phase === "done"
                            ? "text-ink-2"
                            : "text-ink-3",
                      )}
                    >
                      {s.label}
                    </span>
                  </li>
                ))}
              </ol>

              {(progress.sideLabel || progress.chunksTotal !== undefined) && (
                <div className="mt-2.5 flex flex-wrap items-center justify-between gap-2 font-mono text-[11.5px] text-ink-3">
                  {progress.sideLabel && (
                    <span className="badge badge-hl !font-sans">
                      {progress.sideLabel}
                      {progress.activeSide !== undefined
                        ? ` (0x${progress.activeSide.toString(16).toUpperCase().padStart(2, "0")})`
                        : ""}
                    </span>
                  )}
                  {progress.chunksTotal !== undefined && (
                    <span>
                      {progress.chunksSent ?? 0}/{progress.chunksTotal} chunks
                      {progress.bytesTotal !== undefined
                        ? ` · ${formatBytes(progress.bytesSent ?? 0)} / ${formatBytes(progress.bytesTotal)}`
                        : ""}
                    </span>
                  )}
                </div>
              )}
            </div>
          )}

          {flash.phase === "flashing" && (
            <Button
              variant="danger"
              icon={X}
              className="mt-4 w-full"
              onClick={() => abortRef.current?.abort()}
            >
              Abort transfer
            </Button>
          )}

          {flash.phase === "done" && (
            <div className="mt-4 grid gap-2.5">
              <div className="notice notice-ok">
                <CircleCheck size={16} className="mt-0.5 flex-none" />
                <span>{flash.progress.message}</span>
              </div>
              {flash.result.needsSecondBudPass && (
                <div className="notice notice-warn text-[12.5px]">
                  <TriangleAlert size={15} className="mt-0.5 flex-none" />
                  <span>
                    Sequential bud pass finished ({flash.result.sideLabel}).
                    Once it reboots, reconnect to update the other bud with the
                    same <code className="font-mono">.up</code> image.
                  </span>
                </div>
              )}
              <Button
                variant="secondary"
                onClick={() => {
                  setFlash({ phase: "idle" });
                  void runPreflightCheck();
                }}
              >
                Flash another bud / image
              </Button>
            </div>
          )}

          {flash.phase === "error" && (
            <div className="mt-4 grid gap-2">
              <div className="notice notice-bad">
                <ShieldAlert size={16} className="mt-0.5 flex-none" />
                <span>{flash.message}</span>
              </div>
              <Button
                variant="secondary"
                onClick={() => {
                  setFlash({ phase: "idle" });
                  void runPreflightCheck();
                }}
              >
                Start over
              </Button>
            </div>
          )}
        </div>
      </div>
    </Card>
  );
}
