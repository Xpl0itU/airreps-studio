import { useEffect, useRef, useState } from "react";
import {
  HardDriveDownload,
  RefreshCw,
  SlidersHorizontal,
  TriangleAlert,
  Volume2,
} from "lucide-react";
import { useSession } from "../session";
import {
  HUILIAN_EQ_CUSTOM_ID,
  HUILIAN_EQ_PRESET_NAMES,
  huilianFlashSaveState,
  type HuilianCustomEqBand,
  type HuilianCustomEqCapabilities,
  type HuilianCustomEqConfig,
  type HuilianEqPresets,
} from "../lib/huilian";
import { createDefaultBands } from "../lib/peq";
import { readStore } from "../util";
import { useI18n } from "../i18n";
import { Button, RangeSlider, Select, Spinner } from "./ui";

const EQ_STORE_KEY = "airreps.eq.v1";

/** Load something from the connected Huilian once per connection. */
function useHlRead<T>(
  key: string,
  fn: (hl: import("../lib/huilian").HuilianClient) => Promise<T>,
) {
  const { session, act } = useSession();
  const hl = session?.chipset === "huilian" ? session.hl : null;
  const [value, setValue] = useState<T | null | undefined>(undefined);
  useEffect(() => {
    if (!hl) return;
    let live = true;
    setValue(undefined);
    void act(
      key,
      async (s) => (s.chipset === "huilian" ? fn(s.hl) : null),
      { quiet: true },
    ).then((v) => live && setValue(v ?? null));
    return () => {
      live = false;
    };
    // fn is stable per call site
    // eslint-disable-next-line react-hooks/exhaustive-deps
  }, [hl, key]);
  return [value, setValue] as const;
}

function readStoredEqBands(): HuilianCustomEqBand[] {
  const raw = readStore(EQ_STORE_KEY);
  if (raw) {
    try {
      const parsed = JSON.parse(raw) as { bands?: HuilianCustomEqBand[] };
      if (Array.isArray(parsed.bands) && parsed.bands.length > 0) {
        return parsed.bands;
      }
    } catch {
      // fall back to flat default bands
    }
  }
  return createDefaultBands();
}

/**
 * Shown in the flash panel when its capability read (`C0 92`) got no answer. Save to Flash
 * needs that list, so this offers the read again instead of a reconnect.
 */
export function HuilianEqCapsRetry({
  loading,
  onRetry,
}: {
  loading?: boolean;
  onRetry: () => void;
}) {
  const { t } = useI18n();
  return (
    <div className="notice notice-warn mt-3 flex-wrap items-center" role="status">
      <TriangleAlert size={15} className="flex-none" />
      <span className="min-w-0 flex-1 basis-48 text-[12.5px] leading-snug">
        {t("eq.hlCustomCapsLost")}
      </span>
      <Button
        size="sm"
        variant="secondary"
        icon={RefreshCw}
        loading={loading}
        onClick={onRetry}
      >
        {t("eq.hlCustomRecheck")}
      </Button>
    </div>
  );
}

/**
 * StarFun Custom EQ Pre-Gain (`C0 A3` param `0xDD`) & Flash Storage (`C0 92`/`C0 93`/`C0 94`/`C0 A4`).
 * Lets Huilian users adjust pre-gain and persist their 10-band curve permanently to earbud flash.
 *
 * Rendered only where the Equalizer tab's own capability read found a custom EQ (see
 * `HuilianEqPresetPicker`), so the panel stays up when its reads fail and offers them again.
 */
export function HuilianCustomEqFlashPanel({
  onSelectCustom,
  bands: curve,
}: {
  onSelectCustom?: () => void;
  /** The curve to save, as sent to the earbuds (e.g. with the Personal Tuning layer). Defaults to the stored EQ. */
  bands?: HuilianCustomEqBand[];
}) {
  const { act, pending, toast } = useSession();
  const { t } = useI18n();
  const [caps, setCaps] = useHlRead<HuilianCustomEqCapabilities | null>(
    "hlEqCaps",
    (hl) => hl.readCustomEqCapabilities(),
  );
  const saveState = huilianFlashSaveState(caps);
  const [stored, setStored] = useHlRead<
    (HuilianCustomEqConfig & { rawLength: number }) | null
  >("hlEqStored", (hl) => hl.readCustomEq());
  const [preGain, setPreGain] = useState(0);
  const preGainTimer = useRef<number | undefined>(undefined);
  useEffect(() => () => window.clearTimeout(preGainTimer.current), []);

  useEffect(() => {
    if (stored) setPreGain(Math.round(stored.preGain * 2) / 2);
  }, [stored]);

  const recheckCaps = () =>
    void act(
      "hlEqCaps",
      async (s) => {
        if (s.chipset !== "huilian") throw new Error(t("extras.hlNeedsConnection"));
        return s.hl.readCustomEqCapabilities();
      },
      { quiet: true },
    ).then((res) => setCaps(res ?? null));

  const pushPreGain = (db: number) => {
    setPreGain(db);
    window.clearTimeout(preGainTimer.current);
    preGainTimer.current = window.setTimeout(() => {
      void act(
        "hlEqPreGain",
        async (s) => {
          if (s.chipset !== "huilian") throw new Error(t("extras.hlNeedsConnection"));
          await s.hl.setCustomEqPreGain(db);
          return true;
        },
        { errorTitle: t("hlEq.preGainFailed"), quiet: true },
      );
    }, 280);
  };

  const refreshFlash = () =>
    void act(
      "hlEqReadFlash",
      async (s) => {
        if (s.chipset !== "huilian") throw new Error(t("extras.hlNeedsConnection"));
        return s.hl.readCustomEq();
      },
      { errorTitle: t("hlEq.readSavedFailed") },
    ).then((res) => {
      if (res !== undefined) {
        setStored(res);
        if (res) {
          toast({
            tone: "info",
            title: t("hlEq.readCurveToast", { n: res.bands.length }),
            body: t("hlEq.readCurveBody", {
              gain: `${res.preGain >= 0 ? "+" : ""}${res.preGain.toFixed(1)}`,
              bytes: res.rawLength,
            }),
          });
        }
      }
    });

  const saveToFlash = () =>
    void act(
      "hlEqSaveFlash",
      async (s) => {
        if (s.chipset !== "huilian") throw new Error(t("extras.hlNeedsConnection"));
        const bands = curve ?? readStoredEqBands();
        const res = await s.hl.saveCustomEq(
          { preGain, bands },
          { paramTypes: caps?.paramTypes },
        );
        await s.hl.selectEqPreset(HUILIAN_EQ_CUSTOM_ID);
        const readBack = await s.hl.readCustomEq();
        return { ...res, readBack };
      },
      {
        errorTitle: t("hlEq.saveFlashFailed"),
        success: (r) =>
          t("hlEq.saveFlashDone", { bytes: r.bytesWritten, packets: r.packets }),
      },
    ).then((res) => {
      if (!res) return;
      if (res.readBack) setStored(res.readBack);
      onSelectCustom?.();
    });

  return (
    <div className="mt-4 grid gap-4">
      {caps?.supportsPreGain && (
        <div>
          <div className="mb-1.5 flex items-center justify-between text-[13px]">
            <span className="flex items-center gap-1.5 font-medium">
              <Volume2 size={14} className="text-ink-3" /> {t("hlEq.preGainTitle")}
            </span>
            <span className="font-mono tabular-nums text-ink-2">
              {preGain >= 0 ? `+${preGain.toFixed(1)}` : preGain.toFixed(1)} dB
            </span>
          </div>
          <RangeSlider
            label={t("hlEq.preGainAria")}
            min={-12}
            max={12}
            step={0.5}
            value={preGain}
            onChange={pushPreGain}
          />
          <div className="mt-1 flex justify-between text-[11px] text-ink-3">
            <span>−12 dB</span>
            <span>0 dB</span>
            <span>+12 dB</span>
          </div>
        </div>
      )}

      <div className="rounded-xl border border-line bg-well p-3.5">
        <div className="flex flex-wrap items-center justify-between gap-2">
          <div className="min-w-0">
            <div className="eyebrow flex items-center gap-1.5">
              <SlidersHorizontal size={12} /> {t("hlEq.flashEyebrow")}
            </div>
            <div className="mt-1 text-[12.5px] text-ink-2">
              {stored === undefined ? (
                <span className="inline-flex items-center gap-1.5 text-ink-3">
                  <Spinner size={12} /> {t("hlEq.checkingSaved")}
                </span>
              ) : stored ? (
                <span>
                  {t("hlEq.savedInFlash")}{" "}
                  <span className="font-mono">
                    {t("hlEq.bands", { n: stored.bands.length })}
                  </span>
                  {" · "}
                  {t("hlEq.preGainWord")}{" "}
                  <span className="font-mono">
                    {stored.preGain >= 0 ? "+" : ""}
                    {stored.preGain.toFixed(1)} dB
                  </span>
                  {" · "}
                  <span className="font-mono text-ink-3">{stored.rawLength} B</span>
                </span>
              ) : (
                <span className="text-ink-3">{t("hlEq.noCurve")}</span>
              )}
            </div>
          </div>
          <div className="flex flex-wrap gap-2">
            <Button
              size="sm"
              variant="ghost"
              icon={RefreshCw}
              loading={pending.hlEqReadFlash}
              onClick={refreshFlash}
            >
              {t("common.read")}
            </Button>
            <Button
              size="sm"
              variant="teal"
              icon={HardDriveDownload}
              loading={pending.hlEqSaveFlash}
              // Needs the capability list: without it the save would send every parameter type.
              disabled={saveState !== "ready"}
              onClick={saveToFlash}
            >
              {t("hlEq.saveToFlash")}
            </Button>
          </div>
        </div>
        {saveState === "retry" && (
          <HuilianEqCapsRetry loading={pending.hlEqCaps} onRetry={recheckCaps} />
        )}
        <p className="mt-2 text-[11.5px] leading-snug text-ink-3">
          {t("hlEq.flashHelp")}
        </p>
      </div>
    </div>
  );
}

/**
 * StarFun built-in EQ list (C090) + Custom EQ pre-gain & flash persistence (C092–C0A4).
 * `allowCustom` is false on models without a custom EQ: the "Custom" entry and the flash
 * panel are then left out so nothing offers a curve the earbuds cannot take.
 */
export function HuilianEqPresetPicker({
  allowCustom = true,
  bands,
}: {
  allowCustom?: boolean;
  /** Curve for "Save to Flash"; defaults to the stored EQ. */
  bands?: HuilianCustomEqBand[];
}) {
  const { act, pending } = useSession();
  const { t } = useI18n();
  const [presets, setPresets] = useHlRead<HuilianEqPresets | null>(
    "hlEqList",
    (hl) => hl.readEqPresets(),
  );
  if (!presets) return null;
  const ids = allowCustom
    ? presets.ids
    : presets.ids.filter(
        (id) => id !== HUILIAN_EQ_CUSTOM_ID || id === presets.current,
      );
  return (
    <div>
      <div className="eyebrow mb-2.5">{t("hlEq.presetEyebrow")}</div>
      <Select
        label={t("hlEq.presetLabel")}
        value={presets.current}
        pending={pending.hlEqPreset}
        options={ids.map((id) => ({
          value: id,
          label: HUILIAN_EQ_PRESET_NAMES[id] ?? t("hlEq.presetFallback", { id }),
        }))}
        onChange={(id) =>
          void act(
            "hlEqPreset",
            async (s) => {
              if (s.chipset !== "huilian") throw new Error(t("extras.hlNeedsConnection"));
              await s.hl.selectEqPreset(id);
              return true;
            },
            { errorTitle: t("hlEq.presetSwitchFailed") },
          ).then((ok) => ok && setPresets({ ...presets, current: id }))
        }
      />
      {allowCustom && (
        <>
          <p className="mt-2 text-[12px] text-ink-3">
            {presets.current === HUILIAN_EQ_CUSTOM_ID
              ? t("hlEq.customActive")
              : t("hlEq.pickCustom")}
          </p>
          <HuilianCustomEqFlashPanel
            bands={bands}
            onSelectCustom={() =>
              setPresets((p) =>
                p ? { ...p, current: HUILIAN_EQ_CUSTOM_ID } : p,
              )
            }
          />
        </>
      )}
      <div className="divider my-5" />
    </div>
  );
}
