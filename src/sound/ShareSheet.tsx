import { useMemo, useRef, useState } from "react";
import { FileText, Link2, Share2 } from "lucide-react";
import { Button, Sheet } from "../components/ui";
import { useI18n } from "../i18n";
import { decodeEqImport, type ImportedSound, type SharedSound } from "../lib/eqShare";
import { padBandsToTen } from "../lib/peq";
import { textOf } from "../lib/say";
import { useSession } from "../session";
import { INEXACT_DB } from "./curve";
import { loadSound } from "./draft";
import { SharedPreview } from "./SharedPreview";
import { copySoundLink, shareSound } from "./share";
import { UNNAMED } from "./titles";

type Read = { sound: ImportedSound } | { error: unknown };

/** Sends the curve in the editor to a friend, and takes theirs. */
export function ShareSheet({ open, onClose, current }: { open: boolean; onClose: () => void; current: SharedSound }) {
  const { t } = useI18n();
  const { toast } = useSession();
  const [text, setText] = useState("");
  const [fileName, setFileName] = useState<string>();
  const file = useRef<HTMLInputElement>(null);
  const read = useMemo((): Read | null => {
    if (!text.trim()) return null;
    try {
      return { sound: decodeEqImport(text, fileName) };
    } catch (error) {
      return { error };
    }
  }, [text, fileName]);
  const found = read && "sound" in read ? read.sound : null;
  const close = () => {
    setText("");
    setFileName(undefined);
    onClose();
  };
  const use = () => {
    if (!found) return;
    const from = found.source === "file" ? "file" : "link";
    loadSound({ ...found, from, bands: padBandsToTen(found.bands) });
    close();
    toast({ tone: "success", title: t("sound.loaded", { name: found.name || t(UNNAMED[from]) }), body: t("sound.loadedBody") });
  };
  return (
    <Sheet open={open} onClose={close} title={t("sound.shareTitle")}>
      <h3 tabIndex={-1} data-autofocus className="text-[15px] font-semibold outline-none">{t("sound.shareThis", { name: current.name })}</h3>
      <p className="mt-1 text-[13px] leading-snug text-ink-3">{t("sound.shareHelp")}</p>
      <div className="mt-3 flex flex-wrap gap-2">
        {"share" in navigator && (
          <Button variant="primary" icon={Share2} className="!h-11 grow" onClick={() => void shareSound(current, t, toast)}>
            {t("sound.shareLink")}
          </Button>
        )}
        <Button icon={Link2} className="!h-11 grow" onClick={() => void copySoundLink(current, t, toast)}>
          {t("common.copyLink")}
        </Button>
      </div>

      <h3 className="mt-7 text-[15px] font-semibold">{t("sound.loadTitle")}</h3>
      <label className="mt-1 block text-[13px] leading-snug text-ink-3">
        {t("sound.loadHelp")}
        <textarea
          className="input mt-2 font-mono !text-[13px]"
          rows={4}
          spellCheck={false}
          value={text}
          onChange={(e) => {
            setText(e.target.value);
            setFileName(undefined);
          }}
        />
      </label>
      <input
        ref={file}
        type="file"
        accept=".txt,.csv,text/plain"
        className="hidden"
        onChange={async (e) => {
          const picked = e.target.files?.[0];
          e.target.value = "";
          if (!picked) return;
          setFileName(picked.name);
          setText(await picked.slice(0, MAX_FILE_BYTES).text());
        }}
      />
      <Button icon={FileText} className="mt-2 !h-11" onClick={() => file.current?.click()}>
        {t("common.chooseFile")}
      </Button>

      {read && "error" in read && (
        <p className="mt-3 text-[13px] leading-snug text-bad" role="alert">
          {textOf(t, read.error)}
        </p>
      )}
      {found && (
        <div className="mt-5 border-t border-line pt-4" role="group" aria-label={t("sound.found")}>
          <h4 className="mb-2 text-[15px] font-semibold wrap-anywhere">{found.name || t("sound.noName")}</h4>
          <SharedPreview sound={found} madeOn={current.madeOn} />
          <ul className="mt-2 grid gap-1 text-[12.5px] leading-snug text-ink-3">
            {found.redrawnFrom && <li>{t("sound.redrawn", { count: found.redrawnFrom })}</li>}
            {found.errorDb > INEXACT_DB && <li>{t("sound.redrawnOff", { db: found.errorDb.toFixed(1) })}</li>}
            {found.skipped > 0 && <li>{t("sound.skipped", { count: found.skipped })}</li>}
            {found.source === "file" && <li>{t("sound.otherHeadphone")}</li>}
          </ul>
          <Button variant="primary" className="mt-4 !h-12 w-full" onClick={use}>
            {t("sound.useThis")}
          </Button>
        </div>
      )}
    </Sheet>
  );
}

/** A little over what `decodeEqImport` accepts, so that it can say why it refuses. */
const MAX_FILE_BYTES = 256 * 1024;
