import { CircleCheck, Download, TriangleAlert, X } from "lucide-react";
import { Button } from "../../components/ui";
import { useI18n } from "../../i18n";
import { textOf } from "../../lib/say";
import { cx, formatBytes } from "../../util";
import { targetLabel } from "./dumpFiles";
import type { DumpFile, DumpState } from "./dumpJob";

type Outcome = Extract<DumpState, { phase: "done" | "cancelled" | "error" }>;

export function DumpOutcomeNotice({
  state,
  earlierPair,
  onSave,
  onClose,
}: {
  state: Outcome;
  /** Firmware version of the pair this was read from, when that connection has ended. */
  earlierPair?: string | null;
  onSave: (bytes: Uint8Array, fileName: string) => void;
  onClose: () => void;
}) {
  const { t } = useI18n();
  const done = state.phase === "done";
  const partial = done ? undefined : state.partial;
  const Icon = done ? CircleCheck : TriangleAlert;
  const tone = done ? "notice-ok" : state.phase === "error" ? "notice-bad" : "notice-warn";

  return (
    <div className={cx("notice mt-4", tone)} role="status" data-dump-outcome={state.phase}>
      <Icon size={16} className="mt-0.5 flex-none" />
      <div className="grid min-w-0 flex-1 gap-3">
        <div>
          <p className="font-medium">{headline(state, t)}</p>
          {earlierPair && <p className="mt-1 text-[12.5px] opacity-90">{t("lab.dump.earlierPair", { version: earlierPair })}</p>}
        </div>
        {partial && (
          <div data-dump-partial>
            <p className="mb-2 text-[12.5px] opacity-90">
              {t("lab.dumpPartialHint", { read: partial.pagesRead, total: partial.pagesTotal })}
            </p>
            <SavedFile file={partial.file} />
            <Button size="sm" icon={Download} className="mt-2" onClick={() => onSave(partial.file.bytes, partial.file.fileName)}>
              {t("lab.dumpSavePartial", {
                size: formatBytes(partial.file.bytes.length),
                read: partial.pagesRead,
                total: partial.pagesTotal,
              })}
            </Button>
          </div>
        )}
        {(state.files ?? []).map((file) => (
          <div key={file.fileName}>
            <SavedFile file={file} />
            <Button size="sm" icon={Download} className="mt-2" onClick={() => onSave(file.bytes, file.fileName)}>
              {t("lab.downloadAgain")}
            </Button>
          </div>
        ))}
      </div>
      <button type="button" className="icon-btn -me-2 -mt-1.5 flex-none" aria-label={t("common.close")} onClick={onClose}>
        <X size={15} />
      </button>
    </div>
  );
}

function headline(state: Outcome, t: ReturnType<typeof useI18n>["t"]): string {
  if (state.phase === "error") return textOf(t, state.error);
  if (state.phase === "cancelled") return t("lab.dumpCancelled");
  if (state.files.length > 1) return t("lab.dumpDoneBoth", { sec: state.totalSeconds });
  return t("lab.savedInSec", { size: formatBytes(state.files[0].bytes.length), sec: state.totalSeconds });
}

/** Which earbud, how much, how long, and the file name in full. */
function SavedFile({ file }: { file: DumpFile }) {
  const { t } = useI18n();
  return (
    <>
      {file.target !== "single" && (
        <p className="text-[12.5px] opacity-80">
          {targetLabel(file.target, t)} · {formatBytes(file.bytes.length)}
        </p>
      )}
      <p className="font-mono text-[12px] break-all opacity-85">{file.fileName}</p>
    </>
  );
}
