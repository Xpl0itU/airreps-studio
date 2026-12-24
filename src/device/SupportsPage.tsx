import { Check, Minus } from "lucide-react";
import { ListCard, ListRow } from "../components/ui";
import { describeSession } from "../deviceView";
import { useI18n, type MessageKey } from "../i18n";
import { deriveCapabilities, type CapabilityId, type CapabilityItem } from "../lib/capabilities";
import { useSession, type Session } from "../session";

const TEXT: Record<CapabilityId, { title: MessageKey; desc: MessageKey }> = {
  noise: { title: "setup.cap.noise", desc: "setup.cap.noiseDesc" },
  popup: { title: "setup.cap.popup", desc: "setup.cap.popupDesc" },
  gestures: { title: "setup.cap.gestures", desc: "setup.cap.gesturesDesc" },
  inEar: { title: "setup.cap.inEar", desc: "setup.cap.inEarDesc" },
  eq: { title: "setup.cap.eq", desc: "setup.cap.eqDesc" },
  findMe: { title: "setup.cap.findMe", desc: "setup.cap.findMeDesc" },
  battery: { title: "setup.cap.battery", desc: "setup.cap.batteryDesc" },
  rename: { title: "setup.cap.rename", desc: "setup.cap.renameDesc" },
  firmware: { title: "setup.cap.firmware", desc: "setup.cap.firmwareDesc" },
  personalSound: { title: "setup.cap.personalSound", desc: "setup.cap.personalSoundDesc" },
};

export function capabilitiesForSession(session: Session): CapabilityItem[] {
  return deriveCapabilities({
    chipset: session.chipset,
    model: describeSession(session).model,
    supportsNoiseControl:
      session.chipset === "yfy"
        ? undefined
        : session.chipset === "bluetrum"
          ? session.info.ancSupported
          : session.info.supportsAnc,
    yfy:
      session.chipset === "yfy"
        ? { inEarDetectionSupported: session.settings.inEarDetectionSupported }
        : null,
  });
}

export function SupportsPage({ session }: { session: Session }) {
  const { setTab, fotaLock } = useSession();
  const { t } = useI18n();
  const items = capabilitiesForSession(session);
  const missing = items.filter((i) => !i.available);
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
    </>
  );
}
