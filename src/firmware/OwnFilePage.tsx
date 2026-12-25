import { ArrowLeftRight, FlaskConical, TriangleAlert } from "lucide-react";
import { useRef } from "react";
import { Button, Segmented } from "../components/ui";
import { useI18n } from "../i18n";
import { useSession } from "../session";
import { formatBytes } from "../util";
import { FileDrop, FileInput } from "./FileDrop";
import type { Flasher } from "./flasher";
import type { HrFlasher, HrSlot } from "./useHrFlasher";

/** One file per earbud. The names on the files do not always say which is which. */
function SideSlot({ slots, side, disabled }: { slots: HrFlasher["slots"]; side: Exclude<HrSlot, "unified">; disabled: boolean }) {
  const { t } = useI18n();
  const input = useRef<HTMLInputElement>(null);
  const bin = slots[side];
  return (
    <div className="flex items-center gap-3 rounded-xl border border-line bg-well p-3.5">
      <div className="min-w-0 flex-1">
        <div className="text-[14px] font-medium">{t(side === "left" ? "common.leftEarbud" : "common.rightEarbud")}</div>
        <div className="mt-0.5 text-[13px] [overflow-wrap:anywhere] text-ink-3">
          {bin ? `${bin.file.name} · ${formatBytes(bin.file.size)}` : t("fw.file.none")}
        </div>
      </div>
      <Button className="flex-none" disabled={disabled} onClick={() => input.current?.click()}>
        {t("common.chooseFile")}
      </Button>
      <FileInput accept=".bin,application/octet-stream" input={input} onFiles={([f]) => void slots.load(side, f)} />
    </div>
  );
}

/** Says so when the two files may lie the wrong way round. */
export function SidesWarning({ slots }: { slots: HrFlasher["slots"] }) {
  const { t } = useI18n();
  const { sides, left, right } = slots;
  // One file alone is not finished yet, but one that says the other side is wrong already.
  if (sides !== "swapped" && !(sides === "unclear" && left && right)) return null;
  return (
    <p className="flex items-start gap-2 text-[13px] leading-relaxed text-warn">
      <TriangleAlert size={15} aria-hidden className="mt-[3px] flex-none" />
      {t(sides === "swapped" ? "hrFota.swappedWarn" : "fw.sides.unclear")}
    </p>
  );
}

function LeftAndRight({ slots, disabled, onReady }: { slots: HrFlasher["slots"]; disabled: boolean; onReady: () => void }) {
  const { t } = useI18n();
  return (
    <div className="grid gap-2.5">
      <SideSlot slots={slots} side="left" disabled={disabled} />
      <SideSlot slots={slots} side="right" disabled={disabled} />
      <SidesWarning slots={slots} />
      <div className="flex flex-wrap gap-2.5">
        <Button variant="primary" disabled={disabled || !slots.left || !slots.right} onClick={onReady}>
          {t("fw.continue")}
        </Button>
        {(slots.left || slots.right) && (
          <Button variant="ghost" icon={ArrowLeftRight} disabled={disabled} onClick={slots.swap}>
            {t("hrFota.swapLr")}
          </Button>
        )}
      </div>
    </div>
  );
}

export function OwnFilePage({ flasher, hr, onReady }: { flasher: Flasher; hr: HrFlasher | null; onReady: () => void }) {
  const { t } = useI18n();
  const { fotaLock } = useSession();
  const { files, loading, problem } = flasher;
  const busy = fotaLock || loading !== null;
  const slots = files.leftAndRight ? (hr?.slots ?? null) : null;
  const twoFiles = slots?.mode === "dual";
  const kind = files.accept.split(",")[0];

  const load = async (picked: File[]) => {
    if (await flasher.loadFiles(picked)) onReady();
  };

  return (
    <section className="card grid max-w-[720px] gap-4 p-4 sm:p-6">
      {slots && (
        <Segmented
          label={t("fw.file.howMany")}
          value={slots.mode}
          disabled={busy}
          options={[
            { value: "unified", label: t("fw.file.one") },
            { value: "dual", label: t("fw.file.two") },
          ]}
          onChange={slots.setMode}
        />
      )}
      {twoFiles ? (
        <LeftAndRight slots={slots} disabled={busy} onReady={onReady} />
      ) : (
        <FileDrop
          kind={kind}
          accept={files.accept}
          multiple={files.leftAndRight}
          loading={loading !== null}
          disabled={fotaLock}
          onFiles={(picked) => void load(picked)}
        />
      )}
      {problem && (
        <div className="notice notice-bad text-[13px]" role="alert">
          <TriangleAlert size={16} aria-hidden className="mt-0.5 flex-none" />
          <span>{problem}</span>
        </div>
      )}
      {files.demo && (
        <Button
          variant="ghost"
          icon={FlaskConical}
          disabled={busy}
          onClick={async () => {
            if (await files.demo?.()) onReady();
          }}
        >
          {t("firmware.useDemoPkg")}
        </Button>
      )}
    </section>
  );
}
