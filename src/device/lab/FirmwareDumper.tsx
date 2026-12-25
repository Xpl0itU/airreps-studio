import { useEffect, useId, useState } from "react";
import { Download, HardDrive, X } from "lucide-react";
import { Button, Card, Modal, ProgressBar } from "../../components/ui";
import { useI18n, type I18nContextValue } from "../../i18n";
import {
  getDumpPresetsForDevice,
  parseCustomDumpRange,
  planDualCupDump,
  type DumpPreset,
  type DumpProgress,
} from "../../lib/dumper";
import { extractProjectCode, isDualCupProject } from "../../lib/airohaProject";
import { keepScreenAwake } from "../../lib/wakeLock";
import { askBeforeLeaving } from "../../navigation";
import { useSession, type YfySession } from "../../session";
import { formatBytes } from "../../util";
import { Choice } from "./Choice";
import { CustomDumpRangeFields } from "./CustomDumpRangeFields";
import {
  CUSTOM_DUMP_PRESET_ID,
  customDumpPresetId,
  dumpPresetText,
  dumpRegionText,
  formatHexLength,
  formatHexStart,
  regionSize,
  saveBytes,
  targetLabel,
} from "./dumpFiles";
import { cancelDump, clearDump, runDump, useDumpJob, type DumpState } from "./dumpJob";
import { DumpOutcomeNotice } from "./DumpOutcomeNotice";
import { DumpSides, useAgentSide } from "./DumpSides";

/** Read-only SPI flash dumper over RACE 0x0403 (never writes). */
export function FirmwareDumper() {
  const { session } = useSession();
  const { t } = useI18n();
  const job = useDumpJob();
  const { state } = job;
  const yfy = session?.chipset === "yfy" ? session : null;

  return (
    <Card icon={HardDrive} eyebrow="RACE 0x0403 · STORAGE_READ_PAGE" title={t("lab.dumperTitle")} bodyClassName="wrap-buttons">
      <p className="text-[13.5px] leading-relaxed text-ink-2">{t("lab.dumperDesc")}</p>
      {yfy ? (
        <DumpForm key={yfy.id} yfy={yfy} state={state} />
      ) : (
        <p className="notice notice-info mt-4">{t(session ? "lab.dumperNeedsYfy" : "lab.dumperConnectFirst")}</p>
      )}
      {state.phase !== "idle" && state.phase !== "running" && (
        <DumpOutcomeNotice
          state={state}
          earlierPair={job.sessionId === session?.id ? null : job.version}
          onSave={saveBytes}
          onClose={clearDump}
        />
      )}
    </Card>
  );
}

function DumpForm({ yfy, state }: { yfy: YfySession; state: DumpState }) {
  const { toast } = useSession();
  const { t } = useI18n();
  const group = useId();
  const presets = getDumpPresetsForDevice(chipHint(yfy), yfy.info.firmwareVersion);
  const [presetId, setPresetId] = useState(presets[0].id);
  const [customStart, setCustomStart] = useState("");
  const [customLength, setCustomLength] = useState("");
  const [sides, setSides] = useState({ left: true, right: true });
  const isDualCup = isDualCupProject(
    extractProjectCode(yfy.info.fotaCompany) ?? extractProjectCode(yfy.info.firmwareVersion),
  );
  const agent = useAgentSide(isDualCup ? yfy : null);
  const plan = isDualCup
    ? planDualCupDump({
        agentSide: agent.side === "checking" ? null : agent.side,
        partnerPeer: yfy.info.peer ?? null,
        dumpLeft: sides.left,
        dumpRight: sides.right,
      })
    : null;

  const running = state.phase === "running";
  const isCustom = presetId === CUSTOM_DUMP_PRESET_ID;
  const chosen = presets.find((p) => p.id === presetId) ?? presets[0];
  const preset = isCustom ? customPreset(customStart, customLength) : chosen;
  const chips = plan ? (plan.ok ? plan.steps.length : 0) : 1;

  const start = async () => {
    if (!preset || running || (plan && !plan.ok)) return;
    const steps = plan?.ok ? plan.steps.map((s) => ({ target: s.side, peer: s.peer })) : [{ target: "single" as const }];
    const end = await runDump(yfy, preset, steps);
    if (end.phase === "done") {
      toast({ tone: "success", title: t("lab.dumpComplete"), body: t("lab.dumpCompleteBody") });
    } else if (end.phase === "idle" || end.phase === "cancelled") {
      toast({ tone: "info", title: t("lab.dumpCancelled"), body: t("lab.dumpCancelledBody") });
    }
  };

  return (
    <>
      {plan && (
        <DumpSides
          agentSide={agent.side}
          plan={plan}
          chosen={sides}
          disabled={running}
          onChoose={(side, on) => setSides((s) => ({ ...s, [side]: on }))}
          onRetry={agent.retry}
        />
      )}

      <fieldset className="mt-4 grid min-w-0 gap-2 sm:grid-cols-2">
        <legend className="mb-2.5 text-[13.5px] font-medium">{t("lab.dump.what")}</legend>
        {presets.map((p) => {
          const text = dumpPresetText(p, t);
          return (
            <Choice
              key={p.id}
              type="radio"
              name={group}
              checked={p.id === presetId}
              disabled={running}
              title={text.label}
              onChange={() => setPresetId(p.id)}
            >
              {text.description}
              <span className="mt-1 block font-mono text-[12px]">{dumpRegionText(p, t)}</span>
            </Choice>
          );
        })}
        <Choice
          type="radio"
          name={group}
          checked={isCustom}
          disabled={running}
          title={t("lab.dump.custom")}
          onChange={() => {
            setCustomStart(formatHexStart(chosen.startAddr));
            setCustomLength(formatHexLength(chosen.length));
            setPresetId(CUSTOM_DUMP_PRESET_ID);
          }}
          className="sm:col-span-2"
        >
          {t("lab.dump.customDesc")}
        </Choice>
      </fieldset>

      {isCustom && (
        <CustomDumpRangeFields
          startText={customStart}
          lengthText={customLength}
          onStartChange={setCustomStart}
          onLengthChange={setCustomLength}
          disabled={running}
        />
      )}

      {state.phase === "running" ? (
        <DumpProgressView state={state} />
      ) : (
        <Button
          variant="primary"
          icon={Download}
          className="mt-5 max-sm:w-full"
          disabled={!preset || chips === 0}
          onClick={() => void start()}
        >
          {preset && chips > 0 ? t("lab.dumpBtn", { size: regionSize(preset.length * chips) }) : t("lab.dumpBtnPlain")}
        </Button>
      )}
    </>
  );
}

function DumpProgressView({ state }: { state: Extract<DumpState, { phase: "running" }> }) {
  const { t } = useI18n();
  const { progress, target, preset } = state;
  const label = t("lab.readingRegion", { label: dumpPresetText(preset, t).label });
  return (
    <div className="mt-5" data-dump-running>
      <div className="mb-2 flex items-baseline justify-between gap-3 text-[13.5px]">
        <span className="min-w-0 text-ink-2">
          {label}
          {target !== "single" && <span className="block text-[12.5px] text-ink-3">{targetLabel(target, t)}</span>}
        </span>
        <span translate="no" className="flex-none font-mono tabular-nums">
          {progress.percent}%
        </span>
      </div>
      <ProgressBar percent={progress.percent} label={label} animated />
      <div className="mt-2 flex flex-wrap justify-between gap-x-4 gap-y-1 font-mono text-[12px] text-ink-3">
        <span translate="no">
          {formatBytes(progress.bytesRead)} / {formatBytes(progress.bytesTotal)}
        </span>
        <span>{timeLeft(progress, t)}</span>
      </div>
      <Button variant="danger" icon={X} className="mt-4 w-full" onClick={cancelDump}>
        {t("lab.cancelDump")}
      </Button>
      <LeaveGuard percent={progress.percent} />
    </div>
  );
}

/** While reading, leaving the Lab or the page asks first, and the screen stays on. */
function LeaveGuard({ percent }: { percent: number }) {
  const { t } = useI18n();
  const [leave, setLeave] = useState<(() => void) | null>(null);

  useEffect(() => askBeforeLeaving((go) => setLeave(() => go)), []);
  useEffect(() => keepScreenAwake(), []);
  useEffect(() => {
    const onBeforeUnload = (e: BeforeUnloadEvent) => {
      e.preventDefault();
      e.returnValue = "";
    };
    window.addEventListener("beforeunload", onBeforeUnload);
    return () => window.removeEventListener("beforeunload", onBeforeUnload);
  }, []);

  const stay = () => setLeave(null);
  return (
    <Modal
      open={leave !== null}
      onClose={stay}
      title={t("lab.leave.title")}
      width={460}
      footer={
        <>
          <Button
            variant="danger"
            onClick={() => {
              cancelDump();
              // Closed first: with a dialog open, Back would only close that.
              setLeave(null);
              leave?.();
            }}
          >
            {t("lab.leave.stop")}
          </Button>
          <Button variant="primary" onClick={stay} data-autofocus>
            {t("lab.leave.stay")}
          </Button>
        </>
      }
    >
      <p className="text-[14px] leading-relaxed text-ink-2">{t("lab.leave.body", { percent })}</p>
    </Modal>
  );
}

const chipHint = ({ info }: YfySession): string =>
  [info.sdkVersion, info.fotaModule, info.fotaCompany, ...info.buildInfo].filter(Boolean).join(" ");

function customPreset(start: string, length: string): DumpPreset | null {
  const range = parseCustomDumpRange(start, length);
  if (!range.ok) return null;
  const id = customDumpPresetId(range.startAddr, range.length);
  return { id, label: "Custom range", description: "", startAddr: range.startAddr, length: range.length };
}

/** Empty until the first percent is read: before that the speed is only a guess. */
function timeLeft({ percent, etaSeconds }: DumpProgress, t: I18nContextValue["t"]): string {
  if (etaSeconds === null || percent < 1) return "";
  return etaSeconds < 60 ? t("lab.etaSec", { sec: etaSeconds }) : t("lab.etaMin", { min: Math.ceil(etaSeconds / 60) });
}
