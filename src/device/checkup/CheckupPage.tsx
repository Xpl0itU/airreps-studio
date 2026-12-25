import { AudioLines, BatteryLow, Check, Headphones, ListChecks, Minus, Pointer, Unplug, VolumeX } from "lucide-react";
import { ListCard, ListRow, Spinner, type IconType } from "../../components/ui";
import { SoundCheckCard } from "../../components/SoundCheckCard";
import { describeSession } from "../../deviceView";
import { useI18n, type MessageKey } from "../../i18n";
import { useSession, type Session } from "../../session";
import { useSessionBattery } from "../battery";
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

/** Something seems wrong: pick what, answer a few questions, get one verdict. */
export function CheckupPage({ session }: { session: Session }) {
  const { setSettings, patchInfo, patchHlInfo, patchHrInfo, fotaLock } = useSession();
  const { t } = useI18n();
  const checkup = useCheckupState(session);
  const { points } = useSessionBattery(session);
  const headset = describeSession(session).singleUnit;

  const start = async (problem: Problem) => {
    const { run } = startCheckup(session, problem);
    const { facts, fresh } = await readFacts(session, {
      headset,
      points,
      onStage: (stage, answered) => markRead(run, stage, answered),
    });
    if (session.chipset === "yfy") {
      if (fresh.info) patchInfo(fresh.info);
      if (fresh.settings) setSettings(fresh.settings);
    } else if (session.chipset === "huilian" && fresh.info) patchHlInfo(fresh.info);
    else if (session.chipset === "hr" && fresh.info) patchHrInfo(fresh.info);
    updateCheckup(run, { facts });
  };

  if (!checkup) {
    const noiseSwitch =
      session.chipset === "hr" ? session.info.supportsAnc : session.chipset === "bluetrum" ? session.info.ancSupported : true;
    return (
      <>
        <p className="-mt-1 max-w-[62ch] text-[14px] leading-relaxed text-ink-2 sm:-mt-3">{t("device.check.intro")}</p>
        <ListCard>
          {problemsFor({ headset, noiseSwitch }).map((problem) => {
            const { icon, title, sub } = PROBLEM_VIEW[problem];
            return (
              <ListRow
                key={problem}
                icon={icon}
                title={t(title)}
                sub={t(sub)}
                disabled={fotaLock}
                onClick={() => void start(problem)}
              />
            );
          })}
        </ListCard>
        <SoundCheckCard />
      </>
    );
  }
  const { facts } = checkup;
  if (!facts) return <Reading session={session} checkup={checkup} headset={headset} />;

  const checked = { ...checkup, facts };
  const next = evaluate(checked);
  if ("ask" in next) {
    const { answers, run } = checkup;
    const back = () => updateCheckup(run, { answers: answers.slice(0, -1) });
    return (
      <Question
        key={`${next.ask}-${answers.length}`}
        session={session}
        step={next.ask}
        number={answers.length + 1}
        facts={facts}
        onAnswer={(value) => updateCheckup(run, { answers: [...answers, [next.ask, value]] })}
        onBack={answers.length > 0 ? back : null}
        onEnd={clearCheckup}
      />
    );
  }
  return (
    <Verdict
      key={next.result.verdict.id}
      session={session}
      checkup={checkup}
      checked={checked}
      result={next.result}
      onRestart={() => void start(checkup.problem)}
    />
  );
}

/** The part Studio does alone, one line per read. */
function Reading({ session, checkup, headset }: { session: Session; checkup: Checkup; headset: boolean }) {
  const { t } = useI18n();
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
