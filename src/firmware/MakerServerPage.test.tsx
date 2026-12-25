import { renderToStaticMarkup } from "react-dom/server";
import { describe, expect, it, vi } from "vitest";
import { I18nProvider } from "../i18n";
import { MESSAGES } from "../testing/messages";
import type { MakerServer, MakerUpdate } from "./flasher";
import { MakerServerPage } from "./MakerServerPage";

vi.mock("../session", () => ({ useSession: () => ({ fotaLock: false }) }));

const page = (update: Partial<MakerUpdate>, reported = "130.6.52.29", loadProblem: string | null = null) => {
  const maker: MakerServer = {
    name: "FlyCC",
    canAsk: true,
    asking: false,
    answer: { version: "130.6.52.128", isNewer: true, notes: null, fileNames: ["left.bin", "right.bin"], blocked: null, ...update },
    problem: null,
    downloading: null,
    ask: async () => {},
    download: async () => true,
  };
  return renderToStaticMarkup(
    <I18nProvider initialLocale="en">
      <MakerServerPage maker={maker} loadProblem={loadProblem} reported={reported} onReady={() => {}} />
    </I18nProvider>,
  );
};

describe("what the maker's server offers", () => {
  it("can be fetched, unless Studio must not install it", () => {
    expect(page({})).toContain(MESSAGES.en["fw.server.get"]);
    const blocked = page({ blocked: "It erases the sounds." });
    expect(blocked).toContain("It erases the sounds.");
    expect(blocked).toContain(MESSAGES.en["fw.server.newer"]);
    expect(blocked).not.toContain(MESSAGES.en["fw.server.get"]);
  });

  it("says why the download failed and offers to try again", () => {
    const html = page({}, undefined, "The firmware could not be downloaded.");
    expect(html).toContain("The firmware could not be downloaded.");
    expect(html).toContain(MESSAGES.en["common.tryAgain"]);
  });

  it("does not push the version that is on the earbuds already", () => {
    const html = page({ isNewer: false }, "130.6.52.128");
    expect(html).toContain(MESSAGES.en["fw.server.same"]);
    expect(html).toContain(MESSAGES.en["fw.status.again"]);
    expect(html).not.toContain("btn-primary");
    expect(page({})).toContain("btn-primary");
  });

  it("is not fetched when there are no files", () => {
    expect(page({ fileNames: [] })).not.toContain(MESSAGES.en["fw.server.get"]);
  });
});
