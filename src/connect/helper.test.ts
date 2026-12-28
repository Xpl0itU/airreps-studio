import { afterEach, beforeEach, describe, expect, it, vi } from "vitest";
import {
  connectGuidance,
  type ConnectFailureReason,
  type ConnectGuidanceInput,
  type ConnectTransport,
  type HostOs,
} from "../lib/connectGuidance";
import { BRIDGE_STEP, VERDICT_SEEN, helperCard, offerOtherDevice, type HelperCard } from "./helper";
import { clearJournal, KEEP_MS, describeJournal, forgetTried, noteAttempt, noteClosing, noteListed, noteTried, readJournal, restartSteps, type Attempt } from "./journal";
import { STEP_LOOK } from "./steps";
import { likelyUnsupported } from "./verdict";

interface Failure extends Partial<ConnectGuidanceInput> {
  os: HostOs;
  transport: ConnectTransport;
  reason: ConnectFailureReason;
  filtered?: boolean;
}

/** The card after this failure, with whatever the journal holds. */
function card({ filtered = false, ...f }: Failure): HelperCard {
  const guidance = connectGuidance({
    brave: false,
    serialSupported: f.os !== "ios",
    bleSupported: true,
    bridgeRunning: false,
    ...f,
  });
  return helperCard({ guidance, transport: f.transport, reason: f.reason, os: f.os, filtered, journal: readJournal() });
}

/** Marks one step after the other as done and lists what was shown. */
function walk(failure: Failure): string[] {
  const seen: string[] = [];
  for (let i = 0; i < 20; i++) {
    const c = card(failure);
    if (c.kind === "step") {
      seen.push(`${c.step} > ${c.action}`);
      expect(STEP_LOOK[c.step], c.step).toBeDefined();
      noteTried(c.step);
    } else if (c.kind === "bridge") {
      seen.push(`bridge ${c.mode}`);
      noteTried(BRIDGE_STEP);
    } else return [...seen, c.kind];
  }
  throw new Error(`never ends: ${seen.join(", ")}`);
}

const attempt = (over: Partial<Attempt>): Attempt => ({ transport: "webserial", reason: "handshake", ms: 5_000, ...over });

beforeEach(() => {
  const store = new Map<string, string>();
  vi.stubGlobal("window", {
    localStorage: {
      getItem: (k: string) => store.get(k) ?? null,
      setItem: (k: string, v: string) => void store.set(k, v),
      removeItem: (k: string) => void store.delete(k),
    },
  });
  clearJournal();
});
afterEach(() => {
  clearJournal();
  vi.unstubAllGlobals();
});

describe("the step-by-step help", () => {
  it("asks first whether the earbuds were in the list, and goes the matching way", () => {
    const closed: Failure = { os: "windows", transport: "webserial", reason: "picker-dismissed" };
    expect(card(closed)).toEqual({ kind: "ask" });
    noteListed("webserial", false);
    // Missing: picking the right entry can't help.
    expect(walk(closed)).toEqual([
      "guide.winPair > serial",
      "guide.winRepair > serial",
      "guide.winOthers > serial",
      "guide.stepCloseApps > serial",
      "end",
    ]);
    restartSteps();
    noteListed("webserial", true);
    expect(card(closed)).toMatchObject({ kind: "step", step: "guide.pickEntry", number: 1, of: 5 });
  });

  it("remembers what was done when the next failure is another one", () => {
    noteTried("guide.stepBudsOut");
    expect(walk({ os: "windows", transport: "webserial", reason: "port-open" })).toEqual([
      "guide.portBusy > serial",
      "guide.tryOtherEntry > serial",
      "guide.winRepair > serial",
      "end",
    ]);
  });

  it("goes for the TigerBuilder list once the standard entry stayed silent, then back to the full one", () => {
    expect(walk({ os: "android", transport: "webserial", reason: "handshake", serialEntry: "spp" })).toEqual([
      "guide.standardEntryTb > serial-tb",
      "guide.stepBudsOut > serial",
      "guide.phoneCloseApps > serial",
      "end",
    ]);
  });

  it("leads away from Bluetooth LE wherever the other way exists", () => {
    const first = card({ os: "windows", transport: "webbluetooth", reason: "ble-connect" });
    expect(first).toMatchObject({ kind: "step", step: "guide.serialAlt", action: "serial" });
    const phone = card({ os: "android", transport: "webbluetooth", reason: "ble-connect" });
    expect(phone).toMatchObject({ kind: "step", step: "guide.androidPair", action: "serial" });
    const dropped = card({ os: "android", transport: "webbluetooth", reason: "link-dropped" });
    expect(dropped).toMatchObject({ kind: "step", step: "guide.androidSerialAlt", action: "serial" });
  });

  it("opens the full list after a filtered one before anything else", () => {
    const f: Failure = { os: "android", transport: "webbluetooth", reason: "picker-dismissed", serialSupported: false, filtered: true };
    expect(card(f)).toMatchObject({ step: "connect.filteredMissed", action: "ble-all" });
    noteTried("connect.filteredMissed");
    expect(card(f)).toEqual({ kind: "ask" });
  });

  it("starts with the Bridge on a Mac, and does not let go of it while it is not running", () => {
    expect(walk({ os: "macos", transport: "webserial", reason: "port-open" })).toEqual([
      "bridge setup",
      "guide.macBleAlt > ble",
      "end",
    ]);
    // Skipped before, but now it is what is missing.
    expect(card({ os: "macos", transport: "bridge", reason: "bridge-not-running" })).toEqual({
      kind: "bridge",
      mode: "setup",
    });
  });

  it("tries the other channel of the same earbuds first on the Bridge", () => {
    expect(card({ os: "macos", transport: "bridge", reason: "handshake", bridgeOther: true })).toMatchObject({
      step: "connect2.bridgeOtherChannel",
      action: "bridge-other",
    });
  });

  it("goes back to known earbuds without the list, except where the list is the point", () => {
    expect(walk({ os: "windows", transport: "webserial", reason: "earbuds-away", knownEntry: true })).toEqual([
      "guide.winPair > known",
      "connect2.droppedOtherDevice > known",
      "guide.portBusy > known",
      "guide.winRepair > serial",
      "end",
    ]);
    restartSteps();
    expect(walk({ os: "android", transport: "webserial", reason: "port-open", knownEntry: true })).toEqual([
      "guide.androidPortBusy > known",
      "guide.stepBudsOut > known",
      "guide.tryOtherEntry > serial",
      "guide.androidRepair > serial",
      "end",
    ]);
  });

  it("stops the browser on Android only after they were paired again and the list was still empty (#69)", () => {
    noteListed("webserial", false);
    expect(walk({ os: "android", transport: "webserial", reason: "picker-dismissed" })).toEqual([
      "guide.androidPair > serial",
      "guide.androidRepair > serial",
      "guide.androidRestart > serial",
      "guide.phoneCloseApps > serial",
      "end",
    ]);
  });

  it("goes back to the same earbuds over the Bridge too, and never on to another pair", () => {
    const away: Failure = { os: "macos", transport: "bridge", reason: "earbuds-away", bridgeRunning: true, knownEntry: true };
    const c = card(away);
    expect(c).toMatchObject({ kind: "step", action: "known" });
    // The way in is running, so nothing about setting it up.
    expect(walk(away).join()).not.toContain("bridge ");
  });

  it("goes back one step at a time, also to the Bridge", () => {
    const failure: Failure = { os: "windows", transport: "webserial", reason: "port-open" };
    expect(card(failure)).toMatchObject({ step: "guide.portBusy", number: 1, previous: null });
    noteTried("guide.portBusy");
    expect(card(failure)).toMatchObject({ number: 2, previous: "guide.portBusy" });
    forgetTried("guide.portBusy");
    expect(card(failure)).toMatchObject({ step: "guide.portBusy", number: 1, previous: null });
    clearJournal();
    // A step of another failure is not part of this path.
    noteTried("guide.iosCaseFirst");
    expect(card(failure)).toMatchObject({ previous: null });
    noteTried(BRIDGE_STEP);
    expect(card({ ...failure, os: "macos" })).toMatchObject({ kind: "step", previous: BRIDGE_STEP });
  });

  it("sends a Mac to the Bridge unless its browser has reached these earbuds before", () => {
    const away: Failure = { os: "macos", transport: "webserial", reason: "earbuds-away" };
    expect(card(away)).toEqual({ kind: "bridge", mode: "setup" });
    expect(card({ ...away, knownEntry: true })).toMatchObject({ step: "guide.bridgeNoDevicesStep", action: "known" });
  });

  it("notices the Bridge as soon as it runs", () => {
    const missing: Failure = { os: "macos", transport: "bridge", reason: "bridge-not-running" };
    expect(card({ ...missing, bridgeRunning: true })).toEqual({ kind: "bridge", mode: "ready" });
    expect(card({ ...missing, bridgeRunning: true, bridgeOutdated: true })).toEqual({ kind: "bridge", mode: "update" });
  });

  it("shows instructions that belong together as one card", () => {
    const blocked = card({ os: "macos", transport: "bridge", reason: "bridge-blocked" });
    expect(blocked).toMatchObject({ kind: "list", action: "reload" });
    const brave = card({ os: "android", brave: true, transport: "webbluetooth", reason: "ble-disabled" });
    expect(brave.kind).toBe("list");
  });

  it("reloads the page on an iPhone that is refused, and ends at another device", () => {
    const steps = walk({ os: "ios", transport: "webbluetooth", reason: "ble-refused" });
    expect(steps[0]).toBe("connect2.iosReload > reload");
    expect(steps.at(-2)).toBe("guide.iosUseComputer > other-device");
    clearJournal();
    // The same device again, without the list that is so hard to open.
    expect(card({ os: "ios", transport: "webbluetooth", reason: "ble-connect" })).toMatchObject({
      step: "guide.iosCaseFirst",
      action: "ble-same",
    });
  });

  it("offers another device on an iPhone after two failures, never elsewhere", () => {
    noteAttempt(attempt({ transport: "webbluetooth", reason: "ble-connect" }));
    expect(offerOtherDevice("ios", readJournal())).toBe(false);
    noteAttempt(attempt({ transport: "webbluetooth", reason: "ble-connect" }));
    expect(offerOtherDevice("ios", readJournal())).toBe(true);
    expect(offerOtherDevice("windows", readJournal())).toBe(false);
  });

  it.each(["macos", "windows", "linux", "chromeos", "android", "ios"] as const)("always comes to an end on %s", (os) => {
    const reasons: ConnectFailureReason[] = [
      "picker-dismissed", "picker-not-shown", "port-open", "earbuds-away", "handshake", "link-dropped", "ble-connect", "ble-refused",
      "ble-no-service", "ble-nothing-found", "ios-list-never-opened", "bridge-no-devices", "unsupported", "unknown",
    ];
    for (const transport of ["webserial", "webbluetooth", "bridge"] as const) {
      for (const reason of reasons) {
        clearJournal();
        noteListed(transport, false);
        expect(["end", "list"], `${transport} ${reason}`).toContain(walk({ os, transport, reason }).at(-1));
      }
    }
  });
});

describe("earbuds that most likely can't work with Studio", () => {
  const silent = attempt({ serialEntry: "spp" });
  const noTigerBuilder = attempt({ reason: "picker-dismissed", tbOnly: true });

  /** Awake, and not in the hands of a phone app. */
  const ruledOut = () => {
    noteTried("guide.stepBudsOut");
    noteTried("guide.stepCloseApps");
  };

  it("does not diagnose a new visit from old failures in a tab left open", () => {
    const now = Date.now();
    const clock = vi.spyOn(Date, "now").mockReturnValue(now);
    try {
      ruledOut();
      noteAttempt(silent);
      noteAttempt(silent);
      noteListed("webserial", false);
      clock.mockReturnValue(now + KEEP_MS);
      noteAttempt(noTigerBuilder);
      expect(likelyUnsupported(readJournal(), false)).toBeNull();
      expect(readJournal()).toEqual({ attempts: [noTigerBuilder], tried: [], listed: {} });
    } finally {
      clock.mockRestore();
    }
  });

  it("takes two different signs, not the same one twice", () => {
    ruledOut();
    noteAttempt(silent);
    noteAttempt(silent);
    expect(likelyUnsupported(readJournal(), false)).toBeNull();
    noteAttempt(noTigerBuilder);
    expect(likelyUnsupported(readJournal(), false)).toEqual(["connect2.signSilent", "connect2.signNoTbEntry"]);
    const verdict: Failure = { os: "windows", transport: "webserial", reason: "handshake", serialEntry: "spp" };
    expect(card(verdict).kind).toBe("unlikely");
    // "Keep trying" leads on to the steps.
    noteTried(VERDICT_SEEN);
    expect(card(verdict).kind).toBe("step");
  });

  it("waits for the usual causes of silence to be out of the way, and for a second try", () => {
    noteAttempt(silent);
    noteAttempt(noTigerBuilder);
    // Most earbuds are not in the TigerBuilder list, and these may just be asleep.
    expect(likelyUnsupported(readJournal(), false)).toBeNull();
    noteAttempt(silent);
    expect(likelyUnsupported(readJournal(), false)).toBeNull();
    noteTried("guide.stepBudsOut");
    expect(likelyUnsupported(readJournal(), false)).toBeNull();
    noteTried("guide.phoneCloseApps");
    expect(likelyUnsupported(readJournal(), false)).toHaveLength(2);
    clearJournal();
    ruledOut();
    noteAttempt(silent);
    noteAttempt(noTigerBuilder);
    expect(likelyUnsupported(readJournal(), false)).toBeNull();
  });

  it("counts an Airoha chip that is not from TigerBuilder, but not alone", () => {
    ruledOut();
    // HR earbuds have such a chip too, and answer on the standard entry.
    noteAttempt(attempt({ serialEntry: "airoha", otherAiroha: true }));
    noteAttempt(attempt({ serialEntry: "airoha", otherAiroha: true }));
    expect(likelyUnsupported(readJournal(), false)).toBeNull();
    noteAttempt(silent);
    noteAttempt(silent);
    expect(likelyUnsupported(readJournal(), false)).toEqual(["connect2.signSilent", "connect2.signOtherAiroha"]);
  });

  it("does not call such a chip silent over the Bridge as well", () => {
    ruledOut();
    const answered = attempt({ transport: "bridge", otherAiroha: true });
    noteAttempt(answered);
    noteAttempt(answered);
    expect(likelyUnsupported(readJournal(), true)).toBeNull();
    noteAttempt(attempt({ transport: "bridge" }));
    noteAttempt(attempt({ transport: "bridge" }));
    expect(likelyUnsupported(readJournal(), true)).toEqual(["connect2.signOtherAiroha", "connect2.signBridgeSilent"]);
  });

  it("does not count what proves nothing", () => {
    ruledOut();
    noteAttempt(silent);
    noteAttempt(silent);
    // Closed too fast to have looked, a lost link, an entry that only echoes, a port that did not open.
    noteAttempt(attempt({ reason: "picker-dismissed", tbOnly: true, ms: 400 }));
    noteAttempt(attempt({ reason: "link-dropped" }));
    noteAttempt(attempt({ serialEntry: "spp", echo: true }));
    noteAttempt(attempt({ reason: "port-open" }));
    expect(likelyUnsupported(readJournal(), false)).toBeNull();
  });

  it("ignores silence in a Mac's browser, where macOS may have opened the wrong channel", () => {
    ruledOut();
    noteAttempt(silent);
    noteAttempt(silent);
    noteAttempt(noTigerBuilder);
    noteAttempt(attempt({ transport: "bridge" }));
    noteAttempt(attempt({ transport: "bridge" }));
    // Silence over the Bridge counts, but it is one sign and not two.
    expect(likelyUnsupported(readJournal(), true)).toBeNull();
    noteAttempt(attempt({ transport: "webbluetooth", reason: "ble-no-service" }));
    expect(likelyUnsupported(readJournal(), true)).toEqual(["connect2.signBridgeSilent", "connect2.signNoService"]);
  });

  it("only believes 'not in the list' after they were paired again", () => {
    ruledOut();
    noteAttempt(silent);
    noteAttempt(silent);
    noteAttempt(attempt({ reason: "picker-dismissed" }));
    noteListed("webserial", false);
    expect(likelyUnsupported(readJournal(), false)).toBeNull();
    noteTried("guide.winRepair");
    // On Windows one other device can empty the list (#104).
    expect(likelyUnsupported(readJournal(), false)).toBeNull();
    noteTried("guide.winOthers");
    expect(likelyUnsupported(readJournal(), false)).toEqual(["connect2.signSilent", "connect2.signNotListed"]);
  });

  it("only believes 'not in the list' on Android after the browser was stopped too (#69)", () => {
    ruledOut();
    noteAttempt(silent);
    noteAttempt(silent);
    noteAttempt(attempt({ reason: "picker-dismissed" }));
    noteListed("webserial", false);
    noteTried("guide.androidRepair");
    expect(likelyUnsupported(readJournal(), false)).toBeNull();
    noteTried("guide.androidRestart");
    expect(likelyUnsupported(readJournal(), false)).toEqual(["connect2.signSilent", "connect2.signNotListed"]);
  });
});

describe("the journal", () => {
  it("survives a reload, because reloading is one of the steps", async () => {
    noteAttempt(attempt({ transport: "webbluetooth", reason: "ble-connect", timedOut: true }));
    noteTried("connect2.iosReload");
    vi.resetModules();
    const fresh = await import("./journal");
    expect(fresh.readJournal().attempts).toHaveLength(1);
    expect(fresh.readJournal().tried).toEqual(["connect2.iosReload"]);
  });

  it("counts a step that stops the browser as done once Studio is opened again", async () => {
    noteTried("guide.androidRepair");
    noteClosing("guide.androidRestart");
    // Still on the screen: not done yet.
    expect(readJournal().tried).toEqual(["guide.androidRepair"]);
    for (let opened = 0; opened < 2; opened++) {
      vi.resetModules();
      const fresh = await import("./journal");
      expect(fresh.readJournal().tried).toEqual(["guide.androidRepair", "guide.androidRestart"]);
      expect(fresh.describeJournal(fresh.readJournal())).toContain("steps done: androidRepair, androidRestart");
    }
    // Another step took its place, so opening Studio again says nothing about it.
    noteClosing(undefined);
    vi.resetModules();
    expect((await import("./journal")).readJournal().tried).toEqual(["guide.androidRepair"]);
  });

  it("survives a restart of the browser, but not until the next visit", async () => {
    noteTried("guide.winRepair");
    const now = Date.now();
    const clock = vi.spyOn(Date, "now");
    for (const [later, tried] of [[KEEP_MS - 60_000, ["guide.winRepair"]], [KEEP_MS + 60_000, []]] as const) {
      clock.mockReturnValue(now + later);
      vi.resetModules();
      const fresh = await import("./journal");
      expect(fresh.readJournal().tried).toEqual(tried);
    }
    clock.mockRestore();
  });

  it("keeps the original deadline after a reload and extends it on the next write", async () => {
    const now = Date.now();
    const clock = vi.spyOn(Date, "now").mockReturnValue(now);
    try {
      noteTried("guide.winRepair");
      vi.resetModules();
      const fresh = await import("./journal");
      clock.mockReturnValue(now + KEEP_MS - 1);
      expect(fresh.readJournal().tried).toEqual(["guide.winRepair"]);
      clock.mockReturnValue(now + KEEP_MS);
      expect(fresh.readJournal().tried).toEqual([]);
      fresh.noteTried("guide.winPair");
      clock.mockReturnValue(now + 2 * KEEP_MS - 1);
      fresh.noteTried("guide.winRepair");
      clock.mockReturnValue(now + 2 * KEEP_MS);
      expect(fresh.readJournal().tried).toEqual(["guide.winPair", "guide.winRepair"]);
    } finally {
      clock.mockRestore();
    }
  });

  it("puts everything that was tried into one line for a report", () => {
    noteAttempt(attempt({ serialEntry: "spp" }));
    noteAttempt(attempt({ serialEntry: "spp" }));
    noteAttempt(attempt({ transport: "webbluetooth", reason: "ble-connect", timedOut: true }));
    noteListed("webserial", true);
    noteTried("guide.stepBudsOut");
    expect(describeJournal(readJournal())).toBe(
      "failed: 2x webserial handshake, spp entry; 1x webbluetooth ble-connect, timed out | in the list: webserial yes | steps done: stepBudsOut",
    );
  });

  it("starts over without forgetting what failed", () => {
    noteAttempt(attempt({ serialEntry: "spp" }));
    noteTried("guide.stepBudsOut");
    restartSteps();
    expect(readJournal()).toMatchObject({ tried: [], listed: {} });
    expect(readJournal().attempts).toHaveLength(1);
  });

  it("copes with damaged storage", async () => {
    window.localStorage.setItem("airreps.connectJournal", "{not json");
    vi.resetModules();
    const fresh = await import("./journal");
    expect(fresh.readJournal().attempts).toEqual([]);
  });
});
