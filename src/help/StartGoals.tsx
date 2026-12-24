import { Fingerprint, HardDriveDownload, Headphones, SlidersVertical } from "lucide-react";
import { useI18n, type MessageKey } from "../i18n";

const PILLARS: ReadonlyArray<{
  icon: typeof HardDriveDownload;
  tone: string;
  titleKey: MessageKey;
  bodyKey: MessageKey;
}> = [
  {
    icon: HardDriveDownload,
    tone: "coral",
    titleKey: "connect.pillar1Title",
    bodyKey: "connect.pillar1Body",
  },
  {
    icon: SlidersVertical,
    tone: "teal",
    titleKey: "connect.pillar2Title",
    bodyKey: "connect.pillar2Body",
  },
  {
    icon: Headphones,
    tone: "hl",
    titleKey: "connect.pillar3Title",
    bodyKey: "connect.pillar3Body",
  },
  {
    icon: Fingerprint,
    tone: "tb",
    titleKey: "connect.pillar4Title",
    bodyKey: "connect.pillar4Body",
  },
];

/** What people come for, on the start page. */
export function StartGoals() {
  const { t } = useI18n();
  return (
      <section
        className="studio-pillars"
        aria-label={t("connect.pillarsAria")}
      >
        {PILLARS.map(({ icon: Icon, tone, titleKey, bodyKey }) => (
          <article key={titleKey} className="studio-pillar">
            <span className={`studio-pillar-icon studio-tone-${tone}`}>
              <Icon size={18} strokeWidth={1.75} />
            </span>
            <h2>{t(titleKey)}</h2>
            <p>{t(bodyKey)}</p>
          </article>
        ))}
      </section>
  );
}
