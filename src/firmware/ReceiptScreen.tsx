import { ArrowRight, Check, FlaskConical, TriangleAlert } from "lucide-react";
import type { ReactNode } from "react";
import { Button, Spinner } from "../components/ui";
import { describeSession } from "../deviceView";
import { useI18n, type MessageKey } from "../i18n";
import { identityDrift, loadIdentity } from "../lib/identityGuard";
import { textOf } from "../lib/say";
import { openReport } from "../report/store";
import { useSession, type Session } from "../session";
import { shortVersion } from "./builds";
import { canCheckInstalled, runInstalledCheck, useInstalledCheck } from "./installedCheck";
import { MaxCaseStep } from "./MaxCaseStep";
import { judgeUpdate, type Verdict } from "./receipt";
import type { FlashRun } from "./run";
import { useHrRestore } from "./useHrRestore";
import { GROUP_LABEL, useSettingsOffer } from "./useSettingsOffer";

/** What the reported version proves, and the words for exactly that. */
const VERDICT: Record<Verdict, { title: MessageKey; body: MessageKey; tone: "good" | "back" | "warn" }> = {
  confirmed: { title: "fw.receipt.finished", body: "fw.receipt.confirmed", tone: "good" },
  changed: { title: "fw.receipt.finished", body: "fw.receipt.changed", tone: "good" },
  "same-number": { title: "fw.receipt.back", body: "fw.receipt.sameNumber", tone: "back" },
  unread: { title: "fw.receipt.back", body: "fw.receipt.unread", tone: "back" },
  old: { title: "fw.receipt.old", body: "fw.receipt.oldBody", tone: "warn" },
  other: { title: "fw.receipt.other", body: "fw.receipt.otherBody", tone: "warn" },
};

const TONE = {
  good: "bg-ok/20 text-ok",
  back: "bg-teal/20 text-teal",
  warn: "bg-warn/20 text-warn",
};

function Mark({ tone }: { tone: keyof typeof TONE }) {
  return (
    <span className={`grid size-[76px] place-items-center rounded-full ${TONE[tone]}`} aria-hidden>
      {tone === "warn" ? (
        <TriangleAlert size={32} />
      ) : (
        <svg width="34" height="34" viewBox="0 0 24 24" fill="none" stroke="currentColor" strokeWidth="2.6">
          <path d="M4.5 12.5l5 5 10-11" pathLength={1} strokeLinecap="round" strokeLinejoin="round" className="receipt-tick" />
        </svg>
      )}
    </span>
  );
}

function Row({ label, children }: { label: string; children: ReactNode }) {
  return (
    <div className="flex min-h-12 items-center justify-between gap-4 py-2.5">
      <dt className="text-[14px] text-ink">{label}</dt>
      <dd className="min-w-0 text-end text-[14px] text-ink-2">{children}</dd>
    </div>
  );
}

function PutBackRow({ label, onClick }: { label: string; onClick: () => void }) {
  const { t } = useI18n();
  return (
    <Row label={label}>
      <Button size="sm" onClick={onClick}>
        {t("fw.receipt.serialBack")}
      </Button>
    </Row>
  );
}

/** Both earbuds are compared only when asked: it reads from them for a while. */
function SidesRow({ session }: { session: Session }) {
  const { t } = useI18n();
  const check = useInstalledCheck(session);
  const match = check?.result?.partnerMatchesAgent;
  return (
    <Row label={t("fw.receipt.sides")}>
      <span role="status" className="flex items-center justify-end gap-2">
        {check?.running ? (
          <>
            <Spinner /> {t("common.checking")}
          </>
        ) : match === true ? (
          <>
            <Check size={18} aria-hidden className="text-ok" />
            <span className="sr-only">{t("fw.receipt.sidesYes")}</span>
          </>
        ) : match === false ? (
          <span className="text-warn">{t("fw.receipt.sidesNo")}</span>
        ) : check ? (
          <span>{check.error ? textOf(t, check.error) : t("fw.receipt.sidesUnknown")}</span>
        ) : (
          <Button size="sm" onClick={() => void runInstalledCheck(session)}>
            {t("fw.receipt.check")}
          </Button>
        )}
      </span>
    </Row>
  );
}

/** What the update put back to default, whichever family's copy it comes from. */
function useOffer() {
  const yfy = useSettingsOffer();
  const hr = useHrRestore();
  if (yfy) return { ...yfy, name: yfy.name !== null, count: yfy.reset.length };
  // Whether a copy is from this pair at all is asked on the first page.
  if (hr?.samePair) {
    const name = hr.items.includes("name");
    return { ...hr, name, count: hr.items.length - (name ? 1 : 0), unsupported: [] };
  }
  return null;
}

/** What the earbuds report since they are back, next to what they reported before. */
export function ReceiptScreen({
  run,
  session,
  onDone,
  onDevice,
  onNextEarbud,
  onTryAgain,
}: {
  run: FlashRun;
  /** Null once they are disconnected again, for example because a headset went into its case. */
  session: Session | null;
  onDone: () => void;
  /** Name and serial number are put back in the Device section. */
  onDevice: () => void;
  onNextEarbud: () => void;
  onTryAgain: () => void;
}) {
  const { t } = useI18n();
  const { fotaLock } = useSession();
  const offer = useOffer();
  const before = run.device.versionBefore;
  const after = run.after?.version ?? null;
  const next = run.result?.nextSide;
  const compared = useInstalledCheck(session)?.result ?? null;
  const matches =
    run.build.entryId !== null &&
    compared?.matchedEntry?.id === run.build.entryId &&
    compared.partnerMatchesAgent !== false;
  const verdict = judgeUpdate({ before, after, expected: run.result?.expected ?? null, matches });
  const { title, body, tone } = VERDICT[verdict];
  const headset = run.device.units === "headset";
  const view = session && describeSession(session);
  // The Device section puts these back, after asking when nothing tells whose they are.
  const lost =
    session?.chipset === "yfy" && view ? identityDrift(loadIdentity(session), view.btName, view.serial) : null;
  const { snapshot, kept } = run.result?.settings ?? {};
  const noCopy =
    run.family !== "yfy" || run.link.kind === "demo" || !snapshot
      ? null
      : !kept
        ? "fw.receipt.noCopy"
        : snapshot.soundsNotRead
          ? "flash.soundsNotSaved"
          : null;
  const params = { name: run.build.name, version: after ? shortVersion(after) : "" };

  if (next) {
    return (
      <div className="grid gap-5">
        <div className="grid justify-items-center gap-5 text-center">
          <Mark tone="good" />
          <div>
            <h1 tabIndex={-1} data-autofocus className="text-[26px] leading-tight font-semibold tracking-[-0.03em] outline-none">
              {t("fw.second.title")}
            </h1>
            <p className="mx-auto mt-2.5 max-w-[42ch] text-[15px] leading-relaxed text-ink-2">
              {t(next === "left" ? "fw.second.leftBody" : "fw.second.rightBody", params)}
            </p>
          </div>
        </div>
        <Button variant="primary" size="lg" className="w-full" onClick={onNextEarbud}>
          {t(next === "left" ? "fw.second.left" : "fw.second.right")}
        </Button>
        <Button variant="ghost" className="justify-self-center" onClick={onDone}>
          {t("fw.second.later")}
        </Button>
      </div>
    );
  }

  const confirmed = verdict === "confirmed";
  const canCompare = !headset && canCheckInstalled(session);
  const again = verdict === "old" && session !== null;
  return (
    <div className="grid gap-5">
      <div className="grid justify-items-center gap-5 text-center">
        <Mark tone={tone} />
        <div role="status">
          <h1 tabIndex={-1} data-autofocus className="text-[26px] leading-tight font-semibold tracking-[-0.03em] outline-none">
            {t(title)}
          </h1>
          <p className="mx-auto mt-2.5 max-w-[42ch] text-[15px] leading-relaxed text-ink-2">{t(body, params)}</p>
          {verdict === "same-number" && (run.build.newSounds || (canCompare && !compared)) && (
            <p className="mx-auto mt-2 max-w-[42ch] text-[15px] leading-relaxed text-ink-2">
              {t(run.build.newSounds ? "fw.receipt.listen" : "fw.receipt.compare")}
            </p>
          )}
        </div>
      </div>
      <dl className="card divide-y divide-line px-4">
        <Row label={t("fw.receipt.firmware")}>
          <span className="flex flex-wrap items-center justify-end gap-x-2 font-mono text-[13px]" dir="ltr">
            {before && before !== after && (
              <>
                <span>{shortVersion(before)}</span>
                <ArrowRight size={14} aria-label={t("fw.receipt.to")} />
              </>
            )}
            <span className="text-ink">
              {confirmed ? run.build.name : after ? shortVersion(after) : t("common.notReported")}
            </span>
          </span>
        </Row>
        {canCompare && <SidesRow session={session} />}
        {offer?.name ? (
          <Row label={t("fw.receipt.name")}>{t("fw.receipt.nameReset")}</Row>
        ) : (
          lost?.name && <PutBackRow label={t("fw.receipt.name")} onClick={onDevice} />
        )}
        {offer && offer.count > 0 && (
          <Row label={t("fw.receipt.settings")}>{t("fw.receipt.settingsReset", { n: offer.count })}</Row>
        )}
        {lost?.serial && <PutBackRow label={t("fw.receipt.serial")} onClick={onDevice} />}
      </dl>
      {offer && offer.unsupported.length > 0 && (
        <p className="px-1 text-[13px] leading-relaxed text-ink-3">
          {t("postFlashRestore.unsupported", {
            items: offer.unsupported.map((g) => t(GROUP_LABEL[g])).join(t("postFlashRestore.listSep")),
          })}
        </p>
      )}
      {headset && <MaxCaseStep />}
      {noCopy && <p className="px-1 text-[13px] leading-relaxed text-ink-3">{t(noCopy)}</p>}
      <div className="grid gap-2.5">
        {again ? (
          <Button variant="primary" size="lg" className="w-full" onClick={onTryAgain}>
            {t("fw.fail.again")}
          </Button>
        ) : offer ? (
          <>
            <Button
              variant="primary"
              size="lg"
              className="w-full"
              loading={offer.restoring}
              disabled={offer.restoring || fotaLock}
              onClick={() => void offer.restore()}
            >
              {t(offer.name ? (offer.count > 0 ? "fw.receipt.putBack" : "fw.receipt.putNameBack") : "fw.receipt.putSettingsBack")}
            </Button>
            <Button
              variant="ghost"
              size="lg"
              className="w-full"
              disabled={offer.restoring}
              onClick={() => {
                offer.keepDefaults();
                onDone();
              }}
            >
              {t("fw.receipt.keep")}
            </Button>
          </>
        ) : null}
        {(!offer || again) && (
          <Button
            variant={again ? "ghost" : "primary"}
            size="lg"
            className="w-full"
            onClick={onDone}
          >
            {t("fw.receipt.done")}
          </Button>
        )}
        {run.build.tester && run.build.entryId && run.link.kind !== "demo" && (
          <Button
            variant="ghost"
            icon={FlaskConical}
            className="justify-self-center"
            onClick={() => openReport({ source: "tester-result", category: "firmware", message: run.build.entryId! })}
          >
            {t("firmware.testerSendResult")}
          </Button>
        )}
      </div>
    </div>
  );
}
