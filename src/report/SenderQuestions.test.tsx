import { renderToStaticMarkup } from "react-dom/server";
import { expect, it } from "vitest";
import type { SenderQuestion } from "./schema";
import { SenderQuestions } from "./SenderQuestions";

const asks = (...questions: SenderQuestion[]) => renderToStaticMarkup(<SenderQuestions questions={questions} />);

it("asks only for the firmware when a reload was asked for as well", () => {
  expect(asks("newest", "firmware")).toBe(asks("firmware"));
  expect(asks("firmware")).toContain("Include the firmware of this headset");
  expect(asks("newest")).toContain("Reload this page");
  expect(asks()).toBe("");
});
