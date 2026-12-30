import { ArrowRight, Check, FlaskConical, TriangleAlert } from "lucide-react";
import { useState, type ReactNode } from "react";
import { RestoreProblems } from "../components/RestoreProblems";
import { Button, Spinner } from "../components/ui";
import { describeSession } from "../deviceView";
import { useI18n, type MessageKey } from "../i18n";
import { identityDrift, loadIdentity } from "../lib/identityGuard";
import { textOf } from "../lib/say";
import { notRestored, type RestoreItem } from "../lib/settingsBackup";
import { openReport } from "../report/store";
import { useSession, type Session } from "../session";
import { shortVersion } from "./builds";
import { HR_ITEM_LABEL } from "./HrRestoreNotice";
import { canCheckInstalled, runInstalledCheck, useInstalledCheck } from "./installedCheck";
import { MaxCaseStep } from "./MaxCaseStep";
import { judgeUpdate, type Verdict } from "./receipt";
import type { FlashRun, NextEarbud } from "./run";
import { TestSetup } from "./TestSetup";
import { UpdateHeading } from "./UpdateHeading";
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

const NEXT: Record<NextEarbud, { body: MessageKey; button: MessageKey }> = {
  left: { body: "fw.second.leftBody", button: "fw.second.left" },
  right: { body: "fw.second.rightBody", button: "fw.second.right" },
  other: { body: "fw.second.otherBody", button: "fw.second.other" },
};

const TONE = {
  good: "bg-ok/20 text-ok",
  back: "bg-teal/20 text-teal",
  warn: "bg-warn/20 text-warn",
};

/** The name of a file of one's own can be one long word. */
const ABOUT = "mx-auto mt-2.5 max-w-[42ch] text-[15px] leading-relaxed [overflow-wrap:anywhere] text-ink-2";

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

function Row({ label, sub, children }: { label: string; sub?: string; children: ReactNode }) {
  return (
    <div className="flex min-h-12 items-center justify-between gap-4 py-2.5">
      <dt className="text-[14px] break-keep text-ink">
        {label}
        {sub && <span className="mt-0.5 block text-[13px] leading-snug break-normal text-ink-3">{sub}</span>}
      </dt>
      <dd className="min-w-0 text-end text-[14px] [overflow-wrap:anywhere] text-ink-2">{children}</dd>
    </div>
  );
}

function PutBackRow({ label, onClick }: { label: string; onClick: () => void }) {
  const { t } = useI18n();
  return (
    <Row label={label}>
      <Button size="sm" onClick={onClick}>
        {t("fw.receipt.putItBack")}
      </Button>
    </Row>
  );
}

/** What this row is about is on the earbuds again. */
function PutBack() {
  const { t } = useI18n();
  return (
    <span className="flex items-center justify-end gap-2">
      <Check size={18} aria-hidden className="text-ok" />
      {t("fw.receipt.isBack")}
    </span>
  );
}

/** Both earbuds are compared only when asked: it reads from them for a while. */
function SidesRow({ session }: { session: Session }) {
  const { t } = useI18n();
  const check = useInstalledCheck(session);
  const match = check?.result?.partnerMatchesAgent;
  return (
    <Row label={t("fw.receipt.sides")}>
      {/* There from the start: only what appears inside it is read out. */}
      <span role="status" className="flex items-center justify-end gap-2">
        {check?.running ? (
          <>
            <Spinner /> {t("common.checking")}
          </>
        ) : match === true ? (
          <>
            <Check size={18} aria-hidden className="text-ok" />
            {t("fw.receipt.sidesYes")}
          </>
        ) : match === false ? (
          <span className="text-warn">{t("fw.receipt.sidesNo")}</span>
        ) : (
          check && <span>{check.error ? textOf(t, check.error) : t("fw.receipt.sidesUnknown")}</span>
        )}
      </span>
      {!check && (
        <Button size="sm" onClick={() => void runInstalledCheck(session)}>
          {t("fw.receipt.check")}
        </Button>
      )}
    </Row>
  );
}

interface Reset {
  name: boolean;
  /** The settings in words. */
  items: string[];
}

/** What the update put back to default, whichever family's copy it comes from. */
function useOffer() {
  const { t } = useI18n();
  const yfy = useSettingsOffer();
  const hr = useHrRestore();
  if (yfy) return { ...yfy, name: yfy.name !== null, items: yfy.reset.map((g) => t(GROUP_LABEL[g])) };
  // Whether a copy is from this pair at all is asked on the first page.
  if (hr?.samePair) {
    const items = hr.items.flatMap((i) => (i === "name" ? [] : [t(HR_ITEM_LABEL[i])]));
    return { ...hr, name: hr.items.includes("name"), items, unsupported: [] };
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
  const [restored, setRestored] = useState<(Reset & { result: RestoreItem[] }) | null>(null);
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
  const list = (items: string[]) => items.join(t("common.listSep"));
  const problems = notRestored(restored?.result ?? []);
  const tuning = run.result?.tuningLost && (
    <p className="px-1 text-[13px] leading-relaxed text-ink-3">{t("fw.receipt.tuningFile")}</p>
  );

  if (next) {
    return (
      <div className="grid gap-5">
        <div className="grid justify-items-center gap-5 text-center">
          <Mark tone="good" />
          <div>
            <UpdateHeading>{t("fw.second.title")}</UpdateHeading>
            <p className={ABOUT}>
              {t(NEXT[next].body, params)}
            </p>
          </div>
        </div>
        {tuning}
        <Button variant="primary" size="lg" className="w-full" onClick={onNextEarbud}>
          {t(NEXT[next].button)}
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
        <div>
          <UpdateHeading>{t(title)}</UpdateHeading>
          <div role="status">
            <p className={ABOUT}>{t(body, params)}</p>
            {verdict === "same-number" && (run.build.newSounds || (canCompare && !compared)) && (
              <p className={ABOUT}>{t(run.build.newSounds ? "fw.receipt.listen" : "fw.receipt.compare")}</p>
            )}
          </div>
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
            <span className="text-ink [overflow-wrap:anywhere]">
              {confirmed ? run.build.name : after ? shortVersion(after) : t("common.notReported")}
            </span>
          </span>
        </Row>
        {canCompare && <SidesRow session={session} />}
        {offer?.name ? (
          <Row label={t("fw.receipt.name")}>{t("fw.receipt.nameReset")}</Row>
        ) : lost?.name ? (
          <PutBackRow label={t("fw.receipt.name")} onClick={onDevice} />
        ) : (
          restored?.name &&
          problems.length === 0 && (
            <Row label={t("fw.receipt.name")}>
              <PutBack />
            </Row>
          )
        )}
        {offer && offer.items.length > 0 ? (
          <Row label={t("fw.receipt.settings")} sub={list(offer.items)}>
            {t("fw.receipt.nameReset")}
          </Row>
        ) : (
          restored &&
          restored.items.length > 0 &&
          problems.length === 0 && (
            <Row label={t("fw.receipt.settings")} sub={list(restored.items)}>
              <PutBack />
            </Row>
          )
        )}
        {lost?.serial && <PutBackRow label={t("fw.receipt.serial")} onClick={onDevice} />}
      </dl>
      {problems.length > 0 && (
        <div className="notice notice-warn block text-[13px]" role="status">
          <p className="mb-1 font-medium text-ink">{t("postFlashRestore.restorePartial")}</p>
          <RestoreProblems items={problems} />
        </div>
      )}
      {offer && offer.unsupported.length > 0 && (
        <p className="px-1 text-[13px] leading-relaxed text-ink-3">
          {t("postFlashRestore.unsupported", { items: list(offer.unsupported.map((g) => t(GROUP_LABEL[g]))) })}
        </p>
      )}
      {tuning}
      {headset && <MaxCaseStep />}
      {noCopy && <p className="px-1 text-[13px] leading-relaxed text-ink-3">{t(noCopy)}</p>}
      <div className="grid gap-2.5">
        {again ? (
          <Button variant="primary" size="lg" className="w-full" onClick={onTryAgain}>
            {t("common.tryAgain")}
          </Button>
        ) : offer ? (
          <>
            <Button
              variant="primary"
              size="lg"
              className="w-full"
              loading={offer.restoring}
              disabled={fotaLock}
              onClick={async () => {
                const { name, items } = offer;
                const result = await offer.restore();
                if (result) setRestored({ name, items, result });
              }}
            >
              {t(offer.name ? (offer.items.length > 0 ? "fw.receipt.putBack" : "fw.receipt.putNameBack") : "fw.receipt.putSettingsBack")}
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
            {t("common.done")}
          </Button>
        )}
      </div>
      <TestSetup session={session} onOpen={onDone} />
      {run.build.tester && run.build.entryId && run.link.kind !== "demo" && (
        <section className="card grid gap-3 p-4">
          <p className="text-[14px] leading-relaxed text-ink-2">{t("fw.receipt.tester")}</p>
          <Button
            icon={FlaskConical}
            className="justify-self-start"
            onClick={() => openReport({ source: "tester-result", category: "firmware", message: run.build.entryId! })}
          >
            {t("firmware.testerSendResult")}
          </Button>
        </section>
      )}
    </div>
  );
}
