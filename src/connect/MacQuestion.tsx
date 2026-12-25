import { ListRow } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";
import { useSession } from "../session";
import { routeFor, type MacEarbuds } from "./macRoute";
import { Question } from "./Question";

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
  return (
    <Question title={t("connect2.macAskTitle")} body={t("connect2.macAskBody")}>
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
    </Question>
  );
}
