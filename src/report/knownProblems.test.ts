import { describe, expect, it } from "vitest";
import { BRIDGE_VERSION } from "../lib/bridge";
import { BluetrumClient, appendBluetrumCrc16 } from "../lib/bluetrum";
import { BluetrumDemoTransport } from "../lib/demo/bluetrum";
import type { HostOs } from "../lib/connectGuidance";
import { parseHrBattery } from "../lib/hr";
import { decodeHuilianBatteryPayload } from "../lib/huilian";
import { MESSAGES } from "../testing/messages";
import type { Session } from "../session";
import { collectDiagnostics } from "./diagnostics";
import { KNOWN_PROBLEMS, findKnownProblem } from "./knownProblems";
import type { ReportCategory, ReportConnectFailure, ReportDevice, ReportDiagnostics } from "./schema";
import { SessionLog } from "./sessionLog";
import { sampleConnectedReport, sampleReport } from "./testFixtures";

type Platform = Partial<ReportDiagnostics["platform"]>;
type Connection = Partial<ReportDiagnostics["connection"]>;

/** Nothing connected, category "Won't connect". */
function notConnected(os: HostOs, failure: ReportConnectFailure | null, platform: Platform = {}, connection: Connection = {}) {
  const d = sampleReport().diagnostics;
  return {
    source: "header",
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
    source: "header",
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
    ["Bluefy, connected but no answer", notConnected("ios", le("handshake"), { webSerial: false }), "iphone-silent"],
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
      "a Bridge that finds nothing and can't say why",
      notConnected("macos", { transport: "bridge", reason: "bridge-no-devices" }, {}, { bridge: { version: "1.14.1", deviceCount: 0 } }),
      "bridge-outdated",
    ],
    [
      "a Bridge without earbuds",
      notConnected("macos", { transport: "bridge", reason: "bridge-no-devices" }, {}, { bridge: { version: BRIDGE_VERSION, deviceCount: 0 } }),
      "bridge-finds-nothing",
    ],
    [
      "a Bridge without the earbuds that were asked for",
      notConnected("macos", { transport: "bridge", reason: "earbuds-away" }, {}, { bridge: { version: BRIDGE_VERSION, deviceCount: 1 } }),
      "bridge-earbuds-away",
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
    ["a closed list on Windows", notConnected("windows", serial("picker-dismissed")), "not-in-list-windows"],
    ["a closed list on Linux", notConnected("linux", serial("picker-dismissed")), "not-in-list"],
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
    const facts = notConnected("windows", null);
    const { failure: _absent, ...connection } = facts.diagnostics.connection;
    expect(idFor({ ...facts, diagnostics: { ...facts.diagnostics, connection } })).toBeNull();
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
    // Neither the partner nor the battery answered: that says nothing.
    expect(idFor(connected("firmware", { flags, battery: { left: null, right: null } }))).toBeNull();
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
    const s52 = { firmware: { version: "130.6.52.29" }, flags: { singleUnit: false, airpodsMax: false } };
    expect(findKnownProblem(connected("connect", s52))).toMatchObject({ id: "iphone-refuses-earbuds", issue: 78 });
    expect(idFor(connected("sound", s52))).toBeNull();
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

  it("sends updates away from the iPhone, but only where they are done", () => {
    const facts = { ...connected("firmware"), os: "ios" as const };
    const on = (tab: string) => ({ ...facts, diagnostics: { ...facts.diagnostics, app: { ...facts.diagnostics.app, tab } } });
    expect(idFor(on("firmware"))).toBe("update-on-iphone");
    expect(idFor(on("home"))).toBeNull();
  });
});

describe("what a real handshake leaves open", () => {
  /** What the form finds for these earbuds, connected in Chrome on Windows. */
  function idsFor(session: Session) {
    const { diagnostics } = collectDiagnostics({
      app: { version: "2.0.0", commit: null, mode: "test", path: "/", tab: "home" },
      env: {
        userAgent: "Mozilla/5.0 (Windows NT 10.0; Win64; x64) Chrome/143.0.0.0 Safari/537.36",
        hostOs: "windows",
        language: "en",
        viewport: { width: 1280, height: 800, dpr: 1 },
        touch: false,
        online: true,
        secureContext: true,
        webSerial: true,
        webBluetooth: true,
      },
      session,
      connecting: null,
      connectError: null,
      connectFailure: null,
      lastChipset: null,
      bridgeDetected: null,
      fotaLock: false,
      log: new SessionLog(),
    });
    return (["firmware", "sound"] as const).map((category) =>
      idFor({ source: "header", os: "windows", category, diagnostics }),
    );
  }
  const session = (part: object) =>
    ({ id: 1, kind: "webserial", transportName: "Bluetooth", demoProfile: null, connectedAt: Date.now(), settings: {}, ...part }) as unknown as Session;

  it("Bluetrum firmware that doesn't say whether both earbuds are linked", async () => {
    /** Answers the EQ question in the old "EQ0" form, which has no such field. */
    class OldFirmware extends BluetrumDemoTransport {
      override async write(data: Uint8Array): Promise<void> {
        if (String.fromCharCode(...data.slice(0, 4)) !== "EQ?#") return super.write(data);
        const reply = appendBluetrumCrc16(new Uint8Array([0x45, 0x51, 0x30, 0x2a, 0x06, 0x00, 0x0c, 0x04, 0x05, 0x01]));
        (this as unknown as { emit(bytes: Uint8Array): void }).emit(reply);
      }
    }
    const transport = new OldFirmware();
    const bt = new BluetrumClient(transport);
    const { info, settings } = await bt.handshakeAndRead();
    expect(info).toMatchObject({ twsConnected: false, fot: null });
    expect(idsFor(session({ chipset: "bluetrum", info, settings, bt }))).toEqual([null, null]);

    transport.twsConnected = false;
    const fot = await bt.probeFotInfo();
    expect(idsFor(session({ chipset: "bluetrum", info: { ...info, fot }, settings, bt }))).toEqual(["one-earbud", "one-earbud"]);
  });

  it("Huilian and HR earbuds that never sent their battery levels", () => {
    const huilian = (reply: Uint8Array | null) => session({ chipset: "huilian", info: decodeHuilianBatteryPayload(reply) });
    expect(idsFor(huilian(null))).toEqual([null, null]);
    expect(idsFor(huilian(new Uint8Array([80, 0x7f, 60])))).toEqual(["one-earbud", "one-earbud"]);

    const hr = (reply: string) => {
      const { left, right } = parseHrBattery(reply);
      return session({
        chipset: "hr",
        info: { batteryLeft: left, batteryRight: right, leftConnected: left !== null, rightConnected: right !== null },
      });
    };
    expect(idsFor(hr(""))).toEqual([null, null]);
    expect(idsFor(hr("80,90,60"))).toEqual([null, null]);
    expect(idsFor(hr("80,,60"))).toEqual(["one-earbud", "one-earbud"]);
  });
});

describe("where the form was opened", () => {
  const facts = connected("connect", { family: "hr", flags: { singleUnit: false } });
  const onTheirOwn = ["header", "footer", "link", "help"];

  /** The tag of every button outside this folder, read from the source, so none is forgotten. */
  const tags = Object.values(
    import.meta.glob<string>(["../**/*.tsx", "!./**"], { query: "?raw", import: "default", eager: true }),
  )
    .flatMap((code) => [...code.matchAll(/(?:<ReportThisButton|openReport\()[^;]*?source[=:]\s*(\{[^}]*\}|"[^"]*")/g)])
    .flatMap(([, value]) => [...value.matchAll(/"([\w.-]+)"/g)].map(([, tag]) => tag));

  it("answers people who came on their own", () => {
    for (const source of onTheirOwn) expect(idFor({ ...facts, source }), source).toBe("iphone-refuses");
  });

  it("never answers next to an explanation, or when we asked for the report", () => {
    expect(tags).toEqual(
      expect.arrayContaining([
        ...["connect-error", "connect-hint", "crash", "firmware.max-layout", "flash-error", "help-iphone"],
        ...["hr-unknown-model", "huilian-unknown-model", "identity-check", "tester-result", "toast"],
      ]),
    );
    for (const source of [...tags, "follow-up"].filter((tag) => !onTheirOwn.includes(tag))) {
      expect(idFor({ ...facts, source }), source).toBeNull();
    }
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
