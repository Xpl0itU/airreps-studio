import {
  ChevronDown,
  CircleCheck,
  CircleHelp,
  CircleX,
  Lock,
  ScanSearch,
  TriangleAlert,
  Undo2,
  Wrench,
} from "lucide-react";
import type { ReactNode } from "react";
import { useKeepFocus } from "../controls/keepFocus";
import { describeSession } from "../deviceView";
import {
  identityCheckStarted,
  rememberIdentityCheck,
  useIdentityCheck,
} from "../identityCheckStore";
import { useI18n, type I18nContextValue, type MessageKey } from "../i18n";
import {
  IDENTITY_RECORDS,
  IdentityCheckStoppedError,
  appleModeIsOnlyFault,
  canEnableAppleMode,
  identityRules,
  isIdentityRecordOptional,
  isIdentityRecordTooLong,
  isIdentityRecordTooShort,
  runIphoneIdentityCheck,
  summarizeIdentityResult,
  type AppleModeRepairEligibility,
  type BudIdentity,
  type IdentityRecordId,
  type IdentityRecordResult,
  type IdentityRules,
  type IphoneIdentityResult,
} from "../lib/iphoneIdentity";
import { YFY_NVKEY } from "../lib/yfy";
import { ReportThisButton } from "../report/ReportButtons";
import { asYfy, useSession, type Session, type YfySession } from "../session";
import { useTechNames } from "../techNames";
import { cx, hex16 } from "../util";
import { Button, Card, type IconType } from "./ui";
import { useAppleModeRepair, type AppleModeOutcome } from "./useAppleModeRepair";

const RECORD_LABEL: Record<IdentityRecordId, MessageKey> = {
  mode: "identity.check.rec.mode",
  serial: "identity.check.rec.serial",
  serialLeft: "identity.check.rec.serialLeft",
  serialRight: "identity.check.rec.serialRight",
  model: "identity.check.rec.model",
  maker: "identity.check.rec.maker",
  build: "identity.check.rec.build",
  extra: "identity.check.rec.extra",
};

const byteHex = (n: number) => n.toString(16).toUpperCase().padStart(2, "0");

/** One bud's answer for one record. Serial and build-number values are never available here. */
function RecordCell({
  record,
  bud,
  rules,
  empty,
}: {
  record: IdentityRecordResult | undefined;
  bud: BudIdentity | null;
  rules: IdentityRules;
  /** What to say when this bud was not reached. */
  empty: string;
}) {
  const { t } = useI18n();
  const techNames = useTechNames();
  if (!record || !bud) {
    return (
      <span className="text-ink-3" title={empty}>
        <span aria-hidden>—</span>
        <span className="sr-only">{empty}</span>
      </span>
    );
  }
  // A record this firmware replaces with a default is worth showing, but stops nothing.
  const optional = isIdentityRecordOptional(record.id, rules);
  let Icon: IconType = CircleCheck;
  let tone = "text-ok";
  let text: string;
  if (record.state === "missing") {
    Icon = optional ? TriangleAlert : CircleX;
    tone = optional ? "text-warn" : "text-bad";
    text = t("identity.check.cellMissing");
  } else if (record.state === "unreadable") {
    Icon = CircleHelp;
    tone = "text-ink-3";
    text = t("identity.check.cellUnread");
  } else if (isIdentityRecordTooLong(record, rules)) {
    Icon = optional ? TriangleAlert : CircleX;
    tone = optional ? "text-warn" : "text-bad";
    text = t("identity.check.cellTooLong", {
      n: record.length ?? 0,
      max: rules.maxLength[record.id],
    });
  } else if (isIdentityRecordTooShort(record, rules)) {
    Icon = TriangleAlert;
    tone = "text-warn";
    text = t("identity.check.cellTooShort", { n: record.filled ?? 0, min: rules.fullLength[record.id] ?? 0 });
  } else if (record.id === "mode" && bud.mode !== null) {
    const off = bud.mode === 0;
    if (off) {
      Icon = TriangleAlert;
      tone = "text-warn";
    }
    text = t(off ? "identity.check.cellModeOff" : "identity.check.cellModeOn");
    if (techNames) text += ` · ${byteHex(bud.mode)}`;
  } else if (record.id === "model" && bud.model) {
    text = bud.model;
  } else {
    // Presence and size are all that is known about this record: its bytes were not kept.
    text = t("identity.check.cellBytes", { n: record.length ?? 0 });
  }
  return (
    <span className="inline-flex items-center gap-1.5 whitespace-nowrap">
      <Icon size={14} className={cx("flex-none", tone)} />
      {record.state === "present" && (
        <span className="sr-only">{t("identity.check.cellStored")}</span>
      )}
      <span
        className={cx(
          "text-[13px]",
          record.state === "present"
            ? "text-ink"
            : record.state === "missing" && !optional
              ? "text-[#ff9194]"
              : "text-ink-3",
        )}
      >
        {text}
      </span>
    </span>
  );
}

function ReportResult({ result, variant }: { result: IphoneIdentityResult; variant: "button" | "link" }) {
  return (
    <ReportThisButton
      source="identity-check"
      category="other"
      message={summarizeIdentityResult(result)}
      variant={variant}
    />
  );
}

function Verdict({
  result,
  rules,
  project,
  repairEligibility,
  repairing,
  repairDone,
  repairDisabled,
  onEnableAppleMode,
}: {
  result: IphoneIdentityResult;
  rules: IdentityRules;
  project: string | null;
  repairEligibility: AppleModeRepairEligibility;
  repairing: boolean;
  repairDone: boolean;
  repairDisabled: boolean;
  onEnableAppleMode: () => void;
}) {
  const { t } = useI18n();
  const techNames = useTechNames();
  const partnerChecked = result.partnerStatus === "checked";
  const buds: Array<[string, BudIdentity | null]> = [
    [t("identity.check.colConnected"), result.connected],
    [t("identity.check.colPartner"), result.partner],
  ];
  const recordName = (key: number, withNumber = techNames) => {
    const id = IDENTITY_RECORDS.find((r) => r.key === key)!.id;
    return withNumber ? `${t(RECORD_LABEL[id])} (${hex16(key)})` : t(RECORD_LABEL[id]);
  };

  // What was found, per bud. Record names only: there are no values to show.
  const findings: string[] = [];
  let unread = 0;
  for (const [label, bud] of buds) {
    if (!bud) continue;
    unread += bud.unreadable.length;
    if (bud.missing.length) {
      findings.push(
        t("identity.check.budMissing", {
          bud: label,
          list: bud.missing.map((key) => recordName(key)).join(t("common.listSep")),
        }),
      );
    }
    if (bud.tooLong.length) {
      findings.push(
        t("identity.check.budTooLong", {
          bud: label,
          list: bud.tooLong.map((key) => recordName(key)).join(t("common.listSep")),
        }),
      );
    }
    if (bud.tooShort.length) {
      findings.push(
        t("identity.check.budTooShort", {
          bud: label,
          // The way to fix it starts with this number.
          list: bud.tooShort.map((key) => recordName(key, true)).join(t("common.listSep")),
        }),
      );
    }
    if (bud.mode === 0) findings.push(t("identity.check.budModeOff", { bud: label }));
  }

  const report = (variant: "button" | "link") => <ReportResult result={result} variant={variant} />;

  if (result.verdict === "ok") {
    if (hasShortText(result)) {
      return (
        <div className="notice notice-warn">
          <TriangleAlert size={17} className="mt-0.5 flex-none" />
          <div className="min-w-0">
            <div className="font-medium text-[#f6d48f]">{t("identity.check.tooShortTitle")}</div>
            <ul className="mt-1.5 grid gap-1 text-ink">
              {findings.map((line) => (
                <li key={line}>{line}</li>
              ))}
            </ul>
            <div className="mt-2 opacity-85">{t("identity.check.tooShortBody")}</div>
            {!partnerChecked && (
              <div className="mt-1.5 opacity-85">{t("identity.check.partnerNotChecked")}</div>
            )}
            <div className="mt-2 opacity-85">
              {t("identity.check.tooShortFix", {
                tool: t("lab.nvkeyTitle"),
                fill: t("lab.identityFill"),
                both: t("lab.relayPartner"),
                write: t("common.write"),
              })}
            </div>
            <div className="mt-3">{report("button")}</div>
          </div>
        </div>
      );
    }
    if (repairDone) {
      return (
        <div className="notice notice-ok">
          <CircleCheck size={17} className="mt-0.5 flex-none" />
          <div>
            <div className="font-medium">{t("identity.check.enableAppleModeDoneTitle")}</div>
            <div className="mt-0.5 opacity-85">
              {t(project === "S505" ? "identity.check.enableAppleModeDoneS505" : "identity.check.enableAppleModeDoneBody")}
            </div>
            <div className="mt-2 flex flex-wrap items-center gap-x-2 gap-y-1 text-[12.5px] opacity-85">
              <span>{t("identity.check.okStill")}</span>
              {report("link")}
            </div>
          </div>
        </div>
      );
    }
    // Only possible on firmware that sends a default for the records listed here.
    if (buds.some(([, bud]) => bud && bud.missing.length + bud.tooLong.length + bud.unreadable.length)) {
      return (
        <div className="notice notice-info">
          <CircleCheck size={17} className="mt-0.5 flex-none" />
          <div className="min-w-0">
            <div className="font-medium">{t("identity.check.okGapsTitle")}</div>
            <div className="mt-0.5 opacity-85">{t("identity.check.okGapsBody")}</div>
            {findings.length > 0 && (
              <ul className="mt-1.5 grid gap-1 text-ink">
                {findings.map((line) => (
                  <li key={line}>{line}</li>
                ))}
              </ul>
            )}
            {!partnerChecked && (
              <div className="mt-1.5 opacity-85">{t("identity.check.partnerNotChecked")}</div>
            )}
            <div className="mt-1.5 opacity-85">{t("identity.check.okSteps")}</div>
            <div className="mt-2 flex flex-wrap items-center gap-x-2 gap-y-1 text-[12.5px] opacity-85">
              <span>{t("identity.check.okStill")}</span>
              {report("link")}
            </div>
          </div>
        </div>
      );
    }
    return partnerChecked ? (
      <div className="notice notice-ok">
        <CircleCheck size={17} className="mt-0.5 flex-none" />
        <div>
          <div className="font-medium">{t("identity.check.okTitle")}</div>
          <div className="mt-0.5 opacity-85">{t("identity.check.okBody")}</div>
          <div className="mt-1.5 opacity-85">{t("identity.check.okSteps")}</div>
          <div className="mt-2 flex flex-wrap items-center gap-x-2 gap-y-1 text-[12.5px] opacity-85">
            <span>{t("identity.check.okStill")}</span>
            {report("link")}
          </div>
        </div>
      </div>
    ) : (
      <div className="notice notice-info">
        <CircleCheck size={17} className="mt-0.5 flex-none" />
        <div>
          <div className="font-medium">{t("identity.check.okOneTitle")}</div>
          <div className="mt-0.5 opacity-85">{t("identity.check.okOneBody")}</div>
        </div>
      </div>
    );
  }

  if (result.verdict === "inconclusive") {
    return (
      <div className="notice notice-info">
        <CircleHelp size={17} className="mt-0.5 flex-none" />
        <div>
          <div className="font-medium">{t("identity.check.inconclusiveTitle")}</div>
          <div className="mt-0.5 opacity-85">
            {t("identity.check.inconclusiveBody", { count: unread })}
          </div>
          {!partnerChecked && (
            <div className="mt-1.5 opacity-85">{t("identity.check.partnerNotChecked")}</div>
          )}
          <div className="mt-2 flex flex-wrap items-center gap-x-2 gap-y-1 text-[12.5px] opacity-85">
            <span>{t("identity.check.inconclusiveStill")}</span>
            {report("link")}
          </div>
        </div>
      </div>
    );
  }

  const missing = result.verdict === "missing";
  const tooLong = result.verdict === "too-long";
  // Only the main serial can be rewritten in Studio.
  const canRewriteSerial =
    tooLong &&
    [result.connected, result.partner].every(
      (b) =>
        !b ||
        b.records.every(
          (r) =>
            r.key === YFY_NVKEY.SERIAL_MAIN ||
            isIdentityRecordOptional(r.id, rules) ||
            !b.tooLong.includes(r.key),
        ),
    );
  const canRepair = repairEligibility.ok;
  const blockedBy =
    !repairEligibility.ok && appleModeIsOnlyFault(result, rules) ? repairEligibility.reason : null;
  const needsUltra = blockedBy === "not-ultra";
  // Records that gave no answer are read again the same way: with both earbuds out of the case.
  const needsPartner =
    blockedBy === "partner-unreachable" ||
    (result.verdict === "mode-off" && !canRepair && !needsUltra);
  return (
    <div className="notice notice-warn">
      <TriangleAlert size={17} className="mt-0.5 flex-none" />
      <div className="min-w-0">
        <div className="font-medium text-[#f6d48f]">
          {t(
            missing
              ? "identity.check.missingTitle"
              : tooLong
                ? "identity.check.tooLongTitle"
                : "identity.check.modeOffTitle",
          )}
        </div>
        <ul className="mt-1.5 grid gap-1 text-ink">
          {findings.map((line) => (
            <li key={line}>{line}</li>
          ))}
        </ul>
        <div className="mt-2 opacity-85">
          {t(
            (!missing && !tooLong) || rules.needed.size === 1
              ? "identity.check.modeOffBody"
              : rules.needed.size < rules.records.length
                ? "identity.check.neededBody"
                : missing
                  ? "identity.check.missingBody"
                  : "identity.check.tooLongBody",
          )}
        </div>
        {!partnerChecked && (
          <div className="mt-1.5 opacity-85">{t("identity.check.partnerNotChecked")}</div>
        )}
        <div className="mt-2 opacity-85">
          {canRepair
            ? t("identity.check.enableAppleModeHint")
            : canRewriteSerial
              ? t("identity.check.tooLongFix")
            : needsUltra
              ? t("identity.check.enableAppleModeNeedsUltra", {
                  // v1.7.0 can do it too; this is the one the Firmware page recommends.
                  firmware: project === "S705" ? "ULTRA v1.8.0" : "ULTRA",
                })
              : needsPartner
                ? t("identity.check.enableAppleModeNeedsPartner")
                : t("identity.check.noRepair")}
        </div>
        <div className="mt-3 flex flex-wrap items-center gap-2">
          {canRepair && (
            <Button
              size="sm"
              variant="primary"
              icon={Wrench}
              loading={repairing}
              disabled={repairDisabled}
              onClick={onEnableAppleMode}
            >
              {t(
                repairing
                  ? "identity.check.enablingAppleMode"
                  : "identity.check.enableAppleModeBtn",
              )}
            </Button>
          )}
          {report("button")}
        </div>
      </div>
    </div>
  );
}

/**
 * How switching Apple mode on or back off ended. That it is on for both is told by the verdict.
 * With one earbud changed this takes the place of the verdict, so that one box says it all.
 */
export function RepairNotice({
  outcome,
  running,
  disabled,
  canSwitchOn,
  onSwitchOn,
  onUndo,
  report,
}: {
  outcome: AppleModeOutcome;
  running: "on" | "undo" | null;
  disabled: boolean;
  /** Both earbuds were seen, and the other one can be switched on as well. */
  canSwitchOn: boolean;
  onSwitchOn: () => void;
  onUndo: () => void;
  report?: ReactNode;
}) {
  const { t } = useI18n();
  if (outcome.kind === "on") return null;
  if (outcome.kind === "undone") {
    return (
      <div className="notice notice-ok mb-4" role="status">
        <CircleCheck size={17} className="mt-0.5 flex-none" />
        <div>{t("identity.repair.undone")}</div>
      </div>
    );
  }
  if (outcome.kind === "unconfirmed") {
    return (
      <div className="notice notice-info mb-4" role="alert">
        <CircleHelp size={17} className="mt-0.5 flex-none" />
        <div>{t("identity.repair.unconfirmed")}</div>
      </div>
    );
  }
  if (outcome.kind === "failed") {
    return (
      <div className="notice notice-bad mb-4" role="alert">
        <TriangleAlert size={17} className="mt-0.5 flex-none" />
        <div className="min-w-0">
          <div className="font-medium">{t("identity.check.enableAppleModeFailed")}</div>
          <div className="mt-0.5 opacity-85">{outcome.reason}</div>
        </div>
      </div>
    );
  }
  const { sure, reason } = outcome;
  return (
    <div className="notice notice-warn mb-4" role="alert">
      <TriangleAlert size={17} className="mt-0.5 flex-none" />
      <div className="min-w-0">
        <div className="font-medium text-[#f6d48f]">
          {t(sure ? "identity.repair.halfTitle" : "identity.repair.maybeTitle")}
        </div>
        <div className="mt-1.5 text-ink">
          {reason || t(sure ? "identity.repair.halfBody" : "identity.repair.maybeBody")}
        </div>
        {sure && !reason && !canSwitchOn && (
          <div className="mt-2 opacity-85">{t("identity.check.enableAppleModeNeedsPartner")}</div>
        )}
        <div className="mt-2 opacity-85">{t("identity.repair.halfUndo")}</div>
        <div className="mt-3 flex flex-wrap items-center gap-2">
          {canSwitchOn && (
            <Button
              size="sm"
              variant="primary"
              icon={Wrench}
              loading={running === "on"}
              disabled={disabled}
              onClick={onSwitchOn}
            >
              {t(running === "on" ? "identity.check.enablingAppleMode" : "identity.repair.halfSwitchOn")}
            </Button>
          )}
          <Button size="sm" icon={Undo2} loading={running === "undo"} disabled={disabled} onClick={onUndo}>
            {t("common.undo")}
          </Button>
          {report}
        </div>
      </div>
    </div>
  );
}

/**
 * iPhone says "Unknown"? For Pro 3 V7 TB (S865), Pro 2 V5.3 TB (S705) and Pro 2 V5.2 TB (S505):
 * reads whether the records iOS depends on are stored on each bud and whether Apple mode is on, and
 * offers a guarded one-click `0xFB00 = 0x01` repair when only Apple mode is off (S865 and S705: on
 * ULTRA). Rendered only for models the finding is verified on (see `iphoneIdentityCheckApplies`).
 */
export function IPhoneIdentityCard({
  session,
  project,
  partnerFirmwareVersion,
}: {
  session: YfySession;
  project?: string | null;
  partnerFirmwareVersion?: string | null;
}) {
  const { act, pending, fotaLock, isFotaLocked, patchInfo } = useSession();
  const { t } = useI18n();
  const techNames = useTechNames();
  const result = useIdentityCheck(session.id);
  // Every button here goes away or switches off once it was pressed.
  useKeepFocus(".subpage");

  const resolvedProject = project ?? describeSession(session).model?.yfyProject ?? null;
  const rules = identityRules(resolvedProject, session.info.firmwareVersion);
  const repairEligibility = canEnableAppleMode({
    project: resolvedProject,
    firmwareVersion: session.info.firmwareVersion,
    partnerFirmwareVersion,
    result,
  });

  const remember = (id: number, checked: IphoneIdentityResult) => {
    rememberIdentityCheck(id, checked);
    const mode = checked.connected.records.find((r) => r.id === "mode");
    // Keeps the hint on the other pages in step with what was just read.
    if (id === session.id && mode && mode.state !== "unreadable") {
      patchInfo({ appleModeOff: !checked.connected.mode });
    }
  };

  const { running, outcome, switchOn, undo, forget } = useAppleModeRepair({
    session,
    project: resolvedProject,
    partnerFirmwareVersion,
    onChecked: remember,
  });
  const busy = running !== null || !!pending.identityCheck || fotaLock;
  // Which earbud has it on is then the whole story, unless something else is wrong as well.
  const onlyHalf =
    outcome?.kind === "half" &&
    !!result &&
    (appleModeIsOnlyFault(result, rules) || !["missing", "too-long"].includes(result.verdict));

  const run = async () => {
    forget(null);
    const out = await act(
      "identityCheck",
      async (s) => {
        // The Firmware tab will not start an update until this is called.
        const finished = identityCheckStarted();
        try {
          // `act` checks the firmware lock once. This is a sweep of up to sixteen reads,
          // so it asks again before each one and stops if an update has started.
          const result = await runIphoneIdentityCheck(asYfy(s).race, {
            rules,
            shouldStop: isFotaLocked,
          });
          return { id: s.id, result };
        } catch (e) {
          // Stopped for a firmware update: nothing to report, the last result stays.
          if (e instanceof IdentityCheckStoppedError) return null;
          throw e;
        } finally {
          finished();
        }
      },
      { errorTitle: t("identity.check.failed") },
    );
    if (out) {
      remember(out.id, out.result);
      forget(out.result);
    }
  };

  return (
    <>
      <Card>
        {!result && (
          <p className="mb-4 text-[14.5px] leading-relaxed text-ink-2">{t("identity.check.intro")}</p>
        )}
        {result && !onlyHalf && (
          <div className="mb-4" role="status">
            <Verdict
              result={result}
              rules={rules}
              project={resolvedProject}
              repairEligibility={repairEligibility}
              repairing={running === "on"}
              repairDone={outcome?.kind === "on"}
              repairDisabled={busy}
              onEnableAppleMode={() => void switchOn()}
            />
          </div>
        )}
        {outcome && (
          <RepairNotice
            outcome={outcome}
            running={running}
            disabled={busy}
            canSwitchOn={onlyHalf && repairEligibility.ok}
            onSwitchOn={() => void switchOn()}
            onUndo={() => void undo()}
            report={onlyHalf && result && <ReportResult result={result} variant="link" />}
          />
        )}
        <div className="flex flex-wrap items-center gap-x-4 gap-y-2.5">
          <Button
            variant={result ? "secondary" : "primary"}
            className="max-sm:w-full"
            icon={ScanSearch}
            loading={pending.identityCheck}
            disabled={busy}
            onClick={() => void run()}
          >
            {t(result ? "common.checkAgain" : "identity.check.run")}
          </Button>
          <span className="text-[13px] text-ink-3 max-sm:order-first">{t("identity.check.hint")}</span>
        </div>
      </Card>

      {result && (
        <details className="card group">
          <summary className="flex min-h-14 cursor-pointer list-none items-center gap-3 px-4 py-3 text-[15px] font-medium sm:px-5 [&::-webkit-details-marker]:hidden">
            <span className="min-w-0 flex-1">{t("identity.check.details")}</span>
            <ChevronDown size={17} aria-hidden className="flex-none text-ink-3 transition-transform group-open:rotate-180" />
          </summary>
          <div className="overflow-x-auto border-t border-line">
            <table className="w-full border-collapse text-start text-[14px]">
              <thead>
                <tr className="border-b border-line text-[12.5px] text-ink-3">
                  <th scope="col" className="py-2.5 ps-4 pe-2 text-start font-medium sm:ps-5">
                    {t("identity.check.colRecord")}
                  </th>
                  <th scope="col" className="px-2 py-2.5 text-start font-medium">
                    {t("identity.check.colConnected")}
                  </th>
                  <th scope="col" className="py-2.5 ps-2 pe-4 text-start font-medium sm:pe-5">
                    {t("identity.check.colPartner")}
                  </th>
                </tr>
              </thead>
              <tbody className="divide-y divide-line">
                {rules.records.map(({ key, id }, i) => (
                  <tr key={key}>
                    <th scope="row" className="py-2.5 ps-4 pe-2 text-start font-normal text-ink-2 sm:ps-5">
                      {t(RECORD_LABEL[id])}
                      {techNames && <span className="ms-2 font-mono text-[12px] text-ink-3">{hex16(key)}</span>}
                    </th>
                    <td className="px-2 py-2.5">
                      <RecordCell
                        record={result.connected.records[i]}
                        bud={result.connected}
                        rules={rules}
                        empty={t("identity.check.cellNotReached")}
                      />
                    </td>
                    <td className="py-2.5 ps-2 pe-4 sm:pe-5">
                      <RecordCell
                        record={result.partner?.records[i]}
                        bud={result.partner ?? null}
                        rules={rules}
                        empty={t("identity.check.cellNotReached")}
                      />
                    </td>
                  </tr>
                ))}
              </tbody>
            </table>
          </div>
          <p className="flex items-start gap-2 border-t border-line px-4 py-3 text-[13px] leading-snug text-ink-3 sm:px-5">
            <Lock size={13} aria-hidden className="mt-0.5 flex-none" />
            <span>{t("identity.check.valuesHidden")}</span>
          </p>
        </details>
      )}
    </>
  );
}

/** One of the earbuds sends a text that moves the ones behind it. */
function hasShortText(result: IphoneIdentityResult): boolean {
  return [result.connected, result.partner].some((bud) => bud?.tooShort.length);
}

/** What the check found, short enough for the row that opens it. */
export function iphoneRowState(
  session: Session,
  result: IphoneIdentityResult | null,
  t: I18nContextValue["t"],
): string | undefined {
  if (result?.verdict === "ok" && hasShortText(result)) return t("identity.check.rowProblem");
  // "All fine" is about both earbuds, so not after a check that reached only one.
  if (result?.verdict === "ok") return result.partner ? t("identity.check.rowOk") : undefined;
  if (session.chipset === "yfy" && session.info.appleModeOff) return t("identity.check.modeOffTitle");
  return result && result.verdict !== "inconclusive" ? t("identity.check.rowProblem") : undefined;
}
