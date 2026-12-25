import { FileUp } from "lucide-react";
import { useRef, useState, type DragEvent } from "react";
import { Button } from "../components/ui";
import { useI18n } from "../i18n";
import { cx } from "../util";

/** Hands picked files on, and forgets them so the same file can be picked again. */
export function FileInput({ accept, multiple, onFiles, input }: {
  accept: string;
  multiple?: boolean;
  onFiles: (files: File[]) => void;
  input: React.RefObject<HTMLInputElement | null>;
}) {
  return (
    <input
      ref={input}
      type="file"
      accept={accept}
      multiple={multiple}
      className="hidden"
      onChange={(e) => {
        const files = Array.from(e.target.files ?? []);
        e.target.value = "";
        if (files.length > 0) onFiles(files);
      }}
    />
  );
}

/** Drop a file here, or choose one. */
export function FileDrop({
  kind,
  accept,
  multiple,
  loading,
  disabled = false,
  onFiles,
}: {
  /** What the files end in, e.g. ".bin". */
  kind: string;
  accept: string;
  multiple?: boolean;
  loading: boolean;
  disabled?: boolean;
  onFiles: (files: File[]) => void;
}) {
  const { t } = useI18n();
  const [over, setOver] = useState(false);
  const input = useRef<HTMLInputElement>(null);
  const onDrop = (e: DragEvent) => {
    e.preventDefault();
    setOver(false);
    const dropped = Array.from(e.dataTransfer.files ?? []);
    if (!disabled && !loading && dropped.length > 0) onFiles(dropped);
  };
  return (
    <div
      onDragOver={(e) => {
        e.preventDefault();
        setOver(true);
      }}
      onDragLeave={() => setOver(false)}
      onDrop={onDrop}
      className={cx(
        "grid justify-items-center gap-4 rounded-2xl border border-dashed px-5 py-8 text-center transition-colors",
        over ? "border-teal bg-teal/[0.06]" : "border-line-strong bg-well",
      )}
    >
      <FileUp size={24} aria-hidden className="text-ink-3" />
      <p className="max-w-[42ch] text-[14px] leading-relaxed text-ink-2">{t("fw.file.drop", { kind })}</p>
      <Button variant="primary" loading={loading} disabled={disabled} onClick={() => input.current?.click()}>
        {t(loading ? "fw.file.reading" : "firmware.chooseFile")}
      </Button>
      <FileInput accept={accept} multiple={multiple} input={input} onFiles={onFiles} />
    </div>
  );
}
