import { useEffect } from "react";
import { CircleHelp, LifeBuoy, Smartphone, Wrench } from "lucide-react";
import { Button, ListCard, ListRow, Subpage } from "../components/ui";
import { useI18n } from "../i18n";
import { useSession } from "../session";
import { cx } from "../util";
import { CheckPage } from "./CheckPage";
import { shareLink } from "./params";
import { Question, ShareButton, reportFromHelp, useOpenGoal } from "./parts";
import { PROBLEMS, QUESTIONS, type Action, type Entry } from "./questions";
import { WhichPage } from "./WhichPage";

const HEADING = "mb-3 px-1 text-[16px] font-semibold tracking-[-0.015em]";

function useAction(): (action: Action) => void {
  const { setTab } = useSession();
  const openGoal = useOpenGoal();
  return (action) => {
    if ("place" in action) setTab(action.place.tab, action.place.section);
    else if ("goal" in action) openGoal(action.goal);
    else reportFromHelp();
  };
}

function EntryList({
  entries,
  open,
  linked,
}: {
  entries: readonly Entry[];
  open: string | null;
  linked?: boolean;
}) {
  const { t } = useI18n();
  const run = useAction();
  return (
    <div className="card divide-y divide-line overflow-hidden">
      {entries.map(({ id, title, answer, action }) => (
        <Question key={id} id={id} title={t(title)} startOpen={id === open}>
          <p className="max-w-[62ch] text-[14.5px] leading-relaxed text-ink-2">{t(answer)}</p>
          <div className="mt-3.5 flex flex-wrap items-center gap-2 empty:hidden">
            {action && <Button onClick={() => run(action)}>{t(action.label)}</Button>}
            {linked && (
              <ShareButton
                variant="ghost"
                className={cx(!action && "-ms-4")}
                link={shareLink({ tab: "help", section: id })}
                label={t("help.copyAnswer")}
              />
            )}
          </div>
        </Question>
      ))}
    </div>
  );
}

function ProblemsPage() {
  const { goUp } = useSession();
  const { t } = useI18n();
  return (
    <Subpage title={t("help.problems.title")} intro={t("help.problems.intro")} onBack={goUp}>
      <div className="lg:max-w-[760px]">
        <EntryList entries={PROBLEMS} open={null} />
      </div>
    </Subpage>
  );
}

function QuestionsPage({ open }: { open: string | null }) {
  const { setTab } = useSession();
  const { t } = useI18n();
  // A link to one answer brings it into view, not only opens it.
  useEffect(() => {
    if (!open) return;
    const later = window.setTimeout(
      () => document.getElementById(`q-${open}`)?.scrollIntoView({ block: "center" }),
      60,
    );
    return () => window.clearTimeout(later);
  }, [open]);
  return (
    <Subpage title={t("help.title")}>
      <div className="grid items-start gap-6 lg:grid-cols-[minmax(0,5fr)_minmax(0,7fr)]">
        <section>
          <h2 className={HEADING}>{t("help.tools")}</h2>
          <ListCard>
            <ListRow
              icon={Smartphone}
              title={t("help.check.title")}
              sub={t("help.check.sub")}
              onClick={() => setTab("help", "iphone")}
            />
            <ListRow
              icon={CircleHelp}
              title={t("help.which.title")}
              sub={t("help.which.sub")}
              onClick={() => setTab("help", "which")}
            />
            <ListRow
              icon={Wrench}
              title={t("help.problems.title")}
              sub={t("help.problems.sub")}
              onClick={() => setTab("help", "problems")}
            />
            <ListRow
              icon={LifeBuoy}
              title={t("report.open")}
              sub={t("help.reportSub")}
              onClick={reportFromHelp}
            />
          </ListCard>
        </section>
        <section>
          <h2 className={HEADING}>{t("help.questions")}</h2>
          <EntryList entries={QUESTIONS} open={open} linked />
        </section>
      </div>
    </Subpage>
  );
}

/** `?tab=help`: the questions, and behind `section` the three pages that answer about one pair. */
export function HelpPages() {
  const { section } = useSession();
  if (section === "iphone") return <CheckPage />;
  if (section === "which") return <WhichPage />;
  if (section === "problems") return <ProblemsPage />;
  return <QuestionsPage open={QUESTIONS.some((q) => q.id === section) ? section : null} />;
}
