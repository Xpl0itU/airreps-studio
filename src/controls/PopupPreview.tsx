import { useState } from "react";
import { ArrowRight, ChevronDown, TriangleAlert } from "lucide-react";
import { IPhonePopup } from "../components/IPhonePopup";
import { Sheet } from "../components/ui";
import { describeSession } from "../deviceView";
import { Steps } from "../help/parts";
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

/** Worth a try when the switch is on and an iPhone still shows nothing. */
function NothingAppears() {
  const { session } = useSession();
  const { t } = useI18n();
  if (!session) return null;
  const steps = describeSession(session).singleUnit
    ? (["help.step.forget", "help.step.caseMax", "help.step.pairMax"] as const)
    : (["help.step.forget", "help.step.case", "controls2.popup.nothingNear"] as const);
  return (
    <details className="group">
      <summary className="inline-flex min-h-10 cursor-pointer list-none items-center gap-1.5 text-[13.5px] text-ink-2 hover:text-ink [&::-webkit-details-marker]:hidden">
        {t("controls2.popup.nothing")}
        <ChevronDown size={15} aria-hidden className="text-ink-3 transition-transform group-open:rotate-180" />
      </summary>
      <div className="grid gap-3 pt-1 pb-2">
        <Steps items={steps.map((key) => t(key))} />
        <p className="text-[13.5px] leading-snug text-ink-3">{t("controls2.popup.nothingRest")}</p>
      </div>
    </details>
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
              {t(refused ? "controls.popupRejectedTitle" : "firmware.unpatchedTitle")}
            </div>
            <div className="mt-0.5 opacity-85">{t(unpatched ? "controls.popupUnpatchedBody" : "controls2.keptBody")}</div>
            {unpatched && (
              <button
                type="button"
                onClick={() => setTab("firmware")}
                className="mt-1 inline-flex min-h-10 cursor-pointer items-center gap-1.5 text-[13px] font-medium text-warn hover:underline"
              >
                {t("controls.openFirmwareUpdater")} <ArrowRight size={14} className="rtl:rotate-180" />
              </button>
            )}
          </div>
        </div>
      )}
      <PopupPreview on={on} />
      {on && !unpatched && !refused && <NothingAppears />}
    </div>
  );
}
