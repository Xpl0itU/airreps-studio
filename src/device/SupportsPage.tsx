import { AudioLines, Check, Minus } from "lucide-react";
import { ListCard, ListRow } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";
import { useSession, type Session } from "../session";
import { useEarbudState } from "../sound/earbudSounds";
import { useReadPlaying } from "../sound/playing";
import { reachOf } from "../sound/useSound";
import { capabilitiesForSession, iphoneGaps, withSound, type SupportItem } from "./capabilities";

/**
 * Called what the setting or the page is called that the row opens. `missing`: the name on earbuds
 * without it, where the page is there all the same.
 */
const TEXT: Record<SupportItem["id"], { title: MessageKey; desc: MessageKey; missing?: MessageKey }> = {
  noise: { title: "controls.noiseControl", desc: "setup.cap.noiseDesc" },
  popup: { title: "controls.popupTitle", desc: "setup.cap.popupDesc" },
  gestures: { title: "controls2.group.touch", desc: "setup.cap.gesturesDesc" },
  inEar: { title: "controls.inEarDetection", desc: "controls.inEarDetectionDesc" },
  eq: { title: "tabs.sound", desc: "setup.cap.eqDesc", missing: "setup.cap.eq" },
  styles: { title: "tabs.sound", desc: "setup.cap.stylesDesc" },
  soundChecking: { title: "tabs.sound", desc: "sound.state.checking" },
  findMe: { title: "home.find.button", desc: "setup.cap.findMeDesc" },
  battery: { title: "device.battery.title", desc: "setup.cap.batteryDesc" },
  rename: { title: "device.name.title", desc: "setup.cap.renameDesc" },
  firmware: { title: "tabs.firmware", desc: "setup.cap.firmwareDesc" },
  personalSound: { title: "sound.hearing.title", desc: "setup.cap.personalSoundDesc" },
};

export function SupportsPage({ session }: { session: Session }) {
  const { setTab, fotaLock } = useSession();
  const { t } = useI18n();
  useReadPlaying(session, "playing");
  const items = withSound(capabilitiesForSession(session), reachOf(session, useEarbudState(session)));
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
              icon={id === "soundChecking" ? AudioLines : Check}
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
                title={<span className="text-ink-2">{t(TEXT[id].missing ?? TEXT[id].title)}</span>}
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
