import { useState } from "react";
import {
  Check,
  ChevronDown,
  CircleHelp,
  Download,
  ListRestart,
  RotateCcw,
  SlidersHorizontal,
  Sparkles,
  TriangleAlert,
  Undo2,
} from "lucide-react";
import { Button, ListCard, type IconType } from "../../components/ui";
import { useI18n } from "../../i18n";
import { useSession, type Session } from "../../session";
import { cx } from "../../util";
import { useFix } from "./changes";
import { findingText, KIND_LABEL } from "./findings";
import { SOURCE_LABEL, testedRows } from "./report";
import { readableCauses, type Case, type Facts, type Finding, type Result, type VerdictKind } from "./rules";
import { SellerCardPanel } from "./SellerCardPanel";
import { clearCheckup, updateCheckup, type Checkup } from "./store";

const LOOK: Record<VerdictKind, { icon: IconType; tone: string }> = {
  setting: { icon: SlidersHorizontal, tone: "bg-teal/15 text-[#8fd0e1]" },
  update: { icon: Download, tone: "bg-teal/15 text-[#8fd0e1]" },
  hardware: { icon: TriangleAlert, tone: "bg-warn/15 text-warn" },
  care: { icon: Sparkles, tone: "bg-ok/15 text-ok" },
  unsure: { icon: CircleHelp, tone: "bg-white/[0.07] text-ink-2" },
  fine: { icon: Check, tone: "bg-ok/15 text-ok" },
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
  const [undo, setUndo] = useState<(() => Promise<boolean>) | null>(null);
  const { verdict, also } = result;
  const { run, fixed, solved } = checkup;
  const { headset } = checked.facts;
  const words = findingText(verdict, headset, t);
  const { icon: Icon, tone } = LOOK[verdict.kind];
  // Something the reads alone explain comes before the questions. They are still there.
  const early = checked.problem !== "all" && readableCauses(checked).some(({ id }) => id === verdict.id);

  const fix = async () => {
    const back = await applyFix(verdict);
    if (!back) return;
    setUndo(() => back);
    updateCheckup(run, { fixed: verdict });
  };
  const putBack = async () => {
    if (!(await undo?.())) return;
    setUndo(null);
    updateCheckup(run, { fixed: null, solved: false });
  };
  const goOn = () =>
    fixed
      ? updateCheckup(run, { fixed: null, facts: factsAfter(checked.facts, fixed) })
      : updateCheckup(run, { dismissed: [...checked.dismissed, verdict.id] });

  return (
    <>
      <section className="card p-5 sm:p-7" aria-live="polite">
        <span className={cx("grid size-12 place-items-center rounded-[16px]", fixed ? LOOK.fine.tone : tone)}>
          {fixed ? <Check size={22} /> : <Icon size={22} />}
        </span>
        <p className="mt-4 text-[13.5px] text-ink-3">{t(KIND_LABEL[verdict.kind])}</p>
        <h2 className="mt-1 text-[22px] leading-tight font-semibold tracking-[-0.03em]">
          {fixed ? t("check.fixedTitle") : words.title}
        </h2>
        <p className="mt-2 text-[14.5px] leading-relaxed text-ink-2">
          {fixed ? t(solved ? "check.solvedBody" : "check.fixedBody") : words.body}
        </p>

        <div className="mt-5 flex flex-wrap gap-2 empty:hidden max-sm:flex-col">
          {verdict.kind === "setting" && !fixed && (
            <Button variant="primary" icon={SlidersHorizontal} loading={pending.check} onClick={() => void fix()}>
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
          {fixed && !solved && (
            <>
              <Button variant="primary" onClick={() => updateCheckup(run, { solved: true })}>
                {t("check.solvedYes")}
              </Button>
              <Button onClick={goOn}>{t("check.solvedNo")}</Button>
            </>
          )}
          {early && !fixed && <Button onClick={goOn}>{t("check.goOn")}</Button>}
          {fixed && undo && (
            <Button variant="ghost" icon={Undo2} loading={pending.check} onClick={() => void putBack()}>
              {t("check.undo")}
            </Button>
          )}
        </div>
      </section>

      {verdict.kind === "hardware" && (
        <SellerCardPanel session={session} checked={checked} result={result} at={checkup.at} />
      )}

      {also.length > 0 && (
        <section>
          <h2 className="mb-2.5 text-[15px] font-semibold">{t("check.also")}</h2>
          <ListCard>
            {also.map((found) => (
              <AlsoRow key={found.id} found={found} headset={headset} />
            ))}
          </ListCard>
        </section>
      )}

      <TestedList session={session} checked={checked} result={result} />

      <Button variant="ghost" icon={ListRestart} className="justify-self-start" onClick={clearCheckup}>
        {t("check.otherProblem")}
      </Button>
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
function AlsoRow({ found, headset }: { found: Finding; headset: boolean }) {
  const { pending } = useSession();
  const { t } = useI18n();
  const applyFix = useFix();
  const [done, setDone] = useState(false);
  const { title, body } = findingText(found, headset, t);
  return (
    <div className="setting max-sm:flex-wrap">
      <div className="min-w-0 flex-1 max-sm:basis-full">
        <div className="text-[15px] leading-tight font-medium">{title}</div>
        <p className="mt-1 text-[13px] leading-snug text-ink-3">{body}</p>
      </div>
      {found.kind === "setting" &&
        (done ? (
          <span className="badge badge-ok">{t("check.changed")}</span>
        ) : (
          <Button loading={pending.check} onClick={async () => setDone((await applyFix(found)) !== null)}>
            {t("check.fix")}
          </Button>
        ))}
    </div>
  );
}
