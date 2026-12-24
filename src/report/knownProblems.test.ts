import { describe, expect, it } from "vitest";
import { BRIDGE_VERSION } from "../lib/bridge";
import type { HostOs } from "../lib/connectGuidance";
import { MESSAGES } from "../testing/messages";
import { KNOWN_PROBLEMS, findKnownProblem } from "./knownProblems";
import type { ReportCategory, ReportConnectFailure, ReportDevice, ReportDiagnostics } from "./schema";
import { sampleConnectedReport, sampleReport } from "./testFixtures";

type Platform = Partial<ReportDiagnostics["platform"]>;
type Connection = Partial<ReportDiagnostics["connection"]>;

/** Nothing connected, category "Won't connect". */
function notConnected(os: HostOs, failure: ReportConnectFailure | null, platform: Platform = {}, connection: Connection = {}) {
  const d = sampleReport().diagnostics;
  return {
    os,
    category: "connect" as ReportCategory,
    diagnostics: {
      ...d,
      platform: { ...d.platform, ...platform },
      connection: { ...d.connection, ...connection, failure },
    },
  };
}

/** A pair is connected. */
function connected(category: ReportCategory, device: Partial<ReportDevice> = {}, connection: Connection = {}) {
  const d = sampleConnectedReport().diagnostics;
  return {
    os: "windows" as HostOs,
    category,
    diagnostics: {
      ...d,
      connection: { ...d.connection, ...connection },
      device: { ...d.device!, ...device },
    },
  };
}

const serial = (reason: string, entry?: string): ReportConnectFailure => ({
  transport: "webserial",
  reason,
  ...(entry ? { entry } : {}),
});
const le = (reason: string): ReportConnectFailure => ({ transport: "webbluetooth", reason });
const idFor = (facts: Parameters<typeof findKnownProblem>[0]) => findKnownProblem(facts)?.id ?? null;
const noApis = { webSerial: false, webBluetooth: false };

describe("known problems while nothing is connected", () => {
  it.each<[string, ReturnType<typeof notConnected>, string | null]>([
    ["Safari on an iPhone", notConnected("ios", null, noApis), "iphone-browser"],
    ["Bluefy, earbuds picked, no link", notConnected("ios", le("ble-connect"), { webSerial: false }), "iphone-connection"],
    ["Bluefy, list closed by itself", notConnected("ios", le("ble-nothing-found"), { webSerial: false }), "iphone-connection"],
    ["Bluefy before any attempt", notConnected("ios", null, { webSerial: false }), null],
    ["Bluefy with Bluetooth switched off", notConnected("ios", le("ble-unavailable"), { webSerial: false }), "bluetooth-off"],
    ["Firefox on Windows", notConnected("windows", null, noApis), "browser-without-bluetooth"],
    ["a page without https has no Bluetooth either", notConnected("windows", null, { ...noApis, secureContext: false }), null],
    [
      "Firefox on a Mac with the Bridge",
      notConnected("macos", null, noApis, { bridge: { version: BRIDGE_VERSION, deviceCount: 1 } }),
      null,
    ],
    ["a browser that never showed its list", notConnected("android", serial("picker-not-shown")), "list-never-shown"],
    ["an iPhone that never showed its list", notConnected("ios", le("picker-not-shown"), { webSerial: false }), null],
    ["a Mac that can't open the port", notConnected("macos", serial("port-open", "airoha")), "mac-needs-bridge"],
    ["a Mac where nothing answers", notConnected("macos", serial("handshake", "spp")), "mac-needs-bridge"],
    ["a Mac with a closed list", notConnected("macos", serial("picker-dismissed")), "mac-needs-bridge"],
    ["a Mac over Bluetooth LE", notConnected("macos", le("ble-connect")), "mac-needs-bridge"],
    ["a Mac with Bluetooth switched off", notConnected("macos", le("ble-unavailable")), "bluetooth-off"],
    ["Brave, which blocks Bluetooth", notConnected("windows", le("ble-disabled")), "browser-bluetooth-off"],
    [
      "a Mac with an old Bridge",
      notConnected("macos", { transport: "bridge", reason: "handshake" }, {}, { bridge: { version: "1.0.0", deviceCount: 1 } }),
      "bridge-outdated",
    ],
    [
      "a Mac with an old Bridge, before any attempt",
      notConnected("macos", null, {}, { bridge: { version: "1.0.0", deviceCount: 1 } }),
      null,
    ],
    [
      "a Bridge without earbuds",
      notConnected("macos", { transport: "bridge", reason: "bridge-no-devices" }, {}, { bridge: { version: BRIDGE_VERSION, deviceCount: 0 } }),
      "bridge-finds-nothing",
    ],
    [
      "a Bridge that gets no answer",
      notConnected("macos", { transport: "bridge", reason: "handshake" }, {}, { bridge: { version: BRIDGE_VERSION, deviceCount: 2 } }),
      "bridge-silent",
    ],
    ["the standard entry stays silent", notConnected("windows", serial("handshake", "spp")), "standard-entry-silent"],
    ["the TigerBuilder entry stays silent: cause unknown", notConnected("windows", serial("handshake", "airoha")), null],
    ["Bluetooth LE on Android", notConnected("android", le("ble-connect")), "bluetooth-le-off-mac"],
    ["Bluetooth LE where it is the only way", notConnected("android", le("ble-connect"), { webSerial: false }), null],
    ["a closed list on Windows", notConnected("windows", serial("picker-dismissed")), "not-in-list"],
    ["a port that is busy", notConnected("windows", serial("port-open", "airoha")), null],
    ["no attempt yet", notConnected("windows", null), null],
  ])("%s", (_name, facts, id) => {
    expect(idFor(facts)).toBe(id);
  });

  it("stays silent when the report is about something else", () => {
    const facts = notConnected("windows", serial("picker-dismissed"));
    for (const category of ["settings", "sound", "app", "other"] as const) {
      expect(idFor({ ...facts, category }), category).toBeNull();
    }
  });

  it("stays silent for a report from an app that doesn't record the attempt", () => {
    const { os, category, diagnostics } = notConnected("windows", null);
    const { failure: _absent, ...connection } = diagnostics.connection;
    expect(idFor({ os, category, diagnostics: { ...diagnostics, connection } })).toBeNull();
  });
});

describe("known problems with connected earbuds", () => {
  it.each<[string, Partial<ReportDevice>]>([
    ["TigerBuilder", { flags: { singleUnit: false, partnerLinked: false }, battery: { left: 80, right: null } }],
    ["Huilian", { family: "huilian", flags: { singleUnit: false, leftConnected: true, rightConnected: false } }],
    ["HR", { family: "hr", flags: { singleUnit: false, leftConnected: false, rightConnected: true } }],
    ["Bluetrum", { family: "bluetrum", flags: { singleUnit: false, twsConnected: false } }],
  ])("%s with one earbud missing", (_name, device) => {
    expect(idFor(connected("firmware", device))).toBe("one-earbud");
    expect(idFor(connected("sound", device))).toBe("one-earbud");
    expect(idFor(connected("app", device))).toBeNull();
  });

  it("trusts two battery levels more than one unanswered question for the partner", () => {
    const flags = { singleUnit: false, partnerLinked: false };
    const battery = { left: 80, right: 90, chargingLeft: false, chargingRight: false };
    expect(idFor(connected("firmware", { flags, battery }))).toBeNull();
    // The level of an earbud in the case is known, but it does not answer.
    expect(idFor(connected("firmware", { flags, battery: { ...battery, chargingRight: true } }))).toBe("one-earbud");
    expect(idFor(connected("firmware", { flags, battery: { ...battery, right: null } }))).toBe("one-earbud");
  });

  it("never asks a headset for its second earbud, or a pair that is complete", () => {
    expect(idFor(connected("firmware", { flags: { singleUnit: true, partnerLinked: false } }))).toBeNull();
    expect(idFor(connected("firmware", { flags: { singleUnit: false, partnerLinked: true } }))).toBeNull();
    expect(idFor(connected("firmware", { flags: {} }))).toBeNull();
  });

  it("asks about the iPhone when Studio is connected and the owner says it won't connect", () => {
    const max = { flags: { singleUnit: true, airpodsMax: true } };
    expect(idFor(connected("connect", max))).toBe("iphone-refuses");
    expect(idFor(connected("connect", { family: "hr", flags: { singleUnit: false } }))).toBe("iphone-refuses");
    expect(idFor(connected("firmware", max))).toBeNull();
    // No report says an iPhone refuses these.
    expect(idFor(connected("connect", { flags: { singleUnit: false, airpodsMax: false } }))).toBeNull();
  });

  it("names Apple mode only when it was read as off", () => {
    expect(idFor(connected("settings", { flags: { appleModeOff: true } }))).toBe("apple-mode-off");
    expect(idFor(connected("settings", { flags: { appleModeOff: false } }))).toBeNull();
    expect(idFor(connected("settings", { flags: {} }))).toBeNull();
    expect(idFor(connected("sound", { flags: { appleModeOff: true } }))).toBeNull();
  });

  it("keeps quiet for demo earbuds and during an update", () => {
    const one = { flags: { singleUnit: false, partnerLinked: false }, battery: { left: 80, right: null } };
    expect(idFor(connected("firmware", one))).toBe("one-earbud");
    expect(idFor(connected("firmware", one, { demo: true }))).toBeNull();
    expect(idFor(connected("firmware", one, { firmwareUpdateInProgress: true }))).toBeNull();
  });

  it("sends updates away from the iPhone", () => {
    expect(idFor({ ...connected("firmware"), os: "ios" })).toBe("update-on-iphone");
  });
});

describe("the rules themselves", () => {
  it("have ids a report may carry, each once", () => {
    const ids = KNOWN_PROBLEMS.map((p) => p.id);
    expect(new Set(ids).size).toBe(ids.length);
    for (const id of ids) expect(id).toMatch(/^[a-z][a-z-]{2,39}$/);
  });

  it("each say what to do, in both languages", () => {
    for (const p of KNOWN_PROBLEMS) {
      expect(p.steps.length, p.id).toBeGreaterThan(0);
      for (const key of [p.title, p.body, ...p.steps, ...(p.goTo ? [p.goTo.label] : [])]) {
        expect(MESSAGES.en[key], key).toBeTruthy();
        expect(MESSAGES.zh[key], key).toBeTruthy();
      }
    }
  });
});
