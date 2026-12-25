import { renderToStaticMarkup } from "react-dom/server";
import { afterEach, describe, expect, it, vi } from "vitest";
import { I18nProvider } from "../../i18n";
import type { Session } from "../../session";
import { demoSession } from "../../testing/demoSession";
import { MESSAGES } from "../../testing/messages";
import { CheckupPage } from "./CheckupPage";
import { readFacts } from "./facts";
import { clearCheckup, startCheckup, updateCheckup } from "./store";

vi.mock("../../session", () => ({
  useSession: () => ({ host: { os: "android" }, pending: {}, fotaLock: false }),
}));

const EN = MESSAGES.en;
const page = (session: Session) =>
  renderToStaticMarkup(
    <I18nProvider initialLocale="en">
      <CheckupPage session={session} />
    </I18nProvider>,
  );

afterEach(clearCheckup);

describe("Check my earbuds after the connection dropped", () => {
  it("shows the open question again when the pair is back, and the problems to any other pair", async () => {
    const { session: before } = await demoSession("yfy");
    const { run } = startCheckup(before, "taps");
    const { facts } = await readFacts(before, { headset: false, points: [], onStage: () => {} });
    updateCheckup(run, { facts, answers: [["taps", "left"]] });
    // The step that ends the connection says what to do then.
    expect(page(before)).toContain(EN["check.linkLostKept"]);

    const { session: again } = await demoSession("yfy");
    expect(again.id).not.toBe(before.id);
    const html = page(again);
    expect(html).toContain(EN["check.q.tapsAgain"]);
    expect(html).toContain(EN["check.previous"]);

    const { session: other } = await demoSession("huilian");
    expect(page(other)).toContain(EN["check.p.battery"]);
    expect(page(other)).not.toContain(EN["check.q.tapsAgain"]);
  });
});
