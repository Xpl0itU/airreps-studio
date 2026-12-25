import { useEffect, useRef } from "react";
import { ArrowRight, ExternalLink } from "lucide-react";
import { Button } from "../components/ui";
import { useI18n } from "../i18n";
import { useSession } from "../session";
import type { KnownProblem } from "./knownProblems";
import { closeReport } from "./store";

const ISSUE_URL = "https://github.com/airpodsreplicas/airreps-studio/issues/";

/** The answer to a known problem, in place of the rest of the form. */
export function KnownProblemAnswer({ problem }: { problem: KnownProblem }) {
  const { t } = useI18n();
  const { setTab } = useSession();
  const { goTo, steps, issue } = problem;
  const ref = useRef<HTMLElement>(null);
  useEffect(() => {
    // On a small phone it would open below the fold. Braces matter: new browsers return a
    // promise here, and React would call that as a cleanup.
    ref.current?.scrollIntoView({ block: "nearest" });
  }, [problem]);
  return (
    <section ref={ref} className="report-answer mt-5" aria-labelledby="report-answer-title">
      <p className="text-[12.5px] font-medium text-[#9bd6e6]">{t("reports2.known.label")}</p>
      <h3 id="report-answer-title" className="mt-1.5 text-[16px] leading-snug font-semibold">
        {t(problem.title)}
      </h3>
      <p className="mt-1.5 text-[14px] leading-relaxed text-ink-2">{t(problem.body)}</p>
      <ol className="report-steps mt-4">
        {steps.map((step) => (
          <li key={step}>{t(step)}</li>
        ))}
      </ol>
      {(goTo || issue) && (
        <div className="mt-4 flex flex-wrap items-center gap-x-4 gap-y-1">
          {goTo && (
            <Button
              icon={ArrowRight}
              className="btn-wrap [&>svg]:rtl:rotate-180"
              onClick={() => {
                closeReport();
                setTab(goTo.tab, goTo.section);
              }}
            >
              {t(goTo.label)}
            </Button>
          )}
          {issue && (
            <a className="report-link" href={`${ISSUE_URL}${issue}`} target="_blank" rel="noreferrer">
              {t("reports2.known.issue")} <ExternalLink size={13} aria-hidden />
            </a>
          )}
        </div>
      )}
    </section>
  );
}
