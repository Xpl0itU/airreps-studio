import { beforeEach, describe, expect, it, vi } from "vitest";
import { readPlace } from "../navigation";
import type { Session } from "../session";

const host = vi.hoisted(() => ({ ios: false }));
vi.mock("../session", () => ({ isIosHost: () => host.ios, useSession: () => ({}) }));

const address = { search: "", pathname: "/", origin: "https://studio.example" };
vi.stubGlobal("window", { location: address, addEventListener: () => {} });
vi.stubGlobal("history", {
  state: { index: 3 },
  replaceState: (_: unknown, __: string, url: string) => {
    address.search = url.includes("?") ? url.slice(url.indexOf("?")) : "";
  },
});

const { GOAL_IDS, GOAL_PAGE, clearGoal, landingFor, pickGoal } = await import("./goals");
const { shareLink, writeParam } = await import("./params");
const { PROBLEMS, QUESTIONS, problemsFor } = await import("./questions");

const pair = (chipset: Session["chipset"], info: object = {}) =>
  ({ id: 1, kind: "webserial", chipset, info: { buildInfo: [], ...info }, settings: {} }) as unknown as Session;
const TB = pair("yfy", { firmwareVersion: "V310.1.865.10" });
const HR = pair("hr", { otaVersion: "A5G_BY_G23_M05_ST_007_20260122_L", chipCode: "03E" });
const BLUETRUM = pair("bluetrum", { eqCaps: {} });
const HUILIAN = pair("huilian", { productModel: "A10" });

beforeEach(() => {
  address.search = "";
  host.ios = false;
});

describe("the goal in the address", () => {
  it("is there while it waits, next to what else the address says", () => {
    address.search = "?demo=tb&tab=help&section=iphone";
    pickGoal("pair");
    expect(address.search).toBe("?demo=tb&goal=pair&tab=help&section=iphone");
    clearGoal();
    expect(address.search).toBe("?demo=tb&tab=help&section=iphone");
  });

  it("writes and removes one key only", () => {
    address.search = "?tab=eq&x=1";
    writeParam("for", "152.6.23.41");
    expect(new URLSearchParams(address.search).get("for")).toBe("152.6.23.41");
    writeParam("for", null);
    expect(address.search).toBe("?x=1&tab=eq");
  });

  it("makes links that carry nothing else from this visit", () => {
    address.search = "?demo=tb&tab=eq";
    expect(shareLink({ tab: "home", section: null }, { goal: "sound" })).toBe("https://studio.example/?goal=sound");
    expect(shareLink({ tab: "help", section: "iphone" }, { for: "152.6.23.41" })).toBe(
      "https://studio.example/?for=152.6.23.41&tab=help&section=iphone",
    );
  });
});

describe("landingFor", () => {
  it("opens the section that belongs to the goal", () => {
    const at = (goal: (typeof GOAL_IDS)[number]) => {
      const { tab, section } = landingFor(goal, TB);
      return section ? `${tab}/${section}` : tab;
    };
    expect(GOAL_IDS.map(at)).toEqual(["help/iphone", "controls/devices", "eq", "controls/touch", "firmware", "identity/check"]);
  });

  it("says so when these earbuds can't do it", () => {
    expect(landingFor("sound", HR)).toEqual({ tab: "eq", section: null, hint: "help.land.builtInSounds" });
    // Not every Huilian pair takes a curve, and the goal can't know.
    expect(landingFor("sound", HUILIAN).hint).toBe("help.land.soundHuilian");
    expect(landingFor("taps", HR).hint).toBe("help.land.taps");
    expect(landingFor("taps", BLUETRUM)).toEqual({ tab: "controls", section: null, hint: "help.land.noTaps" });
    expect(landingFor("popup", BLUETRUM)).toEqual({ tab: "controls", section: null, hint: "help.land.noPopup" });
  });

  it("doesn't promise an update on an iPhone", () => {
    host.ios = true;
    expect(landingFor("update", TB).hint).toBe("help.land.updateIos");
  });
});

describe("questions and problems", () => {
  it("have ids that work as a link and don't collide with the pages", () => {
    for (const list of [QUESTIONS, PROBLEMS]) {
      const ids = list.map((q) => q.id);
      expect(new Set(ids).size).toBe(ids.length);
      for (const id of ids) {
        expect(readPlace(`?tab=help&section=${id}`)).toEqual({ tab: "help", section: id });
        expect([...Object.values(GOAL_PAGE), "which"]).not.toContain(id);
      }
    }
  });

  it("asks about missing chimes only when Studio can look for them", () => {
    const asked = (session: Session | null) => problemsFor(session).some((p) => p.id === "chimes");
    expect(asked(pair("yfy", { firmwareVersion: "130.6.52.29" }))).toBe(true);
    expect(asked(pair("yfy", { firmwareVersion: "130.6.400.3" }))).toBe(false);
    for (const session of [TB, HUILIAN, null]) expect(asked(session)).toBe(false);
    expect(problemsFor(null)).toHaveLength(PROBLEMS.length - 1);
  });
});
