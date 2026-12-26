import { describe, expect, it, vi } from "vitest";
import { describeSession } from "../deviceView";
import { earbudsTogether } from "../home/pair";
import { fill } from "../i18n/format";
import type { MessageKey } from "../i18n";
import type { Chipset, Session } from "../session";
import { demoSession } from "../testing/demoSession";
import { MESSAGES } from "../testing/messages";
import { sellerCard, sellerCardText } from "./checkup/report";
import { evaluate, type Case } from "./checkup/rules";
import { readFacts } from "./checkup/facts";
import { qcCardContent, qcCardText, shortSerial } from "./qcCardContent";

vi.mock("../session", () => ({}));

const CHIPSETS: Chipset[] = ["yfy", "huilian", "hr", "bluetrum"];
const when = new Date(2026, 0, 2, 12);
const NAME = "Kitchen buds";
const ADDRESS = /([0-9a-f]{2}[:-]){5}[0-9a-f]{2}/i;

async function ownPair(chipset: Chipset): Promise<{ session: Session; secrets: string[] }> {
  const { session } = await demoSession(chipset);
  const info = session.info as unknown as Record<string, unknown>;
  const secrets = [NAME];
  // A name the owner chose is as private as the serial number.
  for (const key of ["bluetoothName", "deviceName", "name"]) if (key in info) info[key] = NAME;
  for (const key of ["serial", "serialLeft", "serialRight"]) {
    if (typeof info[key] !== "string" || !info[key]) continue;
    const serial = `ZZ${key.toUpperCase()}9`;
    info[key] = serial;
    secrets.push(serial);
  }
  if ("btAddress" in info) info.btAddress = "0A:1B:2C:3D:4E:5F";
  return { session, secrets };
}

const flat = (x: unknown): string => JSON.stringify(x);

describe.each(["en", "zh"] as const)("what a shared card says, in %s", (locale) => {
  const t = (key: MessageKey, params?: Record<string, string | number>) => fill(MESSAGES[locale][key], params);

  it.each(CHIPSETS)("never names the pair on the quality card (%s)", async (chipset) => {
    const { session, secrets } = await ownPair(chipset);
    const view = describeSession(session);
    const card = qcCardContent(view, { showSerial: false, when, together: earbudsTogether(session, view), locale }, t);
    const all = flat(card) + qcCardText(card, t);
    for (const secret of secrets) expect(all).not.toContain(secret);
    expect(all).not.toMatch(ADDRESS);
    expect(all.toLowerCase()).not.toContain("0a1b2c3d4e5f");
    // A demo picture can't pass for a real pair.
    expect(card.demo).toBe(true);
    expect(card.badge).toBe(t("qc.badgeDemo"));
  });

  it.each(CHIPSETS)("never names the pair on the card for the seller (%s)", async (chipset) => {
    const { session, secrets } = await ownPair(chipset);
    const facts = await readFacts(session, { headset: false, points: [], onStage: () => {} });
    const checked: Case = {
      problem: "drops",
      facts,
      answers: [["drops", "left"], ["other-phone", "yes"], ["pair-again", "same"]],
      dismissed: [],
    };
    const end = evaluate(checked);
    if (!("result" in end)) throw new Error(`still asks ${end.ask}`);
    expect(end.result.verdict).toEqual({ id: "drops-side", kind: "hardware", side: "left" });
    const view = describeSession(session);
    const make = (showSerial: boolean) => sellerCard(view, checked, end.result, [], { showSerial, when, locale }, t);
    const all = flat(make(false)) + sellerCardText(make(false));
    for (const secret of secrets) expect(all).not.toContain(secret);
    expect(all).not.toMatch(ADDRESS);
    // Every line says whether it was read or only answered.
    expect(make(false).tested.at(-1)).toMatchObject({ source: "answer", from: t("check.source.owner") });
    if (view.serial) {
      expect(flat(make(true))).toContain(view.serial);
      expect(make(true).fileName).toBe(make(false).fileName);
    }
    // The name and the address stay out even then.
    expect(flat(make(true))).not.toContain(NAME);
    expect(flat(make(true))).not.toMatch(ADDRESS);
  });
});

describe("what Bluetrum earbuds only tell on the Firmware page", () => {
  const t = (key: MessageKey, params?: Record<string, string | number>) => fill(MESSAGES.en[key], params);
  const cards = async (session: Session, answers: Case["answers"]) => {
    const view = describeSession(session);
    const facts = await readFacts(session, { headset: false, points: [], onStage: () => {} });
    const checked: Case = { problem: "drops", facts, answers, dismissed: [] };
    const end = evaluate(checked);
    if (!("result" in end)) throw new Error(`still asks ${end.ask}`);
    return [
      qcCardText(qcCardContent(view, { showSerial: false, when, together: earbudsTogether(session, view), locale: "en" }, t), t),
      sellerCardText(sellerCard(view, checked, end.result, [], { showSerial: false, when, locale: "en" }, t)),
    ];
  };

  it("is not guessed on a card, and stands there once it was read", async () => {
    const { session } = await demoSession("bluetrum");
    if (session.chipset !== "bluetrum") throw new Error("wrong demo");
    for (const card of await cards(session, [["drops", "pauses"]])) {
      expect(card).toContain(t("common.notReported"));
      // The equalizer is no firmware version, and it does not say whether both are connected.
      expect(card).not.toMatch(/EQv/);
      expect(card).not.toContain(t("qc.link"));
      expect(card).not.toContain(t("check.t.link"));
    }
    const fot = await session.bt.probeFotInfo();
    const alone = { ...session, info: { ...session.info, fot, twsConnected: false } };
    const [quality, seller] = await cards(alone, [["partner-case", "missing"], ["partner-charge", "missing"]]);
    expect(quality).toContain(fot.versionLabel);
    expect(quality).toContain(t("qc.notLinked"));
    expect(seller).toContain(t("check.v.oneReachable"));
  });
});

describe("a quality card of a pair that passed the check", () => {
  const t = (key: MessageKey, params?: Record<string, string | number>) => fill(MESSAGES.en[key], params);
  const card = (session: Session, silentAt = 0) => {
    const view = describeSession(session);
    const together = earbudsTogether(session, view, silentAt);
    const content = qcCardContent(view, { showSerial: false, when, together, checked: t("qc.checkedFine"), locale: "en" }, t);
    return qcCardText(content, t);
  };

  it("says so only while both earbuds answer", async () => {
    const { session } = await demoSession("yfy");
    if (session.chipset !== "yfy") throw new Error("wrong demo");
    expect(card(session)).toContain(t("qc.checkedFine"));
    expect(card(session)).toContain(t("qc.linked"));
    // It did not answer after that report: nobody knows whether it is still there.
    const reported = session.info.batteryUpdatedAt!;
    expect(card(session, reported - 1)).toContain(t("qc.linked"));
    expect(card(session, reported + 1)).not.toContain(t("qc.link"));
    expect(card(session, reported + 1)).not.toContain(t("qc.checkedFine"));
    // The other earbud is looked for only while connecting; the battery report is newer.
    const later = { ...session, info: { ...session.info, batteryLeft: null } };
    expect(later.info.peer).not.toBeNull();
    expect(card(later)).not.toContain(t("qc.checkedFine"));
    expect(card(later)).toContain(t("qc.notLinked"));
    const silent = { ...later, info: { ...later.info, batteryRight: null, batteryAgent: null, batteryPartner: null, peer: null } };
    expect(card(silent)).not.toContain(t("qc.checkedFine"));
    expect(card(silent)).not.toContain(t("qc.link"));
  });
});

describe("the short serial number", () => {
  it("shows two characters of a long one and nothing of a short one", () => {
    expect(shortSerial("ABCDEFGHK7")).toBe("•••• K7");
    expect(shortSerial(" AB12 ")).toBe("••••");
  });
});
