import { renderToStaticMarkup } from "react-dom/server";
import { describe, expect, it } from "vitest";
import { I18nProvider } from "../i18n";
import { IncludedData } from "./IncludedData";
import type { ReportDiagnostics, ReportPayload } from "./schema";
import { sampleConnectedReport } from "./testFixtures";

/** What someone reads before they open the details. */
function closedView(extra: Partial<ReportDiagnostics>, context?: ReportPayload["context"]) {
  const payload = sampleConnectedReport({ context });
  return renderToStaticMarkup(
    <I18nProvider initialLocale="en">
      <IncludedData payload={{ ...payload, diagnostics: { ...payload.diagnostics, ...extra } }} />
    </I18nProvider>,
  );
}

describe("what is sent along", () => {
  it("names battery and error messages without being asked", () => {
    const html = closedView({});
    expect(html).toMatch(/error messages/);
    expect(html).toMatch(/battery/);
    expect(html).not.toContain("iPhone check");
    expect(html).not.toContain("Memory check of the headset");
    expect(html).not.toContain("The result for each earbud");
  });

  it("never tucks away the result of a check", () => {
    const identityCheck = { verdict: "ok" } as ReportDiagnostics["identityCheck"];
    const maxLayout = { ok: false } as ReportDiagnostics["maxLayout"];
    const html = closedView({ identityCheck, maxLayout });
    expect(html).toContain("which details are stored, how long each one is");
    expect(html).toContain("also its first bytes");
    const soundCheck = (source: string) => closedView({}, { source, message: "from the check" });
    expect(soundCheck("sound-check")).toContain("The result for each earbud");
    // It ended early and has no result.
    expect(soundCheck("sound-check-failed")).not.toContain("The result for each earbud");
  });
});
