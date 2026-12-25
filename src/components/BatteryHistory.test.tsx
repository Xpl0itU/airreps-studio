import { renderToStaticMarkup } from "react-dom/server";
import { describe, expect, it } from "vitest";
import { I18nProvider, type Locale } from "../i18n";
import { BatteryHistoryPanel } from "./BatteryHistory";

const HOUR = 60 * 60_000;
const NOW = Date.UTC(2026, 11, 24, 12);
const points = [50, 40, 30].map((age, i) => ({
  t: NOW - age * HOUR,
  l: 90 - i, r: 90 - i, c: null, chL: false, chR: false, chC: null,
}));

const chart = (locale: Locale) =>
  renderToStaticMarkup(
    <I18nProvider initialLocale={locale}>
      <BatteryHistoryPanel points={points} estimate={null} charging={false} onClear={() => {}} now={NOW} />
    </I18nProvider>,
  );

describe("the battery chart", () => {
  it("writes its dates in the language of Studio, not in that of the browser", () => {
    // Readings from the days before, so it starts with seven days: weekdays under the chart.
    expect(chart("en")).toMatch(/17 Thu.*Dec 22, 2026/s);
    expect(chart("zh")).toMatch(/17日周四/);
    expect(chart("zh")).not.toMatch(/\b(Mon|Tue|Wed|Thu|Fri|Sat|Sun|Dec)\b/);
  });
});
