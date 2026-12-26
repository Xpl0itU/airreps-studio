import { CircleCheck, Copy, Download, History, RefreshCw, TriangleAlert, X } from "lucide-react";
import { Button, ProgressBar } from "../components/ui";
import { useI18n } from "../i18n";
import type { HuilianDumpMode, HuilianLivePartitionTable } from "../lib/huilianFota";
import { useSession, type Session } from "../session";
import { useTechNames } from "../techNames";
import { copyText, formatBytes, hex32 } from "../util";
import { useHuilianDump } from "./useHuilianDump";

/** Where everything sits in the memory of the earbuds, for people who work on builds. */
function Layout({ table }: { table: HuilianLivePartitionTable }) {
  return (
    <div className="well px-3.5 py-3 font-mono text-[12px] text-ink-3">
      <div className="text-ink-2">
        {table.flashSizeMb ?? "?"} MB · v{table.version} · {table.partitionCount} partitions
      </div>
      <div className="mt-1 flex flex-wrap gap-x-3 gap-y-0.5">
        {table.partitions.map((p) => (
          <span key={`${p.tag}-${p.offset}`}>
            {p.tag}@{hex32(p.offset)} ({formatBytes(p.length)})
          </span>
        ))}
      </div>
    </div>
  );
}

/** Saves the firmware on Huilian earbuds to a file. The makers publish none, so this is the only copy. */
export function FirmwareCopyPage({
  session,
  table,
}: {
  session: Extract<Session, { chipset: "huilian" }>;
  table: HuilianLivePartitionTable | null;
}) {
  const { t } = useI18n();
  const { toast } = useSession();
  const tech = useTechNames();
  const dump = useHuilianDump(session);
  const { partial, progress, result, running } = dump;
  const copyHash = async () => {
    if (result && (await copyText(result.sha256))) toast({ tone: "info", title: t("firmware.toastShaCopied") });
  };
  return (
    <section className="card grid max-w-[720px] gap-4 p-4 sm:p-6">
      <p className="text-[14px] leading-relaxed text-ink-2">{t("fw.copy.body")}</p>
      {tech && table && <Layout table={table} />}

      {partial && !running && (
        <div className="notice notice-warn text-[13px]" data-partial-dump-panel>
          <History size={16} aria-hidden className="mt-0.5 flex-none" />
          <div className="min-w-0 flex-1">
            <div className="font-medium text-ink">
              {t("huilianDump.partialTitle", { percent: Math.floor((partial.done / partial.total) * 100) })}
            </div>
            <p className="mt-0.5 leading-relaxed">
              {t("huilianDump.partialBody", { bytes: formatBytes(partial.done) })}
            </p>
            <div className="mt-2.5 flex flex-wrap gap-2">
              <Button variant="primary" icon={History} onClick={() => void dump.start(partial.mode as HuilianDumpMode)}>
                {t("huilianDump.resume")}
              </Button>
              <Button
                variant="ghost"
                icon={RefreshCw}
                onClick={() => void dump.start(partial.mode as HuilianDumpMode, false)}
              >
                {t("huilianDump.startOver")}
              </Button>
            </div>
          </div>
        </div>
      )}

      {running && (
        <div className="grid gap-2">
          <div className="flex items-baseline justify-between gap-3 text-[14px] text-ink-2">
            <span>{t("fw.copy.running")}</span>
            <span translate="no" className="font-mono text-ink">
              {progress?.percent ?? 0}%
            </span>
          </div>
          <ProgressBar percent={progress?.percent ?? 0} label={t("fw.copy.running")} animated />
          <p className="text-[13px] text-ink-3">{t("fw.copy.keepOut")}</p>
        </div>
      )}
      {dump.resumeNote && (running || result) && (
        <p className="text-[13px] text-ink-2" data-dump-resume-note>
          {dump.resumeNote}
        </p>
      )}
      {dump.problem && (
        <div className="notice notice-bad text-[13px]" role="alert">
          <TriangleAlert size={16} aria-hidden className="mt-0.5 flex-none" />
          <div>
            <p>{dump.problem}</p>
            {!dump.canResume && <p className="mt-1">{t("huilianDump.noResumeHint")}</p>}
          </div>
        </div>
      )}
      {result && !running && (
        <div className="notice notice-ok text-[13px]" role="status">
          <CircleCheck size={16} aria-hidden className="mt-0.5 flex-none" />
          <div className="min-w-0">
            <p className="[overflow-wrap:anywhere]">
              {t("fw.copy.done", { file: result.suggestedFileName, size: formatBytes(result.bytes.length) })}
            </p>
            {tech && (
              <Button size="sm" variant="ghost" icon={Copy} className="mt-1.5 -ms-3" onClick={() => void copyHash()}>
                SHA-256 {result.sha256.slice(0, 8)}…
              </Button>
            )}
          </div>
        </div>
      )}

      <div className="wrap-buttons flex flex-wrap gap-2.5">
        {running ? (
          <Button variant="danger" icon={X} onClick={dump.stop}>
            {t("common.stop")}
          </Button>
        ) : (
          <>
            <Button variant="primary" icon={Download} onClick={() => void dump.start("full-flash")}>
              {t("fw.copy.all")}
            </Button>
            <Button icon={Download} onClick={() => void dump.start("tone-eq")}>
              {t("fw.copy.sounds")}
            </Button>
            {tech && (
              <Button variant="ghost" icon={Download} onClick={() => void dump.start("partition-table")}>
                {t("fw.copy.layout")}
              </Button>
            )}
          </>
        )}
      </div>
    </section>
  );
}
