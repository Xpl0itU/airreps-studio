import { useI18n, type MessageKey } from "../i18n";
import type { SenderQuestion } from "./schema";

const QUESTION: Record<SenderQuestion, MessageKey> = {
  model: "reports2.ask.model",
  phone: "reports2.ask.phone",
  steps: "reports2.ask.steps",
  newest: "reports2.ask.newest",
  screenshot: "reports2.ask.screenshot",
  firmware: "reports2.ask.firmware",
};

/** What we would like to know about a report. */
export function SenderQuestions({ questions = [], id }: { questions?: readonly SenderQuestion[]; id?: string }) {
  const { t } = useI18n();
  // An older Studio does not know `firmware`, so it is asked together with `newest`. This one is new enough.
  const shown = questions.includes("firmware") ? questions.filter((q) => q !== "newest") : questions;
  if (shown.length === 0) return null;
  return (
    <ul id={id} className="report-questions">
      {shown.map((question) => (
        <li key={question}>{t(QUESTION[question])}</li>
      ))}
    </ul>
  );
}
