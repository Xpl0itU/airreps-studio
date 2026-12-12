import { useEffect, useMemo, useRef, useState } from "react";
import {
  ArrowLeft,
  Binary,
  CircleCheck,
  Copy,
  Download,
  FlaskConical,
  HardDrive,
  Pause,
  Play,
  ShieldCheck,
  Terminal,
  Trash2,
  TriangleAlert,
  X,
} from "lucide-react";
import { asYfy, useSession, errorMessage, type LogEntry } from "../session";
import { YFY_SETTING_ID } from "../lib/yfy";
import { fromHex, toHex, RACE_TYPE_INDICATION, RACE_TYPE_REQUEST, RACE_TYPE_RESPONSE } from "../lib/race";
import { DUMP_PRESETS, dumpFlashRegion, type DumpPreset, type DumpProgress } from "../lib/dumper";
import { Button, Card, ProgressBar, Segmented, Switch } from "../components/ui";
import { copyText, cx, formatBytes, hex16, hex32, parseNvkeyId, raceCmdName } from "../util";

const QUICK_KEYS: Array<{ key: number; label: string }> = [
  { key: 0xfb01, label: "Serial" },
  { key: 0xfc06, label: "FW version" },
  { key: 0xfc08, label: "FC08" },
  { key: 0xfc0c, label: "FC0C" },
  { key: 0xf204, label: "EMP enable" },
  { key: 0xf203, label: "BT name" },
  { key: 0xfb02, label: "Model" },
];

function HexDump({ bytes }: { bytes: Uint8Array }) {
  if (bytes.length === 0) return <div className="px-3 py-3 font-mono text-[12px] text-ink-3">(empty: 0 bytes)</div>;
  const rows: Uint8Array[] = [];
  for (let i = 0; i < bytes.length; i += 16) rows.push(bytes.slice(i, i + 16));
  return (
    <div className="scroll-thin max-h-[220px] overflow-auto px-3 py-2.5 font-mono text-[12px] leading-[1.7]">
      {rows.map((r, ri) => (
        <div key={ri} className="flex gap-4 whitespace-pre">
          <span className="text-ink-3">{(ri * 16).toString(16).padStart(4, "0")}</span>
          <span className="text-ink">
            {Array.from(r, (b) => b.toString(16).padStart(2, "0")).join(" ").padEnd(47, " ")}
          </span>
          <span className="text-teal">
            {Array.from(r, (b) => (b >= 32 && b < 127 ? String.fromCharCode(b) : "·")).join("")}
          </span>
        </div>
      ))}
    </div>
  );
}

function NvkeyInspector() {
  const { session, act, pending, toast } = useSession();
  const yfyReady = session?.chipset === "yfy";
  const [keyText, setKeyText] = useState("0xFC06");
  const [read, setRead] = useState<{ key: number; bytes: Uint8Array } | null>(null);
  const [mode, setMode] = useState<"hex" | "ascii">("hex");
  const [edit, setEdit] = useState("");
  const [relay, setRelay] = useState(true);
  const [armed, setArmed] = useState(false);
  const armTimer = useRef<number | null>(null);

  const key = parseNvkeyId(keyText);
  const editBytes = useMemo(() => {
    if (mode === "ascii") return { ok: true as const, bytes: new TextEncoder().encode(edit) };
    try {
      return { ok: true as const, bytes: fromHex(edit.replace(/^0x/i, "")) };
    } catch (e) {
      return { ok: false as const, error: errorMessage(e) };
    }
  }, [edit, mode]);
  const hexInvalid = mode === "hex" && (!editBytes.ok || /[^0-9a-f\s]/i.test(edit.replace(/^0x/i, "")));

  useEffect(() => () => {
    if (armTimer.current !== null) window.clearTimeout(armTimer.current);
  }, []);

  const doRead = async (k = key) => {
    if (k === null) return;
    setKeyText(hex16(k));
    const bytes = await act("nvRead", (s) => asYfy(s).yfy.readCustomNvkey(k), { errorTitle: `Read ${hex16(k)} failed` });
    if (bytes !== undefined) {
      const b = bytes ?? new Uint8Array(0);
      setRead({ key: k, bytes: b });
      setEdit(mode === "hex" ? toHex(b) : new TextDecoder().decode(b));
    }
  };

  const doWrite = async () => {
    if (key === null || !editBytes.ok || hexInvalid) return;
    if (!armed) {
      setArmed(true);
      armTimer.current = window.setTimeout(() => setArmed(false), 3500);
      return;
    }
    setArmed(false);
    const ok = await act("nvWrite", (s) => asYfy(s).yfy.writeCustomNvkey(key, editBytes.bytes, relay), {
      errorTitle: `Write ${hex16(key)} failed`,
    });
    if (ok === true) {
      toast({ tone: "success", title: `Wrote ${editBytes.bytes.length} bytes to ${hex16(key)}`, body: relay ? "Relayed to partner bud." : "Primary bud only." });
      void doRead(key);
    } else if (ok === false) {
      toast({ tone: "error", title: `Earbuds rejected the write to ${hex16(key)}` });
    }
  };

  const switchMode = (m: "hex" | "ascii") => {
    if (m === mode) return;
    if (m === "ascii" && editBytes.ok) setEdit(new TextDecoder().decode(editBytes.bytes));
    if (m === "hex") setEdit(toHex(new TextEncoder().encode(edit)));
    setMode(m);
  };

  const ext = session?.chipset === "yfy" ? session.settings.extendedFlagsRaw : 0;

  return (
    <Card icon={Binary} eyebrow="RACE 0x0A00 / 0x0A01" title="NVKEY Inspector">
      {session && session.chipset !== "yfy" && (
        <div className="notice notice-info mb-4">
          <span>
            NVKEYs are an Airoha RACE feature.{" "}
            {session.chipset === "huilian" ? "Huilian" : "HR (BullSuper)"} earbuds don’t expose them.
          </span>
        </div>
      )}
      <div className="flex flex-wrap gap-1.5">
        {QUICK_KEYS.map((q) => (
          <button
            key={q.key}
            type="button"
            className={cx("chip transition-colors hover:border-line-strong", read?.key === q.key && "!border-teal/50 !text-ink")}
            onClick={() => void doRead(q.key)}
            disabled={!yfyReady}
          >
            {hex16(q.key)} <b>{q.label}</b>
          </button>
        ))}
      </div>

      <div className="mt-4 flex gap-2">
        <input
          className="input !w-[130px] font-mono uppercase"
          value={keyText}
          aria-label="NVKEY id"
          aria-invalid={key === null}
          spellCheck={false}
          onChange={(e) => setKeyText(e.target.value)}
          onKeyDown={(e) => e.key === "Enter" && void doRead()}
        />
        <Button onClick={() => void doRead()} loading={pending.nvRead} disabled={!yfyReady || key === null}>
          Read
        </Button>
      </div>

      {read && (
        <div className="well mt-4">
          <div className="flex items-center justify-between border-b border-line px-3 py-2">
            <span className="font-mono text-[12px] text-ink-2">
              {hex16(read.key)} · {read.bytes.length} bytes
            </span>
            <button
              type="button"
              className="icon-btn !size-7"
              aria-label="Copy hex"
              onClick={async () => {
                if (await copyText(toHex(read.bytes))) toast({ tone: "info", title: "Hex copied" });
              }}
            >
              <Copy size={13} />
            </button>
          </div>
          <HexDump bytes={read.bytes} />
        </div>
      )}

      <div className="divider my-5" />

      <div className="mb-2.5 flex flex-wrap items-center justify-between gap-3">
        <div className="eyebrow">Write value</div>
        <Segmented
          label="Value format"
          className="w-[160px]"
          options={[
            { value: "hex", label: "Hex" },
            { value: "ascii", label: "ASCII" },
          ]}
          value={mode}
          onChange={switchMode}
        />
      </div>
      <textarea
        className="input font-mono !text-[12.5px]"
        rows={3}
        spellCheck={false}
        value={edit}
        aria-label="Value to write"
        aria-invalid={hexInvalid || undefined}
        placeholder={mode === "hex" ? "01 00 ff" : "text"}
        onChange={(e) => {
          setEdit(e.target.value);
          setArmed(false);
        }}
      />
      <div className="mt-1.5 flex justify-between text-[12px] text-ink-3">
        <span>{hexInvalid ? <span className="text-bad">Hex must be pairs of 0–9 / a–f</span> : `${editBytes.ok ? editBytes.bytes.length : 0} bytes`}</span>
      </div>

      <div className="mt-3 flex flex-wrap items-center gap-3">
        <label className="flex flex-1 items-center gap-3 text-[13px] text-ink-2">
          <Switch label="Relay to partner bud" checked={relay} onChange={setRelay} />
          Relay to partner bud
        </label>
        <Button
          variant={armed ? "danger" : "secondary"}
          icon={armed ? TriangleAlert : undefined}
          loading={pending.nvWrite}
          disabled={!yfyReady || key === null || hexInvalid || !editBytes.ok}
          onClick={() => void doWrite()}
        >
          {armed ? `Click again to write ${hex16(key ?? 0)}` : "Write"}
        </Button>
      </div>

      <div className="notice notice-warn mt-5">
        <FlaskConical size={16} className="mt-0.5 flex-none" />
        <div>
          <div className="font-medium text-[#f6d48f]">Live Translation flag testing (865.10)</div>
          <div className="mt-0.5 opacity-85">
            865.10 adds an extended flags byte (setting {YFY_SETTING_ID.EXTENDED_FLAGS}, now{" "}
            <span className="font-mono">0x{ext.toString(16).padStart(2, "0")}</span>) and new NVKEYs
            around <span className="font-mono">0xFC08</span>/<span className="font-mono">0xFC0C</span>.
            What they control isn’t confirmed yet. Read and save the original bytes before you
            write, and share findings with a packet log.
          </div>
        </div>
      </div>
    </Card>
  );
}

const TYPE_LABEL: Record<number, string> = {
  [RACE_TYPE_REQUEST]: "REQ",
  [RACE_TYPE_RESPONSE]: "RSP",
  [RACE_TYPE_INDICATION]: "IND",
};

function formatTs(ts: number): string {
  const d = new Date(ts);
  return `${d.toTimeString().slice(0, 8)}.${String(d.getMilliseconds()).padStart(3, "0")}`;
}

function cmdName(e: LogEntry): string {
  if (e.proto === "huilian") return "HUILIAN";
  if (e.proto === "hr") return "BULLSUPER";
  return raceCmdName(e.cmd);
}

function logLine(e: LogEntry): string {
  return `${formatTs(e.ts)} ${e.dir.toUpperCase()} ${hex16(e.cmd)} ${cmdName(e)} ${e.hex}`;
}

function PacketConsole() {
  const { logs, clearLogs, toast } = useSession();
  const [filter, setFilter] = useState<"all" | "tx" | "rx">("all");
  const [paused, setPaused] = useState(false);
  const [frozen, setFrozen] = useState<LogEntry[] | null>(null);
  const scrollRef = useRef<HTMLDivElement>(null);
  const stick = useRef(true);

  const source = paused && frozen ? frozen : logs;
  const shown = useMemo(() => (filter === "all" ? source : source.filter((l) => l.dir === filter)), [source, filter]);

  useEffect(() => {
    const el = scrollRef.current;
    if (el && stick.current) el.scrollTop = el.scrollHeight;
  }, [shown]);

  return (
    <Card
      icon={Terminal}
      eyebrow={`${logs.length} frames · newest last`}
      title="Packet Console"
      actions={
        <>
          <button
            type="button"
            className="icon-btn"
            aria-label={paused ? "Resume" : "Pause"}
            title={paused ? "Resume" : "Pause"}
            onClick={() => {
              setFrozen(paused ? null : logs);
              setPaused(!paused);
            }}
          >
            {paused ? <Play size={15} /> : <Pause size={15} />}
          </button>
          <button
            type="button"
            className="icon-btn"
            aria-label="Copy log"
            title="Copy log"
            disabled={shown.length === 0}
            onClick={async () => {
              if (await copyText(shown.map(logLine).join("\n"))) toast({ tone: "info", title: `Copied ${shown.length} frames` });
            }}
          >
            <Copy size={15} />
          </button>
          <button
            type="button"
            className="icon-btn"
            aria-label="Clear log"
            title="Clear log"
            onClick={() => {
              clearLogs();
              setFrozen(paused ? [] : null);
            }}
          >
            <Trash2 size={15} />
          </button>
        </>
      }
    >
      <Segmented
        label="Direction filter"
        className="mb-3 w-[210px]"
        options={[
          { value: "all", label: "All" },
          { value: "tx", label: "TX" },
          { value: "rx", label: "RX" },
        ]}
        value={filter}
        onChange={setFilter}
      />
      <div
        ref={scrollRef}
        onScroll={(e) => {
          const el = e.currentTarget;
          stick.current = el.scrollHeight - el.scrollTop - el.clientHeight < 24;
        }}
        className="well scroll-thin h-[380px] overflow-auto py-1.5 font-mono text-[11.5px] leading-[1.6]"
        role="log"
        aria-live="off"
      >
        {shown.length === 0 ? (
          <div className="grid h-full place-items-center px-6 text-center font-sans text-[13px] text-ink-3">
            Frames appear here as the app talks to the earbuds.
          </div>
        ) : (
          shown.map((e, i) => (
            <div key={`${e.ts}-${i}`} className="flex gap-2.5 px-3 py-[3px] hover:bg-white/[0.03]">
              <span className="flex-none text-ink-3">{formatTs(e.ts)}</span>
              <span className={cx("w-6 flex-none font-semibold", e.dir === "tx" ? "text-coral" : "text-teal")}>
                {e.dir.toUpperCase()}
              </span>
              <span className="w-8 flex-none text-ink-3">
                {e.proto === "huilian" ? "C0" : e.proto === "hr" ? "AT" : TYPE_LABEL[e.type] ?? "?"}
              </span>
              <span className="w-[150px] flex-none truncate text-ink-2" title={cmdName(e)}>
                {hex16(e.cmd)} {cmdName(e)}
              </span>
              <span className="min-w-0 break-all text-ink">{e.hex.replace(/(..)(?!$)/g, "$1 ")}</span>
            </div>
          ))
        )}
      </div>
      {paused && <div className="mt-2 text-[12px] text-warn">Paused. New frames are still captured.</div>}
    </Card>
  );
}

function formatEta(sec: number | null): string {
  if (sec === null) return "estimating…";
  if (sec < 60) return `${sec}s left`;
  const m = Math.floor(sec / 60);
  return `${m}m ${String(sec % 60).padStart(2, "0")}s left`;
}

function triggerDownload(bytes: Uint8Array, name: string) {
  const copy = new Uint8Array(bytes.length);
  copy.set(bytes);
  const url = URL.createObjectURL(new Blob([copy], { type: "application/octet-stream" }));
  const a = document.createElement("a");
  a.href = url;
  a.download = name;
  document.body.appendChild(a);
  a.click();
  a.remove();
  window.setTimeout(() => URL.revokeObjectURL(url), 4000);
}

type DumpState =
  | { phase: "idle" }
  | { phase: "running"; preset: DumpPreset; progress: DumpProgress }
  | { phase: "done"; preset: DumpPreset; bytes: Uint8Array; fileName: string; seconds: number }
  | { phase: "error"; preset: DumpPreset; message: string };

/** Read-only SPI flash dumper over RACE 0x0403 (never writes). */
function FirmwareDumper() {
  const { session, toast } = useSession();
  const [presetId, setPresetId] = useState(DUMP_PRESETS[0].id);
  const [state, setState] = useState<DumpState>({ phase: "idle" });
  const abortRef = useRef<AbortController | null>(null);
  const yfy = session?.chipset === "yfy" ? session : null;
  const running = state.phase === "running";
  const preset = DUMP_PRESETS.find((p) => p.id === presetId) ?? DUMP_PRESETS[0];

  useEffect(() => () => abortRef.current?.abort(), []);

  const start = async () => {
    if (!yfy || running) return;
    const ctrl = new AbortController();
    abortRef.current = ctrl;
    const p = preset;
    const pages = Math.ceil(p.length / 256);
    const startedAt = Date.now();
    setState({
      phase: "running",
      preset: p,
      progress: { pagesRead: 0, pagesTotal: pages, bytesRead: 0, bytesTotal: pages * 256, percent: 0, etaSeconds: null },
    });
    try {
      const bytes = await dumpFlashRegion(yfy.race, p.startAddr, p.length, {
        signal: ctrl.signal,
        onProgress: (progress) =>
          setState((prev) => (prev.phase === "running" ? { ...prev, progress } : prev)),
      });
      const fw = (yfy.info.firmwareVersion ?? "airoha").replace(/[^a-z0-9.]+/gi, "-");
      const fileName = `airreps-${fw}-${p.id}-${hex32(p.startAddr)}.bin`;
      triggerDownload(bytes, fileName);
      setState({ phase: "done", preset: p, bytes, fileName, seconds: Math.round((Date.now() - startedAt) / 1000) });
      toast({ tone: "success", title: "Dump complete", body: `${fileName} · ${formatBytes(bytes.length)}` });
    } catch (e) {
      if (ctrl.signal.aborted) {
        setState({ phase: "idle" });
        toast({ tone: "info", title: "Dump cancelled", body: "Nothing was written to the earbuds." });
      } else {
        setState({ phase: "error", preset: p, message: errorMessage(e) });
      }
    } finally {
      abortRef.current = null;
    }
  };

  return (
    <Card
      icon={HardDrive}
      eyebrow="RACE 0x0403 · STORAGE_READ_PAGE"
      title="Firmware Dumper"
      actions={
        <span className="badge badge-ok">
          <ShieldCheck size={12} /> Read-only
        </span>
      }
    >
      <p className="text-[13.5px] leading-relaxed text-ink-2">
        Back up a flash region straight to a <code className="font-mono">.bin</code> on your computer. It only
        reads pages; nothing on the earbuds changes.
      </p>

      {!yfy && (
        <div className="notice notice-info mt-4">
          <span>
            {session
              ? "The dumper talks Airoha RACE, so it needs TigerBuilder / Airoha (YFY) earbuds."
              : "Connect TigerBuilder / Airoha earbuds to dump flash."}
          </span>
        </div>
      )}

      <div role="radiogroup" aria-label="Flash region" className="mt-4 grid gap-2 sm:grid-cols-2">
        {DUMP_PRESETS.map((p) => {
          const selected = p.id === presetId;
          return (
            <button
              key={p.id}
              type="button"
              role="radio"
              aria-checked={selected}
              disabled={running}
              onClick={() => setPresetId(p.id)}
              className={cx(
                "flex items-start gap-3 rounded-xl border px-3.5 py-3 text-left transition-colors disabled:cursor-not-allowed",
                selected ? "border-teal/45 bg-teal/[0.07]" : "border-line bg-well hover:border-line-strong"
              )}
            >
              <span
                className={cx(
                  "mt-0.5 grid size-4 flex-none place-items-center rounded-full border",
                  selected ? "border-teal" : "border-ink-3/60"
                )}
              >
                {selected && <span className="size-2 rounded-full bg-teal" />}
              </span>
              <span className="min-w-0">
                <span className="block text-[13px] font-medium text-ink">{p.label}</span>
                <span className="mt-0.5 block text-[11.5px] leading-snug text-ink-3">{p.description}</span>
              </span>
            </button>
          );
        })}
      </div>

      <div className="mt-5">
        {state.phase === "running" ? (
          <div>
            <div className="mb-2 flex items-baseline justify-between gap-3 text-[13px]">
              <span className="text-ink-2">
                Reading {state.preset.label.toLowerCase()}…
              </span>
              <span className="font-mono tabular-nums">{state.progress.percent}%</span>
            </div>
            <ProgressBar percent={state.progress.percent} animated />
            <div className="mt-2 flex flex-wrap justify-between gap-2 font-mono text-[11.5px] text-ink-3">
              <span>
                {formatBytes(state.progress.bytesRead)} / {formatBytes(state.progress.bytesTotal)} ·{" "}
                {state.progress.pagesRead}/{state.progress.pagesTotal} pages
              </span>
              <span>{formatEta(state.progress.etaSeconds)}</span>
            </div>
            <Button variant="danger" icon={X} className="mt-4 w-full" onClick={() => abortRef.current?.abort()}>
              Cancel dump
            </Button>
          </div>
        ) : (
          <div className="flex flex-wrap items-center gap-3">
            <Button variant="primary" icon={Download} disabled={!yfy} onClick={() => void start()}>
              Dump {formatBytes(preset.length)} to .bin
            </Button>
            <span className="font-mono text-[11.5px] text-ink-3">
              {hex32(preset.startAddr)} → {hex32(preset.startAddr + preset.length - 1)}
            </span>
          </div>
        )}

        {state.phase === "done" && (
          <div className="notice notice-ok mt-4">
            <CircleCheck size={16} className="mt-0.5 flex-none" />
            <div className="min-w-0 flex-1">
              <div className="font-medium">Saved {formatBytes(state.bytes.length)} in {state.seconds}s</div>
              <div className="mt-0.5 truncate font-mono text-[12px] opacity-85">{state.fileName}</div>
              <button
                type="button"
                className="mt-2 inline-flex items-center gap-1.5 text-[12.5px] font-medium hover:underline"
                onClick={() => triggerDownload(state.bytes, state.fileName)}
              >
                <Download size={13} /> Download again
              </button>
            </div>
          </div>
        )}
        {state.phase === "error" && (
          <div className="notice notice-bad mt-4">
            <TriangleAlert size={16} className="mt-0.5 flex-none" />
            <span>{state.message}</span>
          </div>
        )}
      </div>
    </Card>
  );
}

export function LabTab() {
  const { setTab } = useSession();
  return (
    <div className="grid grid-cols-1 gap-6">
      <div className="flex flex-wrap items-center justify-between gap-3">
        <div className="flex items-center gap-3">
          <span className="grid size-10 place-items-center rounded-xl border border-teal/30 bg-teal/10 text-teal">
            <FlaskConical size={18} />
          </span>
          <div>
            <h2 className="text-[20px] font-semibold tracking-[-0.02em]">Advanced Lab</h2>
            <p className="text-[12.5px] text-ink-3">
              For modders: flash dumps, raw NVKEYs and live packets. Writes here skip the friendly guard rails.
            </p>
          </div>
        </div>
        <Button size="sm" variant="ghost" icon={ArrowLeft} onClick={() => setTab("controls")}>
          Back to Controls
        </Button>
      </div>
      <div className="grid grid-cols-1 gap-6 xl:grid-cols-2">
        <FirmwareDumper />
        <NvkeyInspector />
      </div>
      <PacketConsole />
    </div>
  );
}
