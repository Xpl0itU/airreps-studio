import { AudioLines, BatteryLow, Check, Headphones, ListChecks, Minus, Pointer, Unplug, VolumeX } from "lucide-react";
import { DoubleTapGuard } from "../../components/DoubleTapGuard";
import { SoundCheckCard } from "../../components/SoundCheckCard";
import { ListCard, ListRow, Spinner, type IconType } from "../../components/ui";
import { describeSession } from "../../deviceView";
import { HalfWrittenNotice } from "../../firmware/HalfWrittenNotice";
import { useHalfWritten } from "../../firmware/pausedUpdate";
import { useI18n, type MessageKey } from "../../i18n";
import type { BatteryPoint } from "../../lib/batteryHistory";
import { useSession, type Session } from "../../session";
import { supports } from "../capabilities";
import { ChangedList } from "./ChangedList";
import { useChanges, type Changes } from "./changes";
import { READ_STAGES, readFacts, type ReadStage } from "./facts";
import { Question } from "./Question";
import { evaluate, problemsFor, type Problem } from "./rules";
import { clearCheckup, markRead, startCheckup, updateCheckup, useCheckupState, type Checkup } from "./store";
import { Verdict } from "./Verdict";

const PROBLEM_VIEW: Record<Problem, { icon: IconType; title: MessageKey; sub: MessageKey }> = {
  quiet: { icon: VolumeX, title: "check.p.quiet", sub: "check.p.quietSub" },
  noise: { icon: Headphones, title: "check.p.noise", sub: "check.p.noiseSub" },
  drops: { icon: Unplug, title: "check.p.drops", sub: "check.p.dropsSub" },
  taps: { icon: Pointer, title: "check.p.taps", sub: "check.p.tapsSub" },
  battery: { icon: BatteryLow, title: "check.p.battery", sub: "check.p.batterySub" },
  all: { icon: ListChecks, title: "check.p.all", sub: "check.p.allSub" },
};

const STAGE_LABEL: Record<ReadStage, MessageKey> = {
  link: "check.t.link",
  battery: "check.t.level",
  settings: "check.t.settings",
  firmware: "check.t.versions",
};

/** Starts a check: Studio reads what it can, then the questions begin. */
export function useStartCheckup(session: Session, points: BatteryPoint[]): (problem: Problem) => Promise<void> {
  const { setSettings, patchInfo, patchHlInfo, patchHrInfo } = useSession();
  const patch = { yfy: patchInfo, huilian: patchHlInfo, hr: patchHrInfo, bluetrum: undefined }[session.chipset];
  return async (problem) => {
    const { run } = startCheckup(session, problem);
    const facts = await readFacts(session, {
      headset: describeSession(session).singleUnit,
      points,
      onStage: (stage, answered) => markRead(run, stage, answered),
      onFresh: ({ info, settings }) => {
        if (info) patch?.(info);
        if (settings) setSettings(settings);
      },
    });
    updateCheckup(run, { facts });
  };
}

/** Something seems wrong: pick what, answer a few questions, get one verdict. */
export function CheckupPage({ session, points }: { session: Session; points: BatteryPoint[] }) {
  const checkup = useCheckupState(session);
  const changes = useChanges(session);
  const start = useStartCheckup(session, points);
  const { setTab } = useSession();
  const half = useHalfWritten();
  const facts = checkup?.facts;
  // Most of its steps begin with a rest in the case.
  if (half) return <HalfWrittenNotice side={half} onUpdate={() => setTab("firmware")} />;

  let screen = "choose";
  let content = <Choose session={session} changes={changes} onStart={(problem) => void start(problem)} />;
  if (checkup && !facts) {
    screen = "read";
    content = <Reading session={session} checkup={checkup} />;
  } else if (checkup && facts) {
    const { run, answers, fixed, solved } = checkup;
    const checked = { ...checkup, facts };
    const next = evaluate(checked);
    if ("ask" in next) {
      screen = `${next.ask}-${answers.length}`;
      content = (
        <Question
          key={screen}
          session={session}
          step={next.ask}
          number={answers.length + 1}
          facts={facts}
          onAnswer={(value) => updateCheckup(run, { answers: [...answers, [next.ask, value]] })}
          onBack={answers.length > 0 ? () => updateCheckup(run, { answers: answers.slice(0, -1) }) : null}
          onEnd={clearCheckup}
        />
      );
    } else {
      const { verdict } = next.result;
      screen = [verdict.id, fixed?.id, solved, changes.changed.length].join("-");
      content = (
        <Verdict
          key={verdict.id}
          session={session}
          checkup={checkup}
          checked={checked}
          result={next.result}
          changes={changes}
          onRestart={() => void start(checkup.problem)}
        />
      );
    }
  }
  return <DoubleTapGuard screen={screen}>{content}</DoubleTapGuard>;
}

function Choose({
  session,
  changes,
  onStart,
}: {
  session: Session;
  changes: Changes;
  onStart: (problem: Problem) => void;
}) {
  const { fotaLock } = useSession();
  const { t } = useI18n();
  const headset = describeSession(session).singleUnit;
  return (
    <>
      <p className="-mt-1 max-w-[62ch] text-[14px] leading-relaxed text-ink-2 sm:-mt-3">{t("device.check.intro")}</p>
      <ListCard>
        {problemsFor({ headset, noiseSwitch: supports(session, "noise") }).map((problem) => {
          const { icon, title, sub } = PROBLEM_VIEW[problem];
          return (
            <ListRow
              key={problem}
              icon={icon}
              title={t(title)}
              sub={t(sub)}
              disabled={fotaLock}
              onClick={() => onStart(problem)}
            />
          );
        })}
      </ListCard>
      <ChangedList changed={changes.changed} onUndo={(change) => void changes.putBack(change)} />
      <SoundCheckCard />
    </>
  );
}

/** The part Studio does alone, one line per read. */
function Reading({ session, checkup }: { session: Session; checkup: Checkup }) {
  const { t } = useI18n();
  const headset = describeSession(session).singleUnit;
  const stages = READ_STAGES[session.chipset].filter((stage) => !headset || stage !== "link");
  const current = stages.find((stage) => checkup.reads[stage] === undefined);
  return (
    <section className="card p-5 sm:p-6" aria-live="polite">
      <div className="flex items-center gap-3">
        <AudioLines size={20} aria-hidden className="text-ink-3" />
        <h2 className="text-[17px] font-semibold">{t("check.reading")}</h2>
      </div>
      <ul className="mt-4 grid gap-3.5">
        {stages.map((stage) => {
          const answered = checkup.reads[stage];
          return (
            <li key={stage} className="flex items-center gap-3 text-[14.5px]">
              <span className="grid size-5 flex-none place-items-center text-ink-3">
                {answered === undefined ? (
                  stage === current && <Spinner size={16} />
                ) : answered ? (
                  <Check size={17} className="text-ok" />
                ) : (
                  <Minus size={17} />
                )}
              </span>
              <span className={answered === undefined && stage !== current ? "text-ink-3" : "text-ink"}>
                {t(STAGE_LABEL[stage])}
              </span>
              {answered === false && <span className="ms-auto text-[13px] text-ink-3">{t("check.v.unread")}</span>}
            </li>
          );
        })}
      </ul>
    </section>
  );
}
