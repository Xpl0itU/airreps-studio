import { useEffect, useMemo, useRef, useState } from "react";
import { Copy, Pause, Play, Terminal, Trash2 } from "lucide-react";
import { Card, Segmented, type IconType } from "../../components/ui";
import { useI18n } from "../../i18n";
import { RACE_TYPE_INDICATION, RACE_TYPE_REQUEST, RACE_TYPE_RESPONSE } from "../../lib/race";
import type { KnownIdentifiers } from "../../report/knownIdentifiers";
import { Redactor } from "../../report/redact";
import { reportLog } from "../../report/sessionLog";
import { useSession, type LogEntry } from "../../session";
import { copyText, cx, hex16, raceCmdName } from "../../util";

const RACE_TYPES: Record<number, string> = {
  [RACE_TYPE_REQUEST]: "REQ",
  [RACE_TYPE_RESPONSE]: "RSP",
  [RACE_TYPE_INDICATION]: "IND",
};

/** Names of the protocols as they stand in logs, the same in every language. */
function protocolOf(e: LogEntry): { kind: string; command: string } {
  switch (e.proto) {
    case "huilian":
      return { kind: "C0", command: "HUILIAN" };
    case "hr":
      return { kind: "AT", command: "BULLSUPER" };
    case "bluetrum":
      return { kind: "SPP", command: "BLUETRUM" };
    default:
      return { kind: RACE_TYPES[e.type] ?? "?", command: raceCmdName(e.cmd) };
  }
}

function formatTime(ts: number): string {
  const d = new Date(ts);
  return `${d.toTimeString().slice(0, 8)}.${String(d.getMilliseconds()).padStart(3, "0")}`;
}

const logLine = (e: LogEntry, hex: string): string =>
  `${formatTime(e.ts)} ${e.dir.toUpperCase()} ${hex16(e.cmd)} ${protocolOf(e).command} ${hex}`;

/**
 * The bytes of a packet as they are shown and copied. Connecting reads the serial numbers, the
 * name and the Bluetooth address, so they are in here too: masked, as in a problem report.
 */
function useMaskedHex(): (e: LogEntry) => string {
  const known = JSON.stringify(reportLog.knownIdentifiers());
  return useMemo(() => {
    const redactor = new Redactor(JSON.parse(known) as KnownIdentifiers);
    const done = new WeakMap<LogEntry, string>();
    return (e) => {
      const hex = done.get(e) ?? redactor.hex(e.hex);
      done.set(e, hex);
      return hex;
    };
  }, [known]);
}

/** What the owner chose to see. The page keeps it, because the console goes while another tool is shown. */
export function usePacketView() {
  const [filter, setFilter] = useState<"all" | "tx" | "rx">("all");
  /** The packets as they were when the owner paused. */
  const [frozen, setFrozen] = useState<LogEntry[] | null>(null);
  return { filter, setFilter, frozen, setFrozen };
}

export function PacketConsole({ view }: { view: ReturnType<typeof usePacketView> }) {
  const { logs, clearLogs, toast } = useSession();
  const { t } = useI18n();
  const { filter, setFilter, frozen, setFrozen } = view;
  const scrollRef = useRef<HTMLDivElement>(null);
  const stick = useRef(true);
  const maskedHex = useMaskedHex();

  const source = frozen ?? logs;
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
          <Tool
            icon={frozen ? Play : Pause}
            label={t(frozen ? "lab.resume" : "lab.pause")}
            onClick={() => setFrozen(frozen ? null : logs)}
          />
          <Tool
            icon={Copy}
            label={t("lab.copyLog")}
            disabled={shown.length === 0}
            onClick={async () => {
              if (await copyText(shown.map((e) => logLine(e, maskedHex(e))).join("\n")))
                toast({ tone: "info", title: t("lab.copiedFrames", { n: shown.length }) });
            }}
          />
          <Tool
            icon={Trash2}
            label={t("lab.clearLog")}
            onClick={() => {
              clearLogs();
              if (frozen) setFrozen([]);
            }}
          />
        </>
      }
    >
      <div className="mb-3 flex flex-wrap items-center gap-x-4 gap-y-2">
        <Segmented
          label={t("lab.consoleFilter")}
          className="w-[210px]"
          options={[
            { value: "all", label: t("common.all") },
            { value: "tx", label: "TX" },
            { value: "rx", label: "RX" },
          ]}
          value={filter}
          onChange={setFilter}
        />
        {frozen && <span className="text-[12.5px] text-warn">{t("lab.consolePaused")}</span>}
      </div>
      <div
        ref={scrollRef}
        onScroll={(e) => {
          const el = e.currentTarget;
          stick.current = el.scrollHeight - el.scrollTop - el.clientHeight < 24;
        }}
        dir="ltr"
        className="well scroll-thin h-[380px] overflow-auto py-1.5 font-mono text-[12px] leading-[1.6]"
        role="log"
        aria-label={t("lab.consoleTitle")}
        aria-live="off"
        tabIndex={0}
      >
        {shown.length === 0 ? (
          <p className="grid h-full place-items-center px-6 text-center font-sans text-[13px] text-ink-3">
            {t("lab.consoleEmpty")}
          </p>
        ) : (
          shown.map((e, i) => <Packet key={`${e.ts}-${i}`} entry={e} hex={maskedHex(e)} />)
        )}
      </div>
    </Card>
  );
}

function Tool({ icon: Icon, label, disabled, onClick }: { icon: IconType; label: string; disabled?: boolean; onClick: () => void }) {
  return (
    <button type="button" className="icon-btn" aria-label={label} title={label} disabled={disabled} onClick={onClick}>
      <Icon size={15} />
    </button>
  );
}

/** One row on computers. On phones the bytes get a line of their own. */
function Packet({ entry: e, hex }: { entry: LogEntry; hex: string }) {
  const { kind, command } = protocolOf(e);
  return (
    <div className="flex gap-x-2.5 px-3 py-[3px] hover:bg-white/[0.03] max-sm:flex-wrap max-sm:border-b max-sm:border-line max-sm:py-1.5">
      <span className="flex-none text-ink-3">{formatTime(e.ts)}</span>
      <span className={cx("w-6 flex-none font-semibold", e.dir === "tx" ? "text-coral" : "text-teal")}>
        {e.dir.toUpperCase()}
      </span>
      <span className="w-8 flex-none text-ink-3">{kind}</span>
      <span className="min-w-0 truncate text-ink-2 max-sm:basis-full sm:w-[150px] sm:flex-none" title={command}>
        {hex16(e.cmd)} {command}
      </span>
      <span className="min-w-0 text-ink [overflow-wrap:anywhere] max-sm:basis-full">{hex.replace(/(..)(?!$)/g, "$1 ")}</span>
    </div>
  );
}
