import { CloudDownload, Copy, ExternalLink, RefreshCw, TriangleAlert } from "lucide-react";
import { Button, ProgressBar } from "../components/ui";
import { useI18n } from "../i18n";
import { shownVersionAfterUpdate } from "../lib/models";
import { useSession } from "../session";
import { useTechNames } from "../techNames";
import { copyText } from "../util";
import { olderBase, sameVersion, shortVersion } from "./builds";
import type { MakerServer } from "./flasher";

/** What the maker offers for these earbuds. Asking is a tap: it sends their version to the maker. */
export function MakerServerPage({
  maker,
  loadProblem,
  reported,
  onReady,
}: {
  maker: MakerServer;
  /** Why the files of the maker could not be fetched or read. */
  loadProblem: string | null;
  reported: string | null;
  /** The files are loaded and can be checked. Leave out where no update can be sent from. */
  onReady?: () => void;
}) {
  const { t } = useI18n();
  const { fotaLock, toast } = useSession();
  const tech = useTechNames();
  const { answer, asking, downloading } = maker;
  const problem = maker.problem ?? loadProblem;
  const has = answer !== null && answer.fileNames.length > 0;
  const canGet = has && !answer.blocked && onReady !== undefined;
  const shownAs = answer?.isNewer ? shownVersionAfterUpdate(answer.version) : null;
  const older = olderBase(reported, answer?.version);
  const same = sameVersion(reported, answer?.version);

  const copyAddress = async (address: string) => {
    const copied = await copyText(address);
    toast(copied ? { tone: "info", title: t("common.copied") } : { tone: "error", title: t("common.clipboardBlocked") });
  };
  const get = async () => {
    if (await maker.download()) onReady?.();
  };

  return (
    <section className="card grid max-w-[720px] gap-4 p-4 sm:p-6">
      {answer === null ? (
        <p className="text-[14px] leading-relaxed text-ink-2">
          {t(maker.canAsk ? "fw.server.before" : "fw.server.cannot", { maker: maker.name })}
        </p>
      ) : (
        <div role="status">
          <h2 className="text-[17px] leading-tight font-semibold tracking-[-0.02em]">
            {t(!has ? "fw.server.nothing" : answer.isNewer ? "fw.server.newer" : same ? "fw.server.same" : "fw.server.other")}
          </h2>
          {answer.version && (
            <p className="mt-2 font-mono text-[19px] leading-tight [overflow-wrap:anywhere] text-ink">
              {shortVersion(answer.version)}
            </p>
          )}
          {shownAs && (
            <p className="mt-2 text-[13px] leading-relaxed text-ink-3">
              {t("firmware.officialShownAs", { version: shownAs })}
            </p>
          )}
          {answer.notes && <p className="mt-2 text-[13px] leading-relaxed text-ink-2">{answer.notes}</p>}
          {older && <p className="mt-2 text-[13px] leading-relaxed text-warn">{t("fw.older.note", older)}</p>}
          {tech && has && (
            <p className="mt-2 font-mono text-[12px] [overflow-wrap:anywhere] text-ink-3">{answer.fileNames.join(" · ")}</p>
          )}
        </div>
      )}
      {answer?.blocked && (
        <div className="notice notice-warn text-[13px]" role="note">
          <TriangleAlert size={16} aria-hidden className="mt-0.5 flex-none" />
          <span>{answer.blocked}</span>
        </div>
      )}
      {problem && (
        <div className="notice notice-bad text-[13px]" role="alert">
          <TriangleAlert size={16} aria-hidden className="mt-0.5 flex-none" />
          <span>{problem}</span>
        </div>
      )}
      {downloading && <ProgressBar percent={downloading.percent ?? 0} label={t("fw.server.getting")} animated />}
      <div className="flex flex-wrap gap-2.5">
        {canGet && (
          <Button
            // What is installed already is no news: nothing to push.
            variant={same ? "secondary" : "primary"}
            icon={CloudDownload}
            loading={downloading !== null}
            disabled={fotaLock}
            onClick={() => void get()}
          >
            {t(downloading ? "fw.server.getting" : loadProblem ? "common.tryAgain" : same ? "fw.status.again" : "fw.server.get")}
          </Button>
        )}
        {maker.canAsk && (
          <Button
            variant={canGet ? "ghost" : answer ? "secondary" : "primary"}
            icon={answer ? RefreshCw : undefined}
            loading={asking}
            disabled={fotaLock || downloading !== null}
            onClick={() => void maker.ask()}
          >
            {t(asking ? "common.checking" : answer ? "common.checkAgain" : "fw.server.ask")}
          </Button>
        )}
      </div>
      {tech && maker.address && (
        <div className="flex flex-wrap gap-2 border-t border-line pt-3">
          <Button size="sm" variant="ghost" icon={Copy} onClick={() => void copyAddress(maker.address!)}>
            {t("fw.server.copyAddress")}
          </Button>
          <a className="btn btn-ghost btn-sm" href={maker.address} target="_blank" rel="noreferrer">
            <ExternalLink size={14} aria-hidden /> {t("fw.server.answer")}
          </a>
        </div>
      )}
    </section>
  );
}
