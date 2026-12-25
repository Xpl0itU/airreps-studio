import { renderToStaticMarkup } from "react-dom/server";
import { describe, expect, it, vi } from "vitest";
import { I18nProvider } from "../i18n";
import { MESSAGES } from "../testing/messages";
import type { MakerServer, MakerUpdate } from "./flasher";
import { MakerServerPage } from "./MakerServerPage";

vi.mock("../session", () => ({ useSession: () => ({ fotaLock: false }) }));

const page = (update: Partial<MakerUpdate>) => {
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
      <MakerServerPage maker={maker} reported="130.6.52.29" onReady={() => {}} />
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

  it("is not fetched when there are no files", () => {
    expect(page({ fileNames: [] })).not.toContain(MESSAGES.en["fw.server.get"]);
  });
});
