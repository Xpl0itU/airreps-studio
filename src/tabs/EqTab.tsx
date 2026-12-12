import { useCallback, useEffect, useMemo, useRef, useState } from "react";
import {
  ClipboardPaste,
  Copy,
  HardDriveDownload,
  RotateCcw,
  Share2,
  SlidersVertical,
  Zap,
} from "lucide-react";
import { asYfy, useSession } from "../session";
import { HUILIAN_AUDIO_PRESETS } from "../lib/huilian";
import { HuilianEqPresetPicker } from "../components/HuilianExtras";
import {
  CURATED_PRESETS,
  createDefaultBands,
  decodeEqShareCode,
  encodeEqShareCode,
  type BandFilterType,
  type EqBand,
} from "../lib/peq";
import { Button, Card, Modal, RangeSlider, Segmented, Switch, type SegOption } from "../components/ui";
import { EqGraph, MiniCurve, VerticalFader } from "../components/EqGraph";
import { SoundCheckCard } from "../components/SoundCheckCard";
import { clamp, copyText, cx, formatDb, formatHz, readStore, writeStore } from "../util";
import { errorMessage } from "../session";

const STORE_KEY = "airreps.eq.v1";

interface Stored {
  name: string;
  bands: EqBand[];
}

function loadStored(): Stored {
  const raw = readStore(STORE_KEY);
  if (raw) {
    try {
      const parsed = JSON.parse(raw) as Stored;
      if (Array.isArray(parsed.bands) && parsed.bands.length === 10) return parsed;
    } catch {
      // ignore
    }
  }
  return { name: CURATED_PRESETS[1].name, bands: createDefaultBands(CURATED_PRESETS[1].gains) };
}

const TYPE_OPTIONS: SegOption<BandFilterType>[] = [
  { value: "lowshelf", label: "Low shelf" },
  { value: "peaking", label: "Peak" },
  { value: "highshelf", label: "High shelf" },
];

const PRESET_NAMES = new Set(CURATED_PRESETS.map((p) => p.name));

const SLOT_OPTIONS: SegOption<number>[] = [1, 2, 3, 4].map((n) => ({ value: n, label: `Slot ${n}` }));

export function EqTab() {
  const { session, act, setSettings, patchHlSettings, pending, toast } = useSession();
  const [{ name, bands }, setState] = useState<Stored>(loadStored);
  const [selected, setSelected] = useState(0);
  const [live, setLive] = useState(false);
  const [slot, setSlot] = useState(1);
  const [importOpen, setImportOpen] = useState(false);
  const [lastApplied, setLastApplied] = useState<string | null>(null);
  const liveTimer = useRef<number | null>(null);
  const connected = Boolean(session && session.chipset !== "hr");
  const huilian = session?.chipset === "huilian";

  useEffect(() => {
    writeStore(STORE_KEY, JSON.stringify({ name, bands }));
  }, [name, bands]);

  const signature = useMemo(() => JSON.stringify(bands), [bands]);

  const setBands = useCallback((updater: (b: EqBand[]) => EqBand[], nextName?: string) => {
    setState((s) => ({
      name: nextName ?? (PRESET_NAMES.has(s.name) ? `${s.name} (edited)` : s.name),
      bands: updater(s.bands),
    }));
  }, []);

  const patchBand = useCallback(
    (i: number, patch: Partial<EqBand>) => {
      setBands((bs) => bs.map((b, j) => (j === i ? { ...b, ...patch } : b)));
    },
    [setBands]
  );

  const applyLive = useCallback(
    async (quiet: boolean) => {
      const sig = signature;
      const ok = await act(
        "peqApply",
        async (s) => {
          if (s.chipset === "huilian") {
            await s.hl.applyCustomEqGains(bands);
            return true;
          }
          return asYfy(s).peq.applyRealtime(bands);
        },
        {
        errorTitle: "Live EQ failed",
          success: quiet ? undefined : (r) => (r ? "EQ applied live" : null),
        }
      );
      if (ok) setLastApplied(sig);
      else if (ok === false) toast({ tone: "warning", title: "Earbuds rejected the EQ curve" });
    },
    [act, bands, signature, toast]
  );

  // Auto-apply while "Live" is on.
  useEffect(() => {
    if (!live || !connected || signature === lastApplied) return;
    if (liveTimer.current !== null) window.clearTimeout(liveTimer.current);
    liveTimer.current = window.setTimeout(() => void applyLive(true), 260);
    return () => {
      if (liveTimer.current !== null) window.clearTimeout(liveTimer.current);
    };
  }, [live, connected, signature, lastApplied, applyLive]);

  const loadPreset = (id: string) => {
    const p = CURATED_PRESETS.find((x) => x.id === id);
    if (!p) return;
    setState({ name: p.name, bands: createDefaultBands(p.gains) });
  };

  const presetBands = useMemo(
    () => Object.fromEntries(CURATED_PRESETS.map((p) => [p.id, createDefaultBands(p.gains)])),
    []
  );

  const shareCode = useMemo(() => encodeEqShareCode(bands, name.replace(/ \(edited\)$/, "")), [bands, name]);
  const peak = Math.max(...bands.filter((b) => b.enabled).map((b) => b.gain), 0);
  const band = bands[selected];
  const hwCount = session?.chipset === "yfy" ? session.settings.eqPresetCount : 0;
  const hwIndex = session?.chipset === "yfy" ? session.settings.eqPresetIndex : 0;
  const hlPreset = session?.chipset === "huilian" ? session.settings.audioPreset : 1;
  const inSync = connected && lastApplied === signature;

  return (
    <div className="grid grid-cols-1 gap-6">
      {/* Curve */}
      <Card
        icon={SlidersVertical}
        eyebrow={huilian ? "10-band custom EQ · StarFun 0xC0 A3" : "10-band parametric EQ · RACE 0x0E03"}
        title={
          <span className="flex items-center gap-2">
            <input
              aria-label="Preset name"
              value={name}
              maxLength={24}
              onChange={(e) => setState((s) => ({ ...s, name: e.target.value }))}
              className="-mx-1 w-[220px] max-w-full rounded-md bg-transparent px-1 outline-none hover:bg-white/[0.04] focus:bg-white/[0.06]"
            />
          </span>
        }
        actions={
          <div className="hidden items-center gap-2 sm:flex">
            <span className={cx("badge", peak > 6 ? "badge-warn" : "")} title="Headroom is applied automatically">
              Peak {formatDb(peak)} dB
            </span>
            {connected && (
              <span className={cx("badge", inSync ? "badge-ok" : "")}>
                {inSync ? "On earbuds" : "Not applied"}
              </span>
            )}
          </div>
        }
      >
        <div className="well -mx-1 px-1 pt-2 sm:mx-0 sm:px-2">
          <EqGraph bands={bands} selected={selected} onSelect={setSelected} onBandChange={patchBand} />
        </div>
        <p className="mt-2 text-[12px] text-ink-3">
          Drag a node to move frequency and gain (hold Shift to lock frequency). Double-click a fader
          to zero it.
        </p>

        {/* Faders */}
        <div className="scroll-thin -mx-2 mt-4 overflow-x-auto px-2 pb-1">
          <div className="grid min-w-[620px] grid-cols-10 gap-1">
            {bands.map((b, i) => (
              <div
                key={i}
                className={cx(
                  "flex flex-col items-center gap-2 rounded-xl px-1 py-2.5 transition-colors",
                  i === selected ? "bg-white/[0.05] ring-1 ring-line-strong" : "hover:bg-white/[0.025]"
                )}
                onPointerDown={() => setSelected(i)}
              >
                <span
                  className={cx(
                    "font-mono text-[11.5px] tabular-nums",
                    b.gain > 0 ? "text-coral" : b.gain < 0 ? "text-teal" : "text-ink-3"
                  )}
                >
                  {formatDb(b.gain)}
                </span>
                <VerticalFader
                  label={`${formatHz(b.freq)} Hz gain`}
                  value={b.gain}
                  disabled={!b.enabled}
                  onChange={(v) => patchBand(i, { gain: v })}
                />
                <span className="font-mono text-[11px] text-ink-2">{formatHz(b.freq)}</span>
                <button
                  type="button"
                  role="switch"
                  aria-checked={b.enabled}
                  aria-label={`Band ${i + 1} enabled`}
                  onClick={() => patchBand(i, { enabled: !b.enabled })}
                  className={cx(
                    "h-[18px] w-[30px] rounded-full border text-[9px] font-semibold tracking-wide transition-colors",
                    b.enabled
                      ? "border-coral/50 bg-coral/15 text-coral"
                      : "border-line-strong text-ink-3"
                  )}
                >
                  {b.enabled ? "ON" : "OFF"}
                </button>
              </div>
            ))}
          </div>
        </div>

        {/* Selected band detail */}
        {band && (
          <div className="well mt-4 grid items-center gap-4 px-4 py-3.5 md:grid-cols-[auto_1fr_1.2fr_auto]">
            <div className="flex items-center gap-3">
              <span className="grid size-8 place-items-center rounded-lg bg-coral/15 font-mono text-[12px] text-coral">
                {selected + 1}
              </span>
              <label className="flex items-center gap-2 text-[12.5px] text-ink-3">
                Freq
                <input
                  type="number"
                  className="input !h-8 !w-[88px] font-mono !text-[13px]"
                  min={20}
                  max={20000}
                  value={Math.round(band.freq)}
                  onChange={(e) => {
                    const v = Number(e.target.value);
                    if (Number.isFinite(v) && v > 0) patchBand(selected, { freq: clamp(v, 20, 20000) });
                  }}
                />
                Hz
              </label>
            </div>
            <div className="flex items-center gap-3">
              <span className="w-6 text-[12.5px] text-ink-3">Q</span>
              <RangeSlider
                label="Q factor"
                min={0.3}
                max={10}
                step={0.01}
                value={band.q}
                onChange={(v) => patchBand(selected, { q: v })}
              />
              <span className="w-10 text-right font-mono text-[12.5px] tabular-nums">{band.q.toFixed(2)}</span>
            </div>
            <Segmented
              label="Filter type"
              options={TYPE_OPTIONS}
              value={band.type}
              onChange={(t) => patchBand(selected, { type: t })}
            />
            <Button
              size="sm"
              variant="ghost"
              icon={RotateCcw}
              onClick={() => {
                const def = createDefaultBands()[selected];
                patchBand(selected, { ...def });
              }}
            >
              Reset band
            </Button>
          </div>
        )}
      </Card>

      {/* Presets */}
      <div>
        <div className="mb-3 flex items-center justify-between">
          <div className="eyebrow">Curated presets</div>
          <Button size="sm" variant="ghost" icon={RotateCcw} onClick={() => loadPreset("flat")}>
            Reset all
          </Button>
        </div>
        <div className="scroll-thin -mx-1 flex gap-2.5 overflow-x-auto px-1 pb-2">
          {CURATED_PRESETS.map((p) => {
            const active = name === p.name;
            return (
              <button
                key={p.id}
                type="button"
                onClick={() => loadPreset(p.id)}
                className={cx(
                  "card flex w-[176px] flex-none flex-col items-start gap-2 !rounded-2xl px-3.5 py-3 text-left transition-colors",
                  active ? "!border-coral/50" : "hover:!border-line-strong"
                )}
                title={p.description}
              >
                <MiniCurve bands={presetBands[p.id]} width={148} height={32} />
                <span className="text-[13px] font-medium">{p.name}</span>
                <span className="line-clamp-2 text-[11.5px] leading-snug text-ink-3">{p.description}</span>
              </button>
            );
          })}
        </div>
      </div>

      {/* Acoustic Sound Check & Audition Lab */}
      <SoundCheckCard bands={bands} connected={connected} />

      <div className="grid grid-cols-1 gap-6 lg:grid-cols-2">
        {/* Earbuds */}
        <Card icon={Zap} eyebrow="Send to earbuds" title="Apply & Save">
          {!connected && (
            <div className="notice notice-info mb-4">
              <span>
                {session?.chipset === "hr"
                  ? "Custom 10-band EQ is available on TigerBuilder and Huilian earbuds."
                  : "Design freely without earbuds. Connect your earbuds to preview and save it."}
              </span>
            </div>
          )}
          <div className="flex items-center gap-3.5 py-1">
            <div className="min-w-0 flex-1">
              <div className="text-[14px] font-medium">Auto-preview as you drag</div>
              <div className="text-[12.5px] text-ink-3">
                Hear slider changes right away while music plays (temporary until you save).
              </div>
            </div>
            <Switch label="Auto-preview as you drag" checked={live} disabled={!connected} onChange={setLive} />
          </div>
          <Button
            variant="primary"
            icon={Zap}
            className="mt-3 w-full"
            disabled={!connected}
            loading={pending.peqApply && !live}
            onClick={() => void applyLive(false)}
          >
            Preview on Earbuds (Temporary)
          </Button>

          {huilian ? (
            <>
              <div className="divider my-5" />
              <HuilianEqPresetPicker />
              <div className="eyebrow mb-2.5">Built-in sound preset</div>
              <Segmented
                label="Built-in sound preset"
                options={HUILIAN_AUDIO_PRESETS.map((p) => ({ value: p.code, label: p.label }))}
                value={hlPreset}
                pending={pending.hlPreset}
                onChange={(code) =>
                  void act(
                    "hlPreset",
                    async (s) => {
                      if (s.chipset !== "huilian") throw new Error("Needs a Huilian connection.");
                      await s.hl.setAudioPreset(code);
                      return true;
                    },
                    { errorTitle: "Preset switch failed" }
                  ).then((ok) => ok && patchHlSettings({ audioPreset: code }))
                }
              />
              <p className="mt-2 text-[12px] text-ink-3">
                Switches the earbuds’ built-in sound profile. A live preview curve stays on top until you put the buds back in the case.
              </p>
            </>
          ) : (
          <>
          <div className="divider my-5" />

          <div className="eyebrow mb-2.5">Save permanently (stays after putting buds in case)</div>
          <div className="flex flex-wrap gap-2">
            <Segmented
              label="Saved custom EQ slot"
              className="min-w-[260px] flex-1"
              options={SLOT_OPTIONS}
              value={slot}
              onChange={setSlot}
            />
            <Button
              icon={HardDriveDownload}
              disabled={!connected}
              loading={pending.peqSave}
              onClick={() =>
                void act("peqSave", (s) => asYfy(s).peq.saveCustomSlot(slot, bands), {
                  errorTitle: "Save failed",
                  success: (ok) => (ok ? `Saved permanently to Slot ${slot} on both buds` : null),
                }).then((ok) => {
                  if (ok === false) toast({ tone: "warning", title: "Earbuds rejected the slot write" });
                })
              }
            >
              Save to Buds
            </Button>
          </div>

          {connected && hwCount > 0 && (
            <>
              <div className="divider my-5" />
              <div className="eyebrow mb-2.5">Built-in EQ preset</div>
              <Segmented
                label="Built-in EQ preset"
                options={Array.from({ length: hwCount }, (_, i) => ({
                  value: i,
                  label: i === 0 ? "Default" : `Preset ${i}`,
                }))}
                value={hwIndex}
                pending={pending.hwEq}
                onChange={(i) =>
                  void act("hwEq", (s) => asYfy(s).yfy.setEqPreset(i), { errorTitle: "Preset switch failed" }).then(
                    (next) => next && setSettings(next)
                  )
                }
              />
              <p className="mt-2 text-[12px] text-ink-3">
                Switches between the earbuds’ built-in factory sound profiles (Default = stock tuning). Any temporary preview above overrides it until the buds go back in the case.
              </p>
            </>
          )}
          </>
          )}
        </Card>

        {/* Share */}
        <Card icon={Share2} eyebrow="AirReps Discord" title="Share Code">
          <p className="text-[13.5px] leading-relaxed text-ink-2">
            Post your curve in the AirReps Discord as a single line. Anyone can paste it here to
            load the exact same 10 bands.
          </p>
          <div className="well mt-4 flex items-center gap-2 py-2 pr-2 pl-3.5">
            <code className="min-w-0 flex-1 truncate font-mono text-[12px] text-ink-2" title={shareCode}>
              {shareCode}
            </code>
            <Button
              size="sm"
              variant="primary"
              icon={Copy}
              onClick={async () => {
                const ok = await copyText(shareCode);
                toast(ok ? { tone: "success", title: "Share code copied" } : { tone: "error", title: "Clipboard blocked" });
              }}
            >
              Copy
            </Button>
          </div>
          <div className="mt-4 flex items-center gap-3">
            <MiniCurve bands={bands} width={120} height={36} />
            <div className="min-w-0 flex-1 text-[12.5px] text-ink-3">
              Shares as <span className="text-ink-2">“{name.replace(/ \(edited\)$/, "")}”</span>, all 10 bands with
              frequency, gain, Q and on/off.
            </div>
          </div>
          <Button icon={ClipboardPaste} className="mt-5 w-full" onClick={() => setImportOpen(true)}>
            Import a share code
          </Button>
        </Card>
      </div>

      <ImportModal
        open={importOpen}
        onClose={() => setImportOpen(false)}
        onImport={(n, b) => {
          const full = createDefaultBands().map((def, i) => b[i] ?? { ...def, gain: 0 });
          setState({ name: n, bands: full });
          setSelected(0);
          setImportOpen(false);
          toast({ tone: "success", title: `Loaded “${n}”` });
        }}
      />
    </div>
  );
}

function ImportModal({
  open,
  onClose,
  onImport,
}: {
  open: boolean;
  onClose: () => void;
  onImport: (name: string, bands: EqBand[]) => void;
}) {
  const [text, setText] = useState("");
  const decoded = useMemo(() => {
    if (!text.trim()) return null;
    try {
      return { ok: true as const, ...decodeEqShareCode(text) };
    } catch (e) {
      return { ok: false as const, error: errorMessage(e) };
    }
  }, [text]);

  useEffect(() => {
    if (open) setText("");
  }, [open]);

  return (
    <Modal
      open={open}
      onClose={onClose}
      title="Import EQ share code"
      footer={
        <>
          <Button variant="ghost" onClick={onClose}>
            Cancel
          </Button>
          <Button
            variant="primary"
            disabled={!decoded?.ok}
            onClick={() => decoded?.ok && onImport(decoded.name, decoded.bands)}
          >
            Load curve
          </Button>
        </>
      }
    >
      <div className="flex items-center justify-between gap-2">
        <label htmlFor="eq-import" className="text-[13px] font-medium text-ink-2">
          Paste a code starting with <code className="font-mono">AIRREPS-EQ1:</code>
        </label>
        <Button
          size="sm"
          variant="ghost"
          icon={ClipboardPaste}
          onClick={async () => {
            try {
              setText(await navigator.clipboard.readText());
            } catch {
              // clipboard read blocked — user can paste manually
            }
          }}
        >
          Paste
        </Button>
      </div>
      <textarea
        id="eq-import"
        className="input mt-2 font-mono !text-[12px]"
        rows={4}
        spellCheck={false}
        value={text}
        aria-invalid={decoded ? !decoded.ok : undefined}
        onChange={(e) => setText(e.target.value)}
        placeholder="AIRREPS-EQ1:eyJ2IjoxLCJuIjoi…"
      />
      {decoded && !decoded.ok && <p className="mt-2 text-[12.5px] text-bad">{decoded.error}</p>}
      {decoded?.ok && (
        <div className="well mt-4 flex items-center gap-4 px-4 py-3">
          <MiniCurve bands={decoded.bands} width={150} height={44} />
          <div className="min-w-0">
            <div className="truncate text-[14px] font-medium">{decoded.name}</div>
            <div className="mt-0.5 font-mono text-[11.5px] text-ink-3">
              {decoded.bands.map((b) => formatDb(b.gain, 1)).join(" ")}
            </div>
          </div>
        </div>
      )}
    </Modal>
  );
}
