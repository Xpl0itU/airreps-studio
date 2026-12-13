/**
 * UI-level check for the Lab tab's boot-region button. The repo has no DOM
 * test harness (no jsdom / testing-library), so this is the closest existing
 * equivalent: server-render the actual exported component (its i18n context
 * has an English default, so no providers are needed) and assert the label
 * and description the maintainer reads are really in the rendered output.
 */
import { describe, expect, it } from "vitest";
import { renderToString } from "react-dom/server";
import { BootRegionDumpButton } from "./LabTab";

describe("BootRegionDumpButton (Lab tab)", () => {
  it("renders a button labelled for the boot region, with the FOTA-coverage description", () => {
    const html = renderToString(
      <BootRegionDumpButton disabled={false} onDump={() => {}} />,
    );
    expect(html).toContain("<button");
    expect(html).toContain("Dump boot region (0x0–0x14000)");
    expect(html).toContain("The first 80 KB of flash (0x00000–0x13FFF)");
    expect(html).toContain("FOTA packages don");
    expect(html).not.toContain("disabled");
  });

  it("renders disabled when no dump can start (no device / dump running)", () => {
    const html = renderToString(
      <BootRegionDumpButton disabled onDump={() => {}} />,
    );
    expect(html).toContain("Dump boot region (0x0–0x14000)");
    expect(html).toContain("disabled");
  });
});
