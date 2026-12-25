import {
  Check,
  ChevronDown,
  ChevronLeft,
  CircleHelp,
  Download,
  History,
  ListRestart,
  RotateCcw,
  Share2,
  SlidersHorizontal,
  Sparkles,
  TriangleAlert,
  Undo2,
} from "lucide-react";
import { Button, ListCard, type IconType } from "../../components/ui";
import { useI18n, type MessageKey } from "../../i18n";
import type { TabId } from "../../navigation";
import { useSession, type Session } from "../../session";
import { cx } from "../../util";
import { useFix } from "./changes";
import { ASK_SELLER, findingText, KIND_LABEL, SETTING_VIEW } from "./findings";
import { SOURCE_LABEL, testedRows } from "./report";
import { readableCauses, type Case, type Facts, type Finding, type FindingId, type Result, type VerdictKind } from "./rules";
import { SellerCardPanel } from "./SellerCardPanel";
import { clearCheckup, updateCheckup, type Changed, type Checkup } from "./store";
import { useStartHere } from "./useStartHere";

const LOOK: Record<VerdictKind, { icon: IconType; tone: string }> = {
  setting: { icon: SlidersHorizontal, tone: "bg-teal/15 text-[#8fd0e1]" },
  update: { icon: Download, tone: "bg-teal/15 text-[#8fd0e1]" },
  hardware: { icon: TriangleAlert, tone: "bg-warn/15 text-warn" },
  care: { icon: Sparkles, tone: "bg-ok/15 text-ok" },
  unsure: { icon: CircleHelp, tone: "bg-white/[0.07] text-ink-2" },
  fine: { icon: Check, tone: "bg-ok/15 text-ok" },
};

/** The page that helps on, where the verdict sends the owner to one. */
const NEXT: Partial<Record<FindingId, { icon: IconType; label: MessageKey; to: [TabId, string] }>> = {
  fine: { icon: Share2, label: "check.qualityCard", to: ["identity", "card"] },
  "taps-both": { icon: SlidersHorizontal, label: "check.openControls", to: ["controls", "touch"] },
  "drain-even": { icon: History, label: "device.battery.title", to: ["identity", "battery"] },
  "drain-uneven": { icon: History, label: "device.battery.title", to: ["identity", "battery"] },
};

/** The facts once a setting is changed, so the check goes on without finding it again. */
function factsAfter(facts: Facts, { id }: Finding): Facts {
  const none = { left: false, right: false };
  switch (id) {
    case "spatial-fixed":
      return { ...facts, spatialFixed: false };
    case "noise-off":
      return { ...facts, noiseOff: false };
    case "in-ear":
      return { ...facts, inEar: false };
    case "talking":
      return { ...facts, quietWhenTalking: false };
    case "tap-off":
      return { ...facts, tapOff: none };
    case "press-low":
      return { ...facts, pressLow: none };
    default:
      return facts;
  }
}

export function Verdict({
  session,
  checkup,
  checked,
  result,
  onRestart,
}: {
  session: Session;
  checkup: Checkup;
  checked: Case;
  result: Result;
  onRestart: () => void;
}) {
  const { setTab, pending } = useSession();
  const { t } = useI18n();
  const applyFix = useFix();
  const heading = useStartHere();
  const { verdict, also } = result;
  const { run, fixed, solved, answers, changed } = checkup;
  const { headset } = checked.facts;
  const words = findingText(verdict, headset, t);
  const { icon: Icon, tone } = LOOK[verdict.kind];
  const next = NEXT[verdict.id];
  // Something the reads alone explain comes before the questions. They are still there.
  const early = checked.problem !== "all" && readableCauses(checked).some(({ id }) => id === verdict.id);

  const fix = async (found: Finding, patch: Partial<Pick<Checkup, "fixed">>) => {
    const done = await applyFix(found);
    if (done) updateCheckup(run, { ...patch, changed: [...changed, done] });
  };
  const putBack = async (change: Changed) => {
    if (!(await change.undo())) return;
    updateCheckup(run, { fixed: null, solved: false, changed: changed.filter((c) => c !== change) });
  };
  const goOn = () =>
    fixed
      ? updateCheckup(run, { fixed: null, facts: factsAfter(checked.facts, fixed) })
      : updateCheckup(run, { dismissed: [...checked.dismissed, verdict.id] });
  const isFixed = ({ finding }: Changed) => finding === fixed;
  /** A change can only be taken back over the connection it was made on. */
  const canUndo = (change: Changed) => change.sessionId === session.id;
  const justNow = changed.filter(canUndo).find(isFixed);
  const earlier = changed.filter((change) => canUndo(change) && !isFixed(change));
  const others = also.filter(({ id }) => !changed.some(({ finding }) => finding.id === id));

  return (
    <>
      <section className="card p-5 sm:p-7" aria-live="polite">
        <span className={cx("grid size-12 place-items-center rounded-[16px]", fixed ? LOOK.fine.tone : tone)}>
          {fixed ? <Check size={22} /> : <Icon size={22} />}
        </span>
        <p className="mt-4 text-[13.5px] text-ink-3">{t(KIND_LABEL[verdict.kind])}</p>
        <h2
          ref={heading}
          tabIndex={-1}
          className="mt-1 scroll-mt-48 text-[22px] leading-tight font-semibold tracking-[-0.03em] !outline-none"
        >
          {fixed ? t("check.fixedTitle") : words.title}
        </h2>
        <p className="mt-2 text-[14.5px] leading-relaxed text-ink-2">
          {fixed ? t(solved ? "check.solvedBody" : "check.fixedBody") : words.body}
        </p>

        <div className="mt-5 flex flex-wrap gap-2 empty:hidden max-sm:flex-col">
          {verdict.kind === "setting" && !fixed && (
            <Button variant="primary" icon={SlidersHorizontal} loading={pending.check} onClick={() => void fix(verdict, { fixed: verdict })}>
              {t("check.fix")}
            </Button>
          )}
          {verdict.kind === "update" && (
            <Button variant="primary" icon={Download} onClick={() => setTab("firmware")}>
              {t("check.openFirmware")}
            </Button>
          )}
          {verdict.kind === "care" && (
            <Button variant="primary" icon={RotateCcw} onClick={onRestart}>
              {t("check.again")}
            </Button>
          )}
          {next && (
            <Button variant="primary" icon={next.icon} onClick={() => setTab(...next.to)}>
              {t(next.label)}
            </Button>
          )}
          {verdict.kind === "unsure" && (
            <Button icon={RotateCcw} onClick={onRestart}>
              {t("check.again")}
            </Button>
          )}
          {fixed && !solved && (
            <>
              <Button variant="primary" onClick={() => updateCheckup(run, { solved: true })}>
                {t("check.solvedYes")}
              </Button>
              <Button onClick={goOn}>{t("check.solvedNo")}</Button>
            </>
          )}
          {early && !fixed && <Button onClick={goOn}>{t("check.goOn")}</Button>}
          {justNow && (
            <Button variant="ghost" icon={Undo2} loading={pending.check} onClick={() => void putBack(justNow)}>
              {t("check.undo")}
            </Button>
          )}
        </div>
      </section>

      {(verdict.kind === "hardware" || ASK_SELLER.has(verdict.id)) && (
        <SellerCardPanel session={session} checked={checked} result={result} at={checkup.at} />
      )}

      {others.length > 0 && (
        <section>
          <h2 className="mb-2.5 text-[15px] font-semibold">{t("check.also")}</h2>
          <ListCard>
            {others.map((found) => (
              <AlsoRow key={found.id} found={found} headset={headset} onFix={() => void fix(found, {})} />
            ))}
          </ListCard>
        </section>
      )}

      {earlier.length > 0 && (
        <section>
          <h2 className="mb-2.5 text-[15px] font-semibold">{t("check.changedHere")}</h2>
          <ListCard>
            {earlier.map((change) => (
              <ChangedRow key={change.finding.id} finding={change.finding} onUndo={() => void putBack(change)} />
            ))}
          </ListCard>
        </section>
      )}

      <TestedList session={session} checked={checked} result={result} />

      <div className="flex flex-wrap gap-2">
        {answers.length > 0 && !fixed && (
          <Button variant="ghost" icon={ChevronLeft} onClick={() => updateCheckup(run, { answers: answers.slice(0, -1) })}>
            {t("check.previous")}
          </Button>
        )}
        <Button variant="ghost" icon={ListRestart} onClick={clearCheckup}>
          {t("check.otherProblem")}
        </Button>
      </div>
    </>
  );
}

/** Every read and answer behind the verdict. The seller's card shows the same, so there it starts closed. */
function TestedList({ session, checked, result }: { session: Session; checked: Case; result: Result }) {
  const { t } = useI18n();
  const rows = testedRows(checked, session.chipset, t);
  return (
    <details className="card group" open={result.verdict.kind !== "hardware" && rows.length <= 10}>
      <summary className="flex cursor-pointer list-none items-center gap-3 px-4 py-3.5 sm:px-5 [&::-webkit-details-marker]:hidden">
        <span className="min-w-0 flex-1">
          <span className="block text-[15px] font-medium">{t("check.tested")}</span>
          <span className="mt-1 block text-[13px] leading-snug text-ink-3">
            {t(result.incomplete ? "check.testedIncomplete" : "check.testedHelp")}
          </span>
        </span>
        <ChevronDown size={17} aria-hidden className="flex-none text-ink-3 transition-transform group-open:rotate-180" />
      </summary>
      <dl className="list-card border-t border-line">
        {rows.map(({ test, result: value, source }, i) => (
          <div key={i} className="setting">
            <div className="min-w-0 flex-1">
              <dt className="text-[14.5px] leading-snug text-ink">{test}</dt>
              <dd className="mt-0.5 text-[13px] text-ink-3">{t(SOURCE_LABEL[source])}</dd>
            </div>
            <dd
              className={cx(
                "max-w-[50%] text-end text-[14px] leading-snug",
                source === "read" || source === "answer" ? "text-ink-2" : "text-ink-3",
              )}
            >
              {value}
            </dd>
          </div>
        ))}
      </dl>
    </details>
  );
}

/** Something else that turned up, with its button when it is a setting. */
function AlsoRow({ found, headset, onFix }: { found: Finding; headset: boolean; onFix: () => void }) {
  const { pending } = useSession();
  const { t } = useI18n();
  const { title, body } = findingText(found, headset, t);
  return (
    <div className="setting max-sm:flex-wrap">
      <div className="min-w-0 flex-1 max-sm:basis-full">
        <div className="text-[15px] leading-tight font-medium">{title}</div>
        <p className="mt-1 text-[13px] leading-snug text-ink-3">{body}</p>
      </div>
      {found.kind === "setting" && (
        <Button loading={pending.check} onClick={onFix}>
          {t("check.fix")}
        </Button>
      )}
    </div>
  );
}

/** A setting this check changed. It may not have been the cause, so it can go back. */
function ChangedRow({ finding, onUndo }: { finding: Finding; onUndo: () => void }) {
  const { pending } = useSession();
  const { t } = useI18n();
  const view = SETTING_VIEW[finding.id];
  if (!view) return null;
  return (
    <div className="setting">
      <div className="min-w-0 flex-1">
        <div className="text-[15px] leading-tight font-medium">{t(view.name)}</div>
        <p className="mt-1 text-[13px] leading-snug text-ink-3">{t("check.nowValue", { value: t(view.now) })}</p>
      </div>
      <Button icon={Undo2} loading={pending.check} onClick={onUndo}>
        {t("check.undo")}
      </Button>
    </div>
  );
}
