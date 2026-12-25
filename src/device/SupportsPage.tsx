import { Check, Minus } from "lucide-react";
import { ListCard, ListRow } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";
import type { CapabilityId } from "../lib/capabilities";
import { useSession, type Session } from "../session";
import { capabilitiesForSession, iphoneGaps } from "./capabilities";

/** Settings and pages have the names they have where the row leads. */
const TEXT: Record<CapabilityId, { title: MessageKey; desc: MessageKey }> = {
  noise: { title: "controls.noiseControl", desc: "setup.cap.noiseDesc" },
  popup: { title: "controls.popupTitle", desc: "setup.cap.popupDesc" },
  gestures: { title: "controls2.group.touch", desc: "setup.cap.gesturesDesc" },
  inEar: { title: "controls.inEarDetection", desc: "setup.cap.inEarDesc" },
  eq: { title: "setup.cap.eq", desc: "setup.cap.eqDesc" },
  findMe: { title: "home.find.button", desc: "setup.cap.findMeDesc" },
  battery: { title: "device.battery.title", desc: "setup.cap.batteryDesc" },
  rename: { title: "device.name.title", desc: "setup.cap.renameDesc" },
  firmware: { title: "tabs.firmware", desc: "setup.cap.firmwareDesc" },
  personalSound: { title: "sound.hearing.title", desc: "setup.cap.personalSoundDesc" },
};

export function SupportsPage({ session }: { session: Session }) {
  const { setTab, fotaLock } = useSession();
  const { t } = useI18n();
  const items = capabilitiesForSession(session);
  const missing = items.filter((i) => !i.available);
  const iphone = iphoneGaps(session);
  return (
    <>
      <ListCard>
        {items
          .filter((i) => i.available)
          .map(({ id, tab, section }) => (
            <ListRow
              key={id}
              icon={Check}
              title={t(TEXT[id].title)}
              sub={t(TEXT[id].desc)}
              disabled={fotaLock && tab !== "firmware"}
              onClick={() => setTab(tab, section)}
            />
          ))}
      </ListCard>
      {missing.length > 0 && (
        <section>
          <h2 className="mb-2.5 text-[15px] font-semibold">{t("device.supports.missing")}</h2>
          <ListCard>
            {missing.map(({ id }) => (
              <ListRow
                key={id}
                icon={Minus}
                title={<span className="text-ink-2">{t(TEXT[id].title)}</span>}
              />
            ))}
          </ListCard>
        </section>
      )}
      {iphone && (
        <section>
          <h2 className="text-[15px] font-semibold">{t("device.supports.iphone")}</h2>
          <p className="mt-1 mb-2.5 max-w-[62ch] text-[13.5px] leading-relaxed text-ink-2">{t(iphone.about)}</p>
          <ListCard>
            {iphone.gaps.map(({ title, why }) => (
              <ListRow key={title} icon={Minus} title={<span className="text-ink-2">{t(title)}</span>} sub={why && t(why)} />
            ))}
          </ListCard>
        </section>
      )}
    </>
  );
}
