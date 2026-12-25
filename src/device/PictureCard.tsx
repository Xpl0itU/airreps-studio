import { useEffect, useState } from "react";
import { Copy, Download, Share2, Type } from "lucide-react";
import { Button, Spinner } from "../components/ui";
import { useI18n } from "../i18n";
import { textOf } from "../lib/say";
import { useSession } from "../session";
import { copyText } from "../util";
import { canvasToPng } from "./canvasKit";

/** Phones hand the picture to any app. Desktop browsers mostly can't, and get no button. */
function canShareFile(file: File): boolean {
  try {
    return typeof navigator.share === "function" && navigator.canShare?.({ files: [file] }) === true;
  } catch {
    return false;
  }
}

/** A picture made from text, with the ways to pass it on. */
export function PictureCard({
  text,
  draw,
  fileName,
  ratio,
}: {
  /** The same content as text: copied, read by screen readers, and what triggers a new drawing. */
  text: string;
  draw: () => Promise<HTMLCanvasElement>;
  fileName: string;
  /** Width by height, when it is known before the picture is there. */
  ratio?: number;
}) {
  const { toast } = useSession();
  const { t } = useI18n();
  const [picture, setPicture] = useState<{ url: string; file: File } | null>(null);
  const [error, setError] = useState<string | null>(null);

  useEffect(() => {
    let cancelled = false;
    let url: string | null = null;
    setError(null);
    draw()
      .then(canvasToPng)
      .then((blob) => {
        if (cancelled) return;
        url = URL.createObjectURL(blob);
        setPicture({ url, file: new File([blob], fileName, { type: "image/png" }) });
      })
      .catch((e: unknown) => !cancelled && setError(textOf(t, e)));
    return () => {
      cancelled = true;
      setPicture(null);
      if (url) URL.revokeObjectURL(url);
    };
    // The text holds everything the drawing shows.
    // eslint-disable-next-line react-hooks/exhaustive-deps
  }, [text, fileName]);

  const save = () => {
    if (!picture) return;
    const a = document.createElement("a");
    a.href = picture.url;
    a.download = fileName;
    document.body.appendChild(a);
    a.click();
    a.remove();
    toast({ tone: "success", title: t("qc.savedToast"), body: fileName });
  };

  const share = async () => {
    if (!picture) return;
    try {
      await navigator.share({ files: [picture.file] });
    } catch (e) {
      // Closing the share sheet is a choice, not a failure.
      if ((e as DOMException).name !== "AbortError") toast({ tone: "warning", title: t("qc.shareFailed") });
    }
  };

  const copyPicture = async () => {
    if (!picture) return;
    try {
      await navigator.clipboard.write([new ClipboardItem({ "image/png": picture.file })]);
      toast({ tone: "success", title: t("qc.imageCopied") });
    } catch {
      toast({ tone: "warning", title: t("common.clipboardBlocked"), body: t("qc.useDownloadInstead") });
    }
  };

  const copyAsText = async () => {
    const ok = await copyText(text);
    toast(ok ? { tone: "success", title: t("qc.specsCopied") } : { tone: "error", title: t("common.clipboardBlocked") });
  };

  const shareable = picture !== null && canShareFile(picture.file);
  return (
    <div className="grid gap-3">
      <div
        className="grid min-h-40 place-items-center overflow-hidden rounded-[18px] border border-line bg-well"
        style={{ aspectRatio: ratio }}
      >
        {picture ? (
          <img src={picture.url} alt={text.replace(/[*>]/g, "").trim()} className="h-auto w-full" />
        ) : (
          <span className="px-6 text-center text-[13px] text-ink-3">{error ?? <Spinner size={20} />}</span>
        )}
      </div>
      <div className="flex flex-wrap gap-2">
        {shareable && (
          <Button variant="primary" icon={Share2} className="max-sm:w-full" onClick={() => void share()}>
            {t("qc.share")}
          </Button>
        )}
        <Button
          variant={shareable ? "secondary" : "primary"}
          icon={Download}
          disabled={!picture}
          className="max-sm:flex-1"
          onClick={save}
        >
          {t("qc.downloadPng")}
        </Button>
        <Button icon={Copy} disabled={!picture} className="max-sm:flex-1" onClick={() => void copyPicture()}>
          {t("qc.copyImage")}
        </Button>
        <Button variant="ghost" icon={Type} className="max-sm:w-full" onClick={() => void copyAsText()}>
          {t("qc.copySpecs")}
        </Button>
      </div>
    </div>
  );
}
