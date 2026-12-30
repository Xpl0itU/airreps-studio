import fs from "node:fs";
import { renderToStaticMarkup } from "react-dom/server";
import { afterEach, beforeEach, describe, expect, it, vi } from "vitest";
import { I18nProvider, type MessageKey } from "../i18n";
import { LOCALE_IDS } from "../i18n/locales";
import { asksToReconnect, FlashError } from "../lib/flashText";
import { say, StudioError } from "../lib/say";
import { MESSAGES } from "../testing/messages";
import { COMMUNITY_FIRMWARES, SUPPORTED_MODELS } from "../lib/models";
import type { Session } from "../session";
import { FailedScreen } from "./FailedScreen";
import { runInstalledCheck } from "./installedCheck";
import { InstallingScreen } from "./InstallingScreen";
import { followAiroha } from "./progress";
import { ReceiptScreen } from "./ReceiptScreen";
import { RestartScreen, restartHelp } from "./RestartScreen";
import {
  beginRun,
  clearRun,
  currentRun,
  markBack,
  STEP,
  type FlashRun,
  type RunDevice,
  type RunFailure,
  type RunResult,
} from "./run";

const state = vi.hoisted(() => ({
  session: null as unknown,
  pending: {},
  fotaLock: false,
  connecting: null,
  connectFailure: null,
}));
vi.mock("../session", () => ({ useSession: () => state }));

const PAIR: RunDevice = {
  modelId: "pro3-v7-tb",
  modelName: "AirPods Pro 3 V7 TB",
  image: "./buds/pro.webp",
  units: "pair",
  versionBefore: "V310.1.865.8",
};
const HEADSET: RunDevice = { ...PAIR, image: "./buds/airpods-max.webp", units: "headset" };
const RESULT: RunResult = {
  expected: "V310.1.865.10.ULTRA.v1.7.0",
  restartConfirmed: true,
  settings: { kept: false, snapshot: null },
};
const run = (patch: Partial<FlashRun> = {}): FlashRun => ({
  id: 1,
  family: "yfy",
  build: { name: "ULTRA 1.7.0", entryId: "s865-865.10-ultra", sha256: "aa", soundsOnly: false, newSounds: true, tester: false },
  device: PAIR,
  link: { kind: "demo", demoProfile: "865.8", sessionId: 1 },
  phase: "restarting",
  open: true,
  startedAt: 0,
  installing: true,
  installingSince: null,
  stopping: false,
  progress: { step: STEP.restart, percent: 100 },
  samples: [],
  timeLeft: { minutes: null, higherSince: null },
  restartedAt: 0,
  result: RESULT,
  failure: null,
  after: null,
  ...patch,
});
const session = {
  id: 2,
  chipset: "yfy",
  kind: "demo",
  settings: {},
  info: { firmwareVersion: "V310.1.865.10.ULTRA.v1.7.0", buildInfo: [], fotaCompany: null },
} as unknown as Session;

const render = (locale: "en" | "zh", node: React.ReactNode) =>
  renderToStaticMarkup(<I18nProvider initialLocale={locale}>{node}</I18nProvider>)
    .replaceAll("&quot;", '"')
    .replaceAll("&#x27;", "'")
    .replaceAll("&amp;", "&");
const nothing = () => {};
const restart = (locale: "en" | "zh", r: FlashRun, reading = false) =>
  render(locale, <RestartScreen run={r} reading={reading} onLeave={nothing} />);
const receipt = (locale: "en" | "zh", r: FlashRun, on: Session | null = session) =>
  render(
    locale,
    <ReceiptScreen run={r} session={on} onDone={nothing} onDevice={nothing} onNextEarbud={nothing} onTryAgain={nothing} />,
  );
const back = (version: string | null, patch: Partial<FlashRun> = {}) =>
  run({ phase: "back", after: { sessionId: 2, version }, ...patch });

beforeEach(() => {
  state.session = session;
});
afterEach(() => vi.useRealTimers());

describe("while the earbuds restart", () => {
  it("gives help that fits the family and what was updated", () => {
    expect(restartHelp(run())).toEqual(["fw.restart.helpOut", "postFlash.yfyCase", "postFlash.repair"]);
    // A headset has no charging case.
    expect(restartHelp(run({ device: HEADSET }))).toEqual(["postFlash.repair"]);
    // Between the two halves of a Huilian update the case would restart the wrong earbud.
    expect(restartHelp(run({ family: "huilian", result: { ...RESULT, nextSide: "right" } }))).not.toContain(
      "postFlash.yfyCase",
    );
  });

  it("claims nothing about the update before the earbuds are back", () => {
    for (const locale of ["en", "zh"] as const) {
      const html = restart(locale, run());
      expect(html).not.toContain(MESSAGES[locale]["fw.receipt.finished"]);
      expect(html).toContain(MESSAGES[locale]["common.connectAgain"]);
      expect(html).not.toMatch(/\{[a-z]+\}/i);
    }
    const unsure = restart("en", run({ result: { ...RESULT, restartConfirmed: false } }));
    expect(unsure).toContain(MESSAGES.en["fw.restart.unconfirmed"].replace("{name}", "ULTRA 1.7.0"));
  });

  it("goes on waiting while the earbuds are connected and say what they run", () => {
    const html = restart("en", run({ restartedAt: 1_000 }), true);
    expect(html).toContain(MESSAGES.en["common.connecting"]);
    expect(html).not.toContain(MESSAGES.en["common.connectAgain"]);
  });

  it("asks for both Huilian earbuds to go into the case together, once both are done", () => {
    const step = MESSAGES.en["fw.restart.caseIn"];
    expect(restart("en", run({ family: "huilian" }))).toContain(step);
    expect(restart("en", run({ family: "huilian", result: { ...RESULT, nextSide: "right" } }))).not.toContain(step);
    expect(restart("en", run())).not.toContain(step);
  });
});

describe("the receipt", () => {
  it("says when the sound tuning of an earbud was replaced, on both of its receipts", () => {
    const lost = MESSAGES.en["fw.receipt.tuningFile"];
    const huilian = (more: Partial<RunResult>) =>
      receipt("en", back("261212", { family: "huilian", result: { ...RESULT, ...more } }));
    expect(huilian({ tuningLost: true })).toContain(lost);
    expect(huilian({ tuningLost: true, nextSide: "right" })).toContain(lost);
    expect(huilian({ tuningLost: false })).not.toContain(lost);
  });

  it("asks testers how it went, also when the build was opened as a file", () => {
    const send = MESSAGES.en["firmware.testerSendResult"];
    const real = (tester: boolean) =>
      receipt("en", back("V310.1.865.10.ULTRA.v1.7.0", { build: { ...run().build, tester }, link: { ...run().link, kind: "webserial" } }));
    expect(real(true)).toContain(send);
    expect(real(true)).toContain(MESSAGES.en["fw.receipt.tester"]);
    // What the nod builds add is off until it is set, so the receipt leads there.
    const nods = { ...session, info: { ...session.info, firmwareVersion: "V310.1.705.59.ULTRA.v1.9.0" } } as Session;
    expect(receipt("en", back("V310.1.705.59.ULTRA.v1.9.0"), nods)).toContain(MESSAGES.en["fw.test.setUp"]);
    expect(real(true)).not.toContain(MESSAGES.en["fw.test.setUp"]);
    expect(real(false)).not.toContain(send);
    // The file is known by its fingerprint, so the result names the build and not the file.
    expect(fs.readFileSync("src/firmware/useTbFlasher.ts", "utf8")).toContain(
      "entryId: (catalogEntry ?? limitedBuild)?.id ?? null,",
    );
  });

  const says = (version: string | null, patch: Partial<FlashRun> = {}) => {
    const html = receipt("en", back(version, patch));
    return (["finished", "back", "old", "other"] as const).filter((k) => html.includes(MESSAGES.en[`fw.receipt.${k}`]));
  };

  it("says that the update is finished only when the earbuds report something new", () => {
    expect(says("V310.1.865.10.ULTRA.v1.7.0")).toEqual(["finished"]);
    expect(says("V310.1.865.8")).toEqual(["old"]);
    expect(says(null)).toEqual(["back"]);
    expect(says("V310.1.705.59")).toEqual(["other"]);
    // A sound pack: the number stays, so listening is the only proof.
    expect(says("V310.1.865.8", { result: { ...RESULT, expected: null } })).toEqual(["back"]);
  });

  it("believes the comparison of what is stored more than an unchanged number", async () => {
    const ultra = "s865-865.10-ultra";
    const unsure = MESSAGES.en["fw.receipt.back"];
    const finished = MESSAGES.en["fw.receipt.finished"];
    const sent = back("V310.1.865.8", {
      result: { ...RESULT, expected: null },
      build: { ...run().build, newSounds: false },
    });
    expect(receipt("en", sent)).toContain(MESSAGES.en["fw.receipt.compare"]);
    const compared = async (id: string, partnerMatchesAgent: boolean | null) => {
      const answer = { matchedEntry: COMMUNITY_FIRMWARES.find((b) => b.id === id), partnerMatchesAgent };
      const on = { ...session, yfy: { verifyInstalledFirmware: async () => answer } } as unknown as Session;
      await runInstalledCheck(on);
      return receipt("en", sent, on);
    };
    expect(await compared(ultra, true)).toContain(finished);
    expect(await compared(ultra, null)).toContain(finished);
    // Another build, or only one of the two earbuds.
    expect(await compared("s865-865.10-official", true)).toContain(unsure);
    expect(await compared(ultra, false)).toContain(unsure);
  });

  it("stays when the earbuds are disconnected, without offering what needs them", () => {
    const old = receipt("en", back("V310.1.865.8"), null);
    expect(old).toContain(MESSAGES.en["fw.receipt.old"]);
    expect(old).not.toContain(MESSAGES.en["common.tryAgain"]);
    expect(old).toContain(MESSAGES.en["common.done"]);
    expect(old).not.toContain(MESSAGES.en["fw.receipt.check"] + "</");
  });

  it("goes on with the other earbud instead of calling a half updated pair finished", () => {
    for (const nextSide of ["left", "right", "other"] as const) {
      const html = receipt("en", back("261212", { family: "huilian", result: { ...RESULT, nextSide } }));
      expect(html).toContain(MESSAGES.en[`fw.second.${nextSide}`]);
      expect(html).not.toContain(MESSAGES.en["fw.receipt.finished"]);
    }
  });

  it("is written in Chinese as well, with every value filled in", () => {
    for (const version of ["V310.1.865.10.ULTRA.v1.7.0", "V310.1.865.8", "V310.1.705.59", null]) {
      const html = receipt("zh", back(version));
      expect(html).toMatch(/[一-鿿]/);
      expect(html).not.toMatch(/\{[a-z]+\}/i);
    }
  });
});

describe("when an update fails", () => {
  const failed = (failure: Partial<RunFailure>, patch: Partial<FlashRun> = {}) =>
    render(
      "en",
      <FailedScreen
        run={run({
          phase: "failed",
          result: null,
          failure: { error: new StudioError("fw.problem.damaged"), stopped: false, aftermath: "unknown", canContinue: false, ...failure },
          ...patch,
        })}
        session={state.session as Session}
        onAgain={nothing}
        onAnyway={nothing}
        onOtherVersion={nothing}
        onStatus={nothing}
        onDone={nothing}
      />,
    );

  it("says what is certain about the earbuds, and never more", () => {
    const good = { "nothing-written": true, "update-mode": true, "old-version-runs": true, incomplete: false, "one-of-two": false, unknown: false } as const;
    for (const [aftermath, isGood] of Object.entries(good)) {
      const html = failed({ aftermath: aftermath as keyof typeof good });
      expect(html).toContain(`data-aftermath="${aftermath}"`);
      expect(html.includes("notice-ok"), aftermath).toBe(isGood);
    }
  });

  it("says once which earbud must stay out of the case, whatever else went wrong", () => {
    const HALF = {
      left: "fw.fail.halfLeft",
      right: "fw.fail.halfRight",
      both: "fw.fail.halfBoth",
      one: "fw.fail.partlyWritten",
    } as const;
    const half = (halfWritten: keyof typeof HALF, key: MessageKey, failure: Partial<RunFailure> = {}) =>
      failed({ aftermath: "partly-written", halfWritten, error: new StudioError(key), ...failure }, { family: "huilian" });
    const says = (html: string, key: MessageKey) => html.includes(MESSAGES.en[key]);

    // The engine names it itself.
    for (const key of ["flash.hl.partway.left", "flash.hl.checkFailed.left", "flash.hl.finishLow"] as const) {
      expect(says(half("left", key), HALF.left), key).toBe(false);
    }
    expect(says(half("one", "flash.hl.partway.connected"), HALF.one)).toBe(false);
    // The connected one may go into the case then.
    expect(says(half("one", "flash.hl.otherLow.connected"), HALF.one)).toBe(false);
    // It speaks of something else, or only of one of the two.
    for (const [which, key] of [
      ["left", "flash.hl.otherDevice"],
      ["left", "flash.hl.inCase"],
      ["left", "flash.hl.otherLow.right"],
      ["left", "flash.hl.otherLow.connected"],
      ["one", "fw.huilian.tuningLost"],
      ["both", "flash.hl.checkFailed.right"],
    ] as const) {
      const html = half(which, key);
      expect(says(html, HALF[which]), key).toBe(true);
      expect(html, key).not.toContain("notice-ok");
      expect(html, key).toContain('data-aftermath="partly-written"');
    }
    // After Stop the error is not on the screen.
    expect(says(half("left", "flash.hl.partway.left", { stopped: true }), HALF.left)).toBe(true);
    // The finished one answered again: that one may go into the case, the other one may not.
    const same = half("left", "flash.hl.partway.left", { sameSide: "right" });
    expect(says(same, "fw.fail.sameRight") && says(same, HALF.left)).toBe(true);
    for (const key of Object.values(HALF)) expect(MESSAGES.en[key]).not.toMatch(/old version|still run/i);
  });

  it("says what helps an earbud that only has to restart, also after Stop", () => {
    const error = new StudioError("flash.hl.notRestarted.right");
    for (const stopped of [false, true]) {
      const html = failed({ error, stopped }, { family: "huilian" });
      expect(html).toContain(MESSAGES.en["flash.hl.notRestarted.right"]);
      expect(html).not.toContain(MESSAGES.en["fw.fail.askVersion"]);
      expect(failed({ error, stopped, halfWritten: "left" }, { family: "huilian" })).toContain(MESSAGES.en["fw.fail.halfLeft"]);
    }
    // The text says to connect again, then to install again. So do the buttons.
    const again = (id: number) => {
      state.session = { ...session, id, chipset: "huilian" };
      return failed({ error, aftermath: "unknown" }, { family: "huilian" });
    };
    expect(again(1)).toContain(MESSAGES.en["common.connectAgain"]);
    expect(again(2)).toContain(MESSAGES.en["common.tryAgain"]);
    expect(again(2)).not.toContain(MESSAGES.en["fw.fail.showVersion"]);
  });

  // An earbud leaves its updater only at the end of an update. In the case it starts right into it again.
  it("never sends a Huilian earbud that still waits for its update into the case", () => {
    const lastSentence = (text: string) => text.match(/[^.。]+[.。]$/)![0].trim();
    for (const locale of LOCALE_IDS) {
      const texts = MESSAGES[locale];
      for (const which of ["left", "right", "connected", "both"] as const) {
        const said = texts[`flash.hl.notRestarted.${which}`];
        expect(lastSentence(said), `${locale} ${which}`).toBe(lastSentence(texts[`flash.hl.partway.${which}`]));
        expect(said, `${locale} ${which}: 5 seconds in the case`).not.toContain("5");
      }
      expect(texts["fw.second.reportedBody"], locale).toContain(lastSentence(texts["fw.huilian.onlyAsked"]));
      expect(lastSentence(texts["fw.fail.updateMode"]), locale).toBe(lastSentence(texts["fw.huilian.onlyAsked"]));
    }
  });

  it("asks for a new connection where only that shows how it stands", () => {
    const connect = MESSAGES.en["common.connectAgain"];
    // Still on the connection the update was sent over.
    state.session = { ...session, id: 1 };
    expect(failed({ aftermath: "unknown" })).toContain(connect);
    expect(failed({ aftermath: "nothing-written", sameSide: "left" })).toContain(connect);
    expect(failed({ aftermath: "nothing-written" })).not.toContain(connect);
    state.session = session;
    const back = failed({ aftermath: "unknown" });
    expect(back).toContain(MESSAGES.en["fw.fail.showVersion"]);
    expect(back).not.toContain(MESSAGES.en["common.tryAgain"]);
    expect(failed({ aftermath: "nothing-written", sameSide: "left" })).toContain(MESSAGES.en["fw.continue"]);
  });

  it("goes on with the other earbud after the same one answered twice", () => {
    const failure = { aftermath: "update-mode", sameSide: "left" } as const;
    state.session = { ...session, id: 1 };
    const same = failed(failure);
    expect(same).toContain(MESSAGES.en["fw.fail.sameLeft"]);
    expect(same).toContain(MESSAGES.en["fw.fail.anyway"]);
    // A new connection can be the other one. It goes on with both out of the case.
    state.session = session;
    const html = failed(failure);
    expect(html).toContain(MESSAGES.en["fw.fail.sameBack"]);
    expect(html).toContain(MESSAGES.en["fw.fail.sameLeftBack"]);
    for (const over of ["fw.fail.sameSide", "fw.fail.sameLeft", "fw.fail.anyway", "fw.fail.updateMode"] as const) {
      expect(html, over).not.toContain(MESSAGES.en[over]);
    }
  });

  it("has a heading that leads to what is below it: the error, and the earbud that may not start", () => {
    const described = (html: string) => {
      const [, ids] = /<h1[^>]*aria-describedby="([^"]+)"/.exec(html)!;
      return ids.split(" ").map((id) => html.slice(html.indexOf(`id="${id}"`)).split(/<\/(?:p|div)>/)[0]).join(" ");
    };
    const stopped = failed(
      { stopped: true, aftermath: "partly-written", halfWritten: "left", error: new StudioError("flash.hl.partway.left") },
      { family: "huilian" },
    );
    expect(described(stopped)).toContain(MESSAGES.en["fw.fail.halfLeft"]);
    const damaged = described(failed({ aftermath: "nothing-written" }));
    expect(damaged).toContain(MESSAGES.en["fw.problem.damaged"]);
    expect(damaged).toContain(MESSAGES.en["fw.fail.nothingWritten"]);
  });

  it("sends the update again when only one earbud may have it, instead of asking for the version", () => {
    const error = new StudioError("flash.commit.refusedOneBattery");
    state.session = { ...session, id: 1 };
    expect(failed({ aftermath: "one-of-two", error })).toContain(MESSAGES.en["common.connectAgain"]);
    state.session = session;
    const html = failed({ aftermath: "one-of-two", error });
    expect(html).toContain(MESSAGES.en["fw.fail.oneOfTwo"]);
    expect(html).toContain(MESSAGES.en["common.tryAgain"]);
    expect(html).not.toContain(MESSAGES.en["fw.fail.showVersion"]);
  });

  it("offers to continue only where the written part is kept", () => {
    const aftermath = "old-version-runs";
    expect(failed({ aftermath, canContinue: true })).toContain(MESSAGES.en["fw.continue"]);
    expect(failed({ aftermath, canContinue: false })).toContain(MESSAGES.en["common.tryAgain"]);
    expect(failed({ stopped: true })).toContain(MESSAGES.en["fw.fail.stopped"]);
  });

  it("offers another version, and nothing else, for a build the earbuds do not take", () => {
    const html = failed({ aftermath: "old-version-runs", error: new StudioError("flash.buildRefused"), refused: true });
    expect(html).toContain(MESSAGES.en["fw.ready.otherVersion"]);
    for (const key of ["fw.continue", "common.tryAgain", "common.connectAgain", "firmware.continueHint"] as const) {
      expect(html, key).not.toContain(MESSAGES.en[key]);
    }
    // There are no versions to choose from for these earbuds, only files.
    const file = failed(
      { aftermath: "incomplete", error: new StudioError("flash.bt.wrongFile"), refused: true },
      { family: "bluetrum" },
    );
    expect(file).toContain(MESSAGES.en["fw.fail.otherFile"]);
    expect(file).not.toContain(MESSAGES.en["fw.ready.otherVersion"]);
    expect(file).not.toContain(MESSAGES.en["common.tryAgain"]);
  });

  it("offers a new connection where the text asks for one, even when the old one looks open", () => {
    const connect = MESSAGES.en["common.connectAgain"];
    const goOn = MESSAGES.en["fw.continue"];
    const silent = { aftermath: "old-version-runs", canContinue: true, error: new StudioError("flash.noAnswer.second") } as const;
    state.session = { ...session, id: 1 };
    expect(failed(silent)).toContain(connect);
    expect(failed(silent)).not.toContain(goOn);
    // The owner stopped it, and nothing says that the connection is bad.
    expect(failed({ ...silent, stopped: true })).toContain(goOn);
    state.session = session;
    expect(failed(silent)).toContain(goOn);
  });

  it("keeps the button and the texts together: every error that says to connect again is known", () => {
    for (const [key, text] of Object.entries(MESSAGES.en) as [MessageKey, string][]) {
      if (!key.startsWith("flash.") || key.startsWith("flash.read.")) continue;
      expect(asksToReconnect(say(key)), key).toBe(/connect again\b.*\bagain\b/i.test(text));
    }
  });

  it("does not call a broken off Bluetrum update unclear, and says what to do after Stop", () => {
    const error = new StudioError("flash.bt.cancelled");
    state.session = { ...session, id: 1, chipset: "bluetrum" };
    const html = failed({ aftermath: "incomplete", stopped: true, error }, { family: "bluetrum" });
    expect(html).toContain(MESSAGES.en["flash.bt.cancelled"]);
    expect(html).toContain(MESSAGES.en["common.connectAgain"]);
    expect(html).not.toContain(MESSAGES.en["fw.fail.unknown"]);
    state.session = { ...session, chipset: "bluetrum" };
    expect(failed({ aftermath: "incomplete", error }, { family: "bluetrum" })).toContain(MESSAGES.en["common.tryAgain"]);
  });

  it("ends on the finish page when the link closed during the install command and the new version answers", () => {
    const { family, build, device, link } = run();
    const error = new FlashError("flash.commit.unknown");
    const { fail } = beginRun({ family, build, device, link });
    fail({ error, stopped: false, ...followAiroha().ending(error, true), maybe: { ...RESULT, restartConfirmed: false } });
    expect(currentRun()?.phase).toBe("failed");
    markBack(2, RESULT.expected);
    expect(currentRun()?.phase).toBe("back");
    const html = receipt("en", currentRun()!);
    expect(html).toContain(MESSAGES.en["fw.receipt.finished"]);
    expect(html).not.toContain(MESSAGES.en["fw.fail.unknown"]);
    clearRun();
  });

  it("names the version once the earbuds report one, instead of asking for it again", () => {
    const after = { sessionId: 2, version: "V310.1.865.10.ULTRA.v1.7.0" };
    const told = failed({ error: new StudioError("flash.commit.oneOnly") }, { family: "yfy", after });
    expect(told).toContain("Your earbuds now report ULTRA 1.7.0.");
    expect(told).not.toContain(MESSAGES.en["fw.fail.unknown"]);
    expect(told).not.toContain(MESSAGES.en["fw.receipt.finished"]);
    expect(failed({}, { after: { sessionId: 2, version: null } })).toContain(MESSAGES.en["fw.fail.askVersion"]);
  });
});

describe("while firmware is written", () => {
  const writing = (patch: Partial<FlashRun> = {}) =>
    render("en", <InstallingScreen run={run({ phase: "writing", installing: false, result: null, progress: { step: STEP.copy, percent: 41.6, bud: 2 }, ...patch })} />);

  it("speaks the step and every ten percent, not every percent", () => {
    const html = writing();
    expect(html).toContain('aria-valuenow="41"');
    expect(html).toMatch(/role="status"[^>]*>Copy, 40 percent/);
  });

  it("keeps the numbers that count out of the hands of a page translator", () => {
    const counting = /\d/;
    const loose = (html: string) =>
      html
        .replace(/<(\w+)[^>]*translate="no"[^>]*>.*?<\/\1>/g, "")
        // Changes with every tenth percent only.
        .replace(/<p[^>]*role="status".*?<\/p>/g, "")
        .replaceAll(run().build.name, "")
        .split(/<[^>]*>/)
        .filter((text) => counting.test(text));
    const html = writing({
      timeLeft: { minutes: 3, higherSince: null },
      progress: { step: STEP.copy, percent: 41.6, bud: 2, report: say("flash.scan.second", { percent: 9 }) },
    });
    for (const n of [41, 3, 9]) expect(html).toMatch(new RegExp(`translate="no"[^>]*>${n}<`));
    expect(html.replace(/<[^>]*>/g, "")).toContain("Checking what is already on the second earbud (9%)…");
    expect(loose(html)).toEqual([]);
    vi.useFakeTimers({ now: 1_000 });
    const restarting = restart("en", run({ restartedAt: 1_000 }));
    expect(restarting).toMatch(/translate="no"[^>]*>2</);
    expect(loose(restarting)).toEqual([]);
  });

  it("offers to stop until the update is being installed", () => {
    expect(writing()).toContain(MESSAGES.en["fw.install.stop"]);
    expect(writing({ installing: true })).not.toContain(MESSAGES.en["fw.install.stop"]);
  });

  it("counts on while the earbuds install it and report nothing, and says how long that may take", () => {
    vi.useFakeTimers({ now: 1_000_000 });
    const since = (seconds: number) =>
      writing({
        installing: true,
        installingSince: Date.now() - seconds * 1000,
        progress: { step: STEP.restart, percent: 99, report: say("flash.installing.both") },
      });
    const words = (html: string) => html.replace(/<[^>]*>/g, "");
    expect(words(since(5))).toContain("Installing for 0:05");
    expect(words(since(5))).not.toContain(MESSAGES.en["fw.install.longWait"]);
    expect(words(since(125))).toContain("Installing for 2:05");
    expect(words(since(125))).toContain(MESSAGES.en["fw.install.longWait"]);
    // The clock is not read out every second.
    expect(since(125)).not.toMatch(/role="status"[^>]*>[^<]*2:05/);
  });

  it("says which earbud it is and counts only that one, where each needs an update of its own", () => {
    const timeLeft = { minutes: 0, higherSince: null };
    const huilian = (otherSideDone?: "left") =>
      writing({
        family: "huilian",
        device: { ...PAIR, units: "one-by-one" },
        progress: { step: STEP.copy, percent: 80, side: otherSideDone ? "right" : "left", done: 90, total: 100 },
        timeLeft,
        otherSideDone,
      });
    expect(huilian()).toContain("Earbud 1 of 2");
    expect(huilian()).toContain(MESSAGES.en["fw.install.lessThanMinuteEach"]);
    expect(huilian("left")).toContain("Earbud 2 of 2");
    // One percentage on the page: the picture does not add another one.
    expect(huilian().match(/\d+%</g)).toBeNull();
    // A pair in one go: the time is for both.
    const pair = writing({ progress: { step: STEP.copy, percent: 90, bud: 2, done: 90, total: 100 }, timeLeft });
    expect(pair).toContain(MESSAGES.en["fw.install.lessThanMinute"]);
    expect(pair).not.toMatch(/Earbud \d of 2/);
  });

  it("shows no text of an engine that is not translated", () => {
    const report = { stage: "program", percent: 41, message: "RACE 0x1C08 page 12" };
    expect(writing({ progress: { step: STEP.copy, percent: 41, report } })).not.toContain("0x1C08");
  });

  it("leaves out the page counter, and nothing the owner has to know", () => {
    const at = (report: object) => writing({ progress: { step: STEP.copy, percent: 41, bud: 1, report } });
    expect(at(say("flash.write.first", { done: 754, total: 6297 }))).not.toContain("754");
    expect(at(say("flash.away.second"))).toContain(MESSAGES.en["flash.away.second"]);
  });
});

describe("AirPods Max: Smart Case step after an update", () => {
  const marker = 'data-after-update="max-smart-case"';

  it.each(["en", "zh"] as const)("is shown while it restarts and on the receipt in %s", (locale) => {
    const m = MESSAGES[locale];
    for (const soundsOnly of [false, true]) {
      const max = { device: HEADSET, build: { ...run().build, soundsOnly } };
      for (const html of [restart(locale, run(max)), receipt(locale, back("152.6.23.50", max))]) {
        expect(html).toContain(marker);
        expect(html).toContain("notice notice-warn");
        expect(html).toContain(m["postFlash.maxSmartCaseTitle"]);
        expect(html).toContain(m["postFlash.maxSmartCase"]);
      }
    }
  });

  it.each(["yfy", "hr", "huilian", "bluetrum"] as const)("is not shown for earbuds (%s)", (family) => {
    expect(restart("en", run({ family }))).not.toContain(marker);
    expect(receipt("en", back("261212", { family }))).not.toContain(marker);
  });

  it("says what to do and why, in both languages", () => {
    expect(MESSAGES.en["postFlash.maxSmartCase"]).toBe(
      "Put the AirPods Max in its Smart Case for a few seconds, then take it out. Until you do, the button, ANC and wearing detection may not work.",
    );
    expect(MESSAGES.zh["postFlash.maxSmartCase"]).toMatch(/AirPods Max.*智能耳机套.*按钮.*降噪.*佩戴检测/);
    expect(MESSAGES.zh["postFlash.maxSmartCaseTitle"]).toMatch(/AirPods Max/);
  });

  it("covers every Max target Studio can flash, official and custom, single and L+R", () => {
    // Every catalog build for a Max model goes through the TigerBuilder (YFY) flasher, which
    // starts its runs as a headset when isMaxHeadset, and isMaxHeadset includes the explicit
    // model category.
    const maxModels = SUPPORTED_MODELS.filter((m) => m.category === "max");
    expect(maxModels.map((m) => m.id)).toEqual(["max-v3-tb"]);
    for (const model of maxModels) expect(model.chipset, model.id).toBe("airoha-yfy");
    const maxBuilds = COMMUNITY_FIRMWARES.filter((f) => maxModels.some((m) => m.id === f.modelId));
    // Official Max firmware comes from the FlyCC download or a local file; both are flashed
    // by the same flasher.
    expect(maxBuilds.some((f) => f.bundledLeftUrl && f.bundledRightUrl)).toBe(true);
    expect(maxBuilds.some((f) => f.bundledUrl)).toBe(true);
    // No Max model is served by the HR or Huilian flashers.
    for (const model of SUPPORTED_MODELS.filter((m) => m.chipset !== "airoha-yfy")) {
      expect(model.category, model.id).not.toBe("max");
    }
    const source = fs.readFileSync("src/firmware/useTbFlasher.ts", "utf8");
    expect(source).toMatch(
      /const isMaxHeadset = Boolean\(\s*yfy\?\.settings\.isAirPodsMax \|\| view\?\.model\?\.category === "max",?\s*\)/,
    );
    expect(source.match(/beginRun\(/g)).toHaveLength(1);
    expect(source).toContain('...runDevice(yfy, isMaxHeadset ? "headset" : "pair"),');
  });
});

describe("the texts kept from the checklist", () => {
  it("say when to pair again, and are translated", () => {
    expect(MESSAGES.en["postFlash.repair"]).toMatch(/Forget|forget/);
    expect(MESSAGES.zh["postFlash.repair"]).toMatch(/忽略/);
    const keys = (Object.keys(MESSAGES.en) as MessageKey[]).filter((k) => k.startsWith("postFlash."));
    for (const key of keys) {
      expect(MESSAGES.zh[key], key).not.toBe(MESSAGES.en[key]);
      expect(MESSAGES.zh[key], key).toMatch(/[一-鿿]/);
    }
  });
});
