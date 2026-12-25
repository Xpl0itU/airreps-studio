import { RefreshCw, TriangleAlert } from "lucide-react";
import { useEffect, type ReactNode } from "react";
import { Button, ProgressBar, Subpage } from "../components/ui";
import { useI18n } from "../i18n";
import { COMMUNITY_FIRMWARES, type CommunityFirmwareEntry } from "../lib/models";
import { useSession } from "../session";
import { cx } from "../util";
import { buildLabel } from "./builds";
import { CheckList } from "./CheckList";
import { FileFacts } from "./FileFacts";
import type { Confirmation, Flasher } from "./flasher";
import type { Flashers } from "./flashers";
import { BluetrumExtras, HrConnection, HrExtras, HuilianExtras, TbExtras } from "./ReadyExtras";

function ConfirmBox({ confirmation: c }: { confirmation: Confirmation }) {
  return (
    <label
      className={cx(
        "flex cursor-pointer items-start gap-3 rounded-2xl border bg-well px-4 py-3.5 text-[14px] leading-relaxed text-ink-2",
        c.tester ? "border-[#f6d48f]/35" : "border-line",
        c.disabled && "opacity-60",
      )}
    >
      <input
        type="checkbox"
        className="mt-0.5 size-5 flex-none accent-[#ec645d]"
        checked={c.checked}
        disabled={c.disabled}
        onChange={(e) => c.onChange(e.target.checked)}
      />
      <span>{c.text}</span>
    </label>
  );
}

function Loading({ flasher }: { flasher: Flasher }) {
  const { t } = useI18n();
  const percent = flasher.loading?.percent ?? null;
  return (
    <section className="card grid gap-3 p-4 sm:p-6" role="status">
      <p className="text-[14px] text-ink-2">{t("fw.ready.loading")}</p>
      <ProgressBar percent={percent ?? 8} label={t("fw.ready.loading")} animated />
    </section>
  );
}

function Problem({ text, onRetry, onBack }: { text: string; onRetry: () => void; onBack: () => void }) {
  const { t } = useI18n();
  return (
    <section className="grid gap-3" role="alert">
      <div className="notice notice-bad text-[14px]">
        <TriangleAlert size={16} aria-hidden className="mt-0.5 flex-none" />
        <span>{text}</span>
      </div>
      <div className="flex flex-wrap gap-2.5">
        <Button variant="primary" onClick={onRetry}>
          {t("fw.fail.again")}
        </Button>
        <Button onClick={onBack}>{t("fw.ready.otherVersion")}</Button>
      </div>
    </section>
  );
}

const nameOf = (flasher: Flasher): string => {
  const { chosen, loading } = flasher;
  const build = COMMUNITY_FIRMWARES.find((b) => b.id === loading?.entryId);
  return chosen?.name ?? (build ? buildLabel(build) : "");
};

/** One screen between choosing a version and installing it. */
export function GetReadyPage({
  flashers,
  onRetry,
  onChoose,
  onBack,
}: {
  flashers: Flashers;
  /** Download the same version again. */
  onRetry: () => void;
  onChoose: (build: CommunityFirmwareEntry) => void;
  onBack: () => void;
}) {
  const { t } = useI18n();
  const { current: flasher } = flashers;
  // Nothing chosen: after a reload, or when the file did not fit the earbuds that came back.
  const nothing = !flasher || (!flasher.chosen && !flasher.loading && !flasher.problem);
  useEffect(() => {
    if (nothing) onBack();
  }, [nothing, onBack]);
  if (nothing) return null;
  const name = nameOf(flasher);
  return (
    <Subpage
      // The same words from start to end: a new title would take the focus away from a field.
      title={name ? t("fw.ready.title", { name }) : t("fw.ready.titleFile")}
      onBack={onBack}
    >
      {flasher.loading ? (
        <Loading flasher={flasher} />
      ) : flasher.chosen && !flasher.problem ? (
        <Ready flasher={flasher} flashers={flashers} onChoose={onChoose} onBack={onBack} />
      ) : (
        <Problem text={flasher.problem ?? ""} onRetry={onRetry} onBack={onBack} />
      )}
    </Subpage>
  );
}

function Ready({
  flasher,
  flashers,
  onChoose,
  onBack,
}: {
  flasher: Flasher;
  flashers: Flashers;
  onChoose: (build: CommunityFirmwareEntry) => void;
  onBack: () => void;
}) {
  const { t } = useI18n();
  const { fotaLock } = useSession();
  const { tb, hr, huilian } = flashers;
  const failed = flasher.checks.filter((c) => c.state === "failed");
  const waiting = flasher.checks.some((c) => c.state === "waiting");
  const wrongFile = failed.some((c) => c.id === "model" || c.id === "file" || c.id === "tester");
  const needsChannel = flasher.family === "hr" && hr !== null && !hr.channelReady && !hr.fotaUnconfirmed;
  const askNow = flasher.checks.some((c) => c.onDemand);
  const canRecheck = (failed.length > 0 || askNow || flasher.rechecking) && flasher.recheck !== null;
  const unticked = flasher.confirmations.some((c) => !c.checked);

  let extras: ReactNode = null;
  if (flasher.family === "yfy") extras = <TbExtras tb={tb} />;
  else if (flasher.family === "hr" && hr) extras = <HrExtras hr={hr} />;
  else if (flasher.family === "huilian") extras = <HuilianExtras huilian={huilian} />;
  else if (flasher.family === "bluetrum") extras = <BluetrumExtras />;

  return (
    <div className="grid max-w-[720px] gap-3 sm:gap-4">
      {needsChannel && <HrConnection hr={hr} />}
      <CheckList checks={flasher.checks} checking={flasher.rechecking} onChoose={onChoose} />
      {extras}
      <FileFacts flasher={flasher} flashers={flashers} />
      <div className="grid gap-2.5">
        {flasher.confirmations.map((c) => (
          <ConfirmBox key={c.id} confirmation={c} />
        ))}
      </div>
      <div className="flex flex-wrap gap-2.5">
        {wrongFile && (
          <Button variant="primary" size="lg" className="w-full sm:w-auto sm:min-w-[260px]" onClick={onBack}>
            {t("fw.ready.otherVersion")}
          </Button>
        )}
        {canRecheck ? (
          <Button
            variant={wrongFile ? "secondary" : "primary"}
            size="lg"
            icon={RefreshCw}
            className="w-full sm:w-auto sm:min-w-[260px]"
            loading={flasher.rechecking}
            disabled={fotaLock}
            onClick={() => flasher.recheck?.()}
          >
            {t(flasher.rechecking ? "common.checking" : askNow ? "fw.ready.checkNow" : "fw.ready.checkAgain")}
          </Button>
        ) : (
          <Button
            variant={wrongFile ? "secondary" : "primary"}
            size="lg"
            className="w-full sm:w-auto sm:min-w-[260px]"
            disabled={!flasher.canInstall}
            onClick={() => void flasher.install()}
          >
            {t("fw.ready.install")}
          </Button>
        )}
      </div>
      {!canRecheck && !flasher.canInstall && !fotaLock && (
        <p className="text-[13px] leading-relaxed text-ink-3">
          {t(needsChannel ? "fw.ready.openFirst" : waiting ? "fw.ready.waiting" : unticked ? "fw.ready.tickFirst" : "fw.ready.fixFirst")}
        </p>
      )}
    </div>
  );
}
