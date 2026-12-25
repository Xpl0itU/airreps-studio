import { ArrowLeftRight, Bluetooth, Cable, TriangleAlert } from "lucide-react";
import type { ReactNode } from "react";
import { Button, ToggleRow } from "../components/ui";
import { useI18n } from "../i18n";
import { isRofsOnlyFotaPackage } from "../lib/fota";
import { INFO_FIRMWARE_ADVISORIES } from "../lib/models";
import { checkWebBluetoothSupport, checkWebSerialSupport } from "../lib/transport";
import { useSession } from "../session";
import { TESTER_ISSUE_URL } from "./builds";
import { resetsText } from "./compatible";
import { longDate } from "./dates";
import { FirmwareAdvisories } from "./FirmwareAdvisories";
import { SidesWarning } from "./OwnFilePage";
import { CUT_OFF, MAY_NOT_START } from "./pausedUpdate";
import type { HrChannelKind } from "./useHrChannel";
import type { HrFlasher } from "./useHrFlasher";
import type { HuilianFlasher } from "./useHuilianFlasher";
import type { TbFlasher } from "./useTbFlasher";

function Warning({ title, children }: { title?: string; children: ReactNode }) {
  return (
    <div className="notice notice-warn text-[13px]">
      <TriangleAlert size={16} aria-hidden className="mt-0.5 flex-none" />
      <div className="min-w-0 flex-1 leading-relaxed">
        {title && <div className="mb-0.5 text-[14px] font-medium text-ink">{title}</div>}
        {children}
      </div>
    </div>
  );
}

/** Typing the model's own code is the only way past "Studio cannot tell". */
function TypedCode({
  prompt,
  label,
  value,
  disabled,
  onChange,
}: {
  prompt: string;
  label: string;
  value: string;
  disabled: boolean;
  onChange: (text: string) => void;
}) {
  return (
    <label className="mt-2.5 block font-medium">
      {prompt}
      <input
        className="input mt-1.5 max-w-[260px] font-mono uppercase"
        value={value}
        spellCheck={false}
        autoComplete="off"
        aria-label={label}
        disabled={disabled}
        onChange={(e) => onChange(e.target.value)}
      />
    </label>
  );
}

export function TbExtras({ tb }: { tb: TbFlasher }) {
  const { t } = useI18n();
  const limits = tb.entry?.advisories?.filter((a) => !INFO_FIRMWARE_ADVISORIES.has(a)) ?? [];
  const { session } = useSession();
  const resets = session && resetsText(session);
  const { recovery } = tb;
  return (
    <>
      {limits.length > 0 && (
        <Warning title={t("firmware.advisoryBeforeFlash")}>
          <FirmwareAdvisories advisories={limits} inNotice className="mt-1" />
        </Warning>
      )}
      {resets && tb.pkg && !isRofsOnlyFotaPackage(tb.pkg) && (
        <p className="px-1 text-[13px] leading-relaxed text-ink-3">{t(resets)}</p>
      )}
      {tb.testerChange && (
        <Warning>
          {t("firmware.testerVersionChange", tb.testerChange)}{" "}
          <a href={TESTER_ISSUE_URL} target="_blank" rel="noreferrer" className="text-teal hover:underline">
            {t("firmware.testerVersionChangeLink")}
          </a>
        </Warning>
      )}
      {recovery && (
        <Warning title={t("firmware.recoveryTitle")}>
          {t("firmware.recoveryBody", {
            project: recovery.project,
            model: recovery.model ? ` (${recovery.model})` : "",
          })}
          <TypedCode
            prompt={t("firmware.recoveryPrompt", { project: recovery.project })}
            label={t("firmware.recoveryInputLabel")}
            value={recovery.text}
            disabled={tb.flasher.loading !== null}
            onChange={recovery.setText}
          />
        </Warning>
      )}
    </>
  );
}

/** HR earbuds take firmware over a second connection, which the browser only opens on a tap. */
export function HrConnection({ hr }: { hr: HrFlasher }) {
  const { t } = useI18n();
  const { isMacOs } = useSession();
  const { channel } = hr;
  const busy = channel.opening !== null;
  const open = (kind: HrChannelKind, text: string, primary: boolean) => (
    <Button
      variant={primary ? "primary" : "secondary"}
      icon={kind === "bridge" ? Cable : Bluetooth}
      loading={channel.opening === kind}
      disabled={busy && channel.opening !== kind}
      onClick={() => void channel.open(kind)}
    >
      {text}
    </Button>
  );
  const serial = checkWebSerialSupport().supported;
  return (
    <section className="card grid gap-3 p-4 sm:p-6">
      <div>
        <h2 className="text-[15px] leading-tight font-medium">{t("fw.hr.connectTitle")}</h2>
        <p className="mt-1 text-[13px] leading-relaxed text-ink-2">{t("fw.hr.connectBody")}</p>
      </div>
      <div className="flex flex-wrap gap-2.5">
        {hr.isDemo ? (
          open("demo", t("fw.hr.connect"), true)
        ) : (
          <>
            {serial && open("spp", t("fw.hr.connect"), true)}
            {checkWebBluetoothSupport().supported && open("ble", t("fw.hr.connectBle"), !serial)}
            {isMacOs && open("bridge", t("fw.hr.connectBridge"), false)}
          </>
        )}
      </div>
      {channel.problem && (
        <div className="notice notice-bad text-[13px]" role="alert">
          <TriangleAlert size={16} aria-hidden className="mt-0.5 flex-none" />
          <span className="whitespace-pre-line">{channel.problem}</span>
        </div>
      )}
    </section>
  );
}

/** Nothing in the earbuds tells a left file from a right one, so the owner sees where each goes. */
function WhichSide({ slots }: { slots: HrFlasher["slots"] }) {
  const { t } = useI18n();
  const { fotaLock } = useSession();
  const { left, right } = slots;
  if (slots.mode !== "dual" || !left || !right) return null;
  return (
    <section className="card grid gap-3 p-4 sm:p-6">
      <h2 className="text-[15px] leading-tight font-medium">{t("fw.sides.title")}</h2>
      <dl className="grid gap-2 text-[14px]">
        {([["common.leftEarbud", left], ["common.rightEarbud", right]] as const).map(([side, bin]) => (
          <div key={side}>
            <dt className="text-[13px] text-ink-3">{t(side)}</dt>
            <dd className="[overflow-wrap:anywhere]">{bin.file.name}</dd>
          </div>
        ))}
      </dl>
      <SidesWarning slots={slots} />
      <Button icon={ArrowLeftRight} className="justify-self-start" disabled={fotaLock} onClick={slots.swap}>
        {t("hrFota.swapLr")}
      </Button>
    </section>
  );
}

export function HrExtras({ hr }: { hr: HrFlasher }) {
  return (
    <>
      <WhichSide slots={hr.slots} />
      <BoardQuestion board={hr.board} disabled={hr.flasher.loading !== null} />
    </>
  );
}

function BoardQuestion({ board, disabled }: { board: HrFlasher["board"]; disabled: boolean }) {
  const { t } = useI18n();
  if (!board) return null;
  const { verdict } = board;
  return (
    <Warning title={t("hrFota.boardConfirmTitle")}>
      <p>
        {verdict.kind === "other-board"
          ? verdict.connectedDeviceType
            ? t("hrFota.boardOtherBoard", {
                pkgBoard: verdict.packageDeviceType ?? "",
                board: verdict.connectedDeviceType,
              })
            : t("hrFota.boardOtherBoardUnknown", { pkgBoard: verdict.packageDeviceType ?? "" })
          : verdict.kind === "unlisted"
            ? t("hrFota.boardUnlisted", { board: verdict.connectedDeviceType ?? "" })
            : t("hrFota.boardNothingKnown")}
      </p>
      <p className="mt-1">{t("hrFota.boardConfirmRisk")}</p>
      <TypedCode
        prompt={t("hrFota.boardConfirmPrompt", { token: verdict.token })}
        label={t("hrFota.boardConfirmInputLabel")}
        value={board.typed}
        disabled={disabled}
        onChange={board.type}
      />
    </Warning>
  );
}

export function HuilianExtras({ huilian }: { huilian: HuilianFlasher }) {
  const { t, locale } = useI18n();
  const { fotaLock } = useSession();
  const { tuningLost, keepTuning, versionsDiffer, preflightError, halfDone, cutOff, onlyAsked, answered } = huilian;
  return (
    <>
      {halfDone?.cutOff ? (
        <Warning title={t(CUT_OFF[halfDone.cutOff])}>
          {t(halfDone.cutOff === "both" ? "fw.second.cutOffBothBody" : "fw.second.cutOffBody", {
            name: halfDone.name,
            date: longDate(halfDone.at, locale),
          })}
        </Warning>
      ) : (
        // No note about it. With its tuning gone, the text below says it.
        cutOff && !tuningLost && <Warning title={t(CUT_OFF[cutOff])}>{t(MAY_NOT_START[cutOff])}</Warning>
      )}
      {onlyAsked && <Warning>{t("fw.huilian.onlyAsked")}</Warning>}
      <Warning title={t("fw.huilian.riskTitle")}>
        <p>{t("fw.huilian.risk")}</p>
        <p className="mt-1">{t("fw.huilian.tip")}</p>
      </Warning>
      {preflightError && <Warning>{preflightError}</Warning>}
      {versionsDiffer && <Warning>{t("huilianFota.versionMismatch")}</Warning>}
      {tuningLost === "interrupted" || tuningLost === "unsure" ? (
        <Warning title={t("fw.huilian.tuningLostTitle")}>
          {t(tuningLost === "unsure" ? "fw.huilian.tuningUnsure" : "fw.huilian.tuningLost")}
        </Warning>
      ) : tuningLost === "not-there" ? (
        <p className="px-1 text-[13px] leading-relaxed text-ink-3">{t("fw.huilian.tuningNotThere")}</p>
      ) : answered ? (
        <div className="card px-4 sm:px-6">
          <ToggleRow
            title={t("fw.huilian.keepTuning")}
            desc={t("fw.huilian.keepTuningHelp")}
            checked={keepTuning.kept}
            disabled={fotaLock}
            onChange={keepTuning.set}
          />
        </div>
      ) : null}
    </>
  );
}

export function BluetrumExtras() {
  const { t } = useI18n();
  return (
    <Warning title={t("btFota.riskTitle")}>
      <ul className="list-disc space-y-1 ps-4">
        <li>{t("btFota.riskNoRollback")}</li>
        <li>{t("btFota.riskWriteOnly")}</li>
        <li>{t("btFota.riskKeepLinked")}</li>
        <li>{t("fw.bluetrum.battery")}</li>
      </ul>
    </Warning>
  );
}
