import { renderToStaticMarkup } from "react-dom/server";
import { describe, expect, it, vi } from "vitest";
import { I18nProvider, type Locale } from "../i18n";

vi.mock("../session", () => ({ useSession: () => ({ refreshBattery: () => {}, pending: {}, fotaLock: false }) }));
const { BatteryHistoryPanel } = await import("./BatteryHistory");

const HOUR = 60 * 60_000;
const NOW = Date.UTC(2026, 11, 24, 12);
/** Nothing since yesterday, so it starts with the seven days: weekdays under the chart. */
const points = Array.from({ length: 90 }, (_, i) => ({
  t: NOW - (120 - i) * HOUR,
  l: 90 - (i % 24), r: 90 - (i % 24), c: null, chL: false, chR: false, chC: null,
}));

const chart = (locale: Locale) =>
  renderToStaticMarkup(
    <I18nProvider initialLocale={locale}>
      <BatteryHistoryPanel points={points} estimate={null} charging={false} onClear={() => {}} now={NOW} readAt={NOW} />
    </I18nProvider>,
  );

describe("the battery chart", () => {
  it("writes its dates in the language of Studio, not in that of the browser", () => {
    expect(chart("en")).toMatch(/>19 Sat<.*Dec \d+, 2026/s);
    expect(chart("zh")).toMatch(/>19日周六</);
    expect(chart("zh")).not.toMatch(/\b(Mon|Tue|Wed|Thu|Fri|Sat|Sun|Dec)\b/);
  });
});
