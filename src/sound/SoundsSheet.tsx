import { useEffect, useRef, useState } from "react";
import { Copy, Ellipsis, PencilLine, Share2, Trash2, Undo2 } from "lucide-react";
import { MiniCurve } from "../components/EqGraph";
import { Button, Menu, Sheet } from "../components/ui";
import { useI18n } from "../i18n";
import { useSession } from "../session";
import { cx } from "../util";
import { NameDialog } from "./dialogs";
import { isUntouched, loadSound, useEditor } from "./draft";
import { GALLERY } from "./gallery";
import { duplicateSound, removeSound, renameSound, useMySounds, type MySound } from "./library";
import { shareSound } from "./share";
import { galleryAbout, galleryTitle, type Layers } from "./titles";

/** Every sound there is to pick from: the owner's own first, then the ready-made ones. */
export function SoundsSheet({
  open,
  onClose,
  title,
  layers,
  madeOn,
}: {
  open: boolean;
  onClose: () => void;
  title: string;
  layers: Layers;
  madeOn: string | null;
}) {
  const { t } = useI18n();
  const { toast } = useSession();
  const { settled } = useEditor();
  const mine = useMySounds();
  const [naming, setNaming] = useState<MySound | null>(null);
  const [removed, setRemoved] = useState<{ name: string; restore: () => void } | null>(null);
  const top = useRef<HTMLHeadingElement>(null);
  useEffect(() => {
    // The sheet stays where it was scrolled to, and "My sounds" is at the top.
    if (open) top.current!.parentElement!.scrollTop = 0;
  }, [open]);
  const close = () => {
    setRemoved(null);
    onClose();
  };
  const pick = (sound: Parameters<typeof loadSound>[0]) => {
    loadSound(sound);
    close();
  };
  return (
    <>
      <Sheet open={open} onClose={close} title={title}>
        <h3 ref={top} className="text-[15px] font-semibold">{t("sound.mySounds")}</h3>
        <p className="mt-1 text-[13px] leading-snug text-ink-3">{t(mine.length ? "sound.mySoundsHelp" : "sound.mySoundsEmpty")}</p>
        <ul className="mt-1 divide-y divide-line">
          {mine.map((s) => (
            <li key={s.id} className="flex min-h-14 items-center gap-3">
              <button
                type="button"
                className="flex min-w-0 flex-1 items-center gap-3 self-stretch py-2 text-start"
                onClick={() => pick({ name: s.name, bands: s.bands, onTop: s.onTop })}
              >
                <MiniCurve bands={s.bands} width={64} height={28} className="flex-none" />
                <span className="min-w-0 text-[14.5px] leading-tight font-medium wrap-anywhere">{s.name}</span>
              </button>
              <Menu
                label={t("sound.moreFor", { name: s.name })}
                trigger={<Ellipsis size={18} />}
                triggerClassName="icon-btn !size-10"
                items={[
                  { icon: PencilLine, label: t("sound.rename"), onSelect: () => setNaming(s) },
                  {
                    icon: Copy,
                    label: t("sound.duplicate"),
                    onSelect: () =>
                      duplicateSound(s.id) || toast({ tone: "warning", title: t("sound.libraryFull"), body: t("sound.libraryFullBody") }),
                  },
                  {
                    icon: Share2,
                    label: t("sound.shareLink"),
                    onSelect: () => void shareSound({ ...s, madeOn }, t, toast),
                  },
                  {
                    icon: Trash2,
                    label: t("sound.delete"),
                    onSelect: () => setRemoved({ name: s.name, restore: removeSound(s.id) }),
                  },
                ]}
              />
            </li>
          ))}
        </ul>
        {removed && (
          <div className="well mt-3 flex flex-wrap items-center gap-x-3 gap-y-1 py-1.5 ps-4 pe-2" role="status">
            <span className="min-w-0 flex-1 text-[13.5px] text-ink-2 wrap-anywhere">{t("sound.deleted", { name: removed.name })}</span>
            <Button
              variant="ghost"
              icon={Undo2}
              className="!h-10"
              onClick={() => {
                removed.restore();
                setRemoved(null);
              }}
            >
              {t("sound.undoDelete")}
            </Button>
          </div>
        )}

        <h3 className="mt-7 text-[15px] font-semibold">{t("sound.readyMade")}</h3>
        <ul className="mt-1 divide-y divide-line">
          {GALLERY.map(({ id, bands }) => {
            const chosen = isUntouched(settled) && settled.origin === id;
            return (
              <li key={id}>
                <button
                  type="button"
                  aria-pressed={chosen}
                  className="flex min-h-16 w-full items-center gap-3 py-2 text-start"
                  onClick={() => pick({ origin: id, bands })}
                >
                  <MiniCurve bands={bands} width={64} height={28} className="flex-none" />
                  <span className="min-w-0 flex-1">
                    <span className={cx("block text-[14.5px] leading-tight font-medium", chosen && "text-coral")}>
                      {galleryTitle(t, id, layers.onTop)}
                    </span>
                    <span className="mt-0.5 block text-[12.5px] leading-snug text-ink-3">
                      {galleryAbout(t, id, layers)}
                    </span>
                  </span>
                </button>
              </li>
            );
          })}
        </ul>
      </Sheet>
      <NameDialog
        open={naming !== null}
        name={naming?.name ?? ""}
        onClose={() => setNaming(null)}
        onDone={(name) => naming && renameSound(naming.id, name)}
      />
    </>
  );
}
