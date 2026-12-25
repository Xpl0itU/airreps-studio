import { useEffect, useRef, useState } from "react";
import { ImagePlus, X } from "lucide-react";
import { Button } from "../components/ui";
import { useI18n } from "../i18n";
import { cx, formatBytes } from "../util";
import { prepareScreenshot } from "./image";

const imageIn = (files: FileList | undefined) => Array.from(files ?? []).find((f) => f.type.startsWith("image/"));

/** Office puts a picture of the copied text next to the text itself. In a text field, the text was meant. */
function meansText({ clipboardData, target }: ClipboardEvent): boolean {
  return (
    clipboardData?.types.includes("text/plain") === true &&
    target instanceof Element &&
    target.matches("textarea, input[type=text]")
  );
}

/** Lets a dropped or pasted image land anywhere on the page while the form is open. */
function useImageFromPage(active: boolean, onImage: (file: File) => void): boolean {
  const [dragging, setDragging] = useState(false);
  const onImageRef = useRef(onImage);
  onImageRef.current = onImage;
  useEffect(() => {
    if (!active) return;
    const holdsFiles = (e: DragEvent) => e.dataTransfer?.types.includes("Files") ?? false;
    const onPaste = (e: ClipboardEvent) => {
      const file = imageIn(e.clipboardData?.files);
      if (!file || meansText(e)) return;
      e.preventDefault();
      onImageRef.current(file);
    };
    const onDragOver = (e: DragEvent) => {
      if (!holdsFiles(e)) return;
      // Without this the browser would leave Studio and open the file.
      e.preventDefault();
      setDragging(true);
    };
    const onDragLeave = (e: DragEvent) => {
      if (!e.relatedTarget) setDragging(false);
    };
    const onDrop = (e: DragEvent) => {
      if (!holdsFiles(e)) return;
      e.preventDefault();
      setDragging(false);
      const files = e.dataTransfer?.files;
      // Anything else is passed on as well: the form then says that it is no image.
      const file = imageIn(files) ?? files?.[0];
      if (file) onImageRef.current(file);
    };
    window.addEventListener("paste", onPaste);
    window.addEventListener("dragover", onDragOver);
    window.addEventListener("dragleave", onDragLeave);
    window.addEventListener("drop", onDrop);
    return () => {
      window.removeEventListener("paste", onPaste);
      window.removeEventListener("dragover", onDragOver);
      window.removeEventListener("dragleave", onDragLeave);
      window.removeEventListener("drop", onDrop);
      setDragging(false);
    };
  }, [active]);
  return dragging;
}

/** One image, picked, pasted or dropped. `value` is the cleaned copy that gets sent. */
export function ScreenshotField({
  value,
  onChange,
  disabled,
}: {
  value: Blob | null;
  onChange: (image: Blob | null) => void;
  disabled: boolean;
}) {
  const { t } = useI18n();
  const boxRef = useRef<HTMLDivElement>(null);
  const fileRef = useRef<HTMLInputElement>(null);
  /** Bumped by every choice, so a slower earlier image can't replace a later one. */
  const choice = useRef(0);
  const [failed, setFailed] = useState(false);
  const [preview, setPreview] = useState<string | null>(null);

  useEffect(() => {
    if (!value) return;
    const url = URL.createObjectURL(value);
    setPreview(url);
    return () => {
      URL.revokeObjectURL(url);
      setPreview(null);
    };
  }, [value]);
  useEffect(
    () => () => {
      choice.current++;
    },
    [],
  );

  const pick = async (file: File) => {
    const mine = ++choice.current;
    setFailed(false);
    try {
      const image = await prepareScreenshot(file);
      if (mine === choice.current) onChange(image);
    } catch {
      if (mine === choice.current) setFailed(true);
    }
  };
  const remove = () => {
    choice.current++;
    setFailed(false);
    onChange(null);
  };
  const dragging = useImageFromPage(!disabled, (file) => {
    // It can land anywhere, and what becomes of it shows here.
    void pick(file).then(() =>
      requestAnimationFrame(() => boxRef.current?.scrollIntoView({ block: "nearest" })),
    );
  });
  const openPicker = () => fileRef.current?.click();

  return (
    <div ref={boxRef} className="report-shot-field mt-6" role="group" aria-labelledby="report-shot-label">
      <div id="report-shot-label" className="report-label mb-2">
        {t("report.screenshotLabel")} <small>{t("report.optional")}</small>
      </div>
      <input
        ref={fileRef}
        type="file"
        accept="image/*"
        className="sr-only"
        tabIndex={-1}
        aria-hidden="true"
        onChange={(e) => {
          const file = e.target.files?.[0];
          e.target.value = "";
          if (file) void pick(file);
        }}
      />
      {value && preview ? (
        <div className={cx("report-shot", dragging && "report-drop-over")}>
          <img src={preview} alt="" className="h-14 w-18 flex-none rounded-lg border border-line-strong object-cover" />
          <div className="min-w-0 flex-1">
            <p className="text-[13px] text-ink-2">{t("report.screenshotReady", { size: formatBytes(value.size) })}</p>
            <button type="button" className="report-link" disabled={disabled} onClick={openPicker}>
              {t("report.screenshotChange")}
            </button>
          </div>
          <button
            type="button"
            className="icon-btn !size-10 flex-none"
            aria-label={t("report.screenshotRemove")}
            disabled={disabled}
            onClick={remove}
          >
            <X size={16} />
          </button>
        </div>
      ) : (
        <Button
          icon={ImagePlus}
          disabled={disabled}
          aria-describedby="report-shot-hint"
          className={cx("report-drop", dragging && "report-drop-over")}
          onClick={openPicker}
        >
          {t(dragging ? "reports2.shot.drop" : "reports2.shot.add")}
        </Button>
      )}
      {failed ? (
        <p className="report-error" role="alert">
          {t("report.screenshotFailed")}
        </p>
      ) : (
        <p id="report-shot-hint" className="report-hint">
          {/* Nothing to paste with or drop from on a phone. */}
          <span className="pointer-coarse:hidden">{t("reports2.shot.paste")} </span>
          {t("report.screenshotHint")}
        </p>
      )}
    </div>
  );
}
