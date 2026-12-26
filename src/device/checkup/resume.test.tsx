import type { ReactNode } from "react";
import { renderToStaticMarkup } from "react-dom/server";
import { afterEach, describe, expect, it, vi } from "vitest";
import { beginRun, clearRun } from "../../firmware/run";
import { I18nProvider } from "../../i18n";
import { fill } from "../../i18n/format";
import type { Session } from "../../session";
import { demoSession } from "../../testing/demoSession";
import { MESSAGES } from "../../testing/messages";
import { CheckupPage } from "./CheckupPage";
import { readFacts } from "./facts";
import { SKIP, type Answers, type Finding } from "./rules";
import { clearCheckup, dropChange, keepChange, startCheckup, updateCheckup, usePassedEverything } from "./store";

vi.mock("../../session", () => ({
  isIosHost: () => false,
  useSession: () => ({ host: { os: "android" }, pending: {}, fotaLock: false }),
}));

const EN = MESSAGES.en;
const show = (content: ReactNode) => renderToStaticMarkup(<I18nProvider initialLocale="en">{content}</I18nProvider>);
const page = (session: Session) => show(<CheckupPage session={session} points={[]} />);

afterEach(clearCheckup);

describe("Check my earbuds after the connection dropped", () => {
  it("shows the open question again when the pair is back, and the problems to any other pair", async () => {
    const { session: before } = await demoSession("yfy");
    const { run } = startCheckup(before, "taps");
    const facts = await readFacts(before, { headset: false, points: [], onStage: () => {} });
    updateCheckup(run, { facts, answers: [["taps", "left"]] });
    // The step that ends the connection says what to do then.
    expect(page(before)).toContain(EN["check.linkLostKept"]);

    const { session: again } = await demoSession("yfy");
    expect(again.id).not.toBe(before.id);
    const html = page(again);
    expect(html).toContain(EN["check.q.tapsAgain"]);
    expect(html).toContain(EN["check.previous"]);

    const { session: other } = await demoSession("huilian");
    expect(page(other)).toContain(EN["check.p.battery"]);
    expect(page(other)).not.toContain(EN["check.q.tapsAgain"]);
  });
});

describe("an earbud with only half an update", () => {
  it("gets the rest of it first: most steps of the check begin in the case", async () => {
    const { session } = await demoSession("huilian");
    expect(page(session)).toContain(EN["check.p.quiet"]);
    beginRun({
      family: "huilian",
      build: { name: "own.up", entryId: null, sha256: "aa", soundsOnly: false, newSounds: false, tester: false },
      device: { modelId: "m", modelName: "Pro", image: "", units: "one-by-one", versionBefore: "1" },
      link: { kind: "webserial", demoProfile: null, sessionId: 1 },
    }).fail({ error: new Error("x"), stopped: false, aftermath: "partly-written", halfWritten: "right", canContinue: false });
    try {
      const html = page(session);
      expect(html).not.toContain(EN["check.p.quiet"]);
      expect(html).toContain(EN["fw.fail.halfRight"]);
      expect(html).toContain(EN["common.openFirmware"]);
    } finally {
      clearRun();
    }
  });
});

describe("what the check changed on the earbuds", () => {
  const tap: Finding = { id: "tap-off", kind: "setting", side: "right" };
  const change = { finding: tap, before: [4] };
  /** A new connection of the same demo pair, with this double tap on the right. */
  const connect = async (doubleTapR: number) => {
    const { session } = await demoSession("yfy");
    return { ...session, settings: { ...session.settings, doubleTapR } } as Session;
  };
  const wasNow = fill(EN["check.v.changed"], {
    was: fill(EN["check.v.offWhere"], { where: EN["check.side.right"] }),
    now: EN["check.v.playPause"],
  });

  it("can go back after a new connection and in the next check, as long as it still is that way", async () => {
    const before = await connect(1);
    keepChange(before, change);
    try {
      const again = await connect(1);
      expect(page(again)).toContain(EN["check.changedHere"]);
      expect(page(again)).toContain(wasNow);
      startCheckup(again, "taps");
      clearCheckup();
      expect(page(again)).toContain(EN["common.undo"]);
      // The owner chose something else since. Undo would take that away.
      expect(page(await connect(3))).not.toContain(EN["check.changedHere"]);
      const { session: other } = await demoSession("huilian");
      expect(page(other)).not.toContain(EN["check.changedHere"]);
    } finally {
      dropChange(before, change);
    }
    expect(page(before)).not.toContain(EN["check.changedHere"]);
  });

  it("is told in what was tested, with the value from before and the one now", async () => {
    const session = await connect(1);
    keepChange(session, change);
    try {
      const { run } = startCheckup(session, "taps");
      const facts = await readFacts(session, { headset: false, points: [], onStage: () => {} });
      updateCheckup(run, { facts: { ...facts, tapOff: { left: false, right: true } }, fixed: tap });
      const tested = page(session).split(EN["check.tested"])[1];
      expect(tested).toContain(wasNow);
    } finally {
      dropChange(session, change);
    }
  });
});

describe("the quality card", () => {
  const WELL: Answers = [
    ["output", "yes"], ["channels", "both"], ["balance", "same"], ["sweep", "smooth"],
    ["seal", "same"], ["noise", "both"], ["taps", "both"],
  ];
  /** What the card asks before it says that the check found nothing. */
  const passed = async (problem: "all" | "taps", answers: Answers) => {
    const { session } = await demoSession("yfy");
    const { run } = startCheckup(session, problem);
    const facts = await readFacts(session, { headset: false, points: [], onStage: () => {} });
    updateCheckup(run, { facts: { ...facts, spatialFixed: false }, answers });
    const Passed = () => String(usePassedEverything(session));
    return show(<Passed />);
  };

  it("mentions the check only when all of it was done and nothing was found", async () => {
    const skipped = WELL.map(([step, a]) => [step, step === "taps" ? SKIP : a] as const);
    expect(await passed("all", WELL)).toBe("true");
    expect(await passed("all", skipped)).toBe("false");
    expect(await passed("taps", [["taps", "both"]])).toBe("false");
  });
});
