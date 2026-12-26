import { renderToStaticMarkup } from "react-dom/server";
import { afterEach, beforeEach, describe, expect, it, vi } from "vitest";
import { beginRun, clearRun, type RunFailure } from "../firmware/run";
import { I18nProvider } from "../i18n";
import { MESSAGES } from "../testing/messages";

const place = vi.hoisted(() => ({ section: null as string | null, ios: false }));
vi.mock("../session", () => ({
  isIosHost: () => place.ios,
  useSession: () => ({ session: null, tab: "help", section: place.section, setTab: () => {}, goUp: () => {} }),
}));
const { HelpPages } = await import("./HelpPages");

const EN = MESSAGES.en;
const HALF: RunFailure = { error: new Error("x"), stopped: false, aftermath: "partly-written", halfWritten: "left", canContinue: false };
const show = (section: string | null, ios = false) => {
  Object.assign(place, { section, ios });
  return renderToStaticMarkup(
    <I18nProvider initialLocale="en">
      <HelpPages />
    </I18nProvider>,
  );
};
const breakOff = () =>
  beginRun({
    family: "huilian",
    build: { name: "own.up", entryId: null, sha256: "aa", soundsOnly: false, newSounds: false, tester: false },
    device: { modelId: "m", modelName: "Pro", image: "", units: "one-by-one", versionBefore: "1" },
    link: { kind: "webserial", demoProfile: null, sessionId: 1 },
  }).fail(HALF);

beforeEach(() => vi.stubGlobal("window", { location: { origin: "https://studio.test", pathname: "/", search: "" } }));
afterEach(() => {
  clearRun();
  vi.unstubAllGlobals();
});

describe("advice for an earbud with only half an update", () => {
  const INTO_CASE = /(put|place)[^.]*\bin the case\b/i;

  it.each([
    ["problems", false],
    ["problems", true],
    [null, false],
    [null, true],
  ])("never sends it into the case (%s, iPhone: %s)", (section, ios) => {
    expect(show(section, ios)).toMatch(INTO_CASE);
    breakOff();
    const html = show(section, ios);
    expect(html).not.toMatch(INTO_CASE);
    expect(html).toContain(EN["fw.fail.halfLeft"]);
    expect(html.includes(EN["help.note.updateIos"])).toBe(ios);
  });

  it("offers the rest of the update in place of the check", () => {
    expect(show("problems")).toContain(EN["help.offer.title"]);
    breakOff();
    const html = show("problems");
    expect(html).not.toContain(EN["help.offer.title"]);
    expect(html).toContain(EN["fw.second.cutOffLeft"]);
    expect(html).toContain(EN["common.openFirmware"]);
  });
});
