import { useState } from "react";
import { ArrowRight, TriangleAlert } from "lucide-react";
import { IPhonePopup } from "../components/IPhonePopup";
import { Sheet } from "../components/ui";
import { describeSession } from "../deviceView";
import { useI18n } from "../i18n";
import { productName } from "../productName";
import { useSession } from "../session";
import { useMark } from "./marks";

/** What a nearby iPhone shows: in the page on a computer, in a sheet on a phone. */
function PopupPreview({ on }: { on: boolean | null }) {
  const { session } = useSession();
  const { t } = useI18n();
  const [open, setOpen] = useState(false);
  if (!session || on === null) return null;
  const view = describeSession(session);
  const phone = <IPhonePopup on={on} title={productName(view, t).title} image={view.image} />;
  const caption = (
    <p className="mt-3 text-center text-[13px] leading-snug text-ink-3">
      {t(on ? "controls2.popup.previewOn" : "controls2.popup.previewOff")}
    </p>
  );
  return (
    <>
      <div className="hidden rounded-2xl border border-line bg-well px-4 pt-5 pb-4 lg:block">
        {phone}
        {caption}
      </div>
      <div className="lg:hidden">
        <button type="button" className="btn btn-secondary w-full" onClick={() => setOpen(true)}>
          {t("controls2.popup.look")}
        </button>
        <Sheet open={open} onClose={() => setOpen(false)} title={t("controls.popupTitle")}>
          {phone}
          {caption}
        </Sheet>
      </div>
    </>
  );
}

/** Under the popup switch: why it may not stay, and what it looks like. */
export function PopupBelow({ markKey, on, unpatched }: { markKey: string; on: boolean | null; unpatched?: boolean }) {
  const { t } = useI18n();
  const { setTab } = useSession();
  const refused = useMark(markKey) === "refused";
  return (
    <div className="grid grid-cols-1 gap-3">
      {(unpatched || refused) && (
        <div className="notice notice-warn">
          <TriangleAlert size={17} className="mt-0.5 flex-none" />
          <div className="min-w-0 flex-1">
            <div className="font-medium text-[#f6d48f]">
              {t(refused ? "controls.popupRejectedTitle" : "controls.popupUnpatchedTitle")}
            </div>
            <div className="mt-0.5 opacity-85">{t("controls.popupUnpatchedBody")}</div>
            <button
              type="button"
              onClick={() => setTab("firmware")}
              className="mt-1 inline-flex min-h-10 cursor-pointer items-center gap-1.5 text-[13px] font-medium text-warn hover:underline"
            >
              {t("controls.openFirmwareUpdater")} <ArrowRight size={14} className="rtl:rotate-180" />
            </button>
          </div>
        </div>
      )}
      <PopupPreview on={on} />
    </div>
  );
}
