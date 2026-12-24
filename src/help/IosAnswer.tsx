import type { ReactNode } from "react";
import {
  Bluetooth,
  CircleCheck,
  CircleDashed,
  FlaskConical,
  HardDriveDownload,
  LifeBuoy,
  Monitor,
  Smartphone,
  Wrench,
} from "lucide-react";
import { Button, type IconType } from "../components/ui";
import { useI18n, type I18nContextValue, type MessageKey } from "../i18n";
import { iphoneIdentityCheckApplies } from "../lib/iphoneIdentity";
import { H23_IOS27_CANDIDATE } from "../lib/maxLayout";
import { testerVersionChange, type FirmwareAdvisory } from "../lib/models";
import { isIosHost, useSession } from "../session";
import { cx } from "../util";
import {
  H230_IOS_VERSION,
  IOS_FACTS_CHECKED,
  confirmedOnIos,
  iosVerdict,
  isMax,
  type BoardOption,
  type IosVerdict,
} from "./iosPairing";
import { shareLink } from "./params";
import { ShareButton, Steps, SubjectHead, reportFromHelp, useOpenGoal } from "./parts";
import { decodeFirmwareText, subjectToken, type Subject } from "./subject";

type T = I18nContextValue["t"];
type Tone = "ok" | "warn" | "teal" | "plain";

const LOOK: Record<IosVerdict["kind"], { icon: IconType; tone: Tone; title: MessageKey }> = {
  fix: { icon: Wrench, tone: "ok", title: "help.ios.fix" },
  test: { icon: FlaskConical, tone: "warn", title: "help.ios.test" },
  maker: { icon: HardDriveDownload, tone: "ok", title: "help.ios.maker" },
  included: { icon: CircleCheck, tone: "ok", title: "help.ios.included" },
  none: { icon: CircleDashed, tone: "plain", title: "help.ios.none" },
  fine: { icon: CircleCheck, tone: "teal", title: "help.ios.fine" },
  depends: { icon: Smartphone, tone: "teal", title: "help.ios.depends" },
};

const TONE: Record<Tone, string> = {
  ok: "bg-ok/12 text-ok",
  warn: "bg-warn/12 text-warn",
  teal: "bg-teal/14 text-teal",
  plain: "bg-white/[0.06] text-ink-2",
};

/** What the Firmware section says about a test build, word for word. */
const TEST_FACTS: Partial<Record<FirmwareAdvisory, MessageKey>> = {
  testerBuild: "firmware.advisoryTester",
  testerBuildOne: "firmware.advisoryTesterOne",
  testerBuildMax: "firmware.advisoryTesterMax",
  testerBuildMaxFew: "firmware.advisoryTesterMaxFew",
  testerRoughStart: "firmware.advisoryTesterRough",
};

export function verdictTitle(v: IosVerdict): MessageKey {
  return v.kind === "maker" && v.thenFix ? "help.ios.makerFirst" : LOOK[v.kind].title;
}

function bodyOf(t: T, v: IosVerdict, s: Subject): string {
  switch (v.kind) {
    case "fix":
      return v.entry ? t("help.ios.fixBody") : t("help.ios.fixH23Body", { version: H23_IOS27_CANDIDATE.toVersion });
    case "test":
      return v.entry.advisories?.flatMap((a) => (TEST_FACTS[a] ? [t(TEST_FACTS[a])] : [])).join(" ") ?? "";
    case "maker":
      return t(v.thenFix ? "help.ios.makerFirstBody" : "help.ios.makerBody", { version: v.version });
    case "included":
      return t("help.ios.includedBody", { version: H230_IOS_VERSION });
    case "none":
      return t("help.ios.noneBody");
    case "fine":
      return t("help.ios.fineBody");
    case "depends":
      return t(isMax(s) ? "help.ios.dependsMax" : "help.ios.dependsHr");
  }
}

/** The number shown after the update, or null when these earbuds keep theirs. */
function newNumber(v: IosVerdict, s: Subject): string | null {
  if (v.kind === "test") return testerVersionChange(v.entry, s.version)?.to ?? null;
  const to = v.kind === "fix" && !v.entry ? H23_IOS27_CANDIDATE.toVersion : null;
  return to === s.version ? null : to;
}

/** What else to know before an update. Test builds bring their own warning in the text above. */
function factsOf(t: T, v: IosVerdict, s: Subject): string[] {
  const facts: string[] = [];
  if (v.kind === "fix" && v.entry) {
    const ios = confirmedOnIos(v.entry);
    if (ios) facts.push(t("help.ios.fixConfirmed", { ios }));
    if (v.entry.experimental) facts.push(t("help.ios.fixExperimental"));
  }
  if ((v.kind === "fix" || v.kind === "maker") && isMax(s)) facts.push(t("help.fact.noRescue"));
  if (v.kind === "fix" && !v.entry) facts.push(t("help.fact.popup"));
  if (v.kind === "fix" || v.kind === "test") {
    const version = newNumber(v, s);
    facts.push(version ? t("help.fact.newNumber", { version }) : t("help.fact.sameNumber"));
  }
  const updates = v.kind === "fix" || v.kind === "test" || v.kind === "maker";
  // On an iPhone the next step already says so.
  if (updates && !isIosHost()) facts.push(t("help.fact.computer"));
  return facts;
}

function stepsOf(v: IosVerdict, s: Subject): { title: MessageKey | null; steps: MessageKey[] } | null {
  const max = isMax(s);
  if (v.kind === "fine" || v.kind === "included") {
    return {
      title: null,
      steps: ["help.step.forget", max ? "help.step.caseMax" : "help.step.case", max ? "help.step.pairMax" : "help.step.pair"],
    };
  }
  if (v.kind !== "fix" && v.kind !== "test" && !(v.kind === "maker" && !v.thenFix)) return null;
  return {
    title: "help.next.after",
    steps: max
      ? ["help.step.caseMax", "help.step.forgetBoth", "help.step.iphoneFirst", "help.step.macMissing"]
      : ["help.step.forget", "help.step.case", "help.step.pair"],
  };
}

/** The one thing to do now. */
function NextStep({ verdict, subject, live }: { verdict: IosVerdict; subject: Subject; live: boolean }) {
  const { session, setTab } = useSession();
  const { t } = useI18n();
  const openGoal = useOpenGoal();
  const updates = verdict.kind === "fix" || verdict.kind === "test" || verdict.kind === "maker";
  if (verdict.kind === "none") {
    return (
      <Next hint={t("help.ios.noneNext")}>
        <Button variant="primary" icon={LifeBuoy} onClick={reportFromHelp}>
          {t("help.do.report")}
        </Button>
      </Next>
    );
  }
  if (updates && live) {
    return (
      <Next hint={t("help.next.firmwareBody")}>
        <Button variant="primary" icon={HardDriveDownload} onClick={() => setTab("firmware")}>
          {t("help.next.firmware")}
        </Button>
      </Next>
    );
  }
  if (updates && isIosHost()) {
    const link = shareLink({ tab: "help", section: "iphone" }, { for: subjectToken(subject) });
    return (
      <Next hint={t("help.note.updateIos")}>
        <ShareButton variant="primary" icon={Monitor} link={link} label={t("help.share.computer")} />
      </Next>
    );
  }
  if ((updates || verdict.kind === "depends") && !session) {
    return (
      <Next hint={t("help.next.connectBody")}>
        <Button variant="primary" icon={Bluetooth} onClick={() => openGoal("pair")}>
          {t("help.next.connect")}
        </Button>
      </Next>
    );
  }
  if (verdict.kind === "fine" && live && iphoneIdentityCheckApplies(subject.board)) {
    return (
      <Next>
        <Button icon={Smartphone} onClick={() => setTab("identity", "iphone")}>
          {t("help.next.identity")}
        </Button>
      </Next>
    );
  }
  return null;
}

function Next({ hint, children }: { hint?: string; children: ReactNode }) {
  return (
    <div className="grid justify-items-start gap-2.5">
      {hint && <p className="text-[13.5px] leading-snug text-ink-2">{hint}</p>}
      {children}
    </div>
  );
}

const OPTION_BADGE: Record<BoardOption["kind"], { cls: string; key: MessageKey }> = {
  fix: { cls: "badge-ok", key: "help.badge.fix" },
  test: { cls: "badge-warn", key: "help.badge.test" },
  maker: { cls: "badge-teal", key: "help.badge.maker" },
};

/** The numbers with an answer, to tap instead of typing eleven characters on a phone. */
function BoardChoice({ boards, onPick }: { boards: BoardOption[]; onPick: (s: Subject) => void }) {
  const { t } = useI18n();
  const pick = (number: string) => {
    const decoded = decodeFirmwareText(number);
    if (decoded.kind === "pair") onPick(decoded.subject);
  };
  return (
    <div className="grid gap-4">
      {boards.map((b) => (
        <div key={b.board} className="grid gap-2">
          <div className="flex flex-wrap items-center gap-2">
            {b.versions.length > 0 && <span className="text-[14px] font-medium">{b.board}</span>}
            <span className={cx("badge", OPTION_BADGE[b.kind].cls)}>{t(OPTION_BADGE[b.kind].key)}</span>
          </div>
          <div className="flex flex-wrap gap-2">
            {(b.versions.length ? b.versions : [b.board]).map((number) => (
              <button
                key={number}
                type="button"
                className="btn btn-secondary !h-10 !px-3 font-mono !text-[13px]"
                onClick={() => pick(number)}
              >
                {number}
              </button>
            ))}
          </div>
        </div>
      ))}
      <p className="text-[13px] leading-snug text-ink-3">{t("help.ios.notListed")}</p>
    </div>
  );
}

/** One verdict, what is known, and one next step. */
export function IosAnswer({
  subject,
  live,
  onPick,
}: {
  subject: Subject;
  /** The answer is about the connected pair, not about a number somebody looked up. */
  live: boolean;
  onPick: (s: Subject) => void;
}) {
  const { t, locale } = useI18n();
  const verdict = iosVerdict(subject);
  const { icon: Icon, tone } = LOOK[verdict.kind];
  const facts = factsOf(t, verdict, subject);
  const steps = stepsOf(verdict, subject);
  const checked = new Date(`${IOS_FACTS_CHECKED}T12:00:00`).toLocaleDateString(locale, { dateStyle: "long" });
  return (
    <section className="card rise grid gap-5 p-5 sm:p-6" aria-live="polite" data-verdict={verdict.kind}>
      <SubjectHead subject={subject} over={t(live ? "help.which.connected" : "help.which.you")} />
      <div className="divider" />
      <div className="flex items-start gap-3.5">
        <span className={cx("grid size-11 flex-none place-items-center rounded-2xl", TONE[tone])}>
          <Icon size={21} />
        </span>
        <div className="min-w-0">
          <h2 className="pt-0.5 text-[19px] leading-snug font-semibold tracking-[-0.02em] text-balance">
            {t(verdictTitle(verdict))}
          </h2>
          <p className="mt-2 text-[14.5px] leading-relaxed text-ink-2">{bodyOf(t, verdict, subject)}</p>
        </div>
      </div>
      {verdict.kind === "depends" && <BoardChoice boards={verdict.boards} onPick={onPick} />}
      <NextStep verdict={verdict} subject={subject} live={live} />
      {facts.length > 0 && (
        <div>
          <h3 className="mb-2.5 text-[14px] font-medium">{t("help.ios.know")}</h3>
          <ul className="grid list-disc gap-2 ps-5 text-[14px] leading-snug text-ink-2 marker:text-ink-3">
            {facts.map((f) => (
              <li key={f}>{f}</li>
            ))}
          </ul>
        </div>
      )}
      {steps && (
        <div>
          {steps.title && <h3 className="mb-3 text-[14px] font-medium">{t(steps.title)}</h3>}
          <Steps items={steps.steps.map((key) => t(key))} />
          {!steps.title && (
            <Button variant="ghost" icon={LifeBuoy} className="-ms-4 mt-3" onClick={reportFromHelp}>
              {t("help.ios.stillNot")}
            </Button>
          )}
        </div>
      )}
      <p className="text-[12.5px] leading-snug text-ink-3">{t("help.checked", { date: checked })}</p>
    </section>
  );
}
