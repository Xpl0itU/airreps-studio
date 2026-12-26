import { afterEach, beforeEach, describe, expect, it, vi } from "vitest";
import { HrClient } from "./hr";
import { HrDemoTransport } from "./demo/hr";
import {
  clearHrOtaRecovery,
  type HrRecoverySession,
  loadHrOtaRecovery,
  notThisHrPair,
  restoreHrOtaRecovery,
  saveHrOtaRecovery,
} from "./hrRecovery";
import { hasUpdateRecords, keepUpdateRecords } from "./updateRecords";

const KEY = "airreps.hrOtaRecovery.v2";
const DAY = 24 * 3600 * 1000;
let store: Map<string, string>;
let nextId = 100;
beforeEach(() => {
  store = new Map();
  vi.stubGlobal("localStorage", {
    getItem: (k: string) => store.get(k) ?? null,
    setItem: (k: string, v: string) => void store.set(k, v),
    removeItem: (k: string) => void store.delete(k),
  });
  vi.useFakeTimers({ now: Date.UTC(2026, 11, 24), toFake: ["Date"] });
});
afterEach(() => {
  vi.useRealTimers();
  vi.unstubAllGlobals();
});

type Info = HrRecoverySession["info"];
const PAIR_A: Info = {
  otaVersion: "A5G_BY_G23_M03_EQ2_012_20250715_L",
  bluetoothName: "Test pair A",
  serial: "TESTCASE000A",
  serialLeft: "TESTLEFT000A",
  serialRight: "TESTRGHT000A",
};
/** What an update leaves behind: a name and serial numbers every new pair has. */
const RESET: Partial<Info> = {
  otaVersion: "A5G_BY_G23_M03_EQ2_014_20260301_L",
  bluetoothName: "AirPods Pro",
  serial: "FACTORY00001",
  serialLeft: "",
  serialRight: "",
};
const connection = (info: Partial<Info> = {}, iconId = 2, kind = "webserial"): HrRecoverySession => ({
  id: nextId++,
  kind,
  info: { ...PAIR_A, ...info },
  settings: { iconId, eqEnable: 1 },
});
const update = (session = connection()) => {
  vi.setSystemTime(Date.now() + 1000);
  saveHrOtaRecovery(session);
  return session;
};

describe("the HR name and serial backup", () => {
  it("offers only what the update reset, on a later connection", () => {
    const updated = update();
    expect(loadHrOtaRecovery(updated)).toBeNull();
    expect(loadHrOtaRecovery(connection({ ...RESET, serial: PAIR_A.serial }))).toMatchObject({
      samePair: true,
      snapshot: {
        btName: "Test pair A",
        serial: "",
        serialLeft: "TESTLEFT000A",
        serialRight: "TESTRGHT000A",
        iconId: null,
        eqEnable: null,
        savedAt: Date.now(),
      },
    });
  });

  it("asks when the serial numbers changed, because it may be another pair", () => {
    update();
    expect(loadHrOtaRecovery(connection(RESET))).toMatchObject({
      samePair: false,
      snapshot: { btName: "Test pair A", serial: "TESTCASE000A" },
    });
    // The question has a name in it also when the update left the name alone.
    expect(loadHrOtaRecovery(connection({ ...RESET, bluetoothName: "Test pair A" }))).toMatchObject({
      samePair: false,
      snapshot: { btName: "" },
      was: { btName: "Test pair A" },
    });
  });

  it("is not offered to a pair again after the owner said it is another one", () => {
    update();
    const other = { bluetoothName: "Test pair B", serial: "TESTCASE000B", serialLeft: "", serialRight: "" };
    const session = connection(other);
    notThisHrPair(session, loadHrOtaRecovery(session)!.snapshot);
    expect(loadHrOtaRecovery(connection(other))).toBeNull();
    // It waits for the right pair, also when the update reset those serial numbers.
    expect(loadHrOtaRecovery(connection(RESET))).toMatchObject({ samePair: false });
    expect(loadHrOtaRecovery(connection({ bluetoothName: "AirPods Pro" }))).toMatchObject({ samePair: true });
  });

  it("is never offered to another model, nor when the model is unknown", () => {
    update();
    expect(loadHrOtaRecovery(connection({ ...RESET, otaVersion: "A6E_BY_G02_A6F_ST_01" }))).toBeNull();
    expect(loadHrOtaRecovery(connection({ ...RESET, otaVersion: null }))).toBeNull();
    update(connection({ otaVersion: null }));
    expect(loadHrOtaRecovery(connection({ ...RESET, otaVersion: null }))).toBeNull();
  });

  it("is forgotten once the pair came back unchanged, so another pair is not asked", () => {
    update();
    expect(loadHrOtaRecovery(connection())).toBeNull();
    expect(loadHrOtaRecovery(connection(RESET))).toBeNull();
  });

  it("does not blame the update for the owner's own rename", () => {
    update();
    expect(loadHrOtaRecovery(connection({ bluetoothName: "AirPods Pro" }))?.snapshot.btName).toBe("Test pair A");
    expect(loadHrOtaRecovery(connection({ bluetoothName: "My new name" }))).toBeNull();
  });

  it("survives a second update that starts from the reset values", () => {
    update();
    // Only the name and the icon were reset: the serial numbers still tell the pair.
    const reset = [{ bluetoothName: "AirPods Pro" }, 0] as const;
    update(connection(...reset));
    expect(loadHrOtaRecovery(connection(...reset))).toMatchObject({
      samePair: true,
      snapshot: { btName: "Test pair A", iconId: 2 },
    });
  });

  it("survives a second update when the first one reset the serial numbers too", () => {
    update();
    update(connection(RESET));
    expect(loadHrOtaRecovery(connection(RESET))).toMatchObject({
      samePair: false,
      snapshot: { btName: "Test pair A", serial: "TESTCASE000A", serialLeft: "TESTLEFT000A" },
    });
  });

  it("keeps the backups of three pairs apart and forgets one at a time", () => {
    const pair = (n: number) => ({
      otaVersion: `A5G_BY_G23_M0${n}_EQ2_012_20250715_L`,
      serial: `TESTCASE000${n}`,
      bluetoothName: `Pair ${n}`,
    });
    for (const n of [1, 2, 3, 4]) update(connection(pair(n)));
    const back = (n: number) => loadHrOtaRecovery(connection({ ...pair(n), bluetoothName: "AirPods Pro" }));
    expect(back(1)).toBeNull();
    expect([2, 3, 4].map((n) => back(n)?.snapshot.btName)).toEqual(["Pair 2", "Pair 3", "Pair 4"]);
    clearHrOtaRecovery(back(3)!.snapshot);
    expect([2, 3, 4].map((n) => back(n)?.snapshot.btName)).toEqual(["Pair 2", undefined, "Pair 4"]);
  });

  it("neither stores nor offers anything in the demo", () => {
    update(connection({}, 2, "demo"));
    expect(store.size).toBe(0);
    update();
    expect(loadHrOtaRecovery(connection(RESET, 0, "demo"))).toBeNull();
  });

  it("expires after two weeks", () => {
    update();
    vi.setSystemTime(Date.now() + 15 * DAY);
    expect(loadHrOtaRecovery(connection(RESET))).toBeNull();
  });
});

describe("the HR backup that Studio 1 left behind", () => {
  const KEY_V1 = "airreps.hrOtaRecovery.v1";
  const old = {
    btName: "Test pair A",
    serial: "TESTCASE000A",
    serialLeft: "TESTLEFT000A",
    serialRight: "TESTRGHT000A",
    iconId: 2,
    eqEnable: 1,
  };
  const leave = (change: object = {}) =>
    store.set(KEY_V1, JSON.stringify({ ...old, savedAt: Date.now() - 90 * DAY, ...change }));
  const renamed = () => connection({ bluetoothName: "AirPods Pro" });

  it("is offered to the pair with its serial number, however old it is", () => {
    leave();
    expect(hasUpdateRecords()).toBe(true);
    expect(loadHrOtaRecovery(renamed())).toMatchObject({
      samePair: true,
      fromV1: true,
      snapshot: { btName: "Test pair A", serial: "" },
    });
    expect([...store.keys()]).toEqual([KEY]);
    // Two weeks from now on, like every other one.
    vi.setSystemTime(Date.now() + 13 * DAY);
    expect(loadHrOtaRecovery(renamed())).not.toBeNull();
    vi.setSystemTime(Date.now() + 2 * DAY);
    expect(loadHrOtaRecovery(renamed())).toBeNull();
  });

  it("is only a question for a pair with another serial number", () => {
    leave();
    expect(loadHrOtaRecovery(connection(RESET))).toMatchObject({ samePair: false, fromV1: true });
  });

  it("is dropped when it came from the demo", () => {
    leave({ serial: "TH54W71MW1" });
    expect(loadHrOtaRecovery(connection(RESET))).toBeNull();
    expect(store.get(KEY)).toBe("[]");
  });

  it("is still there after an update, and after one that never started", () => {
    leave();
    const putBack = keepUpdateRecords();
    update(renamed());
    expect(store.has(KEY_V1)).toBe(false);
    expect(loadHrOtaRecovery(renamed())?.snapshot.btName).toBe("Test pair A");
    putBack();
    expect([...store.keys()]).toEqual([KEY_V1]);
    expect(loadHrOtaRecovery(renamed())?.snapshot.btName).toBe("Test pair A");
  });
});

describe("restoring the HR name and serials", () => {
  const saved = {
    btName: "Test pair A",
    serial: "TESTCASE000A",
    serialLeft: "TESTLEFT000A",
    serialRight: "",
    iconId: 2,
    eqEnable: null,
    savedAt: 0,
  };

  it("writes what was saved and nothing else", async () => {
    vi.useRealTimers();
    const buds = new HrDemoTransport();
    const hr = new HrClient(buds);
    await restoreHrOtaRecovery(hr, saved);
    expect(buds.state).toMatchObject({ ca: "Test pair A", sn: "TESTCASE000A", snl: "TESTLEFT000A" });
    expect(buds.sentCommands.filter((line) => line.includes("="))).toEqual([
      "AT+CA=Test pair A",
      "AT+SN=TESTCASE000A",
      "AT+SNL=TESTLEFT000A",
      "AT+ICON=2",
    ]);
    await hr.close();
  });

  it("fails when the earbuds report another serial number, after writing the rest", async () => {
    vi.useRealTimers();
    const buds = new HrDemoTransport();
    const hr = new HrClient(buds);
    vi.spyOn(hr, "setSerial").mockResolvedValue("FACTORY00001");
    await expect(restoreHrOtaRecovery(hr, saved)).rejects.toMatchObject({
      text: { key: "flash.restore.notKept" },
      message: expect.stringContaining("case serial"),
    });
    expect(buds.state.snl).toBe("TESTLEFT000A");
    // No answer at all is no success either.
    vi.spyOn(hr, "setSerial").mockResolvedValue(null);
    await expect(restoreHrOtaRecovery(hr, saved)).rejects.toMatchObject({ text: { key: "flash.restore.notKept" } });
    await hr.close();
  });
});
