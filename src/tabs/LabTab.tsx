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
import { YFY_SETTING_ID, isIdentityNvkey, type CustomNvkeyWriteResult } from "../lib/yfy";
import { fromHex, toHex, RACE_TYPE_INDICATION, RACE_TYPE_REQUEST, RACE_TYPE_RESPONSE } from "../lib/race";
import {
  BOOT_REGION_FILE_NAME,
  BOOT_REGION_PRESET,
  DUMP_PRESETS,
  EVIDENCE_BUNDLE_FILE_NAME,
  EVIDENCE_PRESET,
  FlashDumpError,
  buildDualCupDumpFilename,
  dumpBootRegion,
  dumpEmulatorEvidence,
  dumpFlashRegion,
  getDumpPresetsForDevice,
  parseCustomDumpRange,
  planDualCupDump,
  type DumpPreset,
  type DumpProgress,
  type DumpSide,
} from "../lib/dumper";
import { extractProjectCode, isDualCupProject } from "../lib/fota";
import { runParityHarvest } from "../lib/parityHarvest";
import { Button, Card, ProgressBar, Segmented, Switch } from "../components/ui";
import { copyText, cx, formatBytes, hex16, hex32, parseNvkeyId, raceCmdName } from "../util";
import { useI18n, type I18nContextValue, type MessageKey } from "../i18n";

const QUICK_KEYS: Array<{ key: number; labelKey?: MessageKey; literal?: string }> = [
  { key: 0xfb01, labelKey: "lab.qkSerial" },
  { key: 0xfc06, labelKey: "lab.qkFwVersion" },
  { key: 0xfc08, literal: "FC08" },
  { key: 0xfc0c, literal: "FC0C" },
  // 0xF204 is the AAC codec switch (`YFY_NVKEY.AAC_ENABLE`), not the multipoint flag
  // it was once labelled as. Off means the earbuds fall back to SBC.
  { key: 0xf204, labelKey: "lab.qkAacCodec" },
  { key: 0xf203, labelKey: "lab.qkBtName" },
  { key: 0xfb02, labelKey: "lab.qkModel" },
];

/** Caution shown in the inspector while a key with a known side effect is selected. */
export function nvkeyCautionKey(key: number | null): MessageKey | null {
  if (key === 0xf204) return "lab.f204Notice";
  if (isIdentityNvkey(key)) return "lab.identityKeyNotice";
  return null;
}

/**
 * Extra gate for writing an iPhone identity key (0xFB00–0xFB24) from the inspector.
 * A community report: one 1-byte write, relayed by default, replaced the serial on both
 * buds. Such a key must be read first, and a value of a different length than the one
 * read needs the key id typed out.
 */
export function identityWriteGate(i: {
  key: number | null;
  lastRead: { key: number; length: number } | null;
  newLength: number;
  typed: string;
}): { needsRead: boolean; needsTyped: boolean; cleared: boolean } {
  if (!isIdentityNvkey(i.key)) return { needsRead: false, needsTyped: false, cleared: true };
  if (!i.lastRead || i.lastRead.key !== i.key) {
    return { needsRead: true, needsTyped: false, cleared: false };
  }
  if (i.lastRead.length === i.newLength) {
    return { needsRead: false, needsTyped: false, cleared: true };
  }
  const want = (i.key ?? 0).toString(16).toUpperCase().padStart(4, "0");
  const got = i.typed.trim().toUpperCase().replace(/^0X/, "");
  return { needsRead: false, needsTyped: true, cleared: got === want };
}

/** Toast copy for a Lab NVKEY write, from what the partner really holds afterwards. */
export function nvkeyWriteOutcome(
  partner: CustomNvkeyWriteResult["partner"],
): { tone: "success" | "warning"; body: MessageKey } {
  switch (partner) {
    case "verified":
      return { tone: "success", body: "lab.relayedPartner" };
    case "not-relayed":
      return { tone: "success", body: "lab.primaryOnly" };
    case "no-partner":
      return { tone: "warning", body: "lab.relayNoPartner" };
    case "mismatch":
      return { tone: "warning", body: "lab.relayMismatch" };
    case "unreadable":
      return { tone: "warning", body: "lab.relayUnreadable" };
    case "relay-failed":
      return { tone: "warning", body: "lab.relayFailed" };
  }
}

export const CUSTOM_DUMP_PRESET_ID = "custom";

const DUMP_PRESET_KEYS: Record<
  string,
  { label: MessageKey; desc: MessageKey; defaultLayoutOnly?: boolean }
> = {
  "rofs-chimes": {
    label: "lab.dumpPreset.rofs-chimes",
    desc: "lab.dumpPreset.rofs-chimesDesc",
    defaultLayoutOnly: true,
  },
  "nvdm-config": {
    label: "lab.dumpPreset.nvdm-config",
    desc: "lab.dumpPreset.nvdm-configDesc",
    defaultLayoutOnly: true,
  },
  bootloader: {
    label: "lab.dumpPreset.bootloader",
    desc: "lab.dumpPreset.bootloaderDesc",
    defaultLayoutOnly: true,
  },
  "full-8mb": {
    label: "lab.dumpPreset.full-8mb",
    desc: "lab.dumpPreset.full-8mbDesc",
  },
  "full-4mb": {
    label: "lab.dumpPreset.full-4mb",
    desc: "lab.dumpPreset.full-4mbDesc",
  },
  "full-2mb": {
    label: "lab.dumpPreset.full-2mb",
    desc: "lab.dumpPreset.full-2mbDesc",
  },
  custom: {
    label: "lab.dumpPreset.custom",
    desc: "lab.dumpPreset.customDesc",
  },
  // The fork's one-click AB157x dumps (boot region / emulator evidence):
  // labels for the progress display while those dedicated buttons run.
  "boot-region": {
    label: "lab.bootRegionBtn",
    desc: "lab.bootRegionDesc",
    defaultLayoutOnly: true,
  },
  "emulator-evidence": {
    label: "lab.evidenceBtn",
    desc: "lab.evidenceDesc",
    defaultLayoutOnly: true,
  },
};

export function resolveDumpPresetCopy(
  p: DumpPreset,
  usesDefault8MbPresets: boolean,
  t: I18nContextValue["t"],
): { label: string; description: string } {
  const key = p.id.startsWith("custom-") ? CUSTOM_DUMP_PRESET_ID : p.id;
  const entry = DUMP_PRESET_KEYS[key];
  if (entry && (!entry.defaultLayoutOnly || usesDefault8MbPresets)) {
    return { label: t(entry.label), description: t(entry.desc) };
  }
  return { label: p.label, description: p.description };
}

export function formatCustomHexStart(addr: number): string {
  return `0x${addr.toString(16).toUpperCase().padStart(6, "0")}`;
}

export function formatCustomHexLength(length: number): string {
  return `0x${length.toString(16).toUpperCase()}`;
}

export function customDumpPresetId(startAddr: number, length: number): string {
  return `custom-0x${startAddr.toString(16).toUpperCase().padStart(6, "0")}-0x${length.toString(16).toUpperCase()}`;
}

export function buildPartialDumpFilename(
  completeFileName: string,
  byteLength: number,
): string {
  if (completeFileName.endsWith("_dump.bin")) {
    return `${completeFileName.slice(0, -"_dump.bin".length)}_partial_${byteLength}B_dump.bin`;
  }
  if (completeFileName.endsWith(".bin")) {
    return `${completeFileName.slice(0, -".bin".length)}-partial-${byteLength}B.bin`;
  }
  return `${completeFileName}-partial-${byteLength}B.bin`;
}

function HexDump({ bytes }: { bytes: Uint8Array }) {
  const { t } = useI18n();
  if (bytes.length === 0) return <div className="px-3 py-3 font-mono text-[12px] text-ink-3">{t("lab.emptyBytes")}</div>;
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
  const { t } = useI18n();
  const yfyReady = session?.chipset === "yfy";
  const [keyText, setKeyText] = useState("0xFC06");
  const [read, setRead] = useState<{ key: number; bytes: Uint8Array } | null>(null);
  const [mode, setMode] = useState<"hex" | "ascii">("hex");
  const [edit, setEdit] = useState("");
  const [relay, setRelay] = useState(true);
  const [armed, setArmed] = useState(false);
  const [typedKey, setTypedKey] = useState("");
  const armTimer = useRef<number | null>(null);

  const key = parseNvkeyId(keyText);
  const cautionKey = nvkeyCautionKey(key);
  const identityKey = isIdentityNvkey(key);
  // Identity keys start with relay off: one write must not change both buds by default.
  useEffect(() => {
    setRelay(!identityKey);
    setTypedKey("");
  }, [key, identityKey]);
  const editBytes = useMemo(() => {
    if (mode === "ascii") return { ok: true as const, bytes: new TextEncoder().encode(edit) };
    try {
      return { ok: true as const, bytes: fromHex(edit.replace(/^0x/i, "")) };
    } catch (e) {
      return { ok: false as const, error: errorMessage(e) };
    }
  }, [edit, mode]);
  const hexInvalid = mode === "hex" && (!editBytes.ok || /[^0-9a-f\s]/i.test(edit.replace(/^0x/i, "")));
  const identityGate = identityWriteGate({
    key,
    lastRead: read ? { key: read.key, length: read.bytes.length } : null,
    newLength: editBytes.ok ? editBytes.bytes.length : 0,
    typed: typedKey,
  });

  useEffect(() => () => {
    if (armTimer.current !== null) window.clearTimeout(armTimer.current);
  }, []);

  const doRead = async (k = key) => {
    if (k === null) return;
    if (k !== key) setArmed(false);
    setKeyText(hex16(k));
    const bytes = await act("nvRead", (s) => asYfy(s).yfy.readCustomNvkey(k), { errorTitle: `Read ${hex16(k)} failed` });
    if (bytes !== undefined) {
      const b = bytes ?? new Uint8Array(0);
      setRead({ key: k, bytes: b });
      setEdit(mode === "hex" ? toHex(b) : new TextDecoder().decode(b));
    }
  };

  const doWrite = async () => {
    if (key === null || !editBytes.ok || hexInvalid || !identityGate.cleared) return;
    if (!armed) {
      setArmed(true);
      armTimer.current = window.setTimeout(() => setArmed(false), 3500);
      return;
    }
    setArmed(false);
    const res = await act("nvWrite", (s) => asYfy(s).yfy.writeCustomNvkey(key, editBytes.bytes, relay), {
      errorTitle: `Write ${hex16(key)} failed`,
    });
    if (res?.ok) {
      const outcome = nvkeyWriteOutcome(res.partner);
      toast({
        tone: outcome.tone,
        title: t("lab.wroteBytes", { n: editBytes.bytes.length, key: hex16(key) }),
        body: t(outcome.body),
      });
      setTypedKey("");
      void doRead(key);
    } else if (res && !res.ok) {
      toast({ tone: "error", title: t("lab.nvkeyRejected", { key: hex16(key) }) });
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
    <Card icon={Binary} eyebrow="RACE 0x0A00 / 0x0A01" title={t("lab.nvkeyTitle")}>
      {session && session.chipset !== "yfy" && (
        <div className="notice notice-info mb-4">
          <span>
            {t("lab.nvkeyAirohaOnly", {
              chip:
                session.chipset === "huilian"
                  ? t("chipset.huilian")
                  : session.chipset === "bluetrum"
                    ? t("chipset.bluetrum")
                    : t("chipset.hr"),
            })}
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
            {hex16(q.key)} <b>{q.labelKey ? t(q.labelKey) : q.literal}</b>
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
          onChange={(e) => {
            setKeyText(e.target.value);
            // The confirmation is for one key: retargeting the write cancels it.
            setArmed(false);
          }}
          onKeyDown={(e) => e.key === "Enter" && void doRead()}
        />
        <Button onClick={() => void doRead()} loading={pending.nvRead} disabled={!yfyReady || key === null}>
          {t("common.read")}
        </Button>
      </div>

      {cautionKey && (
        <div className="notice notice-warn mt-4">
          <TriangleAlert size={15} className="mt-0.5 flex-none" />
          <span>{t(cautionKey)}</span>
        </div>
      )}

      {read && (
        <div className="well mt-4">
          <div className="flex items-center justify-between border-b border-line px-3 py-2">
            <span className="font-mono text-[12px] text-ink-2">
              {hex16(read.key)} · {t("lab.bytesCount", { n: read.bytes.length })}
            </span>
            <button
              type="button"
              className="icon-btn !size-7"
              aria-label={t("common.copy")}
              onClick={async () => {
                if (await copyText(toHex(read.bytes))) toast({ tone: "info", title: t("lab.hexCopied") });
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
        <div className="eyebrow">{t("lab.writeValue")}</div>
        <Segmented
          label={t("lab.writeValue")}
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
        aria-label={t("lab.writeValue")}
        aria-invalid={hexInvalid || undefined}
        placeholder={mode === "hex" ? "01 00 ff" : "text"}
        onChange={(e) => {
          setEdit(e.target.value);
          setArmed(false);
        }}
      />
      <div className="mt-1.5 flex justify-between text-[12px] text-ink-3">
        <span>
          {hexInvalid ? (
            <span className="text-bad">{t("lab.hexInvalid")}</span>
          ) : (
            t("lab.bytesCount", { n: editBytes.ok ? editBytes.bytes.length : 0 })
          )}
        </span>
      </div>

      {identityGate.needsRead && (
        <p className="mt-3 text-[12.5px] text-warn" data-identity-needs-read>
          {t("lab.identityReadFirst", { key: hex16(key ?? 0) })}
        </p>
      )}
      {identityGate.needsTyped && (
        <label className="mt-3 block text-[12.5px] text-ink-2" data-identity-typed>
          {t("lab.identityLengthChange", {
            from: read?.bytes.length ?? 0,
            to: editBytes.ok ? editBytes.bytes.length : 0,
            key: hex16(key ?? 0),
          })}
          <input
            className="input mt-1.5 !w-[160px] font-mono uppercase"
            value={typedKey}
            spellCheck={false}
            aria-label={t("lab.identityTypeKey", { key: hex16(key ?? 0) })}
            placeholder={hex16(key ?? 0)}
            onChange={(e) => {
              setTypedKey(e.target.value);
              setArmed(false);
            }}
          />
        </label>
      )}

      <div className="mt-3 flex flex-wrap items-center gap-3">
        <label className="flex flex-1 items-center gap-3 text-[13px] text-ink-2">
          <Switch label={t("lab.relayPartner")} checked={relay} onChange={setRelay} />
          {t("lab.relayPartner")}
        </label>
        <Button
          variant={armed ? "danger" : "secondary"}
          icon={armed ? TriangleAlert : undefined}
          loading={pending.nvWrite}
          disabled={!yfyReady || key === null || hexInvalid || !editBytes.ok || !identityGate.cleared}
          onClick={() => void doWrite()}
        >
          {armed ? t("lab.clickAgainWrite", { key: hex16(key ?? 0) }) : t("common.write")}
        </Button>
      </div>

      <div className="notice notice-warn mt-5">
        <FlaskConical size={16} className="mt-0.5 flex-none" />
        <div>
          <div className="font-medium text-[#f6d48f]">{t("lab.liveTransTitle")}</div>
          <div className="mt-0.5 opacity-85">
            {t("lab.liveTransBody", {
              settingId: YFY_SETTING_ID.EXTENDED_FLAGS,
              hex: `0x${ext.toString(16).padStart(2, "0")}`,
            })}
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
  if (e.proto === "bluetrum") return "BLUETRUM";
  return raceCmdName(e.cmd);
}

function logLine(e: LogEntry): string {
  return `${formatTs(e.ts)} ${e.dir.toUpperCase()} ${hex16(e.cmd)} ${cmdName(e)} ${e.hex}`;
}

function PacketConsole() {
  const { logs, clearLogs, toast } = useSession();
  const { t } = useI18n();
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
      eyebrow={t("lab.consoleEyebrow", { count: logs.length })}
      title={t("lab.consoleTitle")}
      actions={
        <>
          <button
            type="button"
            className="icon-btn"
            aria-label={paused ? t("lab.resume") : t("lab.pause")}
            title={paused ? t("lab.resume") : t("lab.pause")}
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
            aria-label={t("lab.copyLog")}
            title={t("lab.copyLog")}
            disabled={shown.length === 0}
            onClick={async () => {
              if (await copyText(shown.map(logLine).join("\n")))
                toast({ tone: "info", title: t("lab.copiedFrames", { n: shown.length }) });
            }}
          >
            <Copy size={15} />
          </button>
          <button
            type="button"
            className="icon-btn"
            aria-label={t("lab.clearLog")}
            title={t("lab.clearLog")}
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
        label={t("lab.consoleTitle")}
        className="mb-3 w-[210px]"
        options={[
          { value: "all", label: t("common.all") },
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
            {t("lab.consoleEmpty")}
          </div>
        ) : (
          shown.map((e, i) => (
            <div key={`${e.ts}-${i}`} className="flex gap-2.5 px-3 py-[3px] hover:bg-white/[0.03]">
              <span className="flex-none text-ink-3">{formatTs(e.ts)}</span>
              <span className={cx("w-6 flex-none font-semibold", e.dir === "tx" ? "text-coral" : "text-teal")}>
                {e.dir.toUpperCase()}
              </span>
              <span className="w-8 flex-none text-ink-3">
                {e.proto === "huilian"
                  ? "C0"
                  : e.proto === "hr"
                    ? "AT"
                    : e.proto === "bluetrum"
                      ? "SPP"
                      : TYPE_LABEL[e.type] ?? "?"}
              </span>
              <span className="w-[150px] flex-none truncate text-ink-2" title={cmdName(e)}>
                {hex16(e.cmd)} {cmdName(e)}
              </span>
              <span className="min-w-0 break-all text-ink">{e.hex.replace(/(..)(?!$)/g, "$1 ")}</span>
            </div>
          ))
        )}
      </div>
      {paused && <div className="mt-2 text-[12px] text-warn">{t("lab.consolePaused")}</div>}
    </Card>
  );
}

function formatEta(sec: number | null, t: I18nContextValue["t"]): string {
  if (sec === null) return t("lab.etaEstimating");
  if (sec < 60) return t("lab.etaSec", { sec });
  const m = Math.floor(sec / 60);
  return t("lab.etaMinSec", { min: m, sec: String(sec % 60).padStart(2, "0") });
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

export type DumpTarget = DumpSide | "single";

export interface DumpFile {
  bytes: Uint8Array;
  fileName: string;
  target: DumpTarget;
  seconds: number;
}

export interface PartialDump {
  file: DumpFile;
  pagesRead: number;
  pagesTotal: number;
}

export type DumpState =
  | { phase: "idle" }
  | { phase: "running"; preset: DumpPreset; target: DumpTarget; progress: DumpProgress }
  | { phase: "done"; preset: DumpPreset; files: DumpFile[]; totalSeconds: number }
  | { phase: "cancelled"; preset: DumpPreset; files?: DumpFile[]; partial?: PartialDump }
  | { phase: "error"; preset: DumpPreset; message: string; files?: DumpFile[]; partial?: PartialDump };

export function buildInterruptedDumpState(input: {
  error: unknown;
  aborted: boolean;
  preset: DumpPreset;
  target: DumpTarget;
  elapsedSeconds: number;
  completedFiles: DumpFile[];
  completeFileName: string;
  formatError?: (err: unknown) => string;
}): Extract<DumpState, { phase: "idle" | "cancelled" | "error" }> {
  const { error, aborted, preset, target, elapsedSeconds, completedFiles, completeFileName } = input;
  const formatErr = input.formatError ?? errorMessage;
  const isCancelled = aborted || (error instanceof FlashDumpError && error.cancelled);
  const partial: PartialDump | undefined =
    error instanceof FlashDumpError && error.partialBytes && error.partialBytes.length > 0
      ? {
          file: {
            bytes: error.partialBytes,
            fileName: buildPartialDumpFilename(completeFileName, error.partialBytes.length),
            target,
            seconds: elapsedSeconds,
          },
          pagesRead: error.pagesRead,
          pagesTotal: error.pagesTotal,
        }
      : undefined;
  const files = completedFiles.length > 0 ? [...completedFiles] : undefined;

  if (isCancelled) {
    if (!partial && !files) return { phase: "idle" };
    return {
      phase: "cancelled",
      preset,
      ...(files ? { files } : {}),
      ...(partial ? { partial } : {}),
    };
  }

  return {
    phase: "error",
    preset,
    message: formatErr(error),
    ...(files ? { files } : {}),
    ...(partial ? { partial } : {}),
  };
}

export function CustomDumpRangeFields({
  startText,
  lengthText,
  onStartChange,
  onLengthChange,
  disabled,
}: {
  startText: string;
  lengthText: string;
  onStartChange: (value: string) => void;
  onLengthChange: (value: string) => void;
  disabled?: boolean;
}) {
  const { t } = useI18n();
  const range = parseCustomDumpRange(startText, lengthText);

  return (
    <div className="mt-3 rounded-xl border border-line bg-well px-3.5 py-3" data-custom-dump-range>
      <div className="grid gap-3 sm:grid-cols-2">
        <label className="block">
          <span className="block text-[12px] font-medium text-ink-2">
            {t("lab.dumpCustomStart")}
          </span>
          <input
            className="input mt-1.5 font-mono uppercase"
            value={startText}
            aria-label={t("lab.dumpCustomStart")}
            aria-invalid={!range.ok || undefined}
            spellCheck={false}
            disabled={disabled}
            placeholder="0x1A6000"
            onChange={(e) => onStartChange(e.target.value)}
          />
        </label>
        <label className="block">
          <span className="block text-[12px] font-medium text-ink-2">
            {t("lab.dumpCustomLength")}
          </span>
          <input
            className="input mt-1.5 font-mono uppercase"
            value={lengthText}
            aria-label={t("lab.dumpCustomLength")}
            aria-invalid={!range.ok || undefined}
            spellCheck={false}
            disabled={disabled}
            placeholder="0x5A000"
            onChange={(e) => onLengthChange(e.target.value)}
          />
        </label>
      </div>
      {range.ok ? (
        <div className="mt-2.5 font-mono text-[12px] text-ink-3" data-custom-dump-summary>
          {t("lab.dumpCustomSummary", {
            start: hex32(range.startAddr),
            end: hex32(range.endAddr - 1),
            size: formatBytes(range.length),
            pages: range.pages,
          })}
        </div>
      ) : (
        <div className="notice notice-bad mt-3 text-[12.5px]" role="alert" data-custom-dump-error>
          <TriangleAlert size={15} className="mt-0.5 flex-none" />
          <span>{range.error}</span>
        </div>
      )}
    </div>
  );
}

export function DumpOutcomeNotice({
  state,
  isDualCup,
  targetLabel,
  onDownload,
}: {
  state: Extract<DumpState, { phase: "done" | "cancelled" | "error" }>;
  isDualCup: boolean;
  targetLabel: (target: DumpTarget) => string;
  onDownload: (bytes: Uint8Array, fileName: string) => void;
}) {
  const { t } = useI18n();

  if (state.phase === "done") {
    return (
      <div className="notice notice-ok mt-4">
        <CircleCheck size={16} className="mt-0.5 flex-none" />
        <div className="min-w-0 flex-1">
          <div className="font-medium">
            {state.files.length > 1
              ? t("lab.dumpDoneBoth", { sec: state.totalSeconds })
              : t("lab.savedInSec", {
                  size: formatBytes(state.files[0].bytes.length),
                  sec: state.totalSeconds,
                })}
          </div>
          {state.files.map((file) => (
            <div key={file.fileName} className="mt-3 first:mt-2">
              {isDualCup && (
                <div className="text-[12px] text-ink-3">
                  {targetLabel(file.target)} · {formatBytes(file.bytes.length)} ·{" "}
                  {file.seconds}s
                </div>
              )}
              <div className="mt-0.5 truncate font-mono text-[12px] opacity-85">
                {file.fileName}
              </div>
              <button
                type="button"
                className="mt-2 inline-flex items-center gap-1.5 text-[12.5px] font-medium hover:underline"
                onClick={() => onDownload(file.bytes, file.fileName)}
              >
                <Download size={13} /> {t("lab.downloadAgain")}
              </button>
            </div>
          ))}
        </div>
      </div>
    );
  }

  const isError = state.phase === "error";
  const partial = state.partial;
  const completedFiles = state.files ?? [];

  return (
    <div
      className={cx("notice mt-4", isError ? "notice-bad" : "notice-warn")}
      data-dump-outcome={state.phase}
    >
      <TriangleAlert size={16} className="mt-0.5 flex-none" />
      <div className="min-w-0 flex-1">
        <div className="font-medium">
          {isError ? state.message : t("lab.dumpCancelled")}
        </div>
        {partial && (
          <div className="mt-2" data-dump-partial>
            <div className="text-[12.5px] opacity-90">
              {t("lab.dumpPartialHint", {
                read: partial.pagesRead,
                total: partial.pagesTotal,
              })}
            </div>
            {isDualCup && partial.file.target !== "single" && (
              <div className="mt-1.5 text-[12px] opacity-80">
                {targetLabel(partial.file.target)} · {formatBytes(partial.file.bytes.length)}
              </div>
            )}
            <div className="mt-1 truncate font-mono text-[12px] opacity-85">
              {partial.file.fileName}
            </div>
            <Button
              size="sm"
              variant="secondary"
              icon={Download}
              className="mt-2.5"
              onClick={() => onDownload(partial.file.bytes, partial.file.fileName)}
            >
              {t("lab.dumpSavePartial", {
                size: formatBytes(partial.file.bytes.length),
                read: partial.pagesRead,
                total: partial.pagesTotal,
              })}
            </Button>
          </div>
        )}
        {completedFiles.map((file) => (
          <div key={file.fileName} className="mt-3 border-t border-current/15 pt-2.5">
            {isDualCup && (
              <div className="text-[12px] opacity-80">
                {targetLabel(file.target)} · {formatBytes(file.bytes.length)} ·{" "}
                {file.seconds}s
              </div>
            )}
            <div className="mt-0.5 truncate font-mono text-[12px] opacity-85">
              {file.fileName}
            </div>
            <button
              type="button"
              className="mt-2 inline-flex items-center gap-1.5 text-[12.5px] font-medium hover:underline"
              onClick={() => onDownload(file.bytes, file.fileName)}
            >
              <Download size={13} /> {t("lab.downloadAgain")}
            </button>
          </div>
        ))}
      </div>
    </div>
  );
}

/**
 * Dedicated one-click dump of the AB1571AM boot region — flash phys
 * [0x00000, 0x14000), the first 80 KB that no FOTA package covers. A
 * first-class action next to the preset list, not a preset value: one click
 * reads exactly that region (via {@link dumpBootRegion}) and saves it as
 * `flash-boot-region_0x00000-0x14000.bin`. Read-only, like the whole dumper.
 */
export function BootRegionDumpButton({
  disabled,
  onDump,
}: {
  disabled: boolean;
  onDump: () => void;
}) {
  const { t } = useI18n();
  return (
    <div className="mt-4 rounded-xl border border-teal/45 bg-teal/[0.07] px-3.5 py-3">
      <Button variant="primary" icon={Download} disabled={disabled} onClick={onDump}>
        {t("lab.bootRegionBtn")}
      </Button>
      <p className="mt-2 text-[11.5px] leading-snug text-ink-3">
        {t("lab.bootRegionDesc")}
      </p>
    </div>
  );
}

/**
 * Dedicated one-click dump of BOTH inputs the firmware emulator
 * needs for a genuine-state boot, as a single bundle: the writable
 * NVDM areas (flash phys [0x408000, 0x428000) — the live records a
 * FOTA package only templates — and, since Task CT, [0x7F0000,
 * 0x800000), where the state-restore records live) plus the flash
 * part's security registers.
 * One click (via {@link dumpEmulatorEvidence}) records the connected
 * firmware's reported identity — stock, ULTRA or custom; the read
 * path is identical on all of them — dumps both NVDM areas, attempts
 * the register read through every viable host route (currently none:
 * Task BO/CJ proved the registers have no host route on stock or
 * ULTRA, so the bundle's manifest records that verdict instead of
 * bytes), and saves ONE .zip bundle. This supersedes the Task BT
 * NVDM-area-only button; the underlying `dumpNvdmArea` is unchanged.
 * Read-only, like the whole dumper.
 */
export function EmulatorEvidenceDumpButton({
  disabled,
  onDump,
}: {
  disabled: boolean;
  onDump: () => void;
}) {
  const { t } = useI18n();
  return (
    <div className="mt-4 rounded-xl border border-teal/45 bg-teal/[0.07] px-3.5 py-3">
      <Button variant="primary" icon={Download} disabled={disabled} onClick={onDump}>
        {t("lab.evidenceBtn")}
      </Button>
      <p className="mt-2 text-[11.5px] leading-snug text-ink-3">
        {t("lab.evidenceDesc")}
      </p>
    </div>
  );
}

/**
 * One-click full parity evidence harvest (Task GO): snapshot of every
 * readable setting + identity, both NVDM areas + boot region, a cycle
 * of the reversible settings (ANC modes, EQ preset, toggles) with the
 * Phase A snapshot restored and verified afterwards — one .zip bundle
 * for the emulator / firmware parity work. The harvest module itself
 * holds the no-flash-write contract.
 */
export function ParityHarvestButton({
  disabled,
  running,
  detail,
  onHarvest,
}: {
  disabled: boolean;
  running: boolean;
  detail: string;
  onHarvest: () => void;
}) {
  const { t } = useI18n();
  return (
    <div className="mt-4 rounded-xl border border-teal/45 bg-teal/[0.07] px-3.5 py-3">
      <Button variant="primary" icon={Download} disabled={disabled} loading={running} onClick={onHarvest}>
        {t("lab.harvestBtn")}
      </Button>
      <p className="mt-2 text-[11.5px] leading-snug text-ink-3">
        {t("lab.harvestDesc")}
      </p>
      {running && detail && (
        <p className="mt-1.5 text-[11.5px] leading-snug text-ink-2">{detail}</p>
      )}
    </div>
  );
}

/** Read-only SPI flash dumper over RACE 0x0403 (never writes). */
function FirmwareDumper() {
  const { session, toast } = useSession();
  const { t } = useI18n();
  const [presetId, setPresetId] = useState(DUMP_PRESETS[0].id);
  const [customStart, setCustomStart] = useState(() =>
    formatCustomHexStart(DUMP_PRESETS[0].startAddr),
  );
  const [customLength, setCustomLength] = useState(() =>
    formatCustomHexLength(DUMP_PRESETS[0].length),
  );
  const [state, setState] = useState<DumpState>({ phase: "idle" });
  const [dumpLeft, setDumpLeft] = useState(true);
  const [dumpRight, setDumpRight] = useState(true);
  const [agentSide, setAgentSide] = useState<DumpSide | null>(null);
  const [sideChecked, setSideChecked] = useState(false);
  const [sideCheckNonce, setSideCheckNonce] = useState(0);
  const abortRef = useRef<AbortController | null>(null);
  const yfy = session?.chipset === "yfy" ? session : null;
  const running = state.phase === "running";
  const isDualCup = Boolean(
    yfy &&
      isDualCupProject(
        extractProjectCode(yfy.info.fotaCompany) ??
          extractProjectCode(yfy.info.firmwareVersion),
      ),
  );
  const partnerPeer = yfy?.info.peer ?? null;
  const dualPlan = isDualCup
    ? planDualCupDump({ agentSide, partnerPeer, dumpLeft, dumpRight })
    : null;
  const selectedCount = isDualCup ? Number(dumpLeft) + Number(dumpRight) : 1;
  const checkingSide = isDualCup && !sideChecked;
  const sideUnresolved = isDualCup && sideChecked && !agentSide;
  const noSidesSelected = isDualCup && !dumpLeft && !dumpRight;
  const missingSide =
    dualPlan && !dualPlan.ok && dualPlan.reason === "missing-partner"
      ? dualPlan.missingSide
      : null;
  const dumpChipHint = yfy
    ? [
        yfy.info.sdkVersion ?? "",
        yfy.info.fotaModule ?? "",
        yfy.info.fotaCompany ?? "",
        ...yfy.info.buildInfo,
      ].join(" ")
    : "";
  const presets = yfy
    ? getDumpPresetsForDevice(dumpChipHint, yfy.info.firmwareVersion)
    : DUMP_PRESETS;
  const usesDefault8MbPresets = presets === DUMP_PRESETS;
  const isCustom = presetId === CUSTOM_DUMP_PRESET_ID;
  const selectedDevicePreset = presets.find((p) => p.id === presetId) ?? presets[0];
  const customRange = useMemo(
    () => parseCustomDumpRange(customStart, customLength),
    [customStart, customLength],
  );
  const activePreset: DumpPreset | null = isCustom
    ? customRange.ok
      ? {
          id: customDumpPresetId(customRange.startAddr, customRange.length),
          label: t("lab.dumpPreset.custom"),
          description: t("lab.dumpPreset.customDesc"),
          startAddr: customRange.startAddr,
          length: customRange.length,
        }
      : null
    : selectedDevicePreset;
  const startDisabled =
    !yfy || !activePreset || (isDualCup && (checkingSide || !dualPlan?.ok));

  useEffect(() => () => abortRef.current?.abort(), []);

  useEffect(() => {
    abortRef.current?.abort();
    setState({ phase: "idle" });
  }, [yfy?.id]);

  useEffect(() => {
    let cancelled = false;
    setAgentSide(null);
    setSideChecked(false);
    if (!yfy || !isDualCup) return;
    void (async () => {
      let side = await yfy.race.getAudioChannel(1500).catch(() => null);
      for (let i = 0; !side && i < 2; i++) {
        await new Promise((r) => setTimeout(r, 250));
        if (cancelled) return;
        side = await yfy.race.getAudioChannel(1500).catch(() => null);
      }
      if (cancelled) return;
      setAgentSide(side);
      setSideChecked(true);
    })();
    return () => {
      cancelled = true;
    };
  }, [yfy, isDualCup, sideCheckNonce]);

  const targetLabel = (target: DumpTarget) =>
    target === "left"
      ? t("lab.dumpSideLeft")
      : target === "right"
        ? t("lab.dumpSideRight")
        : "";

  const retrySideCheck = () => {
    setSideCheckNonce((n) => n + 1);
  };

  const presetLabel = (p: DumpPreset) =>
    resolveDumpPresetCopy(p, usesDefault8MbPresets, t).label;
  const presetDesc = (p: DumpPreset) =>
    resolveDumpPresetCopy(p, usesDefault8MbPresets, t).description;

  const runDump = async (p: DumpPreset, fileName: string, kind: "preset" | "boot-region" | "evidence") => {
    if (!yfy || running) return;
    if (isDualCup) {
      if (checkingSide || !dualPlan?.ok) {
        if (dualPlan && !dualPlan.ok && dualPlan.reason === "missing-partner") {
          toast({
            tone: "error",
            title: t("lab.dumpSideNotLinked", {
              side: targetLabel(dualPlan.missingSide),
            }),
          });
        } else {
          toast({
            tone: "error",
            title: t(
              dualPlan && !dualPlan.ok && dualPlan.reason === "no-selection"
                ? "lab.dumpSelectAtLeastOne"
                : "lab.dumpSideUnresolved",
            ),
          });
        }
        return;
      }
    }
    const ctrl = new AbortController();
    abortRef.current = ctrl;
    const pages = Math.ceil(p.length / 256);
    const startedAt = Date.now();
    const initialProgress: DumpProgress = {
      pagesRead: 0,
      pagesTotal: pages,
      bytesRead: 0,
      bytesTotal: pages * 256,
      percent: 0,
      etaSeconds: null,
    };
    const steps: Array<{ target: DumpTarget; peer?: typeof partnerPeer }> =
      isDualCup && dualPlan?.ok
        ? dualPlan.steps.map((s) => ({ target: s.side, peer: s.peer ?? null }))
        : [{ target: "single", peer: null }];
    const fw = (yfy.info.firmwareVersion ?? "airoha").replace(/[^a-z0-9.]+/gi, "-");
    const dumpFileName = (target: DumpTarget): string =>
      isDualCup && (target === "left" || target === "right")
        ? buildDualCupDumpFilename({
            fotaCompany: yfy.info.fotaCompany,
            fotaModule: yfy.info.fotaModule,
            firmwareVersion: yfy.info.firmwareVersion,
            side: target,
            presetId: p.id,
          })
        : `airreps-${fw}-${p.id}-${hex32(p.startAddr)}.bin`;

    const files: DumpFile[] = [];
    let currentTarget: DumpTarget = steps[0].target;
    let currentFileStartedAt = startedAt;
    try {
      const opts = {
        signal: ctrl.signal,
        onProgress: (progress: DumpProgress) =>
          setState((prev) => (prev.phase === "running" ? { ...prev, progress } : prev)),
      };
      if (kind !== "preset") {
        // Our one-click AB157x dumps (boot region / emulator evidence):
        // single file under the caller-supplied name, no dual-cup stepping.
        setState({ phase: "running", preset: p, target: "single", progress: initialProgress });
        const bytes =
          kind === "boot-region"
            ? await dumpBootRegion(yfy.race, opts)
            : (
                await dumpEmulatorEvidence(yfy.race, {
                  ...opts,
                  identity: {
                    firmwareVersion: yfy.info.firmwareVersion,
                    sdkVersion: yfy.info.sdkVersion,
                    buildInfo: yfy.info.buildInfo,
                  },
                })
              ).bundle;
        files.push({
          bytes,
          fileName,
          target: "single",
          seconds: Math.round((Date.now() - startedAt) / 1000),
        });
        triggerDownload(bytes, fileName);
      } else for (let idx = 0; idx < steps.length; idx++) {
        const step = steps[idx];
        currentTarget = step.target;
        currentFileStartedAt = Date.now();
        setState({
          phase: "running",
          preset: p,
          target: step.target,
          progress: initialProgress,
        });
        const bytes = await dumpFlashRegion(yfy.race, p.startAddr, p.length, {
          signal: ctrl.signal,
          peer: step.peer ?? undefined,
          targetLabel:
            step.target === "left"
              ? "left chip"
              : step.target === "right"
                ? "right chip"
                : undefined,
          onProgress: (progress) =>
            setState((prev) =>
              prev.phase === "running" && prev.target === step.target
                ? { ...prev, progress }
                : prev,
            ),
        });
        const fileName = dumpFileName(step.target);
        if (ctrl.signal.aborted) {
          throw new FlashDumpError("Firmware dump cancelled.", {
            partialBytes: bytes.length > 0 ? bytes : null,
            startAddr: p.startAddr,
            pagesRead: pages,
            pagesTotal: pages,
            failedAddr: null,
            cancelled: true,
          });
        }
        files.push({
          bytes,
          fileName,
          target: step.target,
          seconds: Math.round((Date.now() - currentFileStartedAt) / 1000),
        });
        triggerDownload(bytes, fileName);
        if (idx + 1 < steps.length) {
          await new Promise<void>((resolve) => {
            const onAbort = () => {
              clearTimeout(timer);
              resolve();
            };
            const timer = setTimeout(() => {
              ctrl.signal.removeEventListener("abort", onAbort);
              resolve();
            }, 500);
            ctrl.signal.addEventListener("abort", onAbort, { once: true });
          });
          if (ctrl.signal.aborted) {
            throw new Error("Firmware dump cancelled.");
          }
        }
      }
      setState({
        phase: "done",
        preset: p,
        files,
        totalSeconds: Math.round((Date.now() - startedAt) / 1000),
      });
      toast({
        tone: "success",
        title: t("lab.dumpComplete"),
        body: files
          .map((f) => `${f.fileName} · ${formatBytes(f.bytes.length)}`)
          .join(" + "),
      });
    } catch (e) {
      const nextState = buildInterruptedDumpState({
        error: e,
        aborted: ctrl.signal.aborted,
        preset: p,
        target: currentTarget,
        elapsedSeconds: Math.round((Date.now() - currentFileStartedAt) / 1000),
        completedFiles: files,
        completeFileName: dumpFileName(currentTarget),
      });
      setState(nextState);
      if (ctrl.signal.aborted || (e instanceof FlashDumpError && e.cancelled)) {
        toast({ tone: "info", title: t("lab.dumpCancelled"), body: t("lab.dumpCancelledBody") });
      }
    } finally {
      abortRef.current = null;
    }
  };

  const start = () => {
    if (!yfy || !activePreset) return;
    const p = activePreset;
    const fw = (yfy.info.firmwareVersion ?? "airoha").replace(/[^a-z0-9.]+/gi, "-");
    void runDump(p, `airreps-${fw}-${p.id}-${hex32(p.startAddr)}.bin`, "preset");
  };

  const startBootRegion = () => {
    void runDump(BOOT_REGION_PRESET, BOOT_REGION_FILE_NAME, "boot-region");
  };

  const startEvidence = () => {
    void runDump(EVIDENCE_PRESET, EVIDENCE_BUNDLE_FILE_NAME, "evidence");
  };

  const [harvest, setHarvest] = useState<
    | { phase: "idle" }
    | { phase: "running"; detail: string }
    | { phase: "done"; partial: boolean; verified: boolean | null }
  >({ phase: "idle" });
  const startHarvest = async () => {
    if (!yfy || harvest.phase === "running") return;
    setHarvest({ phase: "running", detail: "" });
    try {
      const res = await runParityHarvest(
        { yfy: yfy.yfy, race: yfy.race, peq: yfy.peq, info: yfy.info },
        {
          onProgress: (_phase, detail) =>
            setHarvest({ phase: "running", detail }),
        },
      );
      triggerDownload(res.bundle, res.fileName);
      const verified = res.manifest.phases.revert.verifiedAll;
      setHarvest({ phase: "done", partial: res.manifest.partial, verified });
      toast({
        tone: res.manifest.partial ? "info" : "success",
        title: t(res.manifest.partial ? "lab.harvestPartial" : "lab.harvestDone"),
        body: t("lab.harvestRevert", {
          revert: verified === null ? "n/a" : verified ? "✓" : "✗",
        }),
      });
    } catch (e) {
      setHarvest({ phase: "idle" });
      toast({ tone: "error", title: t("lab.harvestFailed"), body: errorMessage(e) });
    }
  };

  return (
    <Card
      icon={HardDrive}
      eyebrow="RACE 0x0403 · STORAGE_READ_PAGE"
      title={t("lab.dumperTitle")}
      bodyClassName="wrap-buttons"
      actions={
        <span className="badge badge-ok">
          <ShieldCheck size={12} /> {t("lab.readOnly")}
        </span>
      }
    >
      <p className="text-[13.5px] leading-relaxed text-ink-2">
        {t("lab.dumperDesc")}
      </p>

      {!yfy && (
        <div className="notice notice-info mt-4">
          <span>
            {session
              ? t("lab.dumperNeedsYfy")
              : t("lab.dumperConnectFirst")}
          </span>
        </div>
      )}

      {isDualCup && (
        <div className="mt-4 rounded-xl border border-line bg-well px-3.5 py-3">
          <div className="text-[13px] font-medium text-ink">
            {t("lab.dumpSidesTitle")}
          </div>
          <div className="mt-0.5 text-[11.5px] leading-snug text-ink-3">
            {t("lab.dumpSidesDesc")}
          </div>
          <div className="mt-3 grid gap-2 sm:grid-cols-2">
            {(["left", "right"] as const).map((side) => {
              const checked = side === "left" ? dumpLeft : dumpRight;
              const setChecked = side === "left" ? setDumpLeft : setDumpRight;
              const subtitle = checkingSide
                ? t("lab.dumpSideChecking")
                : !agentSide
                  ? t("lab.dumpSideUnknown")
                  : agentSide === side
                    ? t("lab.dumpSideAgent")
                    : t("lab.dumpSideRelay");
              return (
                <label
                  key={side}
                  className={cx(
                    "flex cursor-pointer items-start gap-2.5 rounded-lg border px-3 py-2.5 transition-colors",
                    checked
                      ? "border-teal/45 bg-teal/[0.07]"
                      : "border-line bg-card/60 hover:border-line-strong",
                    running && "cursor-not-allowed opacity-70",
                  )}
                >
                  <input
                    type="checkbox"
                    className="mt-0.5 size-4 accent-[var(--teal)]"
                    checked={checked}
                    disabled={running}
                    onChange={(e) => setChecked(e.target.checked)}
                  />
                  <span className="min-w-0">
                    <span className="block text-[13px] font-medium text-ink">
                      {side === "left"
                        ? t("lab.dumpSideLeft")
                        : t("lab.dumpSideRight")}
                    </span>
                    <span className="block text-[11.5px] text-ink-3">
                      {subtitle}
                    </span>
                  </span>
                </label>
              );
            })}
          </div>
          {sideUnresolved && (
            <div className="notice notice-warn mt-3 text-[12.5px]">
              <TriangleAlert size={15} className="mt-0.5 flex-none" />
              <span className="flex-1">{t("lab.dumpSideUnresolved")}</span>
              <Button size="sm" variant="secondary" onClick={retrySideCheck}>
                {t("lab.dumpRetrySide")}
              </Button>
            </div>
          )}
          {noSidesSelected && !sideUnresolved && (
            <div className="notice notice-warn mt-3 text-[12.5px]">
              <TriangleAlert size={15} className="mt-0.5 flex-none" />
              <span>{t("lab.dumpSelectAtLeastOne")}</span>
            </div>
          )}
          {missingSide && (
            <div className="notice notice-warn mt-3 text-[12.5px]">
              <TriangleAlert size={15} className="mt-0.5 flex-none" />
              <span>
                {t("lab.dumpSideNotLinked", { side: targetLabel(missingSide) })}
              </span>
            </div>
          )}
        </div>
      )}

      <div role="radiogroup" aria-label={t("lab.dumperTitle")} className="mt-4 grid gap-2 sm:grid-cols-2">
        {presets.map((p) => {
          const selected = !isCustom && p.id === selectedDevicePreset.id;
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
                <span className="block text-[13px] font-medium text-ink">{presetLabel(p)}</span>
                <span className="mt-0.5 block text-[11.5px] leading-snug text-ink-3">{presetDesc(p)}</span>
              </span>
            </button>
          );
        })}
        <button
          type="button"
          role="radio"
          aria-checked={isCustom}
          disabled={running}
          onClick={() => {
            if (!isCustom) {
              setCustomStart(formatCustomHexStart(selectedDevicePreset.startAddr));
              setCustomLength(formatCustomHexLength(selectedDevicePreset.length));
              setPresetId(CUSTOM_DUMP_PRESET_ID);
            }
          }}
          className={cx(
            "flex items-start gap-3 rounded-xl border px-3.5 py-3 text-left transition-colors disabled:cursor-not-allowed sm:col-span-2",
            isCustom ? "border-teal/45 bg-teal/[0.07]" : "border-line bg-well hover:border-line-strong"
          )}
        >
          <span
            className={cx(
              "mt-0.5 grid size-4 flex-none place-items-center rounded-full border",
              isCustom ? "border-teal" : "border-ink-3/60"
            )}
          >
            {isCustom && <span className="size-2 rounded-full bg-teal" />}
          </span>
          <span className="min-w-0">
            <span className="block text-[13px] font-medium text-ink">{t("lab.dumpPreset.custom")}</span>
            <span className="mt-0.5 block text-[11.5px] leading-snug text-ink-3">{t("lab.dumpPreset.customDesc")}</span>
          </span>
        </button>
      </div>

      {usesDefault8MbPresets && (
        <BootRegionDumpButton disabled={!yfy || running} onDump={startBootRegion} />
      )}

      {usesDefault8MbPresets && (
        <EmulatorEvidenceDumpButton disabled={!yfy || running} onDump={startEvidence} />
      )}

      {usesDefault8MbPresets && (
        <ParityHarvestButton
          disabled={!yfy || running || harvest.phase === "running"}
          running={harvest.phase === "running"}
          detail={harvest.phase === "running" ? harvest.detail : ""}
          onHarvest={() => void startHarvest()}
        />
      )}

      {isCustom && (
        <CustomDumpRangeFields
          startText={customStart}
          lengthText={customLength}
          onStartChange={setCustomStart}
          onLengthChange={setCustomLength}
          disabled={running}
        />
      )}

      <div className="mt-5">
        {state.phase === "running" ? (
          <div>
            <div className="mb-2 flex items-baseline justify-between gap-3 text-[13px]">
              <span className="text-ink-2">
                {t("lab.readingRegion", { label: presetLabel(state.preset) })}
                {isDualCup && ` · ${targetLabel(state.target)}`}
              </span>
              <span className="font-mono tabular-nums">{state.progress.percent}%</span>
            </div>
            <ProgressBar percent={state.progress.percent} animated />
            <div className="mt-2 flex flex-wrap justify-between gap-2 font-mono text-[11.5px] text-ink-3">
              <span>
                {formatBytes(state.progress.bytesRead)} / {formatBytes(state.progress.bytesTotal)} ·{" "}
                {t("lab.pagesProgress", {
                  read: state.progress.pagesRead,
                  total: state.progress.pagesTotal,
                })}
              </span>
              <span>{formatEta(state.progress.etaSeconds, t)}</span>
            </div>
            <Button variant="danger" icon={X} className="mt-4 w-full" onClick={() => abortRef.current?.abort()}>
              {t("lab.cancelDump")}
            </Button>
          </div>
        ) : (
          <div className="flex flex-wrap items-center gap-3">
            <Button variant="primary" icon={Download} disabled={startDisabled} onClick={() => void start()}>
              {t("lab.dumpBtn", {
                size: formatBytes((activePreset?.length ?? 0) * selectedCount),
              })}
            </Button>
            {activePreset && (
              <span className="font-mono text-[11.5px] text-ink-3">
                {hex32(activePreset.startAddr)} → {hex32(activePreset.startAddr + activePreset.length - 1)}
              </span>
            )}
          </div>
        )}

        {(state.phase === "done" || state.phase === "cancelled" || state.phase === "error") && (
          <DumpOutcomeNotice
            state={state}
            isDualCup={isDualCup}
            targetLabel={targetLabel}
            onDownload={triggerDownload}
          />
        )}
      </div>
    </Card>
  );
}

export function LabTab() {
  const { setTab } = useSession();
  const { t } = useI18n();
  return (
    <div className="grid grid-cols-1 gap-6">
      <div className="flex flex-wrap items-center justify-between gap-3">
        <div className="flex items-center gap-3">
          <span className="grid size-10 place-items-center rounded-xl border border-teal/30 bg-teal/10 text-teal">
            <FlaskConical size={18} />
          </span>
          <div>
            <h2 className="text-[20px] font-semibold tracking-[-0.02em]">{t("lab.title")}</h2>
            <p className="text-[12.5px] text-ink-3">{t("lab.subtitle")}</p>
          </div>
        </div>
        <Button size="sm" variant="ghost" icon={ArrowLeft} onClick={() => setTab("controls")}>
          {t("lab.backToControls")}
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
