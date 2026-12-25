import { useEffect, useRef } from "react";
import { Bluetooth, CircleHelp, LifeBuoy, Smartphone, Stethoscope, Wrench } from "lucide-react";
import { SoundCheckCard } from "../components/SoundCheckCard";
import { Button, ListCard, ListRow, Subpage } from "../components/ui";
import { HalfWrittenAdvice, HalfWrittenNotice } from "../firmware/HalfWrittenNotice";
import { useHalfWritten } from "../firmware/pausedUpdate";
import { useI18n } from "../i18n";
import { isIosHost, useSession } from "../session";
import { CheckPage } from "./CheckPage";
import { shareLink } from "./params";
import { afterArrival } from "./page";
import { Question, reportFromHelp, useOpenGoal, useOpenPlace } from "./parts";
import { ShareButton } from "./ShareButton";
import { FINISH_UPDATE, QUESTIONS, problemsFor, type Action, type Entry } from "./questions";
import { WhichPage } from "./WhichPage";

const HEADING = "mb-3 px-1 text-[16px] font-semibold tracking-[-0.015em]";
const ANSWER = "max-w-[62ch] text-[14.5px] leading-relaxed text-ink-2";

function useAction(): (action: Action) => void {
  const openPlace = useOpenPlace();
  const openGoal = useOpenGoal();
  return (action) => {
    if ("place" in action) openPlace(action.place);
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
  const half = useHalfWritten();
  return (
    <div className="card divide-y divide-line overflow-hidden">
      {entries.map(({ id, title, answer, answerIos, action, notHalfWritten }) => {
        const updateFirst = half && (notHalfWritten === "all" || (notHalfWritten === "ios" && isIosHost()));
        const next = updateFirst ? FINISH_UPDATE : action;
        return (
          <Question key={id} id={id} title={t(title)} startOpen={id === open}>
            {updateFirst ? (
              <HalfWrittenAdvice side={half} className={ANSWER} />
            ) : (
              <p className={ANSWER}>{t((isIosHost() && answerIos) || answer)}</p>
            )}
            <div className="mt-3.5 flex flex-wrap items-center gap-x-4 gap-y-1.5 empty:hidden">
              {next && <Button onClick={() => run(next)}>{t(next.label)}</Button>}
              {linked && (
                <ShareButton
                  variant="ghost"
                  className="-ms-2.5 !px-2.5"
                  link={shareLink({ tab: "help", section: id })}
                  label={t("help.copyAnswer")}
                />
              )}
            </div>
          </Question>
        );
      })}
    </div>
  );
}

/** The guided check under Device answers most of what people call broken, so it comes first. */
function CheckOffer() {
  const { session } = useSession();
  const { t } = useI18n();
  const openGoal = useOpenGoal();
  const half = useHalfWritten();
  if (half) {
    return (
      <div className="lg:col-start-2 lg:row-start-1">
        <HalfWrittenNotice side={half} onUpdate={() => openGoal("update")} />
      </div>
    );
  }
  return (
    <section className="card p-5 sm:p-6 lg:col-start-2 lg:row-start-1">
      <span className="grid size-11 place-items-center rounded-2xl bg-teal/14 text-teal max-lg:hidden">
        <Stethoscope size={21} aria-hidden />
      </span>
      <h2 className="text-[17px] leading-snug font-semibold tracking-[-0.02em] lg:mt-4">{t("help.offer.title")}</h2>
      <p className="mt-1.5 mb-4 max-w-[62ch] text-[14px] leading-relaxed text-ink-2">{t("help.offer.body")}</p>
      <Button variant="primary" icon={session ? Stethoscope : Bluetooth} onClick={() => openGoal("broken")}>
        {t(session ? "help.do.soundCheck" : "help.offer.connect")}
      </Button>
    </section>
  );
}

function ProblemsPage({ toSounds }: { toSounds: boolean }) {
  const { goUp, session } = useSession();
  const { t } = useI18n();
  const sounds = useRef<HTMLDivElement>(null);
  useEffect(() => {
    if (toSounds) return afterArrival(() => sounds.current?.scrollIntoView({ block: "start" }));
  }, [toSounds]);
  return (
    <Subpage title={t("help.problems.title")} intro={t("help.problems.intro")} onBack={goUp}>
      <div className="grid items-start gap-4 lg:grid-cols-[minmax(0,7fr)_minmax(0,5fr)] lg:gap-6">
        <CheckOffer />
        <div className="lg:col-start-1 lg:row-span-2 lg:row-start-1">
          <EntryList entries={problemsFor(session)} open={null} />
        </div>
        {/* The guided check has them too, but only for earbuds that this browser can connect. */}
        {!session && (
          <div ref={sounds} className="scroll-mt-24 lg:col-start-2">
            <SoundCheckCard />
          </div>
        )}
      </div>
    </Subpage>
  );
}

function QuestionsPage({ open }: { open: string | null }) {
  const { setTab } = useSession();
  const { t } = useI18n();
  // A link to one answer brings it into view, not only opens it.
  useEffect(() => {
    if (open) return afterArrival(() => document.getElementById(`q-${open}`)?.scrollIntoView({ block: "center" }));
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
  if (section === "problems" || section === "sounds") return <ProblemsPage toSounds={section === "sounds"} />;
  return <QuestionsPage open={QUESTIONS.some((q) => q.id === section) ? section : null} />;
}
