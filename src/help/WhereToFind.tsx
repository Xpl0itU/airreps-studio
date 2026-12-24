import { AppWindow, ChevronDown, MonitorSmartphone, Smartphone } from "lucide-react";
import { ListCard, ListRow, type IconType } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";

const PLACES: ReadonlyArray<{ icon: IconType; title: MessageKey; body: MessageKey }> = [
  { icon: MonitorSmartphone, title: "help.where.studio", body: "help.where.studioBody" },
  { icon: AppWindow, title: "help.where.app", body: "help.where.appBody" },
  { icon: Smartphone, title: "help.where.iphone", body: "help.where.iphoneBody" },
];
const EXAMPLE = { example: "31.6.505.190" };

/** Where an owner reads the firmware number. */
export function WhereToFind() {
  const { t } = useI18n();
  return (
    <section>
      <h2 className="mb-3 px-1 text-[16px] font-semibold tracking-[-0.015em]">{t("help.where.title")}</h2>
      <ListCard>
        {PLACES.map(({ icon, title, body }) => (
          <ListRow key={title} icon={icon} title={t(title)} sub={t(body, EXAMPLE)} />
        ))}
      </ListCard>
    </section>
  );
}

/** The same, folded away under the field, on a page that is about something else. */
export function WhereToFindHint() {
  const { t } = useI18n();
  return (
    <details className="group mt-1.5 -mb-2.5">
      <summary className="inline-flex min-h-10 cursor-pointer list-none items-center gap-1.5 text-[13.5px] text-ink-2 hover:text-ink [&::-webkit-details-marker]:hidden">
        {t("help.where.title")}
        <ChevronDown size={15} aria-hidden className="text-ink-3 transition-transform group-open:rotate-180" />
      </summary>
      <dl className="grid gap-2.5 pt-1 pb-3 text-[13.5px] leading-snug">
        {PLACES.map(({ title, body }) => (
          <div key={title}>
            <dt className="font-medium">{t(title)}</dt>
            <dd className="mt-0.5 text-ink-3">{t(body, EXAMPLE)}</dd>
          </div>
        ))}
      </dl>
    </details>
  );
}
