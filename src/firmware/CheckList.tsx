import { Check, ChevronDown, Circle, CircleCheck, CircleX, TriangleAlert } from "lucide-react";
import { useId, useState } from "react";
import { Button, Spinner } from "../components/ui";
import { useI18n } from "../i18n";
import type { CommunityFirmwareEntry } from "../lib/models";
import { useTechNames } from "../techNames";
import { cx } from "../util";
import { buildLabel } from "./builds";
import type { CheckState, FlashCheck } from "./flasher";
import { useFlashRun } from "./run";

const ICON: Record<CheckState, { icon: typeof Circle; cls: string }> = {
  ok: { icon: CircleCheck, cls: "text-ok" },
  waiting: { icon: Circle, cls: "text-ink-3" },
  warning: { icon: TriangleAlert, cls: "text-warn" },
  failed: { icon: CircleX, cls: "text-bad" },
};

/** One earbud does not answer. There are three reasons, and one of them has no way out. */
function WhyOneEarbud({ keepOut }: { keepOut?: boolean }) {
  const { t } = useI18n();
  const run = useFlashRun();
  const interrupted = run?.failure?.canContinue ?? false;
  return (
    <details className="mt-2 text-[13px] leading-relaxed text-ink-2">
      <summary className="inline-flex min-h-10 cursor-pointer items-center font-medium text-teal">
        {t("fw.oneBud.why")}
      </summary>
      {interrupted && <p className="mb-2 text-warn">{t("fw.oneBud.interrupted")}</p>}
      <ul className="list-disc space-y-1.5 ps-4 marker:text-ink-3">
        <li>{t("fw.oneBud.asleep")}</li>
        {!keepOut && <li>{t("fw.oneBud.unlinked")}</li>}
        <li>{t("fw.oneBud.lost")}</li>
      </ul>
    </details>
  );
}

type OnChoose = (build: CommunityFirmwareEntry) => void;

function CheckRow({ check, onChoose }: { check: FlashCheck; onChoose: OnChoose }) {
  const { t } = useI18n();
  const tech = useTechNames();
  const { icon: Icon, cls } = ICON[check.state];
  return (
    <li className="flex items-start gap-3 py-3" data-check={check.id} data-state={check.state}>
      <Icon size={18} aria-hidden className={cx("mt-px flex-none", cls)} />
      <div className="min-w-0">
        <div className={cx("text-[14px] leading-snug font-medium", check.state === "waiting" ? "text-ink-2" : "text-ink")}>
          {check.title}
          <span className="sr-only"> {t(`fw.check.state.${check.state}`)}</span>
        </div>
        {check.detail && <div className="mt-0.5 text-[13px] leading-relaxed text-ink-2">{check.detail}</div>}
        {tech && check.tech && <div className="mt-1 font-mono text-[12px] text-ink-3">{check.tech}</div>}
        {check.first && (
          <Button className="mt-2.5" onClick={() => onChoose(check.first!)}>
            {t("fw.verify.get", { name: buildLabel(check.first) })}
          </Button>
        )}
        {check.id === "buds" && check.state === "failed" && <WhyOneEarbud keepOut={check.keepOut} />}
      </div>
    </li>
  );
}

/**
 * The checks run by themselves. All good is one line; anything else is spelled out. One that
 * cannot run yet is neutral, not a failure.
 */
export function CheckList({
  checks,
  checking,
  onChoose,
}: {
  checks: FlashCheck[];
  /** The earbuds are being asked again: what passed before is not said again until they answer. */
  checking: boolean;
  onChoose: OnChoose;
}) {
  const { t } = useI18n();
  const [open, setOpen] = useState(false);
  const listId = useId();
  const allOk = checks.every((c) => c.state === "ok");
  if (allOk && checking) {
    return (
      <section className="card flex min-h-14 items-center gap-3 px-4 text-[15px] text-ink-2 sm:px-6" role="status">
        <Spinner /> {t("common.checking")}
      </section>
    );
  }
  const shown = !allOk || open;
  return (
    <section className="card px-4 sm:px-6" aria-label={t("fw.check.title")}>
      {allOk && (
        <button
          type="button"
          className="flex min-h-14 w-full cursor-pointer items-center gap-3 text-start text-[15px] font-medium"
          aria-expanded={open}
          aria-controls={listId}
          onClick={() => setOpen((v) => !v)}
        >
          <span className="grid size-6 flex-none place-items-center rounded-full bg-ok/15 text-ok">
            <Check size={14} aria-hidden />
          </span>
          <span className="flex-1">{t("fw.check.allPassed", { n: checks.length })}</span>
          <ChevronDown size={16} aria-hidden className={cx("text-ink-3 transition-transform", open && "rotate-180")} />
        </button>
      )}
      <ul id={listId} hidden={!shown} className={cx("divide-y divide-line", allOk && "border-t border-line")}>
        {checks.map((c) => (
          <CheckRow key={c.id} check={c} onChoose={onChoose} />
        ))}
      </ul>
    </section>
  );
}
