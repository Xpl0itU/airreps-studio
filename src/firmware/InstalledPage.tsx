import { CircleCheck, Copy, ShieldCheck, TriangleAlert } from "lucide-react";
import { Button, Spinner } from "../components/ui";
import { describeSession } from "../deviceView";
import { useI18n, type MessageKey } from "../i18n";
import type { CommunityFirmwareEntry } from "../lib/models";
import { textOf } from "../lib/say";
import type { FirmwareVerificationResult } from "../lib/yfy";
import { useSession, type Session } from "../session";
import { useTechNames } from "../techNames";
import { copyText } from "../util";
import { shortVersion } from "./builds";
import { runInstalledCheck, useInstalledCheck } from "./installedCheck";

const VERDICT: Record<FirmwareVerificationResult["status"], { title: MessageKey; body: MessageKey; good: boolean }> = {
  latest: { title: "fw.verify.latest", body: "fw.verify.latestBody", good: true },
  "outdated-community": { title: "fw.verify.older", body: "fw.verify.olderBody", good: true },
  stock: { title: "fw.verify.stock", body: "fw.verify.stockBody", good: true },
  "tester-build": { title: "fw.verify.tester", body: "fw.verify.testerBody", good: true },
  unrecognized: { title: "fw.verify.unknown", body: "fw.verify.unknownBody", good: false },
  unsupported: { title: "fw.verify.unsupported", body: "fw.verify.unsupportedBody", good: false },
};

function Hash({ label, value }: { label: string; value: string }) {
  const { t } = useI18n();
  const { toast } = useSession();
  return (
    <div className="flex items-center justify-between gap-3 font-mono text-[12px]">
      <span className="text-ink-3">{label}</span>
      <span className="min-w-0 flex-1 truncate">{value}</span>
      <Button
        size="sm"
        variant="ghost"
        icon={Copy}
        aria-label={t("fw.verify.copyHash", { label })}
        onClick={async () => {
          if (await copyText(value)) toast({ tone: "success", title: t("firmware.toastShaCopied") });
        }}
      >
        {t("common.copy")}
      </Button>
    </div>
  );
}

/** Compares what is stored on the earbuds with the builds Studio knows. It only reads. */
export function InstalledPage({
  session,
  onChoose,
}: {
  session: Session;
  /** Leave out where no update can be sent from. */
  onChoose?: (build: CommunityFirmwareEntry) => void;
}) {
  const { t } = useI18n();
  const { fotaLock } = useSession();
  const tech = useTechNames();
  const check = useInstalledCheck(session);
  const headset = describeSession(session).singleUnit;
  const result = check?.result ?? null;
  const verdict = result && VERDICT[result.status];
  const known = result?.matchedEntry;
  const suggestion =
    result && result.status !== "latest" && result.status !== "tester-build" ? result.latestRecommended : null;
  const Icon = verdict?.good ? CircleCheck : TriangleAlert;
  return (
    <section className="card grid max-w-[720px] gap-4 p-4 sm:p-6">
      <div aria-live="polite" className={check ? "grid gap-4" : "sr-only"}>
        {check?.running ? (
          <p className="flex items-center gap-3 text-[14px] text-ink-2">
            <Spinner /> {t("fw.verify.running")}
          </p>
        ) : verdict ? (
          <div className="flex items-start gap-3">
            <Icon size={22} aria-hidden className={verdict.good ? "mt-0.5 flex-none text-ok" : "mt-0.5 flex-none text-warn"} />
            <div>
              <h2 className="text-[17px] leading-tight font-semibold tracking-[-0.02em]">
                {t(verdict.title, { name: known ? shortVersion(known.version) : "" })}
              </h2>
              <p className="mt-1.5 text-[14px] leading-relaxed text-ink-2">{t(verdict.body)}</p>
              {!headset && result.partnerMatchesAgent !== null && (
                <p className="mt-1.5 text-[14px] leading-relaxed text-ink-2">
                  {t(result.partnerMatchesAgent ? "fw.verify.match" : "fw.verify.differ")}
                </p>
              )}
            </div>
          </div>
        ) : null}
        {check?.error != null && (
          <div className="notice notice-bad text-[13px]">
            <TriangleAlert size={16} aria-hidden className="mt-0.5 flex-none" />
            <span>{textOf(t, check.error)}</span>
          </div>
        )}
      </div>
      {tech && result && (
        <div className="grid gap-2 border-t border-line pt-3">
          <p className="text-[12px] leading-relaxed text-ink-3">{result.detail}</p>
          {result.cm4Sha256 && <Hash label="CM4" value={result.cm4Sha256} />}
          {result.rofsSha256 && <Hash label="ROFS" value={result.rofsSha256} />}
        </div>
      )}
      <div className="flex flex-wrap gap-2.5">
        <Button
          variant={result ? "secondary" : "primary"}
          icon={ShieldCheck}
          loading={check?.running}
          disabled={fotaLock}
          onClick={() => void runInstalledCheck(session)}
        >
          {t(result || check?.error ? "fw.verify.again" : "fw.verify.start")}
        </Button>
        {suggestion && onChoose && (
          <Button variant="primary" disabled={fotaLock} onClick={() => onChoose(suggestion)}>
            {t("fw.verify.get", { name: shortVersion(suggestion.version) })}
          </Button>
        )}
      </div>
    </section>
  );
}
