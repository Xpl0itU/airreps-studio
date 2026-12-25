import { renderToStaticMarkup } from "react-dom/server";
import { afterEach, beforeEach, describe, expect, it, vi } from "vitest";
import type { FlashCheck, Flasher } from "../firmware/flasher";
import { useFlashers } from "../firmware/flashers";
import { hideNote, pairId, rememberAsked, replaceNote } from "../firmware/secondEarbud";
import { I18nProvider } from "../i18n";
import { MESSAGES } from "../testing/messages";
import { fakeStorage } from "../testing/soundSessions";
import { FirmwareTab } from "./FirmwareTab";

const state = vi.hoisted(() => ({
  session: {} as object,
  section: null as string | null,
  pending: {},
  fotaLock: false,
  /** What the connected Huilian earbud answers. It is asked in an effect, and nothing runs those here. */
  inOtaMode: null as boolean | null,
}));
vi.mock("../firmware/useHuilianFlasher", async (original) => {
  const real = await original<typeof import("../firmware/useHuilianFlasher")>();
  return { ...real, useHuilianFlasher: () => ({ ...real.useHuilianFlasher(), inOtaMode: state.inOtaMode }) };
});
vi.mock("../session", () => ({
  useSession: () => state,
  asHuilian: (s: unknown) => s,
  asBluetrum: (s: unknown) => s,
}));

const render = () =>
  renderToStaticMarkup(
    <I18nProvider initialLocale="en">
      <FirmwareTab />
    </I18nProvider>,
  );

/** The flasher as the "get ready" page sees it. */
function flasherNow(): Flasher {
  let seen: Flasher | null = null;
  function Probe() {
    seen = useFlashers().current;
    return null;
  }
  renderToStaticMarkup(
    <I18nProvider initialLocale="en">
      <Probe />
    </I18nProvider>,
  );
  return seen!;
}

const checkNow = (id: string): FlashCheck => flasherNow().checks.find((c) => c.id === id)!;

const tb = (info: object, settings: object = {}) => ({
  id: 1,
  chipset: "yfy",
  kind: "webserial",
  race: {},
  settings,
  info: { buildInfo: [], batteryCharging: { left: null, right: null, case: null }, ...info },
});

beforeEach(() => {
  state.section = null;
  state.fotaLock = false;
  state.inOtaMode = null;
});

describe("a Huilian earbud that waits for the rest of an update", () => {
  const session = { chipset: "huilian", kind: "webserial", info: { productModel: "H2S Ultra", chipModel: "377H3" } };
  const notice = (html: string) => /data-half-done="([\w-]+)"/.exec(html)?.[1] ?? null;
  const buttons = (html: string) =>
    [...html.slice(html.indexOf("data-half-done")).matchAll(/<button type="button" class="btn[^>]*>([^<]*)</g)].map((m) => m[1]);
  beforeEach(() => {
    state.session = session;
    state.inOtaMode = true;
    fakeStorage(vi.stubGlobal);
    Object.assign(window, { location: { search: "" } });
  });
  afterEach(() => vi.unstubAllGlobals());

  it("is named without a note, for example on a second device, with every way to the same version", () => {
    const html = render();
    expect(notice(html)).toBe("reported");
    expect(html).toContain(MESSAGES.en["fw.second.reportedBody"]);
    const [maker, file] = [MESSAGES.en["fw.row.maker"], MESSAGES.en["fw.row.file"]];
    expect(buttons(html).slice(0, 3)).toEqual([MESSAGES.en["fw.row.all"], maker, file]);
    // Not the page that is open already.
    state.section = "file";
    expect(buttons(render()).slice(0, 3)).not.toContain(file);
    state.section = null;
    state.inOtaMode = false;
    expect(notice(render())).toBeNull();
  });

  it("is told apart from one that Studio only told to wait", () => {
    rememberAsked(pairId(session as never), "one");
    const html = render();
    expect(notice(html)).toBe("asked");
    expect(html).toContain(MESSAGES.en["fw.huilian.onlyAsked"]);
    expect(html).not.toContain(MESSAGES.en["fw.second.reportedBody"]);
  });

  it("cannot be put away, and a note that was put away comes back", () => {
    const note = { done: null, cutOff: "left", sha256: "aa", entryId: null, name: "own.up", fileName: "own.up", at: Date.now() } as const;
    const kept = { ...note, pair: pairId(session as never) };
    replaceNote(null, kept);
    state.inOtaMode = null;
    expect(render()).toContain(`>${MESSAGES.en["common.dismiss"]}<`);
    hideNote(kept);
    expect(notice(render())).toBeNull();
    state.inOtaMode = true;
    const html = render();
    expect(notice(html)).toBe("cut-off");
    expect(html).not.toContain(`>${MESSAGES.en["common.dismiss"]}<`);
  });
});

describe("firmware catalog during an update", () => {
  it.each([
    { chipset: "huilian", info: { productModel: "H2S Ultra", chipModel: "377H3" } },
    { chipset: "hr", info: { otaVersion: "A5G_BY_G23_M03_EQ2", chipModel: "AB1562AE" } },
  ])("locks package loading for $chipset until the update finishes", (session) => {
    state.session = session;
    state.section = "versions";
    const loadButtons = (locked: boolean) => {
      state.fotaLock = locked;
      return render()
        .split("<button")
        .slice(1)
        .map((part) => part.split("</button>")[0])
        .filter((button) => button.includes(MESSAGES.en["fw.build.choose"]));
    };
    const available = loadButtons(false);
    expect(available.length).toBeGreaterThan(0);
    expect(available.every((button) => !button.includes('disabled=""'))).toBe(true);
    const locked = loadButtons(true);
    expect(locked).toHaveLength(available.length);
    expect(locked.every((button) => button.includes('disabled=""'))).toBe(true);
  });

  it("locks the recommended build as well", () => {
    state.session = tb({ firmwareVersion: "V310.1.865.8", fotaCompany: "S865_cc" });
    const get = () => render().split("<button").find((part) => part.includes(MESSAGES.en["fw.status.get"]));
    expect(get()).toBeDefined();
    expect(get()).not.toContain('disabled=""');
    state.fotaLock = true;
    expect(get()).toContain('disabled=""');
  });

  it.each(["hr", "huilian"])("blocks acknowledgement for %s before a package is loaded", (chipset) => {
    state.session = { chipset, info: {} };
    const { confirmations, canInstall } = flasherNow();
    expect(confirmations.length).toBeGreaterThan(0);
    expect(confirmations.every((c) => c.disabled && !c.checked)).toBe(true);
    expect(canInstall).toBe(false);
  });

  it("treats an unread HR battery level as a blocker, not as a pass", () => {
    const battery = (info: object) => {
      state.session = { chipset: "hr", info };
      return checkNow("battery");
    };
    expect(battery({}).state).not.toBe("ok");
    expect(battery({}).detail).toBe(MESSAGES.en["fw.check.batteryUnread"]);
    // One bud reporting is still not enough.
    expect(battery({ batteryLeft: 80 }).state).not.toBe("ok");
    expect(battery({ batteryLeft: 80, batteryRight: 10 }).state).toBe("failed");
    const both = battery({ batteryLeft: 80, batteryRight: 75 });
    expect(both.state).toBe("ok");
    expect(both.detail).toContain("80%");
    expect(both.detail).toContain("75%");
  });

  it("warns that buds charging in the case will drop the update", () => {
    const buds = (left: boolean | null, right: boolean | null) => {
      state.session = tb({
        firmwareVersion: "31.6.505.68",
        peer: {},
        batteryLeft: 100,
        batteryRight: 100,
        batteryAgent: 100,
        batteryPartner: 100,
        batteryUpdatedAt: 1,
        batterySource: "event",
        batteryCharging: { left, right, case: false },
      });
      return checkNow("buds");
    };
    const warning = { state: "warning", detail: MESSAGES.en["firmware.budsInCase"] };
    // AR-BKR8ST: both buds in the case, link up, every update cut off by the lid.
    expect(buds(true, true)).toMatchObject(warning);
    expect(buds(true, false)).toMatchObject(warning);
    expect(buds(false, false).state).toBe("ok");
    expect(buds(null, null).state).toBe("ok");
  });

  it("says which earbud is missing instead of only refusing", () => {
    state.session = tb({ firmwareVersion: "31.6.505.68", peer: null });
    expect(checkNow("buds")).toMatchObject({ state: "failed", detail: MESSAGES.en["fw.check.oneBud"] });
    expect(flasherNow().canInstall).toBe(false);
  });

  it("points an H230 Max on an older version at the manufacturer's iOS update", () => {
    const status = (firmwareVersion: string, fotaCompany: string) => {
      state.session = tb(
        { firmwareVersion, fotaCompany, fotaModule: "AB1561M", batteryAgent: 100 },
        { isAirPodsMax: true },
      );
      return render();
    };
    const hint = "152.6.230.5 adds support for newer iOS versions";
    expect(status("152.6.230.1", "H230_cc pro max")).toContain(hint);
    expect(status("152.6.230.4", "H230_cc pro max")).toContain(hint);
    // Already there, or another board: that file is not for them.
    expect(status("152.6.230.5", "H230_cc pro max")).not.toContain(hint);
    expect(status("152.6.23.43", "H23_cc pro max")).not.toContain(hint);
    expect(status("152.6.22.31", "H22_cc pro max")).not.toContain(hint);
  });
});
