import { CloudDownload, RefreshCw, TriangleAlert } from "lucide-react";
import { Button, ProgressBar } from "../components/ui";
import { useI18n } from "../i18n";
import { shownVersionAfterUpdate } from "../lib/models";
import { useSession } from "../session";
import { useTechNames } from "../techNames";
import { olderBase, sameVersion, shortVersion } from "./builds";
import type { MakerServer } from "./flasher";

/** What the maker offers for these earbuds. Asking is a tap: it sends their version to the maker. */
export function MakerServerPage({
  maker,
  reported,
  onReady,
}: {
  maker: MakerServer;
  reported: string | null;
  /** The files are loaded and can be checked. */
  onReady: () => void;
}) {
  const { t } = useI18n();
  const { fotaLock } = useSession();
  const tech = useTechNames();
  const { answer, asking, downloading, problem } = maker;
  const has = answer !== null && answer.fileNames.length > 0;
  const canGet = has && !answer.blocked;
  const shownAs = answer?.isNewer ? shownVersionAfterUpdate(answer.version) : null;
  const older = olderBase(reported, answer?.version);
  const same = sameVersion(reported, answer?.version);

  const get = async () => {
    if (await maker.download()) onReady();
  };

  return (
    <section className="card grid max-w-[720px] gap-4 p-4 sm:p-6">
      {answer === null ? (
        <p className="text-[14px] leading-relaxed text-ink-2">
          {t(maker.canAsk ? "fw.server.before" : "fw.server.cannot", { maker: maker.name })}
        </p>
      ) : (
        <div>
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
            variant="primary"
            icon={CloudDownload}
            loading={downloading !== null}
            disabled={fotaLock || downloading !== null}
            onClick={() => void get()}
          >
            {t(downloading ? "fw.server.getting" : "fw.server.get")}
          </Button>
        )}
        {maker.canAsk && (
          <Button
            variant={canGet ? "ghost" : answer ? "secondary" : "primary"}
            icon={answer ? RefreshCw : undefined}
            loading={asking}
            disabled={fotaLock || asking || downloading !== null}
            onClick={() => void maker.ask()}
          >
            {t(asking ? "common.checking" : answer ? "fw.server.askAgain" : "fw.server.ask")}
          </Button>
        )}
      </div>
    </section>
  );
}
