import { renderToStaticMarkup } from "react-dom/server";
import { describe, expect, it, vi } from "vitest";
import { I18nProvider, type MessageKey } from "../i18n";
import { MESSAGES } from "../testing/messages";
import {
  identityCheckFor,
  identityCheckRunning,
  identityCheckStarted,
  rememberIdentityCheck,
} from "../identityCheckStore";
import {
  IDENTITY_RECORDS,
  identityRules,
  runIphoneIdentityCheck,
  type IdentityReader,
  type IphoneIdentityResult,
} from "../lib/iphoneIdentity";
import type { DemoTransport } from "../lib/demo/airoha";
import { RACE_CMD } from "../lib/race";
import type { YfySession } from "../session";
import { IdentityTab } from "../tabs/IdentityTab";
import { IPhoneIdentityCard, RepairNotice, iphoneRowState } from "./IPhoneIdentityCard";
import { tigerBuilderDemo } from "../testing/demo";
import { useAppleModeRepair, type AppleModeOutcome } from "./useAppleModeRepair";

const state = vi.hoisted(() => ({
  session: null as unknown,
  pending: {} as Record<string, boolean>,
  fotaLock: false,
  act: async () => undefined,
  isFotaLocked: () => false,
  toast: () => {},
  patchInfo: () => {},
  setTab: () => {},
  goUp: () => {},
  section: null as string | null,
}));
const tech = vi.hoisted(() => ({ on: false }));
vi.mock("../techNames", () => ({ useTechNames: () => tech.on, setTechNames: () => {} }));
vi.mock("../session", () => ({
  useSession: () => state,
  asYfy: (s: unknown) => s,
  asHl: (s: unknown) => s,
  asHr: (s: unknown) => s,
  errorMessage: (e: unknown) => String(e),
}));

// Obviously synthetic values: the card must never print them.
const SERIAL_TEXT = "TESTSERIAL";
const BUILD_TEXT = "TESTBLD";
const ascii = (s: string) => new TextEncoder().encode(s);

/** What each bud has stored; `undefined` means "the read got no answer". */
type Stored = Partial<Record<number, Uint8Array | undefined>>;
const GOOD: Record<number, Uint8Array> = {
  0xfb00: new Uint8Array([1]),
  0xfb01: ascii(SERIAL_TEXT),
  0xfb17: ascii("TESTLEFTSERIAL0001"),
  0xfb18: ascii("TESTRIGHTSERIAL002"),
  0xfb02: ascii("A3065"),
  0xfb07: ascii("DEMO BUDS "),
  0xfb19: ascii(`${BUILD_TEXT}\0`),
  0xfb24: new Uint8Array([0, 0]),
};

async function check(
  connected: Stored = {},
  partner: Stored | null = {},
  rules = identityRules(),
): Promise<IphoneIdentityResult> {
  const read = (overrides: Stored, key: number) => {
    if (!(key in overrides)) return GOOD[key];
    const value = overrides[key];
    if (value === undefined) throw new Error("RACE response timed out");
    return value;
  };
  const reader: IdentityReader = {
    readNvkey: async (key) => read(connected, key),
    getPeerDestination: async () => (partner ? { type: 5, id: 6 } : null),
    readPeerNvkey: async (key) => read(partner ?? {}, key),
  };
  return runIphoneIdentityCheck(reader, { rules, timeoutMs: 10, partnerTimeoutMs: 10, peerRetryDelayMs: 1 });
}

const session = (id: number, firmwareVersion = "V310.1.865.10.ULTRA") =>
  ({
    id,
    kind: "demo",
    transportName: "Demo",
    demoProfile: "865.10-ultra",
    connectedAt: 0,
    chipset: "yfy",
    info: {
      compatible: true,
      firmwareVersion,
      sdkVersion: "IoT_SDK_for_BT_Audio_V3.10.0",
      buildInfo: ["AB1571AM"],
      modelNumber: "A3065",
      bluetoothName: "AirPods Pro",
      nameMismatch: false,
      serial: SERIAL_TEXT,
      serialLeft: null,
      serialRight: null,
      peer: { type: 5, id: 6 },
      batteryCharging: { left: false, right: false, case: false },
    },
    settings: { raw: new Uint8Array(4), popupEnabled: true, ancMode: "anc", eqPresetIndex: 0, isAirPodsMax: false },
  }) as never;

let nextId = 100;
function render(
  locale: "en" | "zh",
  result: IphoneIdentityResult | null,
  opts: {
    firmwareVersion?: string;
    project?: string | null;
    partnerFirmwareVersion?: string | null;
  } = {},
) {
  const id = nextId++;
  if (result) rememberIdentityCheck(id, result);
  return renderToStaticMarkup(
    <I18nProvider initialLocale={locale}>
      <IPhoneIdentityCard
        session={session(id, opts.firmwareVersion)}
        project={opts.project}
        partnerFirmwareVersion={opts.partnerFirmwareVersion}
      />
    </I18nProvider>,
  )
    .replaceAll("&quot;", '"')
    .replaceAll("&#x27;", "'")
    .replaceAll("&amp;", "&");
}

const fill = (text: string, vars: Record<string, string | number>) =>
  Object.entries(vars).reduce((out, [k, v]) => out.replaceAll(`{${k}}`, String(v)), text);

describe.each(["en", "zh"] as const)("iPhone identity card in %s", (locale) => {
  const m = MESSAGES[locale];
  const has = (html: string, key: MessageKey) => html.includes(m[key]);
  /** A table cell showing exactly this text (the verdict may use the same word in a sentence). */
  const hasCell = (html: string, key: MessageKey) => html.includes(`>${m[key]}</span>`);

  it("only explains and offers the check before it was run", () => {
    const html = render(locale, null);
    expect(has(html, "identity.check.intro")).toBe(true);
    expect(has(html, "identity.check.run")).toBe(true);
    expect(has(html, "common.checkAgain")).toBe(false);
    expect(html).not.toContain("<table");
    expect(html).not.toContain('role="status"');
  });

  it("puts the verdict before the button and the table, and hides record numbers from everyone who did not ask", async () => {
    const result = await check({}, { 0xfb19: new Uint8Array(0) });
    const html = render(locale, result);
    const order = [m["identity.check.missingTitle"], m["common.checkAgain"], "<table"].map((s) => html.indexOf(s));
    expect(order.every((at) => at > 0)).toBe(true);
    expect([...order].sort((a, b) => a - b)).toEqual(order);
    expect(html).not.toMatch(/0x[0-9A-F]{2}/);
    tech.on = true;
    const expert = render(locale, result);
    tech.on = false;
    for (const { key } of IDENTITY_RECORDS) expect(expert).toContain(`0x${key.toString(16).toUpperCase()}`);
    expect(expert).toContain(`${m["identity.check.rec.build"]} (0xFB19)`);
  });

  it("says so plainly when both buds have all eight records and the mode is on", async () => {
    const html = render(locale, await check());
    expect(has(html, "identity.check.okTitle")).toBe(true);
    expect(has(html, "common.checkAgain")).toBe(true);
    expect(hasCell(html, "identity.check.cellModeOn")).toBe(true);
    expect(html).toContain("A3065");
    expect(html).toContain(fill(m["identity.check.cellBytes"], { n: 18 }));
    expect(hasCell(html, "identity.check.cellMissing")).toBe(false);
    expect(has(html, "identity.check.noRepair")).toBe(false);
    expect(has(html, "identity.check.enableAppleModeBtn")).toBe(false);
  });

  it("names the missing record and the bud, the consequence, and promises no fix", async () => {
    const html = render(locale, await check({}, { 0xfb19: new Uint8Array(0) }));
    expect(has(html, "identity.check.missingTitle")).toBe(true);
    expect(html).toContain(m["identity.check.colPartner"]);
    expect(html).toContain(
      fill(m["identity.check.budMissing"], { bud: m["identity.check.colPartner"], list: m["identity.check.rec.build"] }),
    );
    expect(has(html, "identity.check.missingBody")).toBe(true);
    expect(has(html, "identity.check.noRepair")).toBe(true);
    expect(has(html, "identity.check.enableAppleModeBtn")).toBe(false);
    expect(has(html, "identity.check.enableAppleModeHint")).toBe(false);
    expect(has(html, "report.reportThis")).toBe(true);
    expect(hasCell(html, "identity.check.cellMissing")).toBe(true);
    expect(has(html, "identity.check.okTitle")).toBe(false);
  });

  it("offers one-click Apple Mode repair when mode is off on S865 ULTRA with both buds checked", async () => {
    const html = render(locale, await check({ 0xfb00: new Uint8Array([0]) }));
    expect(has(html, "identity.check.modeOffTitle")).toBe(true);
    expect(html).toContain(fill(m["identity.check.budModeOff"], { bud: m["identity.check.colConnected"] }));
    expect(hasCell(html, "identity.check.cellModeOff")).toBe(true);
    expect(has(html, "identity.check.modeOffBody")).toBe(true);
    expect(has(html, "identity.check.enableAppleModeHint")).toBe(true);
    expect(has(html, "identity.check.enableAppleModeBtn")).toBe(true);
    expect(has(html, "identity.check.noRepair")).toBe(false);
    expect(has(html, "identity.check.enableAppleModeNeedsUltra")).toBe(false);
    expect(has(html, "identity.check.enableAppleModeNeedsPartner")).toBe(false);
    expect(has(html, "identity.check.missingTitle")).toBe(false);

    const partnerOff = render(locale, await check({}, { 0xfb00: new Uint8Array([0]) }));
    expect(has(partnerOff, "identity.check.enableAppleModeBtn")).toBe(true);
    expect(has(partnerOff, "identity.check.enableAppleModeHint")).toBe(true);
  });

  it("says that all is fine only when both earbuds were checked", async () => {
    const t = (key: MessageKey) => m[key];
    const s = session(nextId++);
    expect(iphoneRowState(s, await check(), t)).toBe(m["identity.check.rowOk"]);
    expect(iphoneRowState(s, await check({}, null), t)).toBeUndefined();
    expect(iphoneRowState(s, await check({ 0xfb19: new Uint8Array(0) }, null), t)).toBe(m["identity.check.rowProblem"]);
    expect(iphoneRowState(s, await check({}, { 0xfb07: ascii("TESTM") }), t)).toBe(m["identity.check.rowProblem"]);
  });

  it("offers Undo exactly when one earbud was changed and the other was not, or could not be read", () => {
    const notice = (outcome: AppleModeOutcome, canSwitchOn = false) => {
      const nothing = () => {};
      return renderToStaticMarkup(
        <I18nProvider initialLocale={locale}>
          <RepairNotice
            {...{ outcome, canSwitchOn }}
            running={null}
            disabled={false}
            onSwitchOn={nothing}
            onUndo={nothing}
          />
        </I18nProvider>,
      );
    };
    const HALF = { kind: "half", sure: true, sentBoth: false, reason: "" } as const;
    const half = notice(HALF);
    for (const key of [
      "identity.repair.halfTitle",
      "identity.repair.halfBody",
      "identity.repair.halfUndo",
      "identity.check.enableAppleModeNeedsPartner",
    ] as const) {
      expect(has(half, key), key).toBe(true);
    }
    expect(half).toContain(`${m["common.undo"]}</`);
    expect(has(half, "identity.repair.halfSwitchOn")).toBe(false);
    expect(has(half, "identity.check.enableAppleModeFailed")).toBe(false);
    const seen = notice(HALF, true);
    expect(has(seen, "identity.repair.halfSwitchOn")).toBe(true);
    expect(seen).toContain(`${m["common.undo"]}</`);
    expect(has(seen, "identity.check.enableAppleModeNeedsPartner")).toBe(false);
    const why = notice({ ...HALF, reason: m["identity.repair.partnerGone"] });
    expect(has(why, "identity.repair.partnerGone")).toBe(true);
    expect(has(why, "identity.repair.halfBody")).toBe(false);
    const maybe = notice({ ...HALF, sure: false });
    expect(has(maybe, "identity.repair.maybeTitle")).toBe(true);
    expect(has(maybe, "identity.repair.maybeBody")).toBe(true);
    expect(maybe).not.toContain(`>${m["identity.repair.halfTitle"]}`);
    expect(maybe).toContain(`${m["common.undo"]}</`);
    for (const outcome of [
      { kind: "failed", reason: "" },
      { kind: "unconfirmed" },
      { kind: "undone" },
      { kind: "on" },
    ] as const) {
      expect(notice(outcome), outcome.kind).not.toContain("<button");
    }
    expect(has(notice({ kind: "undone" }), "identity.repair.undone")).toBe(true);
  });

  it("does not offer one-click Apple Mode repair on stock 865.10 and explains ULTRA is required", async () => {
    const html = render(locale, await check({ 0xfb00: new Uint8Array([0]) }), {
      firmwareVersion: "V310.1.865.10",
    });
    expect(has(html, "identity.check.modeOffTitle")).toBe(true);
    expect(has(html, "identity.check.enableAppleModeBtn")).toBe(false);
    expect(has(html, "identity.check.enableAppleModeHint")).toBe(false);
    expect(html).toContain(fill(m["identity.check.enableAppleModeNeedsUltra"], { firmware: "ULTRA" }));
    expect(has(html, "identity.check.enableAppleModeNeedsPartner")).toBe(false);
    expect(has(html, "identity.check.noRepair")).toBe(false);
  });

  it("does not offer one-click Apple Mode repair when the partner bud was not reached", async () => {
    const html = render(locale, await check({ 0xfb00: new Uint8Array([0]) }, null));
    expect(has(html, "identity.check.modeOffTitle")).toBe(true);
    expect(has(html, "identity.check.partnerNotChecked")).toBe(true);
    expect(has(html, "identity.check.enableAppleModeBtn")).toBe(false);
    expect(has(html, "identity.check.enableAppleModeHint")).toBe(false);
    expect(has(html, "identity.check.enableAppleModeNeedsPartner")).toBe(true);
    expect(has(html, "identity.check.enableAppleModeNeedsUltra")).toBe(false);
    expect(has(html, "identity.check.noRepair")).toBe(false);
  });

  it("does not offer one-click Apple Mode repair when a record is also missing", async () => {
    const html = render(
      locale,
      await check({ 0xfb00: new Uint8Array([0]), 0xfb19: new Uint8Array(0) }),
    );
    expect(has(html, "identity.check.missingTitle")).toBe(true);
    expect(has(html, "identity.check.enableAppleModeBtn")).toBe(false);
    expect(has(html, "identity.check.enableAppleModeNeedsUltra")).toBe(false);
    expect(has(html, "identity.check.enableAppleModeNeedsPartner")).toBe(false);
    expect(has(html, "identity.check.noRepair")).toBe(true);
  });

  it("says which records ULTRA v1.7.0 replaces, and that they stop nothing", async () => {
    const firmwareVersion = "V310.1.705.59.ULTRA.v1.7.0";
    const rules = identityRules("S705", firmwareVersion);
    const short = { 0xfb17: ascii("TESTLEFT0001"), 0xfb18: ascii("TESTRIGHT002") };
    const opts = { firmwareVersion, project: "S705" };
    const html = render(locale, await check({}, { ...short, 0xfb24: new Uint8Array(0) }, rules), opts);
    expect(has(html, "identity.check.okGapsTitle")).toBe(true);
    expect(has(html, "identity.check.okGapsBody")).toBe(true);
    expect(html).toContain(m["identity.check.rec.serialLeft"]);
    expect(html).toContain(fill(m["identity.check.cellTooLong"], { n: 18, max: 12 }));
    expect(hasCell(html, "identity.check.cellMissing")).toBe(true);
    for (const key of ["okTitle", "missingTitle", "tooLongTitle", "noRepair"] as const) {
      expect(has(html, `identity.check.${key}`), key).toBe(false);
    }

    const needed = render(locale, await check({ ...short, 0xfb02: new Uint8Array(0) }, short, rules), opts);
    expect(has(needed, "identity.check.missingTitle")).toBe(true);
    expect(has(needed, "identity.check.neededBody")).toBe(true);
    expect(has(needed, "identity.check.missingBody")).toBe(false);
  });

  it("offers the repair on the Pro 2 V5.3 TB with ULTRA v1.7.0 only", async () => {
    const off = async (firmwareVersion: string) => {
      const stored = {
        0xfb00: new Uint8Array([0]),
        0xfb17: ascii("TESTLEFT0001"),
        0xfb18: ascii("TESTRIGHT002"),
      };
      const result = await check(stored, stored, identityRules("S705", firmwareVersion));
      return render(locale, result, { firmwareVersion, project: "S705" });
    };
    const ultra = await off("V310.1.705.59.ULTRA.v1.7.0");
    expect(has(ultra, "identity.check.enableAppleModeBtn")).toBe(true);
    for (const version of ["V310.1.705.59", "V310.1.705.59.ULTRA.v1.5.0"]) {
      const html = await off(version);
      expect(has(html, "identity.check.enableAppleModeBtn"), version).toBe(false);
      expect(html).toContain(
        fill(m["identity.check.enableAppleModeNeedsUltra"], { firmware: "ULTRA v1.8.0" }),
      );
    }
    // A switch that was never stored is repaired the same way.
    const never = await check(
      { 0xfb00: new Uint8Array(0), 0xfb17: ascii("TESTLEFT0001"), 0xfb18: ascii("TESTRIGHT002") },
      { 0xfb17: ascii("TESTLEFT0001"), 0xfb18: ascii("TESTRIGHT002") },
      identityRules("S705", "V310.1.705.59.ULTRA.v1.7.0"),
    );
    const html = render(locale, never, { firmwareVersion: "V310.1.705.59.ULTRA.v1.7.0", project: "S705" });
    expect(has(html, "identity.check.missingTitle")).toBe(true);
    expect(has(html, "identity.check.enableAppleModeBtn")).toBe(true);
    expect(has(html, "identity.check.noRepair")).toBe(false);
  });

  it("names a serial that is too long and says how to fix the one Studio can write", async () => {
    const html = render(locale, await check({ 0xfb01: ascii("TESTSERIAL123") }, { 0xfb01: ascii("TESTSERIAL123") }));
    expect(has(html, "identity.check.tooLongTitle")).toBe(true);
    expect(has(html, "identity.check.tooLongBody")).toBe(true);
    expect(has(html, "identity.check.tooLongFix")).toBe(true);
    expect(html).toContain(m["identity.check.rec.serial"]);
    expect(html).toContain(fill(m["identity.check.cellTooLong"], { n: 13, max: 12 }));
    expect(html).not.toContain("TESTSERIAL123");
    for (const key of ["okTitle", "modeOffTitle", "missingTitle", "noRepair", "enableAppleModeBtn", "enableAppleModeNeedsUltra"] as const) {
      expect(has(html, `identity.check.${key}`), key).toBe(false);
    }
    // Studio can't rewrite the serials of the single earbuds, so it doesn't promise to.
    const left = render(locale, await check({ 0xfb17: ascii("TESTLEFTSERIAL00012") }));
    expect(has(left, "identity.check.tooLongTitle")).toBe(true);
    expect(has(left, "identity.check.tooLongFix")).toBe(false);
    expect(has(left, "identity.check.noRepair")).toBe(true);
  });

  it("does not say all is fine when a text is so short that it moves the serial numbers behind it", async () => {
    const html = render(locale, await check({ 0xfb07: ascii("TESTM") }));
    expect(has(html, "identity.check.tooShortTitle")).toBe(true);
    expect(has(html, "identity.check.tooShortBody")).toBe(true);
    expect(html).toContain(
      fill(m["identity.check.tooShortFix"], {
        tool: m["lab.nvkeyTitle"],
        fill: m["lab.identityFill"],
        both: m["lab.relayPartner"],
        write: m["common.write"],
      }),
    );
    expect(html).toContain(fill(m["identity.check.cellTooShort"], { n: 5, min: 10 }));
    // The way to fix it starts with this number.
    expect(html).toContain(`${m["identity.check.rec.maker"]} (0xFB07)`);
    expect(html).not.toContain("TESTM");
    for (const key of ["okTitle", "missingTitle", "tooLongTitle", "noRepair"] as const) {
      expect(has(html, `identity.check.${key}`), key).toBe(false);
    }
  });

  it("does not call a record missing when its read got no answer", async () => {
    const html = render(locale, await check({ 0xfb07: undefined }));
    expect(has(html, "identity.check.inconclusiveTitle")).toBe(true);
    expect(html).toContain(fill(m["identity.check.inconclusiveBody"], { count: 1 }));
    expect(hasCell(html, "identity.check.cellUnread")).toBe(true);
    expect(hasCell(html, "identity.check.cellMissing")).toBe(false);
    expect(has(html, "identity.check.missingTitle")).toBe(false);
    expect(has(html, "identity.check.enableAppleModeBtn")).toBe(false);
    expect(has(html, "identity.check.noRepair")).toBe(false);
  });

  it("says only one bud was checked when the partner cannot be reached", async () => {
    const html = render(locale, await check({}, null));
    expect(has(html, "identity.check.okOneTitle")).toBe(true);
    expect(has(html, "identity.check.okOneBody")).toBe(true);
    expect(has(html, "identity.check.okTitle")).toBe(false);
    expect(has(html, "identity.check.cellNotReached")).toBe(true);

    const withFinding = render(locale, await check({ 0xfb24: new Uint8Array(0) }, null));
    expect(has(withFinding, "identity.check.missingTitle")).toBe(true);
    expect(has(withFinding, "identity.check.partnerNotChecked")).toBe(true);
  });

  it("never prints a serial or build number, whatever the outcome", async () => {
    const outcomes = [
      await check(),
      await check({ 0xfb19: new Uint8Array(0) }),
      await check({ 0xfb00: new Uint8Array([0]) }),
      await check({ 0xfb01: undefined }, null),
    ];
    for (const result of outcomes) {
      const html = render(locale, result);
      expect(html).not.toContain(SERIAL_TEXT);
      expect(html).not.toContain(BUILD_TEXT);
      expect(html).not.toContain("TESTLEFT");
      expect(html).not.toContain("TESTRIGHT");
      expect(has(html, "identity.check.valuesHidden")).toBe(true);
    }
  });

  it("shows a result only for the connection it was read from", async () => {
    const id = nextId++;
    rememberIdentityCheck(id, await check({ 0xfb19: new Uint8Array(0) }));
    const other = renderToStaticMarkup(
      <I18nProvider initialLocale={locale}>
        <IPhoneIdentityCard session={session(id + 1000)} />
      </I18nProvider>,
    );
    expect(other).not.toContain(m["identity.check.missingTitle"]);
    expect(other).toContain(m["identity.check.run"]);
  });
});

describe("identity check store", () => {
  it("does not let a check that outlived its connection replace the newer connection's result", async () => {
    const older = nextId++;
    const newer = nextId++;
    const fine = await check();
    const finding = await check({ 0xfb19: new Uint8Array(0) });
    rememberIdentityCheck(newer, fine);
    rememberIdentityCheck(older, finding);
    expect(identityCheckFor(newer)).toBe(fine);
    expect(identityCheckFor(older)).toBeNull();
    // A new run on the same connection does replace it.
    rememberIdentityCheck(newer, finding);
    expect(identityCheckFor(newer)).toBe(finding);
  });

  it("counts running checks, so one finishing cannot hide another that is still reading", () => {
    expect(identityCheckRunning()).toBe(false);
    const first = identityCheckStarted();
    const second = identityCheckStarted();
    expect(identityCheckRunning()).toBe(true);
    first();
    first(); // finishing twice counts once
    expect(identityCheckRunning()).toBe(true);
    second();
    expect(identityCheckRunning()).toBe(false);
  });
});

describe("Apple mode on one earbud only", () => {
  /** What the page shows when it is opened now, and what its buttons do. */
  function openPage(session: YfySession) {
    let actions!: ReturnType<typeof useAppleModeRepair>;
    function Buttons() {
      const onChecked = rememberIdentityCheck;
      actions = useAppleModeRepair({ session, project: "S865", onChecked });
      return null;
    }
    const html = renderToStaticMarkup(
      <I18nProvider initialLocale="en">
        <IPhoneIdentityCard session={session} />
        <Buttons />
      </I18nProvider>,
    );
    return { html, actions };
  }
  const HALF = MESSAGES.en["identity.repair.halfTitle"];
  const MAYBE = MESSAGES.en["identity.repair.maybeTitle"];
  const UNDO = MESSAGES.en["identity.repair.halfUndo"];
  const stored = (transport: DemoTransport) =>
    [transport.nvkeys, transport.peerNvkeys].map((bud) => bud.get(0xfb00)![0]);

  async function bothOff() {
    const { session, transport } = await tigerBuilderDemo("865.10-ultra");
    session.id = nextId++;
    transport.nvkeys.set(0xfb00, new Uint8Array([0]));
    transport.peerNvkeys.set(0xfb00, new Uint8Array([0]));
    return { session, transport };
  }

  /** "Check again", as the page does it. */
  async function checkAgain(session: YfySession) {
    openPage(session).actions.forget(null);
    const result = await runIphoneIdentityCheck(session.race);
    rememberIdentityCheck(session.id, result);
    openPage(session).actions.forget(result);
    return openPage(session).html;
  }

  async function halfChanged() {
    const { session, transport } = await bothOff();
    const write = session.race.writeNvkey.bind(session.race);
    // The other earbud goes away as soon as the first one is changed.
    vi.spyOn(session.race, "writeNvkey").mockImplementation((...args) => {
      transport.peerConnected = false;
      return write(...args);
    });
    await openPage(session).actions.switchOn();
    return { session, transport };
  }

  it("still offers Undo after the page was left, and only to these earbuds", async () => {
    const { session, transport } = await halfChanged();
    expect(stored(transport)).toEqual([1, 0]);
    expect(openPage(session).html).toContain(HALF);
    expect(openPage({ ...session, id: nextId++ }).html).not.toContain(HALF);
    transport.peerConnected = true;
    await openPage(session).actions.undo();
    expect(transport.nvkeys.get(0xfb00)![0]).toBe(0);
    const { html } = openPage(session);
    expect(html).not.toContain(HALF);
    expect(html).toContain(MESSAGES.en["identity.repair.undone"]);
  });

  it("does not say that the other earbud refused when it only went out of reach, and keeps Undo until both are off", async () => {
    const { session, transport } = await bothOff();
    const relay = session.race.relayFrame.bind(session.race);
    vi.spyOn(session.race, "relayFrame").mockImplementation(async (...args) => {
      const reply = await relay(...args);
      if (args[2] === RACE_CMD.NVKEY_WRITE) transport.peerConnected = false;
      return reply;
    });
    await openPage(session).actions.switchOn();
    expect(stored(transport)).toEqual([1, 1]);
    let { html } = openPage(session);
    expect(html).toContain(MAYBE);
    expect(html).toContain(MESSAGES.en["identity.repair.maybeBody"]);
    expect(html).not.toContain(HALF);

    await openPage(session).actions.undo();
    expect(stored(transport)).toEqual([0, 1]);
    ({ html } = openPage(session));
    expect(html).toContain(MESSAGES.en["identity.repair.undoFailed"]);
    expect(html).toContain(UNDO);
    expect(html).not.toContain(MESSAGES.en["identity.repair.undone"]);

    vi.mocked(session.race.relayFrame).mockRestore();
    transport.peerConnected = true;
    await openPage(session).actions.undo();
    expect(stored(transport)).toEqual([0, 0]);
    expect(openPage(session).html).toContain(MESSAGES.en["identity.repair.undone"]);
  });

  it("offers Undo when the first earbud took the change but its reply was lost", async () => {
    const { session, transport } = await bothOff();
    const write = session.race.writeNvkey.bind(session.race);
    vi.spyOn(session.race, "writeNvkey").mockImplementation(async (...args) => {
      await write(...args);
      throw new Error("RACE response timed out");
    });
    await openPage(session).actions.switchOn();
    expect(stored(transport)).toEqual([1, 0]);
    const { html } = openPage(session);
    expect(html).toContain(HALF);
    expect(html).toContain(UNDO);
    expect(html).not.toContain(MESSAGES.en["identity.check.enableAppleModeFailed"]);
  });

  it("keeps Undo through a check that did not reach the changed earbud", async () => {
    const { session, transport } = await halfChanged();
    // The changed one is in the case now, and the other one has taken over the link.
    const [changed, other] = [transport.nvkeys.get(0xfb00)!, transport.peerNvkeys.get(0xfb00)!];
    transport.nvkeys.set(0xfb00, other);
    transport.peerNvkeys.set(0xfb00, changed);
    expect(await checkAgain(session)).toContain(MAYBE);
    transport.peerConnected = true;
    const html = await checkAgain(session);
    // One box says it all: what is wrong, how to finish it and how to take it back.
    expect(html).toContain(HALF);
    expect(html).toContain(MESSAGES.en["identity.repair.halfSwitchOn"]);
    expect(html).toContain(UNDO);
    expect(html).not.toContain(MESSAGES.en["identity.check.modeOffTitle"]);
    expect(html).not.toContain(MESSAGES.en["identity.check.enableAppleModeBtn"]);
    // Nothing is left to undo once both were seen to be the same.
    transport.nvkeys.set(0xfb00, new Uint8Array([1]));
    expect(await checkAgain(session)).not.toContain(UNDO);
  });

  it("does not offer to switch off what was on before Studio changed anything", async () => {
    const { session, transport } = await bothOff();
    transport.nvkeys.set(0xfb00, new Uint8Array([1]));
    const relay = session.race.relayFrame.bind(session.race);
    vi.spyOn(session.race, "relayFrame").mockImplementation(async (...args) => {
      if (args[2] !== RACE_CMD.NVKEY_WRITE) return relay(...args);
      transport.peerConnected = false;
      throw new Error("RACE response timed out");
    });
    await openPage(session).actions.switchOn();
    const { html } = openPage(session);
    expect(html).toContain(MESSAGES.en["identity.repair.unconfirmed"]);
    expect(html).not.toContain(UNDO);
  });

  it("does one thing at a time, also when the page is opened again meanwhile", async () => {
    const { session, transport } = await halfChanged();
    const writes = vi.mocked(session.race.writeNvkey);
    writes.mockClear();
    transport.peerConnected = true;
    const first = openPage(session).actions.undo();
    const again = openPage(session);
    expect(again.actions.running).toBe("undo");
    await Promise.all([first, again.actions.undo(), again.actions.switchOn()]);
    expect(writes).toHaveBeenCalledTimes(1);
  });
});

describe("Device section", () => {
  const open = (section: string | null, firmwareVersion: string, serial = SERIAL_TEXT) => {
    const s = session(nextId++, firmwareVersion) as { info: { serial: string } };
    s.info.serial = serial;
    state.session = s;
    state.section = section;
    return renderToStaticMarkup(
      <I18nProvider initialLocale="en">
        <IdentityTab />
      </I18nProvider>,
    );
  };

  it("offers the iPhone check on Pro 3 V7 TB (S865) and Pro 2 V5.3 TB (S705), and on no other model", () => {
    const title = MESSAGES.en["device.iphone.title"];
    for (const v of ["V310.1.865.10.ULTRA", "V310.1.865.8", "V310.1.705.59"]) {
      expect(open(null, v), v).toContain(title);
      expect(open("iphone", v), v).toContain(MESSAGES.en["identity.check.run"]);
    }
    for (const section of [null, "iphone"]) {
      const other = open(section, "V310.1.605.27");
      expect(other).toContain(MESSAGES.en["device.serial.title"]);
      expect(other).not.toContain(title);
    }
  });

  it("explains a stored serial that keeps the iPhone from getting any, on the models that do that", () => {
    const serialPage = (firmwareVersion: string, serial: string) => open("serial", firmwareVersion, serial);
    const notice = fill(MESSAGES.en["identity.serialStoredTooLong"], { count: 14, max: 12 });
    for (const v of ["V310.1.865.10.ULTRA.v1.7.0", "V310.1.705.59", "V310.1.605.27"]) {
      expect(serialPage(v, "TESTSERIAL1234"), v).toContain(notice);
      expect(serialPage(v, "TESTSERIAL12"), v).not.toContain("the firmware takes no more than");
    }
    // The older chips cut a longer serial and keep the rest. S62 shares its model card with S605.
    for (const v of ["31.6.62.15", "31.6.505.190"]) {
      expect(serialPage(v, "TESTSERIAL1234"), v).not.toContain("the firmware takes no more than");
    }
    // What is already stored is not shown as an input error.
    expect(serialPage("31.6.505.190", "TESTSERIAL1234")).not.toContain("Too long");
    expect(serialPage("31.6.505.190", "SHORT")).not.toContain("Too short");
    expect(serialPage("31.6.505.190", "SHORT")).toContain("10 to 12 characters: plain letters, digits and signs");
  });
});
