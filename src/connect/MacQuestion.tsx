import { useEffect, useRef } from "react";
import { ListRow } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";
import { useSession } from "../session";
import { routeFor, type MacEarbuds } from "./macRoute";

const ANSWERS: ReadonlyArray<{ earbuds: MacEarbuds; label: MessageKey }> = [
  { earbuds: "pro", label: "connect2.macPro" },
  { earbuds: "max", label: "connect2.macMax" },
  { earbuds: "other", label: "connect2.macOther" },
  { earbuds: "unsure", label: "connect2.macUnsure" },
];

/** On a Mac the shape of the earbuds decides the way in. Everybody can tell that much by looking. */
export function MacQuestion({ onAnswer }: { onAnswer(): void }) {
  const { connect } = useSession();
  const { t } = useI18n();
  const heading = useRef<HTMLHeadingElement>(null);
  useEffect(() => heading.current?.focus({ preventScroll: true }), []);
  return (
    <section className="studio-question">
      <h2 ref={heading} tabIndex={-1}>
        {t("connect2.macAskTitle")}
      </h2>
      <p>{t("connect2.macAskBody")}</p>
      <div className="card list-card overflow-hidden">
        {ANSWERS.map(({ earbuds, label }) => (
          <ListRow
            key={earbuds}
            title={t(label)}
            onClick={() => {
              onAnswer();
              void connect(routeFor(earbuds));
            }}
          />
        ))}
      </div>
    </section>
  );
}
