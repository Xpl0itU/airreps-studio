import { TriangleAlert } from "lucide-react";
import type { ReactNode } from "react";
import { useEffect, useState } from "react";
import { Button } from "../../components/ui";
import { useI18n } from "../../i18n";
import type { DualCupDumpPlan, DumpSide } from "../../lib/dumper";
import type { YfySession } from "../../session";
import { Choice } from "./Choice";
import { targetLabel } from "./dumpFiles";

/** Which chip answers directly. `checking` until the earbuds said so, `null` when they did not. */
export function useAgentSide(yfy: YfySession | null) {
  const [side, setSide] = useState<DumpSide | "checking" | null>("checking");
  const [attempt, setAttempt] = useState(0);
  const race = yfy?.race;
  useEffect(() => {
    let stopped = false;
    setSide("checking");
    if (!race) return;
    void (async () => {
      let found: DumpSide | null = null;
      for (let i = 0; !found && i < 3; i++) {
        if (i > 0) await new Promise((r) => setTimeout(r, 250));
        if (stopped) return;
        found = await race.getAudioChannel(1500).catch(() => null);
      }
      if (!stopped) setSide(found);
    })();
    return () => {
      stopped = true;
    };
  }, [race, attempt]);
  return { side, retry: () => setAttempt((n) => n + 1) };
}

/** The H25 headset has one chip per cup, and the second one is read through the first. */
export function DumpSides({
  agentSide,
  plan,
  chosen,
  disabled,
  onChoose,
  onRetry,
}: {
  agentSide: DumpSide | "checking" | null;
  plan: DualCupDumpPlan;
  chosen: Record<DumpSide, boolean>;
  disabled: boolean;
  onChoose: (side: DumpSide, on: boolean) => void;
  onRetry: () => void;
}) {
  const { t } = useI18n();
  const state = (side: DumpSide) => {
    if (agentSide === "checking") return t("lab.dumpSideChecking");
    if (!agentSide) return t("lab.dumpSideUnknown");
    return t(agentSide === side ? "lab.dumpSideAgent" : "lab.dumpSideRelay");
  };
  return (
    <fieldset className="mt-4 min-w-0">
      <legend className="text-[13.5px] font-medium">{t("lab.dumpSidesTitle")}</legend>
      <p className="mt-0.5 text-[12.5px] leading-snug text-ink-3">{t("lab.dumpSidesDesc")}</p>
      <div className="mt-2.5 grid gap-2 sm:grid-cols-2">
        {(["left", "right"] as const).map((side) => (
          <Choice
            key={side}
            type="checkbox"
            checked={chosen[side]}
            disabled={disabled}
            title={targetLabel(side, t)}
            onChange={(on) => onChoose(side, on)}
          >
            {state(side)}
          </Choice>
        ))}
      </div>
      {agentSide !== "checking" && !plan.ok && (
        <Problem>
          <span className="flex-1">
            {plan.reason === "missing-partner"
              ? t("lab.dumpSideNotLinked", { side: targetLabel(plan.missingSide, t) })
              : t(plan.reason === "no-selection" ? "lab.dumpSelectAtLeastOne" : "lab.dumpSideUnresolved")}
          </span>
          {plan.reason === "unknown-side" && (
            <Button size="sm" onClick={onRetry}>
              {t("lab.dumpRetrySide")}
            </Button>
          )}
        </Problem>
      )}
    </fieldset>
  );
}

function Problem({ children }: { children: ReactNode }) {
  return (
    <div className="notice notice-warn mt-3 flex-wrap" role="status">
      <TriangleAlert size={15} className="mt-0.5 flex-none" />
      {children}
    </div>
  );
}
